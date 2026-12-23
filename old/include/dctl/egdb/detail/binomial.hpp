//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_EGDB_DETAIL_BINOMIAL_HPP
#define DCTL_EGDB_DETAIL_BINOMIAL_HPP

#include <algorithm> // min
#include <array>     // array
#include <cassert>   // assert
#include <cstddef>   // size_t
#include <cstdint>   // uint64_t
#include <type_traits>
#include <utility> // unreachable

namespace dctl::egdb {
namespace detail {

// https://en.wikipedia.org/wiki/Binomial_coefficient
template<std::size_t N, std::size_t K, class IntegralType>
class binomial
{
        static_assert(K <= N);
        static_assert(std::is_integral_v<IntegralType>);

        // https://en.wikipedia.org/wiki/Pascal's_triangle
        using triangle_type                   = std::array<std::array<IntegralType, K + 1>, N + 1>;
        static constexpr auto pascal_triangle = [] -> triangle_type {
                auto choose = triangle_type{};

                /*

                               0 1 2 3 . K . . . . . N
                             X-----------+-----------+
                          0 /1\0 0 0 . 0/           / 0
                         1 /1 1\0 0 . 0/           / 1
                        2 /1 2 1\0 . 0/           / 2
                       3 /1 3 3 1\. 0/           / 3
                      . /. . . . .\0/           / .
                     K /1 K . . K 1X           / K
                    . /-----------/ \         / .
                   . /.          /   \       / .
                  . /.          /     \     / .
                 . /.          /       \   / .
                N /1 N . . . ./. . . N 1\ / N
                 +-----------+-----------X
                  0 1 2 3 . K . . . . . N

                */

                // upper-right triangle: width K, height K
                for (std::size_t n = 0; n < K; ++n) {
                        for (std::size_t k = n + 1; k < K + 1; ++k) {
                                choose[n][k] = 0;
                        }
                }

                // upper-left triangle: width K+1, height K+1
                choose[0][0] = 1;
                for (std::size_t n = 1; n < K + 1; ++n) {
                        choose[n][0] = 1;
                        for (std::size_t k = 1; k < n; ++k) {
                                choose[n][k] = choose[n - 1][k - 1] + choose[n - 1][k];
                        }
                        choose[n][n] = 1;
                }

                // lower rectangle: width K+1, height N-K
                for (std::size_t n = K + 1; n < N + 1; ++n) {
                        choose[n][0] = 1;
                        for (std::size_t k = 1; k < K + 1; ++k) {
                                choose[n][k] = choose[n - 1][k - 1] + choose[n - 1][k];
                        }
                }

                return choose;
        }();

public:
        static constexpr auto coefficient(std::size_t const n, std::size_t const k) // Throws: Nothing.
                -> IntegralType
        {
                if (k > n) {
                        return 0;
                }
                auto const j = std::min(k, n - k);
                assert(n <= N);
                assert(j <= K);
                // GCC 15 at -O3 otherwise reads choose(n, n + 1) as a subscript of SIZE_MAX, from an n that wraps.
                if (n > N) {
                        std::unreachable();
                }
                return pascal_triangle[n][j];
        }
};

} // namespace detail

inline constexpr auto chess_squares  = 64UZ;
inline constexpr auto xiangqi_points = 90UZ;
inline constexpr auto xiangqi_pieces = 18UZ;

template<std::size_t N = chess_squares, std::size_t K = N / 2>
constexpr auto choose(std::size_t const n, std::size_t const k) // Throws: Nothing.
{
        // choose(n, k) fits in 64 bits for every k <= n / 2 on a chess board, and every k <= 18 on a xiangqi board.
        static_assert((N <= chess_squares and K <= N / 2) or (N <= xiangqi_points and K <= xiangqi_pieces));
        assert(n <= N);

        return detail::binomial<N, K, std::uint64_t>::coefficient(n, k);
}

} // namespace dctl::egdb

#endif // DCTL_EGDB_DETAIL_BINOMIAL_HPP
