//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_CHECKERS_HPP
#define DCTL_CORE_RULES_CHECKERS_HPP

#include <dctl/core/board/board.hpp>       // board, boards
#include <dctl/core/rules/basic_rules.hpp> // basic_rules
#include <dctl/core/rules/rules.hpp>       // rules
#include <dctl/core/rules/type_traits.hpp> // rules_board_v

namespace dctl::core {
namespace rule_sets {

// http://www.usacheckers.com/rulesofcheckers.php
inline constexpr auto checkers = rules{
        .initial_position_gap   = 2,     // 1.11
        .is_long_ranged_king    = false, // 1.17
        .is_backward_pawn_jump  = false, // 1.18
        .is_superior_rank_jump  = false, // 1.18
        .is_passing_capture     = false, // 1.19
        .is_passing_promotion   = false, // 1.19
        .is_quantity_precedence = false, // 1.20
        .max_repetitions        = 3,     // 1.32.1
        .max_reversible_moves   = 80,    // 1.32.2
        .is_algebraic_notation  = false, // 1.5
};

} // namespace rule_sets

using checkers = basic_rules<rule_sets::checkers>;

template<>
inline constexpr board rules_board_v<checkers> = boards::checkers; // 1.1, 1.4

} // namespace dctl::core

#endif // DCTL_CORE_RULES_CHECKERS_HPP
