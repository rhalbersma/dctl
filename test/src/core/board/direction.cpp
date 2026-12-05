//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <dctl/core/board/direction.hpp>        // direction, directions_c, index_of, is_up, oriented, reverse
#include <boost/test/unit_test.hpp>             // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE, BOOST_CHECK
#include <algorithm>                            // all_of, count_if
#include <array>                                // array

using namespace dctl::core;

BOOST_AUTO_TEST_SUITE(Direction)

constexpr auto compass = std::array{
        direction::N, direction::NE, direction::E, direction::SE,
        direction::S, direction::SW, direction::W, direction::NW
};

BOOST_AUTO_TEST_CASE(ReverseIsAnInvolutionWithoutFixedPoints)
{
        static_assert(std::ranges::all_of(compass, [](auto d) { return reverse(reverse(d)) == d && reverse(d) != d; }));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(UpIsTheThreeNorthernPoints)
{
        static_assert(std::ranges::count_if(compass, is_up) == 3);
        static_assert(is_up(direction::NW) && is_up(direction::N) && is_up(direction::NE));
        static_assert(std::ranges::all_of(compass, [](auto d) { return !(is_up(d) && is_up(reverse(d))); }));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(BlackFacesTheOtherWay)
{
        static_assert(oriented<false>(direction::NE) == direction::NE);
        static_assert(oriented<true>(direction::NE) == direction::SW);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(IndexOfIsThePositionInTheRulesOrder)
{
        constexpr auto diagonals = directions_c<direction::NE, direction::NW, direction::SW, direction::SE>;
        static_assert(index_of<direction_c<direction::NE>>(diagonals) == 0);
        static_assert(index_of<direction_c<direction::SE>>(diagonals) == 3);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()
