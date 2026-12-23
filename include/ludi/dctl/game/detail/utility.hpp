//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_GAME_DETAIL_UTILITY_HPP
#define LUDI_DCTL_GAME_DETAIL_UTILITY_HPP

#include <ludi/dctl/game/detail/objective.hpp> // objective
#include <ludi/dctl/game/detail/terminal.hpp>  // terminal_type
#include <ludi/dctl/detail/state/color.hpp>    // color

namespace ludi::dctl {

// What an end of play is worth to a player under an objective: -1, 0 or +1.
template<objective O>
struct utility
{
        template<class State>
        [[nodiscard]] static constexpr auto operator()(terminal_type t, State const& s, color p) noexcept
                -> int
        {
                if (t == terminal_type::no_action_left) {
                        return ((p == s.to_move()) != O.is_misere) ? -1 : +1;
                }
                return 0;
        }
};

} // namespace ludi::dctl

#endif // LUDI_DCTL_GAME_DETAIL_UTILITY_HPP
