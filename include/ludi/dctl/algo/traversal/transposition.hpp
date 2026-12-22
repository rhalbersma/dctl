//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_ALGO_TRAVERSAL_TRANSPOSITION_HPP
#define LUDI_DCTL_ALGO_TRAVERSAL_TRANSPOSITION_HPP

#include <cstdint> // uint64_t

namespace ludi::dctl::algo::traversal {

class Transposition
{
        static constexpr auto node_bits  = 59U;
        static constexpr auto depth_bits = 5U;

        uint64_t nodes_ : node_bits;  // 5.8e17 nodes
        uint64_t depth_ : depth_bits; // 32 ply

public:
        constexpr Transposition() noexcept
                : nodes_{0}
                , depth_{0}
        {}

        constexpr Transposition(uint64_t const n, uint64_t const d) noexcept
                : nodes_{n & ((1ULL << node_bits) - 1)}
                , depth_{d & ((1ULL << depth_bits) - 1)}
        {}

        [[nodiscard]] constexpr auto nodes() const noexcept
        {
                return nodes_;
        }

        [[nodiscard]] constexpr auto depth() const noexcept
        {
                return depth_;
        }
};

} // namespace ludi::dctl::algo::traversal

#endif // LUDI_DCTL_ALGO_TRAVERSAL_TRANSPOSITION_HPP
