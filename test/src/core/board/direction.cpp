//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <dctl/core/board/direction.hpp> // direction, direction_set, remove_if, reverse, transform
#include <boost/test/unit_test.hpp>      // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE, BOOST_CHECK
#include <algorithm>                     // all_of
#include <array>                         // array

namespace {

using namespace dctl::core;

BOOST_AUTO_TEST_SUITE(Direction)

constexpr auto compass = std::array{
        direction::N, direction::NE, direction::E, direction::SE,
        direction::S, direction::SW, direction::W, direction::NW
};

BOOST_AUTO_TEST_CASE(ReverseIsAnInvolutionWithoutFixedPoints)
{
        static_assert(std::ranges::all_of(compass, [](auto d) -> bool { return reverse(reverse(d)) == d and reverse(d) != d; }));
        BOOST_CHECK(true);
}

constexpr auto diagonals = direction_set{direction::NE, direction::NW, direction::SW, direction::SE};

BOOST_AUTO_TEST_CASE(IndexOfIsThePositionInTheRulesOrder)
{
        static_assert(diagonals.index_of(direction::NE) == 0);
        static_assert(diagonals.index_of(direction::SE) == 3);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(RemoveIfKeepsTheOrderOfWhatRemains)
{
        constexpr auto turns = remove_if(diagonals, [](direction d) -> bool { return d == reverse(direction::NE); });
        static_assert(turns == direction_set{direction::NE, direction::NW, direction::SE});
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(TransformByReverseFacesTheOtherSide)
{
        static_assert(transform(direction_set{direction::NE, direction::NW}, reverse) == direction_set{direction::SW, direction::SE});
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
