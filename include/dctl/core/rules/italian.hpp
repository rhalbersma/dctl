//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_ITALIAN_HPP
#define DCTL_CORE_RULES_ITALIAN_HPP

#include <dctl/core/board/board.hpp>       // board, boards
#include <dctl/core/rules/basic_rules.hpp> // basic_rules
#include <dctl/core/rules/rules.hpp>       // rules
#include <dctl/core/rules/type_traits.hpp> // rules_board_v

namespace dctl::core {
namespace rule_sets {

// http://www.fid.it/regolamenti/2008/RegTec_CAPO_I.pdf
inline constexpr auto italian = rules{
        .is_long_ranged_king    = false, // 4.7
        .is_backward_pawn_jump  = false, // 5.3(a)
        .is_superior_rank_jump  = true,  // 5.3(b)
        .is_quantity_precedence = true,  // 6.6
        .is_contents_precedence = true,  // 6.8
        .is_modality_precedence = true,  // 6.7
        .is_ordering_precedence = true,  // 6.9
        .max_repetitions        = 4,     // 9.3(b1)
        .max_reversible_moves   = 80,    // 10.4
};

} // namespace rule_sets

using italian = basic_rules<rule_sets::italian>;

template<>
inline constexpr board rules_board_v<italian> = boards::italian; // 2.1, 2.3

} // namespace dctl::core

#endif // DCTL_CORE_RULES_ITALIAN_HPP
