//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_VARIANT_HPP
#define DCTL_VARIANT_HPP

#include <dctl/board/board.hpp>         // board, boards
#include <dctl/rules/checkers.hpp>      // rule_sets::checkers
#include <dctl/rules/czech.hpp>         // rule_sets::czech
#include <dctl/rules/frisian.hpp>       // rule_sets::frisian
#include <dctl/rules/international.hpp> // rule_sets::international
#include <dctl/rules/italian.hpp>       // rule_sets::italian
#include <dctl/rules/killer.hpp>        // with_halt_behind_king
#include <dctl/rules/pool.hpp>          // rule_sets::pool
#include <dctl/rules/rules.hpp>         // rules
#include <dctl/rules/russian.hpp>       // rule_sets::russian
#include <dctl/rules/spanish.hpp>       // rule_sets::spanish
#include <dctl/rules/thai.hpp>          // rule_sets::thai

namespace dctl {

// A game of draughts: the rules it is played by, and the board it is played on.
struct variant
{
        dctl::rules rules;
        dctl::board board;

        [[nodiscard]] friend auto operator==(variant const&, variant const&) -> bool = default;
};

namespace variants {

inline constexpr auto international = variant{.rules = rule_sets::international, .board = boards::international}; // 2.1, 2.4
inline constexpr auto brazilian     = variant{.rules = rule_sets::international, .board = boards::checkers};
inline constexpr auto canadian      = variant{.rules = rule_sets::international, .board = boards::canadian};
inline constexpr auto sri_lankan    = variant{.rules = rule_sets::international, .board = boards::sri_lankan};
inline constexpr auto killer        = variant{.rules = with_halt_behind_king(rule_sets::international), .board = boards::international};
inline constexpr auto frisian       = variant{.rules = rule_sets::frisian, .board = boards::frisian};

inline constexpr auto checkers = variant{.rules = rule_sets::checkers, .board = boards::checkers};
inline constexpr auto czech    = variant{.rules = rule_sets::czech, .board = boards::czech};
inline constexpr auto italian  = variant{.rules = rule_sets::italian, .board = boards::italian};
inline constexpr auto pool     = variant{.rules = rule_sets::pool, .board = boards::checkers};
inline constexpr auto russian  = variant{.rules = rule_sets::russian, .board = boards::russian};
inline constexpr auto spanish  = variant{.rules = rule_sets::spanish, .board = boards::spanish};
inline constexpr auto thai     = variant{.rules = rule_sets::thai, .board = boards::thai};

} // namespace variants
} // namespace dctl

#endif // DCTL_VARIANT_HPP
