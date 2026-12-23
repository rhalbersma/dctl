//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_UI_CONTENT_HPP
#define LUDI_DCTL_DETAIL_UI_CONTENT_HPP

#include <ludi/dctl/detail/state/color.hpp>      // black_c, white_c
#include <ludi/dctl/detail/state/piece.hpp>      // king_c
#include <ludi/dctl/detail/util/type_traits.hpp> // index_t, mask_t
#include <utility>                               // to_underlying

namespace ludi::dctl {

template<class Token, class Position>
constexpr auto content(Position const& p, index_t<mask_t<Position>> const n) noexcept
{
        if (p.pieces(black_c).contains(n)) {
                if (p.pieces(king_c).contains(n)) {
                        return Token::kings[std::to_underlying(black_c())];
                }
                return Token::pawns[std::to_underlying(black_c())];
        }
        if (p.pieces(white_c).contains(n)) {
                if (p.pieces(king_c).contains(n)) {
                        return Token::kings[std::to_underlying(white_c())];
                }
                return Token::pawns[std::to_underlying(white_c())];
        }
        return Token::empty;
}

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_UI_CONTENT_HPP
