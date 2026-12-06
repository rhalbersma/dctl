//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_RUSSIAN_HPP
#define DCTL_CORE_RULES_RUSSIAN_HPP

#include <dctl/core/board/board.hpp>       // board, boards
#include <dctl/core/rules/basic_rules.hpp> // basic_rules
#include <dctl/core/rules/rules.hpp>       // rules
#include <dctl/core/rules/type_traits.hpp> // rules_board_v

namespace dctl::core {
namespace rule_sets {

// http://www.shashist.ru/kodeks/kodeks2004.doc
inline constexpr auto russian = rules{
        .is_long_ranged_king   = true, // 1.4.5
        .is_backward_pawn_jump = true, // 1.5.3
        .is_passing_promotion  = true, // 1.5.15
        .is_algebraic_notation = true,
        .jumpsep               = ':',
};

} // namespace rule_sets

using russian = basic_rules<rule_sets::russian>;

using shashki = russian;

template<>
inline constexpr board rules_board_v<russian> = boards::russian;

} // namespace dctl::core

#endif // DCTL_CORE_RULES_RUSSIAN_HPP
