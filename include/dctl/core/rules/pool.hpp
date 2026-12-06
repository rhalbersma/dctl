//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_POOL_HPP
#define DCTL_CORE_RULES_POOL_HPP

#include <dctl/core/board/board.hpp>       // board, boards
#include <dctl/core/rules/basic_rules.hpp> // basic_rules
#include <dctl/core/rules/rules.hpp>       // rules
#include <dctl/core/rules/type_traits.hpp> // rules_board_v

namespace dctl::core {
namespace rule_sets {

// http://americanpoolcheckers.us/americanpoolcheckers/index.php/history/apca-tournament-rules-of-play
inline constexpr auto pool = rules{
        .initial_position_gap   = 2,     // 5
        .is_long_ranged_king    = true,  // 15
        .is_backward_pawn_jump  = true,  // 14
        .is_superior_rank_jump  = false, // 16
        .is_passing_capture     = false, // 19 (and 17 and 18)
        .is_passing_promotion   = false, // 16 (and 22 and 23)
        .is_quantity_precedence = false, // 20
        .max_repetitions        = 3,     // 26
        .max_reversible_moves   = 30,    // 26
};

} // namespace rule_sets

using pool = basic_rules<rule_sets::pool>;

template<>
inline constexpr board rules_board_v<pool> = boards::checkers; // 1, 2 (and 4)

} // namespace dctl::core

#endif // DCTL_CORE_RULES_POOL_HPP
