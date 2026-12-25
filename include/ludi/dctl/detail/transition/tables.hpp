//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_TRANSITION_TABLES_HPP
#define LUDI_DCTL_DETAIL_TRANSITION_TABLES_HPP

#include <ludi/dctl/detail/board/mask.hpp>       // basic_mask
#include <ludi/dctl/detail/util/type_traits.hpp> // set_t, square_t
#include <ludi/geom/bit_board.hpp>               // edge, ray
#include <ludi/geom/fold.hpp>                    // for_each
#include <array>                                 // array
#include <cstddef>                               // size_t

namespace ludi::dctl::detail {

// The squares a long-ranged king could capture on, per square and compass: a ray less the square that ends it.
template<class Rules, class Board>
inline constexpr auto king_jump_table = [] -> auto {
        using mask_type  = basic_mask<Board>;
        using set_type   = set_t<mask_type>;
        using table_type = std::array<std::array<set_type, Rules::king_jump_directions.size()>, Board::embedding.size()>;
        table_type result{};
        for (square_t<mask_type> const sq : set_type{mask_type::squares}) { // iterate a copy: GCC under -fsanitize=null holds a template static member's address non-constant, as a weak symbol may be null
                // A copy of the ray: MSVC 19.44 cannot cast an element of a nested array to its derived class (C2131).
                // Spelled out: MSVC cannot name a constexpr local of this lambda in the one below (C2326).
                ludi::geom::for_each<Rules::king_jump_directions>([&](auto dir) -> void {
                        result[static_cast<std::size_t>(sq)][Rules::king_jump_directions.index_of(dir())] = set_type(ludi::geom::ray<dir()>(sq)) - ludi::geom::edge<Board::embedding, dir()>();
                });
        }
        return result;
}();

// The squares beyond a king along a constant compass that hold a piece, up to the farthest square it could capture on.
template<class Rules, class Board>
constexpr auto king_jump(auto dir, auto sq, set_t<basic_mask<Board>> const& empty) noexcept
{
        static_assert(Rules::is_long_ranged_king);
        constexpr auto index = Rules::king_jump_directions.index_of(dir());
        return king_jump_table<Rules, Board>[static_cast<std::size_t>(square_t<basic_mask<Board>>(sq))][index] - empty;
}

} // namespace ludi::dctl::detail

#endif // LUDI_DCTL_DETAIL_TRANSITION_TABLES_HPP
