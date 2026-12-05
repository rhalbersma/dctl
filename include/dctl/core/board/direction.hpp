#pragma once

//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <tabula/compass.hpp>       // basic_compass
#include <tabula/grids/chequer.hpp> // basic_compass<chequer>
#include <algorithm>            // find
#include <array>                // array
#include <cstddef>              // size_t
#include <cstdint>              // uint8_t
#include <tuple>                // tuple
#include <type_traits>          // integral_constant, is_same_v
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

// Toward the far side for white, whose pieces start on the lowest ranks.
[[nodiscard]] constexpr auto is_up(direction d) noexcept
        -> bool
{
        return d == direction::NW || d == direction::N || d == direction::NE;
}

// The direction as seen by the side that moves: black faces the other way, as does a generator run backward.
template<bool IsReversed>
[[nodiscard]] constexpr auto oriented(direction d) noexcept
        -> direction
{
        return IsReversed ? reverse(d) : d;
}

template<class Board, class Direction>
inline constexpr auto vector_v = tabula::basic_compass<Board::grid>::directions[std::to_underlying(Direction::value)];

// The position of a direction in a tuple of directions, which indexes the tables built over that tuple.
template<class Direction, class... Directions>
[[nodiscard]] constexpr auto index_of(std::tuple<Directions...>) noexcept
        -> std::size_t
{
        constexpr auto is_same = std::array<bool, sizeof...(Directions)>{ std::is_same_v<Direction, Directions>... };
        constexpr auto index = static_cast<std::size_t>(std::ranges::find(is_same, true) - is_same.begin());
        static_assert(index < sizeof...(Directions));
        return index;
}

}       // namespace dctl::core
