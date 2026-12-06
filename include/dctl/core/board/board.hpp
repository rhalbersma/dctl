//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_BOARD_BOARD_HPP
#define DCTL_CORE_BOARD_BOARD_HPP

#include <tabula/board.hpp>    // board
#include <tabula/dihedral.hpp> // dihedral
#include <tabula/padding.hpp>  // padding, pad_right
#include <tabula/region.hpp>   // rect, region

namespace dctl::core {

// A draughts board: its playable squares, the colour of a1, and the columns of padding the move generator needs.
struct board
{
        tabula::region region;
        int parity              = 1;
        tabula::padding padding = tabula::pad_right(1);

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;

        // Squares are numbered from the top left, as the player with the white pieces sees the board.
        [[nodiscard]] explicit constexpr operator tabula::board() const noexcept
        {
                return {.region = region, .parity = parity, .padding = padding, .origin = tabula::dihedral::mirror_vertical};
        }
};

namespace boards {

inline constexpr auto nano  = board{.region = tabula::rect(4, 4)};
inline constexpr auto micro = board{.region = tabula::rect(6, 6)};

inline constexpr auto checkers = board{.region = tabula::rect(8, 8)};
inline constexpr auto czech    = checkers;
inline constexpr auto russian  = checkers;
inline constexpr auto thai     = checkers;

inline constexpr auto latin   = board{.region = tabula::rect(8, 8), .parity = 0};
inline constexpr auto italian = latin;
inline constexpr auto spanish = latin;

inline constexpr auto international = board{.region = tabula::rect(10, 10)};
inline constexpr auto frisian       = board{.region = tabula::rect(10, 10), .padding = tabula::pad_right(2)};
inline constexpr auto canadian      = board{.region = tabula::rect(12, 12)};
inline constexpr auto sri_lankan    = board{.region = tabula::rect(12, 12), .parity = 0};
inline constexpr auto dumm          = board{.region = tabula::rect(14, 14)};

inline constexpr auto spantsiretti = board{.region = tabula::rect(10, 8)};

// The rectangular boards of Ktar, whose a1 is a light square.
[[nodiscard]] constexpr auto ktar(int width, int height) noexcept
        -> board
{
        return {.region = tabula::rect(width, height), .parity = 0};
}

} // namespace boards
} // namespace dctl::core

#endif // DCTL_CORE_BOARD_BOARD_HPP
