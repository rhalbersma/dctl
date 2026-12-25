//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_STATE_MOST_RECENTLY_PUSHED_KING_HPP
#define LUDI_DCTL_DETAIL_STATE_MOST_RECENTLY_PUSHED_KING_HPP

#include <ludi/dctl/detail/board/mask.hpp>       // basic_mask
#include <ludi/dctl/detail/state/color.hpp>      // color
#include <ludi/dctl/detail/state/piece.hpp>      // pawn_c
#include <ludi/dctl/detail/util/type_traits.hpp> // set_t, square_t
#include <array>                                 // array
#include <cassert>                               // assert
#include <compare>                               // strong_ordering
#include <cstddef>                               // size_t
#include <cstdint>                               // uint8_t
#include <utility>                               // to_underlying

namespace ludi::dctl {

// How often in a row either side has moved the same king without capturing. A side with a pawn may do so three times in
// Frisian draughts, until it captures or moves another piece (Art. 17). A side without a pawn is not counted.
// https://www.frisiandraughts.com/spagina/104/7/rules-of-the-game.html
template<class Rules, class Board>
class most_recently_pushed_king
{
        using mask_type   = basic_mask<Board>;
        using square_type = square_t<mask_type>;
        using set_type    = set_t<mask_type>;

        // A side that is not counted has a count of zero and the first square, so that equal histories compare equal. Numbers
        // rather than squares, whose xor need not be a square.
        std::array<std::uint8_t, 2> m_index{};
        std::array<std::uint8_t, 2> m_count{};

        constexpr auto reset(color c) noexcept
        {
                m_index[std::to_underlying(c)] = 0;
                m_count[std::to_underlying(c)] = 0;
        }

public:
        auto operator==(most_recently_pushed_king const&) const -> bool                  = default;
        auto operator<=>(most_recently_pushed_king const&) const -> std::strong_ordering = default;

        [[nodiscard]] constexpr auto square(color c) const noexcept
                -> square_type
        {
                return square_type(m_index[std::to_underlying(c)]);
        }

        [[nodiscard]] constexpr auto count(color c) const noexcept
                -> int
        {
                return m_count[std::to_underlying(c)];
        }

        // The king a side may not move again without capturing, if there is one.
        [[nodiscard]] constexpr auto restricted(color c) const noexcept
                -> set_type
        {
                return count(c) == Rules::max_same_king_move ? set_type() | square(c) : set_type();
        }

        constexpr auto set(color c, square_type sq, int n) noexcept
        {
                assert(0 < n and n <= Rules::max_same_king_move);
                m_index[std::to_underlying(c)] = static_cast<std::uint8_t>(static_cast<std::size_t>(sq));
                assert(square(c) == sq);
                m_count[std::to_underlying(c)] = static_cast<std::uint8_t>(n);
        }

        // Makes the change that a delta holds, or takes it back.
        constexpr auto operator^=(most_recently_pushed_king const& d) noexcept
                -> most_recently_pushed_king&
        {
                for (auto const c : {color::black, color::white}) {
                        auto const i = std::to_underlying(c);
                        m_index[i]   = static_cast<std::uint8_t>(m_index[i] ^ d.m_index[i]);
                        m_count[i]   = static_cast<std::uint8_t>(m_count[i] ^ d.m_count[i]);
                }
                return *this;
        }

        // Follows an action by a side, given the position it leads to.
        constexpr auto make(color c, auto const& a, auto const& position) noexcept
        {
                if (a.is_with_king() and not a.is_jump() and not position.pieces(c, pawn_c).empty()) {
                        set(c, a.dest(), count(c) != 0 and square(c) == a.from() ? count(c) + 1 : 1);
                } else {
                        reset(c);
                }
                if (a.is_jump() and count(not c) != 0 and (position.pieces(not c, pawn_c).empty() or a.captured_pieces()[square(not c)])) {
                        reset(not c);
                }
        }
};

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_STATE_MOST_RECENTLY_PUSHED_KING_HPP
