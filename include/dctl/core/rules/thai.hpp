//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_THAI_HPP
#define DCTL_CORE_RULES_THAI_HPP

#include <dctl/core/board/board.hpp>       // board, boards
#include <dctl/core/rules/basic_rules.hpp> // basic_rules
#include <dctl/core/rules/rules.hpp>       // rules
#include <dctl/core/rules/type_traits.hpp> // rules_board_v

namespace dctl::core {
namespace rule_sets {

inline constexpr auto thai = rules{
        .initial_position_gap  = 4,
        .is_long_ranged_king   = true,
        .is_backward_pawn_jump = false,
        .is_land_behind_piece  = true,
        .is_passing_capture    = true,
        .jumpsep               = '-',
};

} // namespace rule_sets

using thai = basic_rules<rule_sets::thai>;

template<>
inline constexpr board rules_board_v<thai> = boards::thai;

} // namespace dctl::core

#endif // DCTL_CORE_RULES_THAI_HPP
