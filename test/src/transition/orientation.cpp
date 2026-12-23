//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/board/direction.hpp>               // compass, reverse
#include <ludi/dctl/detail/transition/orientation.hpp> // is_up, oriented
#include <boost/test/unit_test.hpp>                    // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE, BOOST_CHECK
#include <algorithm>                                   // all_of, count_if
#include <array>                                       // array

namespace {

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(Orientation)

constexpr auto compass = std::array{
        compass::N, compass::NE, compass::E, compass::SE,
        compass::S, compass::SW, compass::W, compass::NW
};

BOOST_AUTO_TEST_CASE(UpIsTheThreeNorthernPoints)
{
        static_assert(std::ranges::count_if(compass, is_up) == 3);
        static_assert(is_up(compass::NW) and is_up(compass::N) and is_up(compass::NE));
        static_assert(std::ranges::all_of(compass, [](auto d) { return not(is_up(d) and is_up(reverse(d))); }));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(BlackFacesTheOtherWay)
{
        static_assert(oriented<false>(compass::NE) == compass::NE);
        static_assert(oriented<true>(compass::NE) == compass::SW);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
