#pragma once

//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <dctl/core/state/color.hpp>            // black, white
#include <xstd/bits/bit_set/bit_fixed_set.hpp>          // basic_bit_fixed_set
#include <xstd/bits/bit_set/bit_key_mapping.hpp>        // bit_range_mapping
#include <xstd/bits/bit_type_traits/bit_least.hpp>      // least_block_t
#include <boost/integer.hpp>                    // uint_value_t
#include <array>                                // array
#include <cstddef>                              // size_t
#include <limits>                               // numeric_limits
#include <utility>                              // to_underlying

namespace dctl::core {

template<class Board>
class basic_mask
{
public:
        // The narrowest block holding the board, filled to whole blocks so that a shift needs no trim of an unused tail.
        using  block_type = xstd::least_block_t<Board::bits()>;
        static constexpr auto num_bits = std::size_t{(Board::bits() + std::numeric_limits<block_type>::digits - 1) / std::numeric_limits<block_type>::digits * std::numeric_limits<block_type>::digits};
        using    set_type = xstd::basic_bit_fixed_set<int, block_type, num_bits, xstd::bit_range_mapping<int, 0, num_bits>>;
        using square_type = typename boost::uint_value_t<set_type::max_size()>::least;

        static constexpr auto squares = [] -> set_type {
                set_type table;
                for (auto sq = 0; sq < Board::size; ++sq) {
                        table.insert(Board::embedding0(sq));
                }
                return table;
        }();

private:
        template<class UnaryPredicate>
        static constexpr auto squares_filter(UnaryPredicate pred) noexcept
                -> set_type
        {
                set_type filter;
                for (auto const n : squares) {
                        if (pred(Board::square(n))) {
                                filter.insert(n);
                        }
                }
                return filter;
        }

        using file_table_type = std::array<std::array<set_type, Board::width>, std::to_underlying(color::size)>;
        static constexpr auto file_table = [] -> file_table_type {
                file_table_type table;
                for (auto&& c : { color::black, color::white }) {
                        for (auto f = 0; f < Board::width; ++f) {
                                table[std::to_underlying(c)][static_cast<std::size_t>(f)] =
                                        squares_filter([=](auto const square) {
                                                return square.file == (c == color::white ? f : Board::width - 1 - f);
                                        })
                                ;
                        }
                }
                return table;
        }();

        using rank_table_type = std::array<std::array<set_type, Board::height>, std::to_underlying(color::size)>;
        static constexpr auto rank_table = [] -> rank_table_type {
                rank_table_type table;
                for (auto&& c : { color::black, color::white }) {
                        for (auto r = 0; r < Board::height; ++r) {
                                table[std::to_underlying(c)][static_cast<std::size_t>(r)] =
                                        squares_filter([=](auto const square) {
                                                return square.rank == (c == color::white ? r : Board::height - 1 - r);
                                        })
                                ;
                        }
                }
                return table;
         }();

public:
        static constexpr auto file(color const c, int const f) // Throws: Nothing.
        {
                assert(0 <= f); assert(f < Board::width);
                return file_table[std::to_underlying(c)][static_cast<std::size_t>(f)];
        }

        static constexpr auto rank(color const c, int const r) // Throws: Nothing.
        {
                assert(0 <= r); assert(r < Board::height);
                return rank_table[std::to_underlying(c)][static_cast<std::size_t>(r)];
        }

        static constexpr auto promotion(color const c) noexcept
        {
                return rank(c, Board::height - 1);
        }

private:
        using initial_table_type = std::array<std::array<set_type, Board::height / 2 + 1>, std::to_underlying(color::size)>;
        static constexpr auto initial_table = [] -> initial_table_type {
                constexpr auto N = Board::height / 2 + 1;
                initial_table_type table;
                for (auto&& c : { color::black, color::white }) {
                        for (auto d = 0; d < N; ++d) {
                                table[std::to_underlying(c)][static_cast<std::size_t>(d)] = [=] -> set_type {
                                        set_type accum;
                                        for (auto r = 0; r < d; ++r) {
                                                accum ^= rank(c, r);
                                        }
                                        return accum;
                                }();
                        }
                }
                return table;
        }();

public:
        static constexpr auto initial(color const c, int const separation) // Throws: Nothing.
        {
                assert((Board::height - separation) % 2 == 0);
                assert(Board::height % 2 <= separation); assert(separation <= Board::height);
                auto const d = (Board::height - separation) / 2;
                assert(d <= Board::height / 2);
                return initial_table[std::to_underlying(c)][static_cast<std::size_t>(d)];
        }
};

}       // namespace dctl::core
