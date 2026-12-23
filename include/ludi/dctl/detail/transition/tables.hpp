//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_TRANSITION_TABLES_HPP
#define LUDI_DCTL_DETAIL_TRANSITION_TABLES_HPP

#include <ludi/dctl/detail/board/direction.hpp>  // direction
#include <ludi/dctl/detail/board/mask.hpp>       // basic_mask
#include <ludi/dctl/detail/util/type_traits.hpp> // set_t
#include <array>                                 // array
#include <cassert>                               // assert
#include <cstddef>                               // size_t
#include <ranges>                                // iota

namespace ludi::dctl::detail {

// The squares a direction reaches from a square: all of them or the nearest, the square itself or not, and the last or not.
template<class Board, bool IsLongRanged, bool IncludesFrom, bool IncludesEdge>
[[nodiscard]] constexpr auto scan(direction const dir, std::size_t const from)
        -> set_t<basic_mask<Board>>
{
        using set_type = set_t<basic_mask<Board>>;
        assert(Board::is_onboard(from));
        auto targets = basic_mask<Board>::ray(dir, from);
        if constexpr (not IncludesEdge) {
                if (not targets.empty()) {
                        targets.erase(basic_mask<Board>::farthest(dir, targets));
                }
        }
        if constexpr (not IsLongRanged) {
                targets = targets.empty() ? set_type{} : set_type{basic_mask<Board>::nearest(dir, targets)};
        }
        if constexpr (IncludesFrom) {
                targets.insert(from);
        }
        return targets;
}

// The squares from which a direction steps onto another square: every square of a ray but its farthest.
template<class Board>
[[nodiscard]] constexpr auto has_next(direction const dir)
        -> set_t<basic_mask<Board>>
{
        auto const squares = set_t<basic_mask<Board>>{basic_mask<Board>::squares}; // a copy: GCC under -fsanitize=null holds a template static member's address non-constant, as a weak symbol may be null
        return squares & basic_mask<Board>::step(dir, squares, -1);
}

// The squares a long-ranged king could capture on, per square and direction: never the farthest square of a ray.
template<class Rules, class Board>
inline constexpr auto king_jump_table = [] -> auto {
        using mask_type           = basic_mask<Board>;
        using set_type            = set_t<mask_type>;
        constexpr auto directions = Rules::king_jump_directions;
        using table_type          = std::array<std::array<set_type, directions.size()>, Board::bits()>;
        table_type result{};
        for (auto const sq : set_type{mask_type::squares}) { // iterate a copy: GCC under -fsanitize=null holds a template static member's address non-constant, as a weak symbol may be null
                for (auto const n : std::views::iota(0UZ, directions.size())) {
                        auto targets = mask_type::ray(directions[n], sq); // a named set: MSVC's constant evaluator loses a temporary's derived type in operator&
                        targets &= has_next<Board>(directions[n]);
                        result[sq][n] = targets;
                }
        }
        return result;
}();

// The squares beyond a king along a constant direction that hold a piece, up to the farthest square it could capture on.
template<class Rules, class Board, class Set>
constexpr auto king_jump(auto dir, std::size_t sq, Set const& empty) noexcept
{
        static_assert(Rules::is_long_ranged_king);
        constexpr auto index = Rules::king_jump_directions.index_of(decltype(dir)::value);
        return king_jump_table<Rules, Board>[sq][index] - empty;
}

} // namespace ludi::dctl::detail

#endif // LUDI_DCTL_DETAIL_TRANSITION_TABLES_HPP
