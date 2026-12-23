//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_BOARD_DIRECTION_HPP
#define LUDI_DCTL_DETAIL_BOARD_DIRECTION_HPP

#include <algorithm>        // contains
#include <array>            // array
#include <cassert>          // assert
#include <cstddef>          // ptrdiff_t, size_t
#include <cstdint>          // uint8_t
#include <initializer_list> // initializer_list
#include <type_traits>      // integral_constant
#include <utility>          // to_underlying

namespace ludi::dctl {

// The compass points of a chequered board, numbered as ludi-geom's compass numbers its directions.
enum class direction : std::uint8_t
{
        N,
        NE,
        E,
        SE,
        S,
        SW,
        W,
        NW,
};

inline constexpr auto num_directions = 8UZ;

template<direction Direction>
using direction_c = std::integral_constant<direction, Direction>;

[[nodiscard]] constexpr auto reverse(direction d) noexcept
        -> direction
{
        return static_cast<direction>((std::to_underlying(d) + (num_directions / 2)) % num_directions);
}

// Distinct directions in the order a generator visits them, structural so that a constant set unrolls as a template argument.
struct direction_set
{
        std::array<direction, num_directions> elems{};
        std::size_t count = 0;

        direction_set() = default;

        constexpr direction_set(std::initializer_list<direction> ilist) noexcept
        {
                for (auto const d : ilist) {
                        push_back(d);
                }
        }

        constexpr auto push_back(direction const d) noexcept
                -> void
        {
                assert(count < num_directions);
                assert(not contains(d));
                elems[count++] = d;
        }

        [[nodiscard]] constexpr auto size() const noexcept
                -> std::size_t
        {
                return count;
        }

        [[nodiscard]] constexpr auto operator[](std::size_t const n) const noexcept
                -> direction
        {
                assert(n < count);
                return elems[n];
        }

        [[nodiscard]] constexpr auto begin() const noexcept
        {
                return elems.begin();
        }

        [[nodiscard]] constexpr auto end() const noexcept
        {
                return elems.begin() + static_cast<std::ptrdiff_t>(count);
        }

        [[nodiscard]] constexpr auto contains(direction const d) const noexcept
                -> bool
        {
                return std::ranges::contains(*this, d);
        }

        // The position of a direction in the set, which indexes the tables built over it.
        [[nodiscard]] constexpr auto index_of(direction const d) const noexcept
                -> std::size_t
        {
                for (auto n = 0UZ; n < count; ++n) {
                        if (elems[n] == d) {
                                return n;
                        }
                }
                assert(false);
                return count;
        }

        [[nodiscard]] friend auto operator==(direction_set const&, direction_set const&) -> bool = default;
};

// The directions of a set that a predicate does not remove, in their order.
[[nodiscard]] constexpr auto remove_if(direction_set const& dirs, auto pred)
        -> direction_set
{
        direction_set result;
        for (auto const d : dirs) {
                if (not pred(d)) {
                        result.push_back(d);
                }
        }
        return result;
}

// Each direction of a set mapped by a function, in their order.
[[nodiscard]] constexpr auto transform(direction_set const& dirs, auto fun)
        -> direction_set
{
        direction_set result;
        for (auto const d : dirs) {
                result.push_back(fun(d));
        }
        return result;
}

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_BOARD_DIRECTION_HPP
