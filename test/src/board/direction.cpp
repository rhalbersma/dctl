//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/board/direction.hpp> // compass, compass_set, reverse
#include <ludi/geom/compass_set.hpp>     // transform
#include <boost/test/unit_test.hpp>      // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE, BOOST_CHECK
#include <algorithm>                     // all_of
#include <array>                         // array

namespace {

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(Direction)

constexpr auto points = std::array{compass::N, compass::NE, compass::E, compass::SE, compass::S, compass::SW, compass::W, compass::NW};

BOOST_AUTO_TEST_CASE(ReverseIsAnInvolutionWithoutFixedPoints)
{
        static_assert(std::ranges::all_of(points, [](compass d) -> bool { return reverse(reverse(d)) == d and reverse(d) != d; }));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ReversedPawnDirectionsFaceTheOtherSide)
{
        static_assert(transform(compass_set{compass::NE, compass::NW}, reverse) == compass_set{compass::SW, compass::SE});
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
