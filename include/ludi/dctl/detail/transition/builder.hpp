//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_TRANSITION_BUILDER_HPP
#define LUDI_DCTL_DETAIL_TRANSITION_BUILDER_HPP

#include <ludi/dctl/detail/rules/type_traits.hpp>
#include <ludi/dctl/detail/state/color.hpp>
#include <ludi/dctl/detail/state/piece.hpp>
#include <ludi/dctl/detail/util/type_traits.hpp>  // board_t, rules_t, set_t, value_t
#include <xstd/misc/attributes/always_inline.hpp> // XSTD_ALWAYS_INLINE
#include <algorithm>                              // none_of
#include <cassert>                                // assert
#include <compare>                                // is_eq, is_gt, is_lt
#include <concepts>                               // same_as
#include <cstddef>                                // size_t

namespace ludi::dctl::detail {

template<class...>
class builder;

template<color Side, class DuplicatesPolicy, class State, class SequenceContainer>
class builder<color_<Side>, DuplicatesPolicy, State, SequenceContainer>
{
public:
        using to_move_                  = color_<Side>;
        static constexpr auto to_move_c = color_c<Side>;
        using action_type               = value_t<SequenceContainer>;
        using board_type                = board_t<State>;
        using rules_type                = rules_t<State>;
        using mask_type                 = mask_t<State>;
        using set_type                  = set_t<mask_type>;
        using index_type                = index_t<mask_type>;

private:
        State const& m_state;
        set_type m_initial_targets;
        set_type m_empty;
        SequenceContainer& m_actions;
        action_type m_candidate_action{};

public:
        constexpr builder(State const& s, SequenceContainer& actions)
                : m_state{s}
                , m_initial_targets(m_state.pieces(not to_move_c))
                , m_empty(m_state.pieces(empty_c))
                , m_actions{actions}
        {}

        constexpr auto toggle_king_targets() noexcept
                requires rules_type::is_superior_rank_jump
        {
                m_initial_targets ^= m_state.pieces(not to_move_c, king_c);
        }

        constexpr auto lift(index_type const sq)
        {
                m_candidate_action.from(sq);
                if constexpr (not rules_type::is_occupied_origin) {
                        m_empty.insert(sq);
                }
        }

        constexpr auto drop(index_type const sq) noexcept
        {
                m_empty.erase(sq);
        }

        constexpr auto capture(index_type const sq)
        {
                m_candidate_action.capture(sq, is_king(sq));
                if constexpr (rules_type::is_passing_capture) {
                        m_empty.insert(sq);
                }
        }

        constexpr auto release(index_type const sq)
        {
                if constexpr (rules_type::is_passing_capture) {
                        m_empty.erase(sq);
                }
                m_candidate_action.release(sq, is_king(sq));
        }

        constexpr auto with(piece const p) noexcept
        {
                m_candidate_action.with(p);
        }

        constexpr auto into(piece const p) noexcept
        {
                m_candidate_action.into(p);
        }

        constexpr auto finalize(index_type const sq, piece const p)
        {
                m_candidate_action.into(p);
                m_candidate_action.dest(sq);
                precedence_duplicates();
        }

        constexpr auto finalize(index_type const sq)
        {
                assert(into() == piece::king);
                m_candidate_action.dest(sq);
                precedence_duplicates();
        }

        [[nodiscard]] constexpr auto pieces(auto&&... args) const noexcept
                requires (sizeof...(args) <= 2)
        {
                return m_state.pieces(std::forward<decltype(args)>(args)...);
        }

        [[nodiscard]] constexpr auto pieces(empty_) const noexcept
        {
                return m_empty;
        }

        [[nodiscard]] constexpr auto pieces(occup_) const noexcept
        {
                return mask_type::squares ^ m_empty;
        }

        [[nodiscard]] constexpr auto targets() const noexcept
        {
                return m_initial_targets - m_candidate_action.captured_pieces();
        }

        [[nodiscard]] constexpr auto is_last_jumped_king(index_type const sq) const noexcept
        {
                return m_state.pieces(king_c).contains(sq);
        }

        [[nodiscard]] constexpr auto with() const noexcept
        {
                return m_candidate_action.with();
        }

        [[nodiscard]] constexpr auto into() const noexcept
        {
                return m_candidate_action.into();
        }

        [[nodiscard]] constexpr auto is_promotion() const noexcept
        {
                return with() == piece::pawn and into() != piece::pawn;
        }

        [[nodiscard]] constexpr auto to_move() const noexcept
        {
                return m_state.to_move();
        }

private:
        [[nodiscard]] constexpr auto is_king(index_type sq) const noexcept
        {
                return m_state.pieces(king_c).contains(sq);
        }

        constexpr auto precedence_duplicates() const
                -> void
        {
                if constexpr (rules_type::is_trivial_precedence) {
                        add_with_equal_precedence();
                } else {
                        add_by_precedence();
                }
        }

        constexpr auto add_with_equal_precedence() const
                -> void
        {
                assert(m_actions.empty() or std::is_eq(precedence{m_candidate_action} <=> precedence{m_actions.back()}));
                if (m_actions.empty() or is_new()) {
                        m_actions.push_back(m_candidate_action);
                }
        }

        // Forced inline: left out of line once the jump generators grew past GCC's large-function growth limit, its call
        // cost Woldouby's perft 0.3% more instructions.
        [[XSTD_ALWAYS_INLINE]] constexpr auto add_by_precedence() const
                -> void
        {
                if (m_actions.empty()) {
                        m_actions.push_back(m_candidate_action);
                        return;
                }
                auto const order = precedence{m_candidate_action} <=> precedence{m_actions.back()};
                if (std::is_lt(order)) {
                        return;
                }
                if (std::is_gt(order)) {
                        m_actions.clear();
                        m_actions.push_back(m_candidate_action);
                        return;
                }
                if (is_new()) {
                        m_actions.push_back(m_candidate_action);
                }
        }

        [[nodiscard]] constexpr auto is_new() const
                -> bool
        {
                if constexpr (std::same_as<DuplicatesPolicy, keep_duplicates_tag>) {
                        return true;
                } else {
                        return is_small() or is_unique();
                }
        }

        [[nodiscard]] constexpr auto is_small() const noexcept
        {
                return m_candidate_action.num_captured_pieces() < rules_type::large_jump;
        }

        [[nodiscard]] constexpr auto is_unique() const noexcept
                requires std::same_as<DuplicatesPolicy, drop_duplicates_tag>
        {
                assert(not m_actions.empty());
                assert(std::is_eq(precedence{m_candidate_action} <=> precedence{m_actions.back()}));
                return std::ranges::none_of(m_actions, [&](auto const& a) { return a == m_candidate_action; });
        }
};

} // namespace ludi::dctl::detail

#endif // LUDI_DCTL_DETAIL_TRANSITION_BUILDER_HPP
