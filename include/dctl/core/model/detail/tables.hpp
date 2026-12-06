//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_MODEL_DETAIL_TABLES_HPP
#define DCTL_CORE_MODEL_DETAIL_TABLES_HPP

#include <dctl/core/board/mask.hpp>            // basic_mask
#include <dctl/core/model/detail/index_of.hpp> // index_of
#include <dctl/core/model/detail/stride.hpp>   // find_first, advance, next
#include <dctl/util/type_traits.hpp>           // set_t
#include <tabula/tuple.hpp>                    // transform_to_array
#include <array>                               // array
#include <cassert>                             // assert
#include <cstddef>                             // size_t
#include <tuple>                               // tuple_size_v
#include <type_traits>                         // bool_constant

namespace dctl::core::detail {

template<class Board, class Direction, bool IsLongRanged, bool IncludesFrom, bool IncludesEdge>
struct scan
{
        using mask_type = basic_mask<Board>;
        using set_type  = set_t<mask_type>;

        constexpr auto operator()(std::size_t from, set_type const& propagator) const
                -> set_type
        {
                assert(Board::is_onboard(from));
                auto const is_within = [&](auto sq) {
                        return Board::is_onboard(sq) and propagator.contains(sq);
                };
                auto const is_valid = [&](auto sq) {
                        return is_within(sq) and (IncludesEdge or is_within(next<Board, Direction>{}(sq)));
                };
                if constexpr (not IncludesFrom) {
                        advance<Board, Direction>{}(from);
                }
                set_type targets;
                if constexpr (IsLongRanged) {
                        while (is_valid(from)) {
                                targets.insert(from);
                                advance<Board, Direction>{}(from);
                        }
                } else {
                        if (is_valid(from)) {
                                targets.insert(from);
                        }
                }
                return targets;
        }
};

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
                                return scan<Board, decltype(dir), IsLongRanged, IncludesFrom, IncludesEdge>{}(sq, mask_type::squares);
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

template<class Board, class Directions, bool IsLongRanged, bool IncludesFrom, bool IncludesEdge>
class board_scan_dir_sq
{
        using mask_type  = basic_mask<Board>;
        using set_type   = set_t<mask_type>;
        using row_type   = std::array<set_type, Board::bits()>;
        using table_type = std::array<row_type, std::tuple_size_v<Directions>>;

        static constexpr auto table = [] -> table_type {
                constexpr auto table_for = [](auto dir) -> row_type {
                        using direction_t = decltype(dir);
                        row_type result;
                        for (auto const sq : set_type{mask_type::squares}) { // iterate a copy: GCC under -fsanitize=null holds a template static member's address non-constant, as a weak symbol may be null
                                result[sq] =
                                        scan<Board, direction_t, IsLongRanged, IncludesFrom, IncludesEdge>{}(sq, mask_type::squares);
                        }
                        return result;
                };
                return tabula::transform_to_array(Directions{}, table_for);
        }();

public:
        constexpr auto operator()(std::size_t sq, std::size_t index) const noexcept
        {
                return table[index][sq];
        }
};

template<class Rules>
using king_jump_directions_t = std::decay_t<decltype(Rules::king_jump_directions)>;

template<class Rules, class Board>
using basic_king_slide = board_scan_sq_dir<Board, king_jump_directions_t<Rules>, Rules::is_long_ranged_king, false, true>;

template<class Rules, class Board>
using basic_king_jump = board_scan_sq_dir<Board, king_jump_directions_t<Rules>, Rules::is_long_ranged_king, false, false>;

template<class Rules, class Board>
using basic_blocker_and_beyond = board_scan_dir_sq<Board, king_jump_directions_t<Rules>, true, true, true>;

template<class Rules, class Direction>
inline constexpr auto jump_index = index_of<Direction>(Rules::king_jump_directions);

template<class Rules, class Board, class Direction>
constexpr auto king_slide(std::size_t sq) noexcept
{
        return basic_king_slide<Rules, Board>{}(sq, jump_index<Rules, Direction>);
}

template<class Rules, class Board, class Direction>
constexpr auto blocker_and_beyond(std::size_t sq) noexcept
{
        static_assert(Rules::is_long_ranged_king);
        return basic_blocker_and_beyond<Rules, Board>{}(sq, jump_index<Rules, Direction>);
}

template<class Rules, class Board, class Direction, class Set>
constexpr auto king_slide(std::size_t sq, Set const& empty) noexcept
        -> Set
{
        assert(Board::is_onboard(sq));
        if constexpr (Rules::is_long_ranged_king) {
                auto targets = king_slide<Rules, Board, Direction>(sq);
                if (auto const blockers = targets - empty; not blockers.empty()) {
                        targets ^= blocker_and_beyond<Rules, Board, Direction>(find_first<Board, Direction>(blockers));
                }
                return targets;
        } else {
                return king_slide<Rules, Board, Direction>(sq) & empty;
        }
}

template<class Rules, class Board, class Direction, class Set>
constexpr auto king_jump(std::size_t sq, Set const& empty) noexcept
{
        return basic_king_jump<Rules, Board>{}(sq, jump_index<Rules, Direction>)-empty;
}

} // namespace dctl::core::detail

#endif // DCTL_CORE_MODEL_DETAIL_TABLES_HPP
