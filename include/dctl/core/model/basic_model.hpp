//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_MODEL_BASIC_MODEL_HPP
#define DCTL_CORE_MODEL_BASIC_MODEL_HPP

#include <dctl/core/action/basic_action.hpp> // basic_action
#include <dctl/core/model/container.hpp>
#include <dctl/core/model/detail/jumps.hpp> // jumps
#include <dctl/core/model/detail/moves.hpp> // moves
#include <dctl/core/model/successor.hpp>    // successor
#include <dctl/core/rules/type_traits.hpp>
#include <dctl/core/state/color.hpp> // black, white
#include <dctl/util/type_traits.hpp> // value_t
#include <cassert>                   // assert
#include <type_traits>               // false_type

namespace dctl::core {

template<class DuplicatesPolicy = drop_duplicates_tag>
class basic_model
{
        template<class Color>
        using jumps = detail::jumps<Color, DuplicatesPolicy>;
        template<class Color>
        using moves = detail::moves<Color, std::false_type>;

        template<class Color>
        static constexpr auto assert_invariants(auto const& state [[maybe_unused]], auto const& actions [[maybe_unused]])
        {
                assert(count<Color>(state) == actions.size() and detect<Color>(state) == (actions.size() > 0));
        }

public:
        [[nodiscard]] static constexpr auto detect(auto const& state) noexcept
        {
                return state.to_move() == color::black ? detect<black_>(state) : detect<white_>(state);
        }

        template<class Color>
        [[nodiscard]] static constexpr auto detect(auto const& state) noexcept
        {
                return moves<Color>::detect(state) or jumps<Color>::detect(state);
        }

        [[nodiscard]] static constexpr auto count(auto const& state)
        {
                return state.to_move() == color::black ? count<black_>(state) : count<white_>(state);
        }

        template<class Color>
        [[nodiscard]] static constexpr auto count(auto const& state)
        {
                if (auto const num_jumps = jumps<Color>::count(state); num_jumps != 0) {
                        return num_jumps;
                }
                return moves<Color>::count(state);
        }

        template<class State, class SequenceContainer = default_container<basic_action<rules_t<State>, board_t<State>>>>
        [[nodiscard]] static constexpr auto generate(State const& state)
                -> SequenceContainer
        {
                SequenceContainer actions;
                generate(state, actions);
                return actions;
        }

        template<class Color, class State, class SequenceContainer = default_container<basic_action<rules_t<State>, board_t<State>>>>
        [[nodiscard]] static constexpr auto generate(State const& state)
                -> SequenceContainer
        {
                SequenceContainer actions;
                generate<Color>(state, actions);
                return actions;
        }

        // The legal actions in a state, as a transition model lists them.
        template<class State>
        [[nodiscard]] static constexpr auto actions(State const& state)
        {
                return generate(state);
        }

        // The state an action leads to.
        template<class State, class Action>
        [[nodiscard]] static constexpr auto result(State const& state, Action const& action) noexcept
                -> State
        {
                return successor(state, action);
        }

        [[nodiscard]] static constexpr auto generate(auto const& state, auto& actions)
        {
                return state.to_move() == color::black ? generate<black_>(state, actions) : generate<white_>(state, actions);
        }

        template<class Color>
        [[nodiscard]] static constexpr auto generate(auto const& state, auto& actions)
        {
                if (jumps<Color>::generate(state, actions); actions.empty()) {
                        moves<Color>::generate(state, actions);
                }
                assert_invariants<Color>(state, actions);
        }
};

inline constexpr auto keep_duplicates_gen = basic_model<keep_duplicates_tag>();
inline constexpr auto drop_duplicates_gen = basic_model<drop_duplicates_tag>();

} // namespace dctl::core

#endif // DCTL_CORE_MODEL_BASIC_MODEL_HPP
