//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef CORE_VARIANTS_HPP
#define CORE_VARIANTS_HPP

#include <ludi/dctl/board/board.hpp>         // board, boards
#include <ludi/dctl/rules/checkers.hpp>      // rule_sets::checkers
#include <ludi/dctl/rules/international.hpp> // rule_sets::international
#include <ludi/dctl/rules/italian.hpp>       // rule_sets::italian
#include <ludi/dctl/rules/spanish.hpp>       // rule_sets::spanish
#include <ludi/dctl/variant.hpp>             // variant
#include <ludi/geom/region.hpp>              // rect

// Rules played on boards other than their own, whose perft counts the literature records.
namespace ludi::dctl::test_variants {

inline constexpr auto checkers_06x06      = variant{.rules = rule_sets::checkers, .board = boards::micro};
inline constexpr auto international_06x06 = variant{.rules = rule_sets::international, .board = boards::micro};
inline constexpr auto italian_08x08       = variant{.rules = rule_sets::italian, .board = boards::checkers};
inline constexpr auto spanish_08x08       = variant{.rules = rule_sets::spanish, .board = boards::checkers};
inline constexpr auto international_14x14 = variant{.rules = rule_sets::international, .board = boards::dumm};
inline constexpr auto spantsiretti        = variant{.rules = rule_sets::international, .board = boards::spantsiretti};
inline constexpr auto ktar_08x10          = variant{.rules = rule_sets::international, .board = boards::ktar(8, 10)};
inline constexpr auto ktar_10x11          = variant{.rules = rule_sets::international, .board = boards::ktar(10, 11)};
inline constexpr auto ktar_10x12          = variant{.rules = rule_sets::international, .board = boards::ktar(10, 12)};
inline constexpr auto international_12x10 = variant{.rules = rule_sets::international, .board = board{.region = ludi::geom::rect(12, 10)}};

} // namespace ludi::dctl::test_variants

#endif // CORE_VARIANTS_HPP
