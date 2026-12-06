//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_BOARD_DIRECTION_HPP
#define DCTL_CORE_BOARD_DIRECTION_HPP

#include <cstdint>              // uint8_t
#include <tuple>                // tuple
#include <type_traits>          // integral_constant
#include <utility>              // to_underlying

namespace dctl::core {

// The compass points of a chequered board, numbered as tabula's compass numbers its directions.
enum class direction : std::uint8_t
{
        N, NE, E, SE, S, SW, W, NW
};

template<direction Direction>
using direction_c = std::integral_constant<direction, Direction>;

template<direction... Directions>
inline constexpr auto directions_c = std::tuple<direction_c<Directions>...>{};

[[nodiscard]] constexpr auto reverse(direction d) noexcept
        -> direction
{
        return static_cast<direction>((std::to_underlying(d) + 4) % 8);
}

}       // namespace dctl::core

#endif // DCTL_CORE_BOARD_DIRECTION_HPP
