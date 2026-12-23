//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_BOARD_BOARD_HPP
#define LUDI_DCTL_DETAIL_BOARD_BOARD_HPP

#include <ludi/geom/board.hpp>         // board
#include <ludi/geom/labels/labels.hpp> // labels
#include <ludi/geom/origin.hpp>        // origin
#include <ludi/geom/padded.hpp>        // padded
#include <ludi/geom/played.hpp>        // played
#include <ludi/geom/region.hpp>        // rect, region

namespace ludi::dctl {

// A draughts board: its playable squares, numbered from the top left, and the padding the move generator needs.
struct board
{
        ludi::geom::region region;
        ludi::geom::played played = ludi::geom::played::even;
        ludi::geom::origin origin = ludi::geom::origin::top_left;
        ludi::geom::labels labels = ludi::geom::labels::numeric;
        // The fewest columns that leave a chequer's padded width odd.
        ludi::geom::padded padded = {.right = region.bounding_rect().width() % 2 == 0 ? 1 : 2};

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(ludi::geom::board<board>);

namespace boards {

inline constexpr auto nano  = board{.region = ludi::geom::rect(4, 4)};
inline constexpr auto micro = board{.region = ludi::geom::rect(6, 6)};

inline constexpr auto checkers = board{.region = ludi::geom::rect(8, 8)};
inline constexpr auto czech    = checkers;
inline constexpr auto russian  = checkers;
inline constexpr auto thai     = checkers;

inline constexpr auto latin   = board{.region = ludi::geom::rect(8, 8), .played = ludi::geom::played::odd};
inline constexpr auto italian = latin;
inline constexpr auto spanish = latin;

inline constexpr auto international = board{.region = ludi::geom::rect(10, 10)};
inline constexpr auto frisian       = board{.region = ludi::geom::rect(10, 10), .padded = {.right = 3}};
inline constexpr auto canadian      = board{.region = ludi::geom::rect(12, 12)};
inline constexpr auto sri_lankan    = board{.region = ludi::geom::rect(12, 12), .played = ludi::geom::played::odd};
inline constexpr auto dumm          = board{.region = ludi::geom::rect(14, 14)};

inline constexpr auto spantsiretti = board{.region = ludi::geom::rect(10, 8)};

// The rectangular boards of Ktar, whose a1 is a light square.
[[nodiscard]] constexpr auto ktar(int width, int height)
        -> board
{
        return {.region = ludi::geom::rect(width, height), .played = ludi::geom::played::odd};
}

} // namespace boards
} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_BOARD_BOARD_HPP
