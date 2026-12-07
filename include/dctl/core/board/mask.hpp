//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_BOARD_MASK_HPP
#define DCTL_CORE_BOARD_MASK_HPP

#include <dctl/core/board/direction.hpp>           // direction, direction_c
#include <dctl/core/state/color.hpp>               // black, white
#include <boost/integer.hpp>                       // uint_value_t
#include <tabula/board.hpp>                        // board
#include <tabula/ray.hpp>                          // rays
#include <xstd/bits/bit/shl.hpp>                   // shl
#include <xstd/bits/bit_set/bit_fixed_set.hpp>     // bit_fixed_set
#include <xstd/bits/bit_type_traits/bit_align.hpp> // bit_align
#include <xstd/bits/bit_type_traits/bit_least.hpp> // bit_least
#include <algorithm>                               // max
#include <array>                                   // array
#include <cassert>                                 // assert
#include <cstddef>                                 // size_t
#include <ranges>                                  // iota
#include <utility>                                 // to_underlying

namespace dctl::core {

template<class Board>
class basic_mask
{
        static constexpr auto num_directions = 8UZ;

        template<direction D>
        static constexpr auto stride = Board::strides[std::to_underlying(D)];

public:
        // The narrowest block that holds the board, filled to whole blocks so that a shift needs no trim of an unused tail.
        using set_type    = xstd::bit_align<xstd::bit_least<xstd::bit_fixed_set<Board::bits()>>>;
        using square_type = boost::uint_value_t<set_type::max_size()>::least;

        static constexpr auto squares = [] -> set_type {
                set_type table;
                for (auto const sq : std::views::iota(0UZ, Board::squares())) {
                        table.insert(Board::embedding0(sq));
                }
                return table;
        }();

private:
        template<class UnaryPredicate>
        static constexpr auto squares_filter(UnaryPredicate pred)
                -> set_type
        {
                set_type filter;
                for (auto const n : set_type{squares}) { // iterate a copy: GCC under -fsanitize=null holds a template static member's address non-constant, as a weak symbol may be null
                        if (pred(Board::square(n))) {
                                filter.insert(n);
                        }
                }
                return filter;
        }

        using file_table_type            = std::array<std::array<set_type, Board::width>, std::to_underlying(color::size)>;
        static constexpr auto file_table = [] -> file_table_type {
                file_table_type table;
                for (auto&& c : {color::black, color::white}) {
                        for (auto f = 0; f < Board::width; ++f) {
                                table[std::to_underlying(c)][static_cast<std::size_t>(f)] =
                                        squares_filter([=](auto const square) {
                                                return square.file == (c == color::white ? f : Board::width - 1 - f);
                                        });
                        }
                }
                return table;
        }();

        using rank_table_type            = std::array<std::array<set_type, Board::height>, std::to_underlying(color::size)>;
        static constexpr auto rank_table = [] -> rank_table_type {
                rank_table_type table;
                for (auto&& c : {color::black, color::white}) {
                        for (auto r = 0; r < Board::height; ++r) {
                                table[std::to_underlying(c)][static_cast<std::size_t>(r)] =
                                        squares_filter([=](auto const square) {
                                                return square.rank == (c == color::white ? r : Board::height - 1 - r);
                                        });
                        }
                }
                return table;
        }();

public:
        static constexpr auto file(color const c, int const f) // Throws: Nothing.
        {
                assert(0 <= f);
                assert(f < Board::width);
                return file_table[std::to_underlying(c)][static_cast<std::size_t>(f)];
        }

        static constexpr auto rank(color const c, int const r) // Throws: Nothing.
        {
                assert(0 <= r);
                assert(r < Board::height);
                return rank_table[std::to_underlying(c)][static_cast<std::size_t>(r)];
        }

        static constexpr auto promotion(color const c) noexcept
        {
                return rank(c, Board::height - 1);
        }

private:
        using initial_table_type            = std::array<std::array<set_type, (Board::height / 2) + 1>, std::to_underlying(color::size)>;
        static constexpr auto initial_table = [] -> initial_table_type {
                constexpr auto N = (Board::height / 2) + 1;
                initial_table_type table;
                for (auto&& c : {color::black, color::white}) {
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

        // The squares a direction reaches from a square, the square itself excluded.
        using ray_table_type            = std::array<std::array<set_type, Board::bits()>, num_directions>;
        static constexpr auto ray_table = [] -> ray_table_type {
                ray_table_type table;
                for (auto const dir : std::views::iota(0UZ, num_directions)) {
                        for (auto const sq : std::views::iota(0UZ, Board::bits())) {
                                for (auto const embedded : tabula::rays<tabula::board(Board::spec)>[dir][sq + static_cast<std::size_t>(Board::first_embedded)]) {
                                        table[dir][sq].insert(static_cast<std::size_t>(embedded - Board::first_embedded));
                                }
                        }
                }
                return table;
        }();

        static constexpr auto longest_ray = [] -> int {
                auto longest = 0UZ;
                for (auto const& rays : ray_table) {
                        for (auto const& ray : rays) {
                                longest = std::max(longest, ray.size());
                        }
                }
                return static_cast<int>(longest);
        }();

public:
        static constexpr auto ray(direction const d, std::size_t const sq) noexcept // Throws: Nothing.
                -> set_type const&
        {
                assert(Board::is_onboard(sq));
                return ray_table[std::to_underlying(d)][sq];
        }

        // A set's squares moved a number of steps along a direction, or back along it where the number is negative.
        template<direction D>
        [[nodiscard]] static constexpr auto step(direction_c<D> /* dir */, set_type const& s, int const distance = 1) noexcept
                -> set_type
        {
                return xstd::shl(s, distance * stride<D>);
        }

        // A step below bit 0 wraps around to a value that is_onboard turns away.
        template<direction D>
        [[nodiscard]] static constexpr auto step(direction_c<D> /* dir */, std::size_t const sq, int const distance = 1) noexcept
                -> std::size_t
        {
                return sq + static_cast<std::size_t>(distance * stride<D>);
        }

        // A set with every square its squares reach by repeated steps along a direction through open squares.
        template<direction D>
        [[nodiscard]] static constexpr auto fill(direction_c<D> dir, set_type from, set_type open) noexcept
                -> set_type
        {
                // Kogge-Stone: each round doubles the distance covered, so k rounds reach 2^k - 1 squares along a ray.
                for (auto distance = 1; distance <= longest_ray; distance *= 2) {
                        from |= open & step(dir, from, distance);
                        open &= step(dir, open, distance);
                }
                return from;
        }

        // The square of a non-empty set that a direction reaches first.
        template<direction D>
        [[nodiscard]] static constexpr auto nearest(direction_c<D> /* dir */, set_type const& s) noexcept
                -> std::size_t
        {
                assert(not s.empty());
                if constexpr (stride<D> > 0) {
                        return s.front();
                } else {
                        return s.back();
                }
        }

        // The square of a non-empty set that a direction reaches last.
        template<direction D>
        [[nodiscard]] static constexpr auto farthest(direction_c<D> /* dir */, set_type const& s) noexcept
                -> std::size_t
        {
                assert(not s.empty());
                if constexpr (stride<D> > 0) {
                        return s.back();
                } else {
                        return s.front();
                }
        }

        static constexpr auto initial(color const c, int const separation) // Throws: Nothing.
        {
                assert((Board::height - separation) % 2 == 0);
                assert(Board::height % 2 <= separation);
                assert(separation <= Board::height);
                auto const d = (Board::height - separation) / 2;
                assert(d <= Board::height / 2);
                return initial_table[std::to_underlying(c)][static_cast<std::size_t>(d)];
        }
};

} // namespace dctl::core

#endif // DCTL_CORE_BOARD_MASK_HPP
