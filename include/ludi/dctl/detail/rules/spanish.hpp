//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_RULES_SPANISH_HPP
#define LUDI_DCTL_DETAIL_RULES_SPANISH_HPP

#include <ludi/dctl/detail/rules/basic_rules.hpp> // basic_rules
#include <ludi/dctl/detail/rules/rules.hpp>       // rules

namespace ludi::dctl {
namespace rule_sets {

// https://www.fmjd.org/sections/pt/Portuguese%20-%20Spanish%20Draughts_Rules_2026_EN%20.pdf
inline constexpr auto spanish = rules{
        .is_long_ranged_king   = true,                                                             // 3.2(a)
        .is_backward_pawn_jump = false,                                                            // 3.4(a)
        .precedence            = {precedence_criterion::quantity, precedence_criterion::regality}, // 3.7
};

} // namespace rule_sets

using spanish = basic_rules<rule_sets::spanish>;

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_RULES_SPANISH_HPP
