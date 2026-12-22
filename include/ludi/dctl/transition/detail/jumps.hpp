//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_TRANSITION_DETAIL_JUMPS_HPP
#define LUDI_DCTL_TRANSITION_DETAIL_JUMPS_HPP

#include <ludi/dctl/action/basic_action.hpp>          // action
#include <ludi/dctl/rules/type_traits.hpp>            // keep_duplicates_tag
#include <ludi/dctl/state/color.hpp>                  // color, color_
#include <ludi/dctl/state/piece.hpp>                  // pawn_, king_
#include <ludi/dctl/transition/container.hpp>         // default_container
#include <ludi/dctl/transition/detail/builder.hpp>    // builder
#include <ludi/dctl/transition/detail/king_jumps.hpp> // king_jumps
#include <ludi/dctl/transition/detail/pawn_jumps.hpp> // pawn_jumps
#include <ludi/dctl/util/type_traits.hpp>             // rules_t, board_t
#include <cassert>                               // assert
#include <concepts>                              // same_as
#include <cstddef>                               // size_t
#include <type_traits>                           // conditional_t

namespace ludi::dctl::detail {

template<class Action>
class counter_container
{
        Action m_action{};
        std::size_t m_count = 0;

public:
        using value_type = Action;

        counter_container() = default;

        [[nodiscard]] constexpr auto back() const -> auto&
        {
                return m_action;
        }

        [[nodiscard]] constexpr auto empty() const
        {
                return m_count == 0;
        }

        [[nodiscard]] constexpr auto size() const
        {
                return m_count;
        }

        constexpr auto push_back(Action const&)
        {
                ++m_count;
        }

        constexpr auto push_back(Action&&)
        {
                ++m_count;
        }

        constexpr auto emplace_back(auto&&...)
        {
                ++m_count;
        }
};

template<class...>
class jumps;

template<color Side, class DuplicatesPolicy>
class jumps<color_<Side>, DuplicatesPolicy>
{
        using to_move_ = color_<Side>;
        template<class State>
        using king_jumps = detail::king_jumps<rules_t<State>, board_t<State>, to_move_>;
        template<class State>
        using pawn_jumps = detail::pawn_jumps<rules_t<State>, board_t<State>, to_move_>;

        template<class State>
        static constexpr bool MSVC_WORKAROUND = rules_t<State>::is_trivial_precedence and std::same_as<DuplicatesPolicy, keep_duplicates_tag>;

        template<class State, class Action>
        using container_type = std::conditional_t<
                MSVC_WORKAROUND<State>,
                counter_container<Action>,
                default_container<Action>>;

public:
        template<class State>
        [[nodiscard]] static constexpr auto detect(State const& state) noexcept
        {
                return pawn_jumps<State>::detect(state.pieces(color_c<Side>, pawn_c), state.targets(color_c<Side>, pawn_c), state.pieces(empty_c)) or
                       king_jumps<State>::detect(state.pieces(color_c<Side>, king_c), state.targets(color_c<Side>, king_c), state.pieces(empty_c));
        }

        template<class State>
        [[nodiscard]] static constexpr auto count(State const& state)
        {
                container_type<State, basic_action<rules_t<State>, board_t<State>>> actions;
                generate(state, actions);
                return actions.size();
        }

        template<class State, class SequenceContainer = default_container<basic_action<rules_t<State>, board_t<State>>>>
        [[nodiscard]] static constexpr auto generate(State const& state) noexcept
        {
                SequenceContainer actions;
                generate(state, actions);
                return actions;
        }

        template<class State, class SequenceContainer>
        static constexpr auto generate(State const& state, SequenceContainer& actions)
        {
                auto b = builder<to_move_, DuplicatesPolicy, State, SequenceContainer>{state, actions};
                king_jumps<State>::generate(b);
                pawn_jumps<State>::generate(b);
        }
};

} // namespace ludi::dctl::detail

#endif // LUDI_DCTL_TRANSITION_DETAIL_JUMPS_HPP
