//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_GAME_UTILITY_HPP
#define LUDI_DCTL_DETAIL_GAME_UTILITY_HPP

#include <ludi/dctl/detail/game/objective.hpp> // objective
#include <ludi/dctl/detail/game/terminal.hpp>  // terminal_type
#include <ludi/dctl/detail/state/color.hpp>    // color
#include <ludi/dctl/detail/state/piece.hpp>    // king_c

namespace ludi::dctl {

// What an end of play is worth to a player under an objective: -1 or +1.
template<objective O>
struct utility
{
        template<class State>
        [[nodiscard]] static constexpr auto operator()(terminal_type t, State const& s, color p) noexcept
                -> int
        {
                auto const has_won = t == terminal_type::first_king ? s.num_pieces(p, king_c) > s.num_pieces(not p, king_c) : p != s.to_move();
                return has_won != O.is_misere ? +1 : -1;
        }
};

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_GAME_UTILITY_HPP
