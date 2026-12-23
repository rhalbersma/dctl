//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_GAME_DETAIL_TERMINAL_HPP
#define DCTL_GAME_DETAIL_TERMINAL_HPP

#include <dctl/game/detail/objective.hpp> // objective
#include <cstdint>                        // uint8_t
#include <optional>                       // nullopt, optional

namespace dctl {

// How play ended, for the utility to score.
enum class terminal_type : std::uint8_t
{
        no_action_left
};

// Where play ends under an objective, or nullopt where it goes on.
template<objective O>
struct terminal
{
        template<class Transition, class State>
        [[nodiscard]] static constexpr auto operator()(Transition const& t, State const& s) noexcept
                -> std::optional<terminal_type>
        {
                if (t.empty(s)) {
                        return terminal_type::no_action_left;
                }
                return std::nullopt;
        }
};

} // namespace dctl

#endif // DCTL_GAME_DETAIL_TERMINAL_HPP
