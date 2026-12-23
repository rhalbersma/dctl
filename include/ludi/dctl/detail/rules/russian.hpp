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

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_RULES_RUSSIAN_HPP
