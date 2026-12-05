#pragma once

//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <dctl/core/board/direction.hpp>        // vector_v
#include <xstd/ints/cstdlib/abs.hpp>            // abs
#include <cassert>
#include <concepts>                             // convertible_to
#include <cstddef>                              // size_t

namespace dctl::core {

// The padded embedding's signed index offset of one step, so that the board's orientation is already applied.
template<class Board, class Direction>
inline constexpr auto signed_stride_v = Board::pad(vector_v<Board, Direction>).stride();

// The step's distance in bits, whichever way it shifts.
template<class Board, class Direction>
inline constexpr auto stride_v = static_cast<std::size_t>(xstd::abs(signed_stride_v<Board, Direction>));

// A step to a higher bit, which shifts a set left.
template<class Board, class Direction>
inline constexpr auto is_left_shift_v = 0 < signed_stride_v<Board, Direction>;

template<class Board, class Direction>
[[nodiscard]] constexpr auto find_first(auto const& set) noexcept
        -> std::size_t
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
        static constexpr auto n = static_cast<std::size_t>(xstd::abs(Distance)) * stride_v<Board, Direction>;
        static constexpr auto is_to_higher_bit = is_left_shift_v<Board, Direction> == (Distance >= 0);

        template<class Set>
        constexpr auto operator()(Set& bs) const noexcept
                -> void
        {
                static_assert(n < Set::max_size());
                if constexpr (is_to_higher_bit) {
                        bs <<= n;
                } else {
                        bs >>= n;
                }
        }

        // A step below bit 0 wraps around to a value that is_onboard turns away.
        constexpr auto operator()(std::size_t& sq) const noexcept
                -> void
        {
                if constexpr (is_to_higher_bit) {
                        sq += n;
                } else {
                        sq -= n;
                }
        }
};

template<class Board, class Direction, int Distance = 1>
struct next
{
        // A set, but not a square, which a proxy to an element converts to.
        template<class Arg>
                requires (!std::convertible_to<Arg, std::size_t>)
        [[nodiscard]] constexpr auto operator()(Arg arg) const noexcept
                -> Arg
        {
                advance<Board, Direction, Distance>{}(arg);
                return arg;
        }

        [[nodiscard]] constexpr auto operator()(std::size_t sq) const noexcept
                -> std::size_t
        {
                advance<Board, Direction, Distance>{}(sq);
                return sq;
        }
};

template<class Board, class Direction, int Distance = 1>
struct prev
{
        // A set, but not a square, which a proxy to an element converts to.
        template<class Arg>
                requires (!std::convertible_to<Arg, std::size_t>)
        [[nodiscard]] constexpr auto operator()(Arg arg) const noexcept
                -> Arg
        {
                advance<Board, Direction, -Distance>{}(arg);
                return arg;
        }

        [[nodiscard]] constexpr auto operator()(std::size_t sq) const noexcept
                -> std::size_t
        {
                advance<Board, Direction, -Distance>{}(sq);
                return sq;
        }
};

}       // namespace dctl::core
