//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_RULES_POOL_HPP
#define LUDI_DCTL_DETAIL_RULES_POOL_HPP

#include <ludi/dctl/detail/rules/basic_rules.hpp> // basic_rules
#include <ludi/dctl/detail/state/color.hpp>       // color
#include <ludi/dctl/detail/rules/rules.hpp>       // rules

namespace ludi::dctl {
namespace rule_sets {

// http://americanpoolcheckers.us/americanpoolcheckers/index.php/history/apca-tournament-rules-of-play
inline constexpr auto pool = rules{
        .first_to_move         = color::black, // https://draughts.github.io/american-pool-checkers.html
        .initial_position_gap  = 2,            // 5
        .is_long_ranged_king   = true,         // 15
        .is_backward_pawn_jump = true,         // 14
        .is_superior_rank_jump = false,        // 16
        .is_passing_capture    = false,        // 19 (and 17 and 18)
        .is_passing_promotion  = false,        // 16 (and 22 and 23)
        .precedence            = {},           // 20
};

} // namespace rule_sets

using pool = basic_rules<rule_sets::pool>;

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_RULES_POOL_HPP
