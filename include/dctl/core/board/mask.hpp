//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_BOARD_MASK_HPP
#define DCTL_CORE_BOARD_MASK_HPP

#include <dctl/core/board/direction.hpp>           // direction, direction_c, num_directions
#include <dctl/core/state/color.hpp>               // black, white
#include <boost/integer.hpp>                       // uint_value_t
#include <tabula/ray.hpp>                          // rays
#include <xstd/bits/bit/shl.hpp>                   // shl
#include <xstd/bits/bit_set/bit_fixed_set.hpp>     // bit_fixed_set
#include <xstd/bits/bit_type_traits/bit_align.hpp> // bit_align
#include <xstd/bits/bit_type_traits/bit_least.hpp> // bit_least
#include <array>                                   // array
#include <cassert>                                 // assert
#include <cstddef>                                 // ptrdiff_t, size_t
#include <ranges>                                  // iota
#include <utility>                                 // to_underlying

namespace dctl::core {

template<class Board>
class basic_mask
{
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
        using file_table_type            = std::array<std::array<set_type, Board::width>, std::to_underlying(color::size)>;
        static constexpr auto file_table = [] -> file_table_type {
                file_table_type table;
                for (auto const n : set_type{squares}) { // iterate a copy: GCC under -fsanitize=null holds a template static member's address non-constant, as a weak symbol may be null
                        auto const f = static_cast<std::size_t>(Board::square(n).file);
                        table[std::to_underlying(color::white)][f].insert(n);
                        table[std::to_underlying(color::black)][static_cast<std::size_t>(Board::width) - 1 - f].insert(n);
                }
                return table;
        }();

        using rank_table_type            = std::array<std::array<set_type, Board::height>, std::to_underlying(color::size)>;
        static constexpr auto rank_table = [] -> rank_table_type {
                rank_table_type table;
                for (auto const n : set_type{squares}) { // iterate a copy: GCC under -fsanitize=null holds a template static member's address non-constant, as a weak symbol may be null
                        auto const r = static_cast<std::size_t>(Board::square(n).rank);
                        table[std::to_underlying(color::white)][r].insert(n);
                        table[std::to_underlying(color::black)][static_cast<std::size_t>(Board::height) - 1 - r].insert(n);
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
                                for (auto const embedded : tabula::rays<Board::embedding>[dir][sq + Board::first_embedded]) {
                                        table[dir][sq].insert(embedded - Board::first_embedded);
                                }
                        }
                }
                return table;
        }();

public:
        static constexpr auto ray(direction const d, std::size_t const sq) noexcept // Throws: Nothing.
                -> set_type const&
        {
                assert(Board::is_onboard(sq));
                return ray_table[std::to_underlying(d)][sq];
        }

        // The index step along a direction.
        [[nodiscard]] static constexpr auto stride(direction const d) noexcept
                -> std::ptrdiff_t
        {
                return Board::strides[std::to_underlying(d)];
        }

        // A set's squares moved a number of steps along a direction, or back along it where the number is negative.
        [[nodiscard]] static constexpr auto step(direction const d, set_type const& s, int const distance = 1) noexcept
                -> set_type
        {
                return xstd::shl(s, distance * stride(d));
        }

        // A step below bit 0 wraps around to a value that is_onboard turns away.
        [[nodiscard]] static constexpr auto step(direction const d, std::size_t const sq, int const distance = 1) noexcept
                -> std::size_t
        {
                return sq + static_cast<std::size_t>(distance * stride(d));
        }

        // The square of a non-empty set that a direction reaches first.
        template<direction D>
        [[nodiscard]] static constexpr auto nearest(direction_c<D>, set_type const& s) noexcept
                -> std::size_t
        {
                assert(not s.empty());
                if constexpr (stride(D) > 0) {
                        return s.front();
                } else {
                        return s.back();
                }
        }

        // The square of a non-empty set that a direction reaches last.
        template<direction D>
        [[nodiscard]] static constexpr auto farthest(direction_c<D>, set_type const& s) noexcept
                -> std::size_t
        {
                assert(not s.empty());
                if constexpr (stride(D) > 0) {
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
