//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <core/board/sequence.hpp>           // BoardSequence
#include <dctl/core/board/direction.hpp>     // direction, directions_c
#include <dctl/core/board/mask.hpp>          // basic_mask
#include <dctl/core/model/detail/tables.hpp> // scan
#include <dctl/util/type_traits.hpp>         // set_t
#include <boost/test/unit_test.hpp>          // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE_TEMPLATE
#include <tabula/tuple.hpp>                  // for_each
#include <algorithm>                         // all_of
#include <cstddef>                           // size_t
#include <utility>                           // to_underlying

namespace {

using namespace dctl::core;

BOOST_AUTO_TEST_SUITE(TestRay)

inline constexpr auto all_directions = directions_c<direction::N, direction::NE, direction::E, direction::SE, direction::S, direction::SW, direction::W, direction::NW>;

// A shift wraps an orthogonal step around a row unless the embedding pads it by two columns or more.
template<class Board, class Direction>
inline constexpr auto is_shiftable = std::to_underlying(Direction::value) % 2 == 1 or Board::padding_width >= 2;

// The scan by repeated shifts that the ray tables replace.
template<class Board, class Direction, bool IsLongRanged, bool IncludesFrom, bool IncludesEdge>
auto shift_scan(std::size_t from)
{
        using mask_type      = basic_mask<Board>;
        auto const is_within = [](auto sq) {
                return Board::is_onboard(sq) and mask_type::squares.contains(sq);
        };
        auto const is_valid = [&](auto sq) {
                return is_within(sq) and (IncludesEdge or is_within(mask_type::step(Direction::value, sq)));
        };
        if constexpr (not IncludesFrom) {
                from = mask_type::step(Direction::value, from);
        }
        set_t<mask_type> targets;
        if constexpr (IsLongRanged) {
                while (is_valid(from)) {
                        targets.insert(from);
                        from = mask_type::step(Direction::value, from);
                }
        } else if (is_valid(from)) {
                targets.insert(from);
        }
        return targets;
}

template<class Board, bool IsLongRanged, bool IncludesFrom, bool IncludesEdge>
auto is_shift_scan()
{
        using mask_type = basic_mask<Board>;
        auto result     = true;
        tabula::for_each(all_directions, [&](auto dir) {
                using direction_t = decltype(dir);
                if constexpr (is_shiftable<Board, direction_t>) {
                        auto const squares = set_t<mask_type>{mask_type::squares};
                        result &= std::ranges::all_of(squares, [dir](auto sq) {
                                return detail::scan<Board, IsLongRanged, IncludesFrom, IncludesEdge>(dir, sq) == shift_scan<Board, direction_t, IsLongRanged, IncludesFrom, IncludesEdge>(sq);
                        });
                }
        });
        return result;
}

BOOST_AUTO_TEST_CASE_TEMPLATE(RayScanIsShiftScan, T, BoardSequence)
{
        BOOST_CHECK((is_shift_scan<T, true, false, true>()));
        BOOST_CHECK((is_shift_scan<T, true, false, false>()));
        BOOST_CHECK((is_shift_scan<T, true, true, true>()));
        BOOST_CHECK((is_shift_scan<T, false, false, true>()));
        BOOST_CHECK((is_shift_scan<T, false, false, false>()));
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
