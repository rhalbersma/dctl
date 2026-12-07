//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_MODEL_BASIC_RETRO_MODEL_HPP
#define DCTL_CORE_MODEL_BASIC_RETRO_MODEL_HPP

#include <dctl/core/action/basic_action.hpp> // basic_action
#include <dctl/core/model/container.hpp>     // default_container
#include <dctl/core/model/detail/moves.hpp>  // moves
#include <dctl/core/state/color.hpp>         // black_, color, white_
#include <dctl/util/type_traits.hpp>         // board_t, rules_t
#include <type_traits>                       // true_type

namespace dctl::core {

// The quiet moves the side not to move can have just made: each action leads from a piece back to where it came from.
// A predecessor in which that side had a capture is kept: compulsory capture is left to the caller.
class basic_retro_model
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

        template<class State, class SequenceContainer = default_container<basic_action<rules_t<State>, board_t<State>>>>
        [[nodiscard]] static constexpr auto generate(State const& state)
                -> SequenceContainer
        {
                SequenceContainer actions;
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

inline constexpr auto retro_gen = basic_retro_model();

} // namespace dctl::core

#endif // DCTL_CORE_MODEL_BASIC_RETRO_MODEL_HPP
