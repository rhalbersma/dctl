//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_UI_DIAGRAM_HPP
#define LUDI_DCTL_DETAIL_UI_DIAGRAM_HPP

#include <ludi/dctl/detail/state/color.hpp> // color
#include <ludi/dctl/detail/state/piece.hpp> // king_c, pawn_c
#include <ludi/geom/bit_board/overlay.hpp>  // layer
#include <utility>                          // to_underlying

namespace ludi::dctl {

// The pieces of a position or a state as one overlay, whatever sets the position holds: each side's pawns and kings are
// disjoint, and show as the token set's symbols.
template<class Token>
[[nodiscard]] auto diagram(auto const& position)
{
        auto const side = [&](color c) -> auto {
                auto const i = std::to_underlying(c);
                return ludi::geom::layer(position.pieces(c, pawn_c), Token::pawns[i]) |
                       ludi::geom::layer(position.pieces(c, king_c), Token::kings[i]);
        };
        return side(color::black) | side(color::white);
}

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_UI_DIAGRAM_HPP
