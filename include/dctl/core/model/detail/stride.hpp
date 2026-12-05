#pragma once

//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <dctl/core/board/direction.hpp>        // vector_v
#include <xstd/ints/cstdlib/abs.hpp>            // abs
#include <cassert>
#include <concepts>                             // convertible_to

namespace dctl::core {

// The padded embedding's signed index offset of one step, so that the board's orientation is already applied.
template<class Board, class Direction>
inline constexpr auto signed_stride_v = Board::pad(vector_v<Board, Direction>).stride();

template<class Board, class Direction>
inline constexpr auto stride_v = xstd::abs(signed_stride_v<Board, Direction>);

// A step to a higher bit, which shifts a set left.
template<class Board, class Direction>
inline constexpr auto is_left_shift_v = 0 < signed_stride_v<Board, Direction>;

template<class Board, class Direction>
[[nodiscard]] constexpr auto find_first(auto const& set) noexcept
{
        if constexpr (is_left_shift_v<Board, Direction>) {
                return set.front();
        } else {
                return set.back();
        }
}

template<class Board, class Direction, int Distance = 1>
struct advance
{
        template<class Set>
        constexpr auto operator()(Set& bs) const noexcept
        {
                constexpr auto n = xstd::abs(Distance) * stride_v<Board, Direction>;
                static_assert(0 <= n && n < Set::max_size());
                if constexpr (!(is_left_shift_v<Board, Direction> ^ (Distance >= 0))) {
                        bs <<= n;
                } else {
                        bs >>= n;
                }
        }

        constexpr auto operator()(int& sq) const noexcept
        {
                constexpr auto n = Distance * stride_v<Board, Direction>;
                if constexpr (is_left_shift_v<Board, Direction>) {
                        sq += n;
                } else {
                        sq -= n;
                }
        }
};

template<class Board, class Direction, int Distance = 1>
struct next
{
        template<class Arg>
                requires (!std::convertible_to<Arg, int>)
        [[nodiscard]] constexpr auto operator()(Arg arg) const noexcept
        {
                advance<Board, Direction, Distance>{}(arg);
                return arg;
        }

        [[nodiscard]] constexpr auto operator()(int arg) const noexcept
        {
                advance<Board, Direction, Distance>{}(arg);
                return arg;
        }
};

template<class Board, class Direction, int Distance = 1>
struct prev
{
        template<class Arg>
                requires (!std::convertible_to<Arg, int>)
        [[nodiscard]] constexpr auto operator()(Arg arg) const noexcept
        {
                advance<Board, Direction, -Distance>{}(arg);
                return arg;
        }

        [[nodiscard]] constexpr auto operator()(int arg) const noexcept
        {
                advance<Board, Direction, -Distance>{}(arg);
                return arg;
        }
};

}       // namespace dctl::core
