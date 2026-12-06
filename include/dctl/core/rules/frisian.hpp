//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_FRISIAN_HPP
#define DCTL_CORE_RULES_FRISIAN_HPP

#include <dctl/core/board/board.hpp>       // board, boards
#include <dctl/core/rules/basic_rules.hpp> // basic_rules
#include <dctl/core/rules/rules.hpp>       // rules
#include <dctl/core/rules/type_traits.hpp> // rules_board_v

namespace dctl::core {
namespace rule_sets {

// http://www.friesdammen.nl/dam/pagefr.php?articleID=20
inline constexpr auto frisian = rules{
        .is_long_ranged_king    = true,
        .is_orthogonal_jumps    = true,
        .max_same_king_move     = 3,
        .is_backward_pawn_jump  = true,
        .is_quantity_precedence = true,
        .is_contents_precedence = true,
        .is_modality_precedence = true,
};

} // namespace rule_sets

using frisian = basic_rules<rule_sets::frisian>;

template<>
inline constexpr board rules_board_v<frisian> = boards::frisian;

} // namespace dctl::core

#endif // DCTL_CORE_RULES_FRISIAN_HPP
