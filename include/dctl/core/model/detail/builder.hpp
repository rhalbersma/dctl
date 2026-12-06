//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_MODEL_DETAIL_BUILDER_HPP
#define DCTL_CORE_MODEL_DETAIL_BUILDER_HPP

#include <dctl/core/rules/type_traits.hpp>
#include <dctl/core/state/color.hpp>
#include <dctl/core/state/piece.hpp>
#include <dctl/util/type_traits.hpp>            // board_t, rules_t, set_t, value_t
#include <algorithm>                            // none_of
#include <cassert>                              // assert
#include <concepts>                             // same_as
#include <iterator>                             // begin, end, prev

namespace dctl::core::detail {

template<class...>
class builder;

template<color Side, class DuplicatesPolicy, class State, class SequenceContainer>
class builder<color_<Side>, DuplicatesPolicy, State, SequenceContainer>
{
public:
        using to_move_ = color_<Side>;
        static constexpr auto to_move_c = color_c<Side>;
        using action_type = value_t<SequenceContainer>;
        using  board_type = board_t<State>;
        using  rules_type = rules_t<State>;
        using   mask_type =  mask_t<State>;
        using    set_type =   set_t<mask_type>;

private:
        State const& m_state;
        set_type m_initial_targets;
        set_type m_empty;
        SequenceContainer& m_actions;
        action_type m_candidate_action{};

public:
        constexpr builder(State const& s, SequenceContainer& actions)
        :
                m_state{s},
                m_initial_targets(m_state.pieces(not to_move_c)),
                m_empty(m_state.pieces(empty_c)),
                m_actions{actions}
        {}

        constexpr auto toggle_king_targets() noexcept
                requires is_superior_rank_jump_v<rules_type>
        {
                m_initial_targets ^= m_state.pieces(not to_move_c, king_c);
        }

        constexpr auto lift(std::size_t const sq) noexcept
        {
                m_candidate_action.from(sq);
                m_empty.insert(sq);
        }

        constexpr auto drop(std::size_t const sq) noexcept
        {
                m_empty.erase(sq);
        }

        constexpr auto capture(std::size_t const sq) noexcept
        {
                m_candidate_action.capture(sq, is_king(sq));
                if constexpr (is_passing_capture_v<rules_type>) {
                        m_empty.insert(sq);
                }
        }

        constexpr auto release(std::size_t const sq)
        {
                if constexpr (is_passing_capture_v<rules_type>) {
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

        constexpr auto finalize(std::size_t const sq, piece const p) noexcept
        {
                m_candidate_action.into(p);
                m_candidate_action.dest(sq);
                precedence_duplicates();
        }

        constexpr auto finalize(std::size_t const sq) noexcept
        {
                assert(into() == piece::king);
                m_candidate_action.dest(sq);
                precedence_duplicates();
        }

        [[nodiscard]] [[nodiscard]] [[nodiscard]] [[nodiscard]] [[nodiscard]] constexpr auto pieces(auto&&... args) const noexcept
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
                return board_type::squares ^ m_empty;
        }

        [[nodiscard]] constexpr auto targets() const noexcept
        {
                return m_initial_targets - m_candidate_action.captured_pieces();
        }

        [[nodiscard]] constexpr auto is_last_jumped_king(std::size_t const sq) const noexcept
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
        [[nodiscard]] constexpr auto is_king(std::size_t sq) const noexcept
        {
                return m_state.pieces(king_c).contains(sq);
        }

        constexpr auto precedence_duplicates() const noexcept
        {
                if constexpr (
                        is_trivial_precedence_v<rules_type> and
                        std::same_as<DuplicatesPolicy, keep_duplicates_tag>
                ) {
                        assert(m_actions.empty() or (precedence{m_candidate_action} <=> precedence{m_actions.back()}) == 0);
                        m_actions.push_back(m_candidate_action);
                }
                if constexpr (
                        is_trivial_precedence_v<rules_type> and
                        std::same_as<DuplicatesPolicy, drop_duplicates_tag>
                ) {
                        assert(m_actions.empty() or (precedence{m_candidate_action} <=> precedence{m_actions.back()}) == 0);
                        if (m_actions.empty() or is_small() or is_unique()) {
                                m_actions.push_back(m_candidate_action);
                        }
                }
                if constexpr (
                        not is_trivial_precedence_v<rules_type> and
                        std::same_as<DuplicatesPolicy, keep_duplicates_tag>
                ) {
                        if (m_actions.empty()) {
                                return m_actions.push_back(m_candidate_action);
                        }
                        auto const order = precedence{m_candidate_action} <=> precedence{m_actions.back()};
                        if (order >= 0) {
                                if (order > 0) {
                                        m_actions.clear();
                                }
                                m_actions.push_back(m_candidate_action);
                        }
                }
                if constexpr (
                        not is_trivial_precedence_v<rules_type> and
                        std::same_as<DuplicatesPolicy, drop_duplicates_tag>
                ) {
                        if (m_actions.empty()) {
                                return m_actions.push_back(m_candidate_action);
                        }
                        auto const order = precedence{m_candidate_action} <=> precedence{m_actions.back()};
                        if (order >= 0) {
                                if (order > 0) {
                                        m_actions.clear();
                                        m_actions.push_back(m_candidate_action);
                                } else if (is_small() or is_unique()) {
                                        m_actions.push_back(m_candidate_action);
                                }
                        }
                }
        }

        [[nodiscard]] constexpr auto is_small() const noexcept
        {
                return m_candidate_action.num_captured_pieces() < large_jump_v<rules_type>;
        }

        [[nodiscard]] constexpr auto is_unique() const noexcept
                requires std::same_as<DuplicatesPolicy, drop_duplicates_tag>
        {
                assert(not m_actions.empty());
                assert((precedence{m_candidate_action} <=> precedence{m_actions.back()}) == 0);
                return std::ranges::none_of(m_actions, [&](auto const& a) { return a == m_candidate_action; });
        }
};

}       // namespace dctl::core::detail

#endif // DCTL_CORE_MODEL_DETAIL_BUILDER_HPP
