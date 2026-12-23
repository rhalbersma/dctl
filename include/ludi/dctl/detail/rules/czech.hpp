//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_RULES_CZECH_HPP
#define LUDI_DCTL_DETAIL_RULES_CZECH_HPP

#include <ludi/dctl/detail/rules/basic_rules.hpp> // basic_rules
#include <ludi/dctl/detail/rules/rules.hpp>       // rules

namespace ludi::dctl {
namespace rule_sets {

// http://www.damweb.cz/pravidla/cdfull.html
inline constexpr auto czech = rules{
        .is_long_ranged_king   = true,                             // 3.9
        .is_backward_pawn_jump = false,                            // 4.1
        .precedence            = {precedence_criterion::modality}, // 4.14
        .is_algebraic_notation = true,                             // 2.6
        .jumpsep               = ':',
};

} // namespace rule_sets

using czech = basic_rules<rule_sets::czech>;

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_RULES_CZECH_HPP
