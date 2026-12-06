//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_CZECH_HPP
#define DCTL_CORE_RULES_CZECH_HPP

#include <dctl/core/board/board.hpp>       // board, boards
#include <dctl/core/rules/basic_rules.hpp> // basic_rules
#include <dctl/core/rules/rules.hpp>       // rules
#include <dctl/core/rules/type_traits.hpp> // rules_board_v

namespace dctl::core {
namespace rule_sets {

// http://www.damweb.cz/pravidla/cdfull.html
inline constexpr auto czech = rules{
        .is_long_ranged_king    = true,  // 3.9
        .is_backward_pawn_jump  = false, // 4.1
        .is_modality_precedence = true,  // 4.14
        .is_algebraic_notation  = true,  // 2.6
        .jumpsep                = ':',
};

} // namespace rule_sets

using czech = basic_rules<rule_sets::czech>;

template<>
inline constexpr board rules_board_v<czech> = boards::czech; // 2.1, 2.4

} // namespace dctl::core

#endif // DCTL_CORE_RULES_CZECH_HPP
