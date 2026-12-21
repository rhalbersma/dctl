//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_DETAIL_TRANSITION_SUCCESSOR_GENERATOR_HPP
#define DCTL_DETAIL_TRANSITION_SUCCESSOR_GENERATOR_HPP

#include <dctl/detail/action/basic_action.hpp> // basic_action
#include <dctl/detail/rules/type_traits.hpp>
#include <dctl/detail/state/color.hpp> // black
#include <dctl/detail/transition/container.hpp>
#include <dctl/detail/transition/jumps.hpp> // jumps
#include <dctl/detail/transition/moves.hpp> // moves
#include <dctl/detail/util/type_traits.hpp> // board_t, rules_t
#include <cassert>                          // assert
#include <type_traits>                      // false_type

namespace dctl::detail {

template<class DuplicatesPolicy = drop_duplicates_tag>
class successor_generator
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

} // namespace dctl::detail

#endif // DCTL_DETAIL_TRANSITION_SUCCESSOR_GENERATOR_HPP
