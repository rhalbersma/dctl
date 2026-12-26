//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_RULES_FRISIAN_HPP
#define LUDI_DCTL_DETAIL_RULES_FRISIAN_HPP

#include <ludi/dctl/detail/rules/basic_rules.hpp> // basic_rules
#include <ludi/dctl/detail/rules/rules.hpp>       // rules

namespace ludi::dctl {
namespace rule_sets {

// https://www.frisiandraughts.com/spagina/104/7/rules-of-the-game.html
inline constexpr auto frisian = rules{
        .is_long_ranged_king   = true,
        .is_orthogonal_jumps   = true,
        .max_same_king_move    = 3,
        .is_backward_pawn_jump = true,
        .precedence            = {precedence_criterion::totality, precedence_criterion::modality},
};

} // namespace rule_sets

using frisian = basic_rules<rule_sets::frisian>;

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_RULES_FRISIAN_HPP
