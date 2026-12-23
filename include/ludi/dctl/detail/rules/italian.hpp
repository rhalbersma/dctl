//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_RULES_ITALIAN_HPP
#define LUDI_DCTL_DETAIL_RULES_ITALIAN_HPP

#include <ludi/dctl/detail/rules/basic_rules.hpp> // basic_rules
#include <ludi/dctl/detail/rules/rules.hpp>       // rules

namespace ludi::dctl {
namespace rule_sets {

// http://www.fid.it/regolamenti/2008/RegTec_CAPO_I.pdf
inline constexpr auto italian = rules{
        .is_long_ranged_king   = false,                                                                                                                            // 4.7
        .is_backward_pawn_jump = false,                                                                                                                            // 5.3(a)
        .is_superior_rank_jump = true,                                                                                                                             // 5.3(b)
        .precedence            = {precedence_criterion::quantity, precedence_criterion::modality, precedence_criterion::regality, precedence_criterion::priority}, // 6.6, 6.7, 6.8, 6.9
        .max_repetitions       = 4,                                                                                                                                // 9.3(b1)
        .max_reversible_moves  = 80,                                                                                                                               // 10.4
};

} // namespace rule_sets

using italian = basic_rules<rule_sets::italian>;

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_RULES_ITALIAN_HPP
