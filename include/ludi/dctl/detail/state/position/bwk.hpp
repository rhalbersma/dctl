//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_STATE_POSITION_BWK_HPP
#define LUDI_DCTL_DETAIL_STATE_POSITION_BWK_HPP

#include <ludi/dctl/detail/board/mask.hpp>           // basic_mask
#include <ludi/dctl/detail/state/color.hpp>          // color, black_c, white_c
#include <ludi/dctl/detail/state/piece.hpp>          // piece,  pawn_c,  king_c, board_, empty_, occup_
#include <ludi/dctl/detail/state/position/legal.hpp> // is_legal
#include <ludi/dctl/detail/util/type_traits.hpp>     // set_t
#include <array>                                     // array
#include <cassert>                                   // assert
#include <compare>                                   // strong_ordering
#include <utility>                                   // forward, to_underlying

namespace ludi::dctl::bwk {

template<class Board>
class position
{
public:
        using board_type = Board;
        using mask_type  = basic_mask<board_type>;
        using set_type   = set_t<mask_type>;

private:
        std::array<set_type, std::to_underlying(color::size)> m_color;
        set_type m_kings;

public:
        position()                                                      = default;
        auto operator==(position const&) const -> bool                  = default;
        auto operator<=>(position const&) const -> std::strong_ordering = default;

        [[nodiscard]] constexpr position(set_type black_pawns, set_type white_pawns, set_type black_kings, set_type white_kings) noexcept
                : m_color({black_pawns | black_kings, white_pawns | white_kings})
                , m_kings(black_kings | white_kings)
        {
                assert(is_legal<board_type>(black_pawns, white_pawns, black_kings, white_kings));
        }

        [[nodiscard]] constexpr position(set_type black_pawns, set_type white_pawns) noexcept
                : m_color({black_pawns, white_pawns})
                , m_kings()
        {
                assert(is_legal<board_type>(black_pawns, white_pawns));
        }

        // What an action changes, laid out as a position: the bits that differ between the positions before and after it.
        [[nodiscard]] constexpr auto delta(color c, auto const& a) const noexcept
                -> position
        {
                auto d = position();
                // An xor, so that a king's capture ending where it began leaves it there.
                auto const from_dest = set_type() ^ a.from() ^ a.dest();
                d.pieces(c)          = from_dest;
                if (a.is_jump()) {
                        d.pieces(not c) = a.captured_pieces();
                        d.m_kings       = m_kings & a.captured_pieces();
                }
                if (a.with() == piece::king) {
                        d.m_kings ^= from_dest;
                } else if (a.into() == piece::king) {
                        d.m_kings ^= a.dest();
                }
                return d;
        }

        // Makes the action of a delta, or takes it back.
        constexpr auto operator^=(position const& d) noexcept
                -> position&
        {
                m_color[0] ^= d.m_color[0];
                m_color[1] ^= d.m_color[1];
                m_kings ^= d.m_kings;
                return *this;
        }

        // The same as *this ^= delta(c, a), and faster.
        [[nodiscard]] constexpr auto make(color c, auto const& a) noexcept // NOLINT(bugprone-exception-escape): an action names squares on the board, which no set refuses
        {
                if (a.is_jump()) {
                        pieces(not c) ^= a.captured_pieces();
                        m_kings -= a.captured_pieces();
                }

                // An xor, so that a king's capture ending where it began leaves it there.
                auto const from_dest = set_type{a.from()} ^ a.dest();
                pieces(c) ^= from_dest;
                if (a.with() == piece::king) {
                        m_kings ^= from_dest;
                } else if (a.into() == piece::king) {
                        m_kings |= a.dest();
                }
        }

private:
        [[nodiscard]] constexpr auto pieces(color c) noexcept -> auto&
        {
                return m_color[std::to_underlying(c)];
        }

public:
        [[nodiscard]] constexpr auto pieces(color c) const noexcept
        {
                return m_color[std::to_underlying(c)];
        }

        [[nodiscard]] constexpr auto pieces(piece p) const noexcept
        {
                return p == piece::pawn ? pieces(pawn_c) : pieces(king_c);
        }

        [[nodiscard]] constexpr auto pieces(auto p) const noexcept
                requires is_integral_constant_v<decltype(p), piece>
        {
                if constexpr (p == pawn_c) {
                        return m_kings ^ pieces(occup_c);
                }
                if constexpr (p == king_c) {
                        return m_kings;
                }
        }

        [[nodiscard]] constexpr auto pieces(color c, piece p) const noexcept
        {
                return p == piece::pawn ? pieces(c, pawn_c) : pieces(c, king_c);
        }

        [[nodiscard]] constexpr auto pieces(color c, auto p) const noexcept
                requires is_integral_constant_v<decltype(p), piece>
        {
                if constexpr (p == pawn_c) {
                        return pieces(c) - m_kings;
                }
                if constexpr (p == king_c) {
                        return pieces(c) & m_kings;
                }
        }

        [[nodiscard]] constexpr auto pieces(board_) const noexcept
        {
                return mask_type::squares;
        }

        [[nodiscard]] constexpr auto pieces(empty_) const noexcept
        {
                return pieces(board_c) ^ pieces(occup_c);
        }

        [[nodiscard]] constexpr auto pieces(occup_) const noexcept
        {
                return pieces(black_c) | pieces(white_c);
        }

        [[nodiscard]] constexpr auto num_pieces(auto&&... args) const noexcept
                requires (sizeof...(args) <= 2)
        {
                return pieces(std::forward<decltype(args)>(args)...).size();
        }
};

} // namespace ludi::dctl::bwk

#endif // LUDI_DCTL_DETAIL_STATE_POSITION_BWK_HPP
