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

// https://www.federdama.org/cms/index.php/federazione-1/statuti-e-regolamenti/regolamento-tecnico
inline constexpr auto italian = rules{
        .is_long_ranged_king   = false,                                                                                                                            // 1.1.4.8
        .is_backward_pawn_jump = false,                                                                                                                            // 1.1.5.3(a)
        .is_superior_rank_jump = true,                                                                                                                             // 1.1.5.3(b)
        .precedence            = {precedence_criterion::quantity, precedence_criterion::modality, precedence_criterion::regality, precedence_criterion::priority}, // 1.1.6.6, 1.1.6.7, 1.1.6.8, 1.1.6.9
};

} // namespace rule_sets

using italian = basic_rules<rule_sets::italian>;

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_RULES_ITALIAN_HPP
