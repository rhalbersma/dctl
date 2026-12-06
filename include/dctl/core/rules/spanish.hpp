//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_SPANISH_HPP
#define DCTL_CORE_RULES_SPANISH_HPP

#include <dctl/core/rules/basic_rules.hpp> // basic_rules
#include <dctl/core/rules/rules.hpp>       // rules

namespace dctl::core {
namespace rule_sets {

// http://www.fpdamas.pt/downloads/Regras%20Damas%20Cl%C3%A1ssicas%20-%20atualizado.pdf
inline constexpr auto spanish = rules{
        .is_long_ranged_king    = true,
        .is_backward_pawn_jump  = false,
        .is_quantity_precedence = true,
        .is_contents_precedence = true,
};

} // namespace rule_sets

using spanish = basic_rules<rule_sets::spanish>;

} // namespace dctl::core

#endif // DCTL_CORE_RULES_SPANISH_HPP
