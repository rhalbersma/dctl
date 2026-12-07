//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_BOARD_BASIC_BOARD_HPP
#define DCTL_CORE_BOARD_BASIC_BOARD_HPP

#include <dctl/core/board/board.hpp> // board
#include <tabula/board.hpp>          // basic_board
#include <tabula/square.hpp>         // basic_square
#include <algorithm>                 // min
#include <array>                     // array
#include <cassert>                   // assert
#include <cstddef>                   // size_t
#include <iomanip>                   // setfill, setw
#include <ranges>                    // iota
#include <sstream>                   // stringstream
#include <string>                    // string

namespace dctl::core {
namespace block_adl {

// A tabula board, whose embedding numbers the bits, with the tables that relate those bits to square numbers.
template<board B>
class basic_board :
        public tabula::basic_board<tabula::board(B)>
{
        using Board = tabula::basic_board<tabula::board(B)>;

public:
        static constexpr auto spec = B;

        using type        = basic_board;
        using square_type = tabula::basic_square<Board::grid>;

        // The number of bits the board's squares span.
        static constexpr auto bits() noexcept
                -> std::size_t
        {
                return static_cast<std::size_t>(Board::valid_size);
        }

        // The number of squares, which square numbers count from 0.
        static constexpr auto squares() noexcept
                -> std::size_t
        {
                return static_cast<std::size_t>(Board::size);
        }

        static constexpr auto is_onboard(std::size_t const n) noexcept
                -> bool
        {
                return n < bits();
        }

private:
        static constexpr auto squares_in_grid = std::views::iota(0, Board::grid.size());

        static constexpr auto square_at(int const index) noexcept
                -> square_type
        {
                auto const [file, rank] = Board::grid.coordinates(index);
                return {file, rank};
        }

public:
        // The lowest index the embedding gives a square, which is above 0 where an orientation empties the first row.
        static constexpr auto first_embedded = [] -> int {
                auto first = Board::padded_size;
                for (auto const index : squares_in_grid) {
                        if (auto const square = square_at(index); Board::is_valid(square)) {
                                first = std::min(first, Board::to_embedded(square));
                        }
                }
                return first;
        }();

private:
        static constexpr auto number(square_type const square) noexcept
                -> std::size_t
        {
                return static_cast<std::size_t>(Board::to_numeric(square) - 1);
        }

public:
        // The square's bit, counted from the first square the embedding reaches.
        static constexpr auto bit(square_type const square) noexcept
                -> std::size_t
        {
                return static_cast<std::size_t>(Board::to_embedded(square) - first_embedded);
        }

private:
        // A bit that represents no square, such as one in a column of padding, maps to the number of squares.
        static constexpr auto numeric0_table = [] -> std::array<std::size_t, bits()> {
                auto table = std::array<std::size_t, bits()>{};
                table.fill(squares());
                for (auto const index : squares_in_grid) {
                        if (auto const square = square_at(index); Board::is_valid(square)) {
                                table[bit(square)] = number(square);
                        }
                }
                return table;
        }();

        static constexpr auto embedding0_table = [] -> std::array<std::size_t, squares()> {
                auto table = std::array<std::size_t, squares()>{};
                for (auto const index : squares_in_grid) {
                        if (auto const square = square_at(index); Board::is_valid(square)) {
                                table[number(square)] = bit(square);
                        }
                }
                return table;
        }();

        static constexpr auto square_table = [] -> std::array<square_type, bits()> {
                auto table = std::array<square_type, bits()>{};
                for (auto const index : squares_in_grid) {
                        if (auto const square = square_at(index); Board::is_valid(square)) {
                                table[bit(square)] = square;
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
                return Board::to_algebraic(square(n));
        }
};

} // namespace block_adl

using block_adl::basic_board;

} // namespace dctl::core

#endif // DCTL_CORE_BOARD_BASIC_BOARD_HPP
