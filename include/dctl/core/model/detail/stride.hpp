//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_MODEL_DETAIL_STRIDE_HPP
#define DCTL_CORE_MODEL_DETAIL_STRIDE_HPP

#include <xstd/bits/bit/shl.hpp> // shl
#include <concepts>              // convertible_to
#include <cstddef>               // size_t
#include <utility>               // to_underlying

namespace dctl::core {

// The signed bit offset of one step, which is positive where the step reaches a higher bit.
template<class Board, class Direction>
inline constexpr auto stride_v = Board::strides[std::to_underlying(Direction::value)];

// The nearest square of a set, seen from where the step comes from.
template<class Board, class Direction>
[[nodiscard]] constexpr auto find_first(auto const& set) noexcept
        -> std::size_t
{
        if constexpr (stride_v<Board, Direction> > 0) {
                return set.front();
        } else {
                return set.back();
        }
}

// The farthest square of a set, seen from where the step comes from.
template<class Board, class Direction>
[[nodiscard]] constexpr auto find_last(auto const& set) noexcept
        -> std::size_t
{
        if constexpr (stride_v<Board, Direction> > 0) {
                return set.back();
        } else {
                return set.front();
        }
}

template<class Board, class Direction, int Distance = 1>
struct next
{
        static constexpr auto offset = Distance * stride_v<Board, Direction>;

        // A set, but not a square, which a proxy to an element converts to.
        template<class Set>
                requires (not std::convertible_to<Set, std::size_t>)
        [[nodiscard]] constexpr auto operator()(Set const& set) const noexcept
                -> Set
        {
                return xstd::shl(set, offset);
        }

        // A step below bit 0 wraps around to a value that is_onboard turns away.
        [[nodiscard]] constexpr auto operator()(std::size_t sq) const noexcept
                -> std::size_t
        {
                return sq + static_cast<std::size_t>(offset);
        }
};

template<class Board, class Direction, int Distance = 1>
using prev = next<Board, Direction, -Distance>;

template<class Board, class Direction, int Distance = 1>
struct advance
{
        constexpr auto operator()(auto& arg) const noexcept
                -> void
        {
                arg = next<Board, Direction, Distance>{}(arg);
        }
};

} // namespace dctl::core

#endif // DCTL_CORE_MODEL_DETAIL_STRIDE_HPP
