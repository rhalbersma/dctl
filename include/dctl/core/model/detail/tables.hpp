//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_MODEL_DETAIL_TABLES_HPP
#define DCTL_CORE_MODEL_DETAIL_TABLES_HPP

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
template<class Board, class Direction, bool IsLongRanged, bool IncludesFrom, bool IncludesEdge>
[[nodiscard]] constexpr auto scan(std::size_t from) noexcept
        -> set_t<basic_mask<Board>>
{
        using set_type = set_t<basic_mask<Board>>;
        assert(Board::is_onboard(from));
        auto targets = basic_mask<Board>::ray(Direction::value, from);
        if constexpr (not IncludesEdge) {
                if (not targets.empty()) {
                        targets.erase(basic_mask<Board>::farthest(Direction{}, targets));
                }
        }
        if constexpr (not IsLongRanged) {
                targets = targets.empty() ? set_type{} : set_type{basic_mask<Board>::nearest(Direction{}, targets)};
        }
        if constexpr (IncludesFrom) {
                targets.insert(from);
        }
        return targets;
}

template<class Board, class Directions, bool IsLongRanged, bool IncludesFrom, bool IncludesEdge>
class board_scan_sq_dir
{
        using mask_type  = basic_mask<Board>;
        using set_type   = set_t<mask_type>;
        using table_type = std::array<std::array<set_type, std::tuple_size_v<Directions>>, Board::bits()>;

        static constexpr auto table = [] -> table_type {
                table_type result;
                for (auto sq : set_type{mask_type::squares}) { // iterate a copy: GCC under -fsanitize=null holds a template static member's address non-constant, as a weak symbol may be null
                        result[sq] = tabula::transform_to_array(Directions{}, [=](auto dir) {
                                return scan<Board, decltype(dir), IsLongRanged, IncludesFrom, IncludesEdge>(sq);
                        });
                }
                return result;
        }();

public:
        constexpr auto operator()(std::size_t sq, std::size_t index) const noexcept
        {
                return table[sq][index];
        }
};

template<class Rules>
using king_jump_directions_t = std::decay_t<decltype(Rules::king_jump_directions)>;

template<class Rules, class Board>
using basic_king_jump = board_scan_sq_dir<Board, king_jump_directions_t<Rules>, Rules::is_long_ranged_king, false, false>;

template<class Rules, class Direction>
inline constexpr auto jump_index = index_of<Direction>(Rules::king_jump_directions);

template<class Rules, class Board, class Direction, class Set>
constexpr auto king_jump(std::size_t sq, Set const& empty) noexcept
{
        return basic_king_jump<Rules, Board>{}(sq, jump_index<Rules, Direction>)-empty;
}

} // namespace dctl::core::detail

#endif // DCTL_CORE_MODEL_DETAIL_TABLES_HPP
