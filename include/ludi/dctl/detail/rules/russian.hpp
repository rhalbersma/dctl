//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_RULES_RUSSIAN_HPP
#define LUDI_DCTL_DETAIL_RULES_RUSSIAN_HPP

#include <ludi/dctl/detail/rules/basic_rules.hpp> // basic_rules
#include <ludi/dctl/detail/rules/rules.hpp>       // rules

namespace ludi::dctl {
namespace rule_sets {

// https://www.fmjd.org/downloads/64cb/Official_Rules_of_the_game_in_64_classic_draughts.pdf
inline constexpr auto russian = rules{
        .is_long_ranged_king   = true, // 4.3
        .is_backward_pawn_jump = true, // 4.1
        .is_passing_promotion  = true, // 4.14
        .is_algebraic_notation = true,
        .jumpsep               = ':',
};

} // namespace rule_sets

using russian = basic_rules<rule_sets::russian>;

using shashki = russian;

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_RULES_RUSSIAN_HPP
