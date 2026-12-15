//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_MODEL_DETAIL_TABLES_HPP
#define DCTL_CORE_MODEL_DETAIL_TABLES_HPP

#include <dctl/core/board/direction.hpp>       // direction
#include <dctl/core/board/mask.hpp>            // basic_mask
#include <dctl/core/model/detail/index_of.hpp> // index_of
#include <dctl/util/type_traits.hpp>           // set_t
#include <tabula/tuple.hpp>                    // transform_to_array
#include <array>                               // array
#include <cassert>                             // assert
#include <cstddef>                             // size_t
#include <tuple>                               // tuple_size_v
#include <type_traits>                         // decay_t

namespace dctl::core::detail {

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
        using mask_type    = basic_mask<Board>;
        using directions_t = std::decay_t<decltype(Rules::king_jump_directions)>;
        using set_type     = set_t<mask_type>;
        using table_type   = std::array<std::array<set_type, std::tuple_size_v<directions_t>>, Board::bits()>;
        table_type result{};
        for (auto const sq : set_type{mask_type::squares}) { // iterate a copy: GCC under -fsanitize=null holds a template static member's address non-constant, as a weak symbol may be null
                result[sq] = tabula::transform_to_array(directions_t{}, [=](auto dir) -> set_type {
                        auto targets = mask_type::ray(dir, sq); // a named set: MSVC's constant evaluator loses a temporary's derived type in operator&
                        targets &= has_next<Board>(dir);
                        return targets;
                });
        }
        return result;
}();

template<class Rules, class Board, class Direction, class Set>
constexpr auto king_jump(std::size_t sq, Set const& empty) noexcept
{
        static_assert(Rules::is_long_ranged_king);
        constexpr auto index = index_of<Direction>(Rules::king_jump_directions);
        return king_jump_table<Rules, Board>[sq][index] - empty;
}

} // namespace dctl::core::detail

#endif // DCTL_CORE_MODEL_DETAIL_TABLES_HPP
