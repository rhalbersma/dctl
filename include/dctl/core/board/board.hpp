//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_BOARD_BOARD_HPP
#define DCTL_CORE_BOARD_BOARD_HPP

#include <tabula/board.hpp>         // board
#include <tabula/labels/labels.hpp> // labels
#include <tabula/origin.hpp>        // origin
#include <tabula/padded.hpp>        // padded
#include <tabula/played.hpp>        // played
#include <tabula/region.hpp>        // rect, region

namespace dctl::core {

// A draughts board: its playable squares, numbered from the top left, and the columns of padding the move generator needs.
struct board
{
        tabula::region region;
        tabula::played played = tabula::played::even;
        tabula::origin origin = tabula::origin::top_left;
        tabula::labels labels = tabula::labels::numeric;
        // The fewest columns that leave a chequer's padded width odd.
        tabula::padded padded = {.right = region.bounding_rect().width() % 2 == 0 ? 1 : 2};

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(tabula::board<board>);

namespace boards {

inline constexpr auto nano  = board{.region = tabula::rect(4, 4)};
inline constexpr auto micro = board{.region = tabula::rect(6, 6)};

inline constexpr auto checkers = board{.region = tabula::rect(8, 8)};
inline constexpr auto czech    = checkers;
inline constexpr auto russian  = checkers;
inline constexpr auto thai     = checkers;

inline constexpr auto latin   = board{.region = tabula::rect(8, 8), .played = tabula::played::odd};
inline constexpr auto italian = latin;
inline constexpr auto spanish = latin;

inline constexpr auto international = board{.region = tabula::rect(10, 10)};
inline constexpr auto frisian       = board{.region = tabula::rect(10, 10), .padded = {.right = 3}};
inline constexpr auto canadian      = board{.region = tabula::rect(12, 12)};
inline constexpr auto sri_lankan    = board{.region = tabula::rect(12, 12), .played = tabula::played::odd};
inline constexpr auto dumm          = board{.region = tabula::rect(14, 14)};

inline constexpr auto spantsiretti = board{.region = tabula::rect(10, 8)};

// The rectangular boards of Ktar, whose a1 is a light square.
[[nodiscard]] constexpr auto ktar(int width, int height)
        -> board
{
        return {.region = tabula::rect(width, height), .played = tabula::played::odd};
}

} // namespace boards
} // namespace dctl::core

#endif // DCTL_CORE_BOARD_BOARD_HPP
