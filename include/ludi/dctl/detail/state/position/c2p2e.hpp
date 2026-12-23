//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_STATE_POSITION_C2P2E_HPP
#define LUDI_DCTL_DETAIL_STATE_POSITION_C2P2E_HPP

#include <ludi/dctl/detail/board/mask.hpp>           // basic_mask
#include <ludi/dctl/detail/state/color.hpp>          // color, black_c, white_c
#include <ludi/dctl/detail/state/piece.hpp>          // piece,  pawn_c,  king_c, board_, empty_, occup_
#include <ludi/dctl/detail/state/position/legal.hpp> // is_legal
#include <ludi/dctl/detail/util/type_traits.hpp>     // set_t
#include <array>                                     // array
#include <cassert>                                   // assert
#include <compare>                                   // strong_ordering
#include <utility>                                   // forward, to_underlying

namespace ludi::dctl::c2p2e {

template<class Board>
class position
{
public:
        using board_type = Board;
        using mask_type  = basic_mask<board_type>;
        using set_type   = set_t<mask_type>;

private:
        std::array<set_type, std::to_underlying(color::size)> m_color;
        std::array<set_type, std::to_underlying(piece::size)> m_piece;
        set_type m_empty;

public:
        position()                                                      = default;
        auto operator==(position const&) const -> bool                  = default;
        auto operator<=>(position const&) const -> std::strong_ordering = default;

        [[nodiscard]] constexpr position(set_type black_pawns, set_type white_pawns, set_type black_kings, set_type white_kings) noexcept
                : m_color({black_pawns | black_kings, white_pawns | white_kings})
                , m_piece({black_pawns | white_pawns, black_kings | white_kings})
                , m_empty(mask_type::squares ^ (m_color[0] | m_color[1]))
        {
                assert(is_legal<board_type>(black_pawns, white_pawns, black_kings, white_kings));
        }

        [[nodiscard]] constexpr position(set_type black_pawns, set_type white_pawns) noexcept
                : m_color({black_pawns, white_pawns})
                , m_piece({black_pawns | white_pawns, {}})
                , m_empty(mask_type::squares ^ (m_color[0] | m_color[1]))
        {
                assert(is_legal<board_type>(black_pawns, white_pawns));
        }

        [[nodiscard]] constexpr auto make(color c, auto const& a) noexcept
        {
                if (a.is_jump()) {
                        pieces(not c) ^= a.captured_pieces();
                        pieces(pawn_c) -= a.captured_pieces();
                        pieces(king_c) -= a.captured_pieces();
                }

                // An xor, so that a king's capture ending where it began leaves it there.
                auto const from_dest = set_type{a.from()} ^ a.dest();
                pieces(c) ^= from_dest;
                pieces(a.with()) ^= a.from();
                pieces(a.into()) ^= a.dest();

                m_empty = mask_type::squares ^ (pieces(black_c) | pieces(white_c));
        }

private:
        [[nodiscard]] constexpr auto pieces(color c) noexcept -> auto&
        {
                return m_color[std::to_underlying(c)];
        }

        [[nodiscard]] constexpr auto pieces(piece p) noexcept -> auto&
        {
                return m_piece[std::to_underlying(p)];
        }

public:
        [[nodiscard]] constexpr auto pieces(color c) const noexcept
        {
                return m_color[std::to_underlying(c)];
        }

        [[nodiscard]] constexpr auto pieces(piece p) const noexcept
        {
                return m_piece[std::to_underlying(p)];
        }

        [[nodiscard]] constexpr auto pieces(color c, piece p) const noexcept
        {
                return pieces(c) & pieces(p);
        }

        [[nodiscard]] constexpr auto pieces(board_) const noexcept
        {
                return mask_type::squares;
        }

        [[nodiscard]] constexpr auto pieces(empty_) const noexcept
        {
                return m_empty;
        }

        [[nodiscard]] constexpr auto pieces(occup_) const noexcept
        {
                return pieces(board_c) ^ pieces(empty_c);
        }

        [[nodiscard]] constexpr auto num_pieces(auto&&... args) const noexcept
                requires (sizeof...(args) <= 2)
        {
                return pieces(std::forward<decltype(args)>(args)...).size();
        }
};

} // namespace ludi::dctl::c2p2e

#endif // LUDI_DCTL_DETAIL_STATE_POSITION_C2P2E_HPP
