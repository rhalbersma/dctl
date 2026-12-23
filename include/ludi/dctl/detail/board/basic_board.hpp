//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_BOARD_BASIC_BOARD_HPP
#define LUDI_DCTL_DETAIL_BOARD_BASIC_BOARD_HPP

#include <ludi/dctl/detail/board/board.hpp> // board
#include <ludi/geom/board.hpp>              // contains, size
#include <ludi/geom/embedding.hpp>          // least
#include <ludi/geom/index.hpp>              // index
#include <ludi/geom/labels/numeric.hpp>     // from_numeric
#include <ludi/geom/played.hpp>             // played
#include <ludi/geom/square.hpp>             // square
#include <cstddef>                          // size_t

namespace ludi::dctl {
namespace block_adl {

// A board embedded in its narrowest orientation: ludi-geom numbers, names and indexes its squares.
template<board B>
class basic_board
{
public:
        static constexpr auto spec      = B;
        static constexpr auto embedding = ludi::geom::least(B, B.padded);

        using type        = basic_board;
        using square_type = ludi::geom::square;
        using index_type  = ludi::geom::index<embedding>;

        static constexpr auto width  = B.region.bounding_rect().width();
        static constexpr auto height = B.region.bounding_rect().height();
        static constexpr auto size   = static_cast<int>(ludi::geom::size(B));

        // Whether a1 is one of the squares played.
        static constexpr auto parity() noexcept
                -> bool
        {
                return B.played == ludi::geom::played::even;
        }

        // The places of padding beside each embedded row, whichever way it runs; an orthogonal jump needs two.
        static constexpr auto padding_width = B.padded.left + B.padded.right;

        // The number of squares, which square numbers count from 1.
        static constexpr auto squares() noexcept
                -> std::size_t
        {
                return static_cast<std::size_t>(size);
        }

        // The index of the square with a number, counting from 1.
        static constexpr auto from_numeric(std::size_t const number)
                -> index_type
        {
                return index_type(ludi::geom::from_numeric(B, number));
        }

        static constexpr auto is_valid(square_type const sq) noexcept
                -> bool
        {
                return ludi::geom::contains(B, sq);
        }
};

} // namespace block_adl

using block_adl::basic_board;

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_BOARD_BASIC_BOARD_HPP
