//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_RULES_THAI_HPP
#define LUDI_DCTL_DETAIL_RULES_THAI_HPP

#include <ludi/dctl/detail/rules/basic_rules.hpp> // basic_rules
#include <ludi/dctl/detail/rules/rules.hpp>       // rules

namespace ludi::dctl {
namespace rule_sets {

inline constexpr auto thai = rules{
        .initial_position_gap  = 4,
        .is_long_ranged_king   = true,
        .is_backward_pawn_jump = false,
        .is_land_behind_piece  = true,
        .is_passing_capture    = true,
        .jumpsep               = '-',
};

} // namespace rule_sets

using thai = basic_rules<rule_sets::thai>;

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_RULES_THAI_HPP
