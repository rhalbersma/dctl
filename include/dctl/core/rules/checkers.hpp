//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_CHECKERS_HPP
#define DCTL_CORE_RULES_CHECKERS_HPP

#include <tabula/games/draughts.hpp> // draughts

namespace dctl::core {
namespace block_adl {

// http://www.usacheckers.com/rulesofcheckers.php

struct checkers
{
        // THE DRAUGHTBOARD AND ITS ARRANGEMENT
        using board = tabula::draughts::checkers;       // 1.1, 1.4
        static constexpr auto is_algebraic_notation     = false;        // 1.5

        // DRAUGHT PIECES AND THEIR ARRANGEMENT
        static constexpr auto initial_position_gap      = 2;            // 1.11

        // Ordinary Move Of A King
        static constexpr auto is_long_ranged_king       = false;        // 1.17

        // Capturing Move Of A Man
        static constexpr auto is_backward_pawn_jump     = false;        // 1.18
        static constexpr auto is_superior_rank_jump     = false;        // 1.18

        // Capturing In General
        static constexpr auto is_passing_promotion      = false;        // 1.19
        static constexpr auto is_passing_capture        = false;        // 1.19
        static constexpr auto is_quantity_precedence    = false;        // 1.20

        // Definition of a Draw
        static constexpr auto max_repetitions           = 3;            // 1.32.1
        static constexpr auto max_reversible_moves      = 80;           // 1.32.2
};

}       // namespace block_adl

using block_adl::checkers;

}       // namespace dctl::core

#endif // DCTL_CORE_RULES_CHECKERS_HPP
