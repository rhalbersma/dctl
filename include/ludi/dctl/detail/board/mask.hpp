//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_BOARD_MASK_HPP
#define LUDI_DCTL_DETAIL_BOARD_MASK_HPP

#include <ludi/dctl/detail/state/color.hpp> // color
#include <ludi/geom/bit_board.hpp>          // bit_board, file, rank, squares
#include <ludi/geom/square.hpp>             // square
#include <algorithm>                        // min
#include <cassert>                          // assert

namespace ludi::dctl {

// The sets of squares a draughts game asks of its board beyond ludi-geom's geometry: ranks and files counted from the
// side to move, the promotion rank and the starting rows.
template<class Board>
class basic_mask
{
        static constexpr auto E = Board::embedding;

public:
        using set_type    = ludi::geom::bit_board<E>;
        using square_type = ludi::geom::square<E>;

        static constexpr auto squares = ludi::geom::squares<E>();

        // The longest diagonal, that goes from corner to corner of a board as wide as it is high.
        static constexpr auto main_diagonal = [] -> set_type {
                auto const is_from_left = not(ludi::geom::file<E>(0) & ludi::geom::rank<E>(0)).empty();
                auto diagonal           = set_type{};
                for (auto i = 0; i < std::min(Board::width, Board::height); ++i) {
                        diagonal |= ludi::geom::file<E>(is_from_left ? i : Board::width - 1 - i) & ludi::geom::rank<E>(i);
                }
                return diagonal;
        }();

        // A file counted from the side's left: black's files run from white's right.
        static constexpr auto file(color const c, int const f) noexcept
                -> set_type
        {
                assert(0 <= f and f < Board::width);
                return ludi::geom::file<E>(c == color::white ? f : Board::width - 1 - f);
        }

        // A rank counted from the side's back rank: black's ranks run down from white's far side.
        static constexpr auto rank(color const c, int const r) noexcept
                -> set_type
        {
                assert(0 <= r and r < Board::height);
                return ludi::geom::rank<E>(c == color::white ? r : Board::height - 1 - r);
        }

        static constexpr auto promotion(color const c) noexcept
                -> set_type
        {
                return rank(c, Board::height - 1);
        }

        // The rows a side sets up on, with separation empty rows between the two sides.
        static constexpr auto initial(color const c, int const separation) noexcept
                -> set_type
        {
                assert((Board::height - separation) % 2 == 0);
                assert(Board::height % 2 <= separation and separation <= Board::height);
                auto rows = set_type{};
                for (auto r = 0; r < (Board::height - separation) / 2; ++r) {
                        rows |= rank(c, r);
                }
                return rows;
        }
};

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_BOARD_MASK_HPP
