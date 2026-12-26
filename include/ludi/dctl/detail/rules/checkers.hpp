//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_RULES_CHECKERS_HPP
#define LUDI_DCTL_DETAIL_RULES_CHECKERS_HPP

#include <ludi/dctl/detail/rules/basic_rules.hpp> // basic_rules
#include <ludi/dctl/detail/state/color.hpp>       // color
#include <ludi/dctl/detail/rules/rules.hpp>       // rules

namespace ludi::dctl {
namespace rule_sets {

// http://www.usacheckers.com/rulesofcheckers.php
inline constexpr auto checkers = rules{
        .first_to_move         = color::black, // 1.13
        .initial_position_gap  = 2,            // 1.11
        .is_long_ranged_king   = false,        // 1.17
        .is_backward_pawn_jump = false,        // 1.18
        .is_superior_rank_jump = false,        // 1.18
        .is_passing_capture    = false,        // 1.19
        .is_passing_promotion  = false,        // 1.19
        .precedence            = {},           // 1.20
        .is_algebraic_notation = false,        // 1.5
};

} // namespace rule_sets

using checkers = basic_rules<rule_sets::checkers>;

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_RULES_CHECKERS_HPP
