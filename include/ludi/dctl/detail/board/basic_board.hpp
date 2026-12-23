//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_BOARD_BASIC_BOARD_HPP
#define LUDI_DCTL_DETAIL_BOARD_BASIC_BOARD_HPP

#include <ludi/dctl/detail/board/board.hpp> // board
#include <ludi/geom/board.hpp>              // contains, size
#include <ludi/geom/compass.hpp>            // compass, compass_points
#include <ludi/geom/embedding.hpp>          // embedding
#include <ludi/geom/labels/algebraic.hpp>   // to_algebraic
#include <ludi/geom/labels/numeric.hpp>     // to_numeric
#include <ludi/geom/played.hpp>             // played
#include <ludi/geom/square.hpp>             // square
#include <algorithm>                        // min
#include <array>                            // array
#include <cassert>                          // assert
#include <cstddef>                          // ptrdiff_t, size_t
#include <iomanip>                          // setfill, setw
#include <limits>                           // numeric_limits
#include <ranges>                           // iota
#include <sstream>                          // stringstream
#include <string>                           // string

namespace ludi::dctl {
namespace block_adl {

// A board embedded in its narrowest orientation, with tables between the embedding's bits and square numbers.
template<board B>
class basic_board
{
public:
        static constexpr auto spec      = B;
        static constexpr auto embedding = ludi::geom::least(B, B.padded);

        using type        = basic_board;
        using square_type = ludi::geom::square;

        static constexpr auto width  = B.region.bounding_rect().width();
        static constexpr auto height = B.region.bounding_rect().height();
        static constexpr auto size   = static_cast<int>(ludi::geom::size(B));

private:
        // The embedding walks the whole board to find its span, so it is walked once rather than at every bits().
        static constexpr auto span = embedding.valid_size();

public:
        // Whether a1 is one of the squares played.
        static constexpr auto parity() noexcept
                -> bool
        {
                return B.played == ludi::geom::played::even;
        }

        // The places of padding beside each embedded row, whichever way it runs; an orthogonal jump needs two.
        static constexpr auto padding_width = B.padded.left + B.padded.right;

        // The index step along each compass point, numbered as the compass is.
        static constexpr auto strides = [] -> std::array<std::ptrdiff_t, ludi::geom::compass_points> {
                auto table = std::array<std::ptrdiff_t, ludi::geom::compass_points>{};
                for (auto const d : std::views::iota(0UZ, ludi::geom::compass_points)) {
                        table[d] = embedding.stride(static_cast<ludi::geom::compass>(d));
                }
                return table;
        }();

        // The number of bits the board's squares span.
        static constexpr auto bits() noexcept
                -> std::size_t
        {
                return span;
        }

        // The number of squares, which square numbers count from 0.
        static constexpr auto squares() noexcept
                -> std::size_t
        {
                return static_cast<std::size_t>(size);
        }

        static constexpr auto is_onboard(std::size_t const n) noexcept
                -> bool
        {
                return n < bits();
        }

        static constexpr auto is_valid(square_type const sq) noexcept
                -> bool
        {
                return ludi::geom::contains(B, sq);
        }

private:
        static constexpr auto bounds = B.region.bounding_rect();

public:
        // The lowest index the embedding gives a square, which bit 0 stands for.
        static constexpr auto first_embedded = [] -> std::size_t {
                auto first = std::numeric_limits<std::size_t>::max();
                for (auto const n : std::views::iota(0UZ, bounds.size())) {
                        if (auto const sq = bounds[n]; is_valid(sq)) {
                                first = std::min(first, embedding[sq]);
                        }
                }
                return first;
        }();

private:
        static constexpr auto number(square_type const sq)
                -> std::size_t
        {
                return ludi::geom::to_numeric(B, sq) - 1;
        }

public:
        // The square's bit, counted from the first square the embedding reaches.
        static constexpr auto bit(square_type const sq) noexcept
                -> std::size_t
        {
                return embedding[sq] - first_embedded;
        }

private:
        // A bit that represents no square, such as one in a column of padding, maps to the number of squares.
        static constexpr auto numeric0_table = [] -> std::array<std::size_t, bits()> {
                auto table = std::array<std::size_t, bits()>{};
                table.fill(squares());
                for (auto const n : std::views::iota(0UZ, bounds.size())) {
                        if (auto const sq = bounds[n]; is_valid(sq)) {
                                table[bit(sq)] = number(sq);
                        }
                }
                return table;
        }();

        static constexpr auto embedding0_table = [] -> std::array<std::size_t, squares()> {
                auto table = std::array<std::size_t, squares()>{};
                for (auto const n : std::views::iota(0UZ, bounds.size())) {
                        if (auto const sq = bounds[n]; is_valid(sq)) {
                                table[number(sq)] = bit(sq);
                        }
                }
                return table;
        }();

        static constexpr auto square_table = [] -> std::array<square_type, bits()> {
                auto table = std::array<square_type, bits()>{};
                for (auto const n : std::views::iota(0UZ, bounds.size())) {
                        if (auto const sq = bounds[n]; is_valid(sq)) {
                                table[bit(sq)] = sq;
                        }
                }
                return table;
        }();

public:
        static constexpr auto square(std::size_t const n) noexcept // Throws: Nothing.
                -> square_type
        {
                assert(is_onboard(n));
                return square_table[n];
        }

        static constexpr auto numeric0(std::size_t const n) noexcept // Throws: Nothing.
                -> std::size_t
        {
                assert(is_onboard(n));
                return numeric0_table[n];
        }

        static constexpr auto numeric1(std::size_t const n) noexcept // Throws: Nothing.
                -> std::size_t
        {
                return numeric0(n) + 1;
        }

        static constexpr auto embedding0(std::size_t const sq) noexcept // Throws: Nothing.
                -> std::size_t
        {
                assert(sq < squares());
                return embedding0_table[sq];
        }

        static constexpr auto embedding1(std::size_t const sq) noexcept // Throws: Nothing.
                -> std::size_t
        {
                assert(1 <= sq);
                return embedding0(sq - 1);
        }

        static auto numeric_from_bit(std::size_t const n)
                -> std::string
        {
                std::stringstream sstr;
                sstr << std::setfill('0') << std::setw(2) << numeric1(n);
                return sstr.str();
        }

        static auto algebraic_from_bit(std::size_t const n)
                -> std::string
        {
                return ludi::geom::to_algebraic(square(n));
        }
};

} // namespace block_adl

using block_adl::basic_board;

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_BOARD_BASIC_BOARD_HPP
