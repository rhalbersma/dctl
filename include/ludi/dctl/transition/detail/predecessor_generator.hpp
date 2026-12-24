//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_TRANSITION_DETAIL_PREDECESSOR_GENERATOR_HPP
#define LUDI_DCTL_TRANSITION_DETAIL_PREDECESSOR_GENERATOR_HPP

#include <ludi/dctl/detail/action/basic_action.hpp>  // basic_action
#include <ludi/dctl/detail/state/color.hpp>          // black_, color, white_
#include <ludi/dctl/detail/transition/container.hpp> // default_container
#include <ludi/dctl/detail/transition/moves.hpp>     // moves
#include <ludi/dctl/detail/util/type_traits.hpp>     // board_t, rules_t
#include <xstd/misc/attributes/indeterminate.hpp>    // XSTD_INDETERMINATE
#include <type_traits>                               // true_type

namespace ludi::dctl::detail {

// The quiet moves the side not to move can have just made: each action leads from a piece back to where it came from.
// A predecessor in which that side had a capture is kept: compulsory capture is left to the caller.
class predecessor_generator
{
        template<class Color>
        using moves = detail::moves<Color, std::true_type>;

public:
        [[nodiscard]] static constexpr auto detect(auto const& state) noexcept
        {
                return state.to_move() == color::black ? moves<white_>::detect(state) : moves<black_>::detect(state);
        }

        [[nodiscard]] static constexpr auto count(auto const& state) noexcept
        {
                return state.to_move() == color::black ? moves<white_>::count(state) : moves<black_>::count(state);
        }

        // Whether a predicate holds for every retraction, which are made one at a time, up to the first one it fails for.
        [[nodiscard]] static constexpr auto all_of(auto const& state, auto&& pred)
                -> bool
        {
                return state.to_move() == color::black ? moves<white_>::all_of(state, pred) : moves<black_>::all_of(state, pred);
        }

        template<class State, class SequenceContainer = default_container<basic_action<rules_t<State>, board_t<State>>>>
        [[nodiscard]] static constexpr auto generate(State const& state)
                -> SequenceContainer
        {
                [[XSTD_INDETERMINATE]] SequenceContainer actions;
                generate(state, actions);
                return actions;
        }

        static constexpr auto generate(auto const& state, auto& actions) noexcept
                -> void
        {
                if (state.to_move() == color::black) {
                        moves<white_>::generate(state, actions);
                } else {
                        moves<black_>::generate(state, actions);
                }
        }
};

} // namespace ludi::dctl::detail

#endif // LUDI_DCTL_TRANSITION_DETAIL_PREDECESSOR_GENERATOR_HPP
