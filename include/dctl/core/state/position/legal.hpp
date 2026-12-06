//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_STATE_POSITION_LEGAL_HPP
#define DCTL_CORE_STATE_POSITION_LEGAL_HPP

#include <dctl/core/board/mask.hpp>     // basic_mask
#include <dctl/core/state/color.hpp> // black_c, white_c
#include <xstd/bits/bit_algorithm/bit_intersects.hpp> // bit_intersects

namespace dctl::core {

template<class Board, class Set>
[[nodiscard]] constexpr auto is_off_board_pieces(Set const& occupied) noexcept
{
        return not (occupied - basic_mask<Board>::squares).empty();
}

template<class Board, class Set>
[[nodiscard]] constexpr auto is_promoted_pawns(Set const& black_pawns, Set const& white_pawns) noexcept
{
        using mask_type = basic_mask<Board>;
        return
                xstd::ranges::bit_intersects(black_pawns, mask_type::promotion(black_c)) or
                xstd::ranges::bit_intersects(white_pawns, mask_type::promotion(white_c))
        ;
}

template<class Set>
[[nodiscard]] constexpr auto is_overlapping_pieces(Set const& black_pawns, Set const& white_pawns, Set const& black_kings, Set const& white_kings) noexcept
{
        return
                xstd::ranges::bit_intersects(black_pawns | black_kings, white_pawns | white_kings) or
                xstd::ranges::bit_intersects(black_pawns | white_pawns, black_kings | white_kings)
        ;
}

template<class Set>
[[nodiscard]] constexpr auto is_overlapping_pieces(Set const& black_pawns, Set const& white_pawns) noexcept
{
        return xstd::ranges::bit_intersects(black_pawns, white_pawns);
}

template<class Board, class Set>
[[nodiscard]] constexpr auto is_legal(Set const& black_pawns, Set const& white_pawns, Set const& black_kings, Set const& white_kings) noexcept
{
        return
                not is_off_board_pieces<Board>(black_pawns | white_pawns | black_kings | white_kings) and
                not is_promoted_pawns<Board>(black_pawns, white_pawns) and
                not is_overlapping_pieces(black_pawns, white_pawns, black_kings, white_kings)
        ;
}

template<class Board, class Set>
[[nodiscard]] constexpr auto is_legal(Set const& black_pawns, Set const& white_pawns) noexcept
{
        return
                not is_off_board_pieces<Board>(black_pawns | white_pawns) and
                not is_promoted_pawns<Board>(black_pawns, white_pawns) and
                not is_overlapping_pieces(black_pawns, white_pawns)
        ;
}

}       // namespace dctl::core

#endif // DCTL_CORE_STATE_POSITION_LEGAL_HPP
