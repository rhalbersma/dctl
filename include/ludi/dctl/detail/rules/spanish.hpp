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

// http://www.fpdamas.pt/downloads/Regras%20Damas%20Cl%C3%A1ssicas%20-%20atualizado.pdf
inline constexpr auto spanish = rules{
        .is_long_ranged_king   = true,
        .is_backward_pawn_jump = false,
        .precedence            = {precedence_criterion::quantity, precedence_criterion::regality},
};

} // namespace rule_sets

using spanish = basic_rules<rule_sets::spanish>;

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_RULES_SPANISH_HPP
