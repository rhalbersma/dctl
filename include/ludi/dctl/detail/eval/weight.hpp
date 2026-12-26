//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_EVAL_WEIGHT_HPP
#define LUDI_DCTL_DETAIL_EVAL_WEIGHT_HPP

#include <array> // array

namespace ludi::dctl::eval {

template<class Rules, class Board>
struct Weight
{
        static constexpr auto material      = std::array{100, 250};
        static constexpr auto mobility      = 1;
        static constexpr auto king_monopoly = 200;

        // The further ahead, the better.
        [[nodiscard]] static constexpr auto tempo(int rank) noexcept
                -> int
        {
                return rank;
        }

        // The closer to the middle, the better.
        [[nodiscard]] static constexpr auto center(int file) noexcept
                -> int
        {
                return file;
        }

        // The closer to the edge, the more it tips the balance.
        [[nodiscard]] static constexpr auto balance(int file) noexcept
                -> int
        {
                return (Board::width / 2) - file;
        }
};

} // namespace ludi::dctl::eval

#endif // LUDI_DCTL_DETAIL_EVAL_WEIGHT_HPP
