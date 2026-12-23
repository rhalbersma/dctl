//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_RULES_INTERNATIONAL_HPP
#define LUDI_DCTL_DETAIL_RULES_INTERNATIONAL_HPP

#include <ludi/dctl/detail/rules/basic_rules.hpp> // basic_rules
#include <ludi/dctl/detail/rules/rules.hpp>       // rules

namespace ludi::dctl {
namespace rule_sets {

// http://www.fmjd.org/docs/Annex%201%20official%20FMJD%20rules%20of%20international%20draughts.doc
inline constexpr auto international = rules{
        .initial_position_gap  = 2,                                // 2.8
        .is_long_ranged_king   = true,                             // 3.9
        .is_backward_pawn_jump = true,                             // 4.1
        .is_superior_rank_jump = false,                            // 4.2 (implied by 3.1)
        .is_passing_capture    = false,                            // 4.11
        .is_passing_promotion  = false,                            // 4.15 (and 3.5)
        .precedence            = {precedence_criterion::quantity}, // 4.13
        .max_repetitions       = 3,                                // 6.1
        .max_reversible_moves  = 50,                               // 6.2
        .is_algebraic_notation = false,                            // 8.1 (and 2.6)
        .pushsep               = '-',                              // 8.2.2
        .jumpsep               = 'x',                              // 8.2.3
};

} // namespace rule_sets

using international = basic_rules<rule_sets::international>;

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_RULES_INTERNATIONAL_HPP
