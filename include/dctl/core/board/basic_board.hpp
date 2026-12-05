#pragma once

//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <tabula/square.hpp>    // basic_square
#include <algorithm>            // min
#include <array>                // array
#include <cassert>              // assert
#include <cstddef>              // size_t
#include <iomanip>              // setfill, setw
#include <ranges>               // iota
#include <sstream>              // stringstream
#include <string>               // string

namespace dctl::core {
namespace block_adl {

// A tabula board, whose embedding numbers the bits, with the tables that relate those bits to square numbers.
template<class Board>
class basic_board
:
        public Board
{
public:
        using type = basic_board;
        using square_type = tabula::basic_square<Board::grid>;

        static constexpr auto bits() noexcept
        {
                return Board::valid_size;
        }

        static constexpr auto is_onboard(int const n) noexcept
        {
                return static_cast<unsigned>(n) < static_cast<unsigned>(bits());
        }

private:
        static constexpr auto squares_in_grid = std::views::iota(0, Board::grid.size());

        static constexpr auto square_at(int const index) noexcept
        {
                auto const [file, rank] = Board::grid.coordinates(index);
                return square_type{file, rank};
        }

        // The lowest index the embedding gives a square, which is above 0 where an orientation empties the first row.
        static constexpr auto first_embedded = [] {
                auto first = Board::padded_size;
                for (auto const index : squares_in_grid) {
                        if (auto const square = square_at(index); Board::is_valid(square)) {
                                first = std::min(first, Board::embedded(square));
                        }
                }
                return first;
        }();

public:
        // The square's bit, counted from the first square the embedding reaches.
        static constexpr auto bit(square_type const square) noexcept
        {
                return Board::embedded(square) - first_embedded;
        }

private:
        // A bit that represents no square, such as one in a column of padding, maps to the board's size.
        static constexpr auto numeric0_table = [] -> std::array<int, static_cast<std::size_t>(bits())> {
                auto table = std::array<int, static_cast<std::size_t>(bits())>{};
                table.fill(Board::size);
                for (auto const index : squares_in_grid) {
                        if (auto const square = square_at(index); Board::is_valid(square)) {
                                table[static_cast<std::size_t>(bit(square))] = Board::numeric(square) - 1;
                        }
                }
                return table;
        }();

        static constexpr auto embedding0_table = [] -> std::array<int, static_cast<std::size_t>(Board::size)> {
                auto table = std::array<int, static_cast<std::size_t>(Board::size)>{};
                for (auto const index : squares_in_grid) {
                        if (auto const square = square_at(index); Board::is_valid(square)) {
                                table[static_cast<std::size_t>(Board::numeric(square) - 1)] = bit(square);
                        }
                }
                return table;
        }();

        static constexpr auto square_table = [] -> std::array<square_type, static_cast<std::size_t>(bits())> {
                auto table = std::array<square_type, static_cast<std::size_t>(bits())>{};
                for (auto const index : squares_in_grid) {
                        if (auto const square = square_at(index); Board::is_valid(square)) {
                                table[static_cast<std::size_t>(bit(square))] = square;
                        }
                }
                return table;
        }();

public:
        static constexpr auto square(int const n) noexcept // Throws: Nothing.
        {
                assert(is_onboard(n));
                return square_table[static_cast<std::size_t>(n)];
        }

        static constexpr auto numeric0(int const n) noexcept // Throws: Nothing.
        {
                assert(is_onboard(n));
                return numeric0_table[static_cast<std::size_t>(n)];
        }

        static constexpr auto numeric1(int const n) noexcept // Throws: Nothing.
        {
                return numeric0(n) + 1;
        }

        static constexpr auto embedding0(int const sq) noexcept // Throws: Nothing.
        {
                assert(0 <= sq); assert(sq < Board::size);
                return embedding0_table[static_cast<std::size_t>(sq)];
        }

        static constexpr auto embedding1(int const sq) noexcept // Throws: Nothing.
        {
                return embedding0(sq - 1);
        }

        static auto numeric_from_bit(int const n)
        {
                std::stringstream sstr;
                sstr << std::setfill('0') << std::setw(2) << numeric1(n);
                return sstr.str();
        }

        static auto algebraic_from_bit(int const n)
        {
                return Board::algebraic(square(n));
        }
};

}       // namespace block_adl

using block_adl::basic_board;

}       // namespace dctl::core
