//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_POOL_HPP
#define DCTL_CORE_RULES_POOL_HPP

#include <dctl/core/board/direction.hpp> // direction, directions_c
#include <tabula/games/draughts.hpp>     // draughts

namespace dctl::core {
namespace block_adl {

// http://americanpoolcheckers.us/americanpoolcheckers/index.php/history/apca-tournament-rules-of-play
struct pool
{
        using board = tabula::draughts::checkers;       // 1, 2 (and 4)
        static constexpr auto initial_position_gap      = 2;            // 5

        static constexpr auto is_backward_pawn_jump     = true;         // 14
        static constexpr auto is_long_ranged_king       = true;         // 15
        static constexpr auto is_superior_rank_jump     = false;        // 16
        static constexpr auto is_passing_promotion      = false;        // 16 (and 22 and 23)
        static constexpr auto is_passing_capture        = false;        // 19 (and 17 and 18)
        static constexpr auto is_quantity_precedence    = false;        // 20

        static constexpr auto pawn_jump_directions = directions_c<direction::NE, direction::NW, direction::SW, direction::SE>;

        static constexpr auto max_repetitions           = 3;            // 26
        static constexpr auto max_reversible_moves      = 30;           // 26
};

}       // namespace block_adl

using block_adl::pool;

}       // namespace dctl::core

#endif // DCTL_CORE_RULES_POOL_HPP
