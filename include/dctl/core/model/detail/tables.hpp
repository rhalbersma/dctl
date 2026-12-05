#pragma once

//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <dctl/core/board/direction.hpp>        // index_of
#include <dctl/core/board/mask.hpp>             // basic_mask
#include <dctl/core/model/detail/stride.hpp>    // find_first, advance, next
#include <dctl/core/rules/type_traits.hpp>
#include <dctl/util/type_traits.hpp>            // set_t
#include <array>                                // array
#include <cassert>                              // assert
#include <cstddef>                              // size_t
#include <tuple>                                // apply, tuple_size_v
#include <type_traits>                          // bool_constant

namespace dctl::core::detail {

template<class Board, class Direction, bool IsLongRanged, bool IncludesFrom, bool IncludesEdge>
struct scan
{
        using mask_type = basic_mask<Board>;
        using  set_type = set_t<mask_type>;

        constexpr auto operator()(int from, set_type const& propagator) const noexcept
                -> set_type
        {
                assert(Board::is_onboard(from));
                auto const is_within = [&](auto sq) {
                        return Board::is_onboard(sq) && propagator.contains(sq);
                };
                auto const is_valid = [&](auto sq) {
                        return is_within(sq) && (IncludesEdge || is_within(next<Board, Direction>{}(sq)));
                };
                if constexpr (!IncludesFrom) {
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

        inline const static auto table = [] -> table_type {
                table_type result;
                for (auto sq : mask_type::squares) {
                        result[static_cast<std::size_t>(sq)] =
                                std::apply([=](auto... dirs) {
                                        return std::array{scan<Board, decltype(dirs), IsLongRanged, IncludesFrom, IncludesEdge>{}(sq, mask_type::squares)...};
                                }, Directions{})
                        ;
                }
                return result;
        }();
public:
        constexpr auto operator()(int sq, int index) const noexcept
        {
                return table[static_cast<std::size_t>(sq)][static_cast<std::size_t>(index)];
        }
};

template<class Board, class Directions, bool IsLongRanged, bool IncludesFrom, bool IncludesEdge>
class board_scan_dir_sq
{
        using mask_type  = basic_mask<Board>;
        using set_type   = set_t<mask_type>;
        using row_type   = std::array<set_type, Board::bits()>;
        using table_type = std::array<row_type, std::tuple_size_v<Directions>>;

        inline const static auto table = [] -> table_type {
                constexpr auto table_for = [](auto dir) -> row_type {
                        using direction_t = decltype(dir);
                        row_type result;
                        for (auto sq : mask_type::squares) {
                                result[static_cast<std::size_t>(sq)] =
                                        scan<Board, direction_t, IsLongRanged, IncludesFrom, IncludesEdge>{}(sq, mask_type::squares)
                                ;
                        }
                        return result;
                };
                return std::apply([=](auto... dirs) { return std::array{table_for(dirs)...}; }, Directions{});
        }();
public:
        constexpr auto operator()(int sq, int index) const noexcept
        {
                return table[static_cast<std::size_t>(index)][static_cast<std::size_t>(sq)];
        }
};

template<class Rules>
using king_jump_directions_t = std::decay_t<decltype(king_jump_directions_v<Rules>)>;

template<class Rules, class Board>
using basic_king_slide = board_scan_sq_dir<Board, king_jump_directions_t<Rules>, is_long_ranged_king_v<Rules>, false, true>;

template<class Rules, class Board>
using basic_king_jump = board_scan_sq_dir<Board, king_jump_directions_t<Rules>, is_long_ranged_king_v<Rules>, false, false>;

template<class Rules, class Board>
using basic_blocker_and_beyond = board_scan_dir_sq<Board, king_jump_directions_t<Rules>, true, true, true>;

template<class Rules, class Direction>
inline constexpr auto jump_index = index_of<Direction>(king_jump_directions_v<Rules>);

template<class Rules, class Board, class Direction>
constexpr auto king_slide(int sq) noexcept
{
        return basic_king_slide<Rules, Board>{}(sq, jump_index<Rules, Direction>);
}

template<class Rules, class Board, class Direction>
constexpr auto blocker_and_beyond(int sq) noexcept
{
        static_assert(is_long_ranged_king_v<Rules>);
        return basic_blocker_and_beyond<Rules, Board>{}(sq, jump_index<Rules, Direction>);
}

template<class Rules, class Board, class Direction, class Set>
constexpr auto king_slide(int sq, Set const& empty) noexcept
        -> Set
{
        assert(Board::is_onboard(sq));
        if constexpr (is_long_ranged_king_v<Rules>) {
                auto targets = king_slide<Rules, Board, Direction>(sq);
                if (auto const blockers = targets - empty; !blockers.empty()) {
                        targets ^= blocker_and_beyond<Rules, Board, Direction>(find_first<Board, Direction>(blockers));
                }
                return targets;
        } else {
                return king_slide<Rules, Board, Direction>(sq) & empty;
        }
}

template<class Rules, class Board, class Direction, class Set>
constexpr auto king_jump(int sq, Set const& empty) noexcept
{
        return basic_king_jump<Rules, Board>{}(sq, jump_index<Rules, Direction>) - empty;
}

}       // namespace dctl::core::detail
