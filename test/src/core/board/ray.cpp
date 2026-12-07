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

namespace {

using namespace dctl::core;

BOOST_AUTO_TEST_SUITE(TestRay)

inline constexpr auto all_directions = directions_c<direction::N, direction::NE, direction::E, direction::SE, direction::S, direction::SW, direction::W, direction::NW>;

// A shift wraps an orthogonal step around a row unless the embedding pads it by two columns or more.
template<class Board, class Direction>
inline constexpr auto is_shiftable = static_cast<int>(Direction::value) % 2 == 1 or Board::padded_width - Board::embedding::grid.width >= 2;

// The scan by repeated shifts that the ray tables replace.
template<class Board, class Direction, bool IsLongRanged, bool IncludesFrom, bool IncludesEdge>
auto shift_scan(std::size_t from)
{
        using mask_type      = basic_mask<Board>;
        auto const is_within = [](auto sq) {
                return Board::is_onboard(sq) and mask_type::squares.contains(sq);
        };
        auto const is_valid = [&](auto sq) {
                return is_within(sq) and (IncludesEdge or is_within(mask_type::step(Direction{}, sq)));
        };
        if constexpr (not IncludesFrom) {
                from = mask_type::step(Direction{}, from);
        }
        set_t<mask_type> targets;
        if constexpr (IsLongRanged) {
                while (is_valid(from)) {
                        targets.insert(from);
                        from = mask_type::step(Direction{}, from);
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
                        result &= std::ranges::all_of(squares, [](auto sq) {
                                return detail::scan<Board, direction_t, IsLongRanged, IncludesFrom, IncludesEdge>(sq) == shift_scan<Board, direction_t, IsLongRanged, IncludesFrom, IncludesEdge>(sq);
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

// A fill through empty squares stops short of the first occupied square on the ray, and runs to its end without one.
template<class Board>
auto fills_up_to_the_blocker()
{
        using mask_type    = basic_mask<Board>;
        using set_type     = set_t<mask_type>;
        auto const squares = set_type{mask_type::squares};
        auto result        = true;
        tabula::for_each(all_directions, [&](auto dir) {
                if constexpr (is_shiftable<Board, decltype(dir)>) {
                        for (auto const sq : squares) {
                                auto const ray  = mask_type::ray(dir.value, sq);
                                auto const from = set_type{sq};
                                result &= (mask_type::fill(dir, from, squares - from) - from) == ray;
                                for (auto const blocker : ray) {
                                        auto const beyond = mask_type::ray(dir.value, blocker) | set_type{blocker};
                                        result &= (mask_type::fill(dir, from, squares - from - set_type{blocker}) - from) == ray - beyond;
                                }
                        }
                }
        });
        return result;
}

BOOST_AUTO_TEST_CASE_TEMPLATE(FillStopsShortOfTheFirstBlocker, T, BoardSequence)
{
        BOOST_CHECK(fills_up_to_the_blocker<T>());
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
