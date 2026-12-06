//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)


#include <dctl/core/board/direction.hpp>        // direction, direction_c, directions_c
#include <dctl/core/model/detail/index_of.hpp>  // index_of
#include <boost/test/unit_test.hpp>             // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE, BOOST_CHECK

namespace {

using namespace dctl::core;

BOOST_AUTO_TEST_SUITE(IndexOf)

BOOST_AUTO_TEST_CASE(IndexOfIsThePositionInTheRulesOrder)
{
        constexpr auto diagonals = directions_c<direction::NE, direction::NW, direction::SW, direction::SE>;
        static_assert(index_of<direction_c<direction::NE>>(diagonals) == 0);
        static_assert(index_of<direction_c<direction::SE>>(diagonals) == 3);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()

}       // namespace
