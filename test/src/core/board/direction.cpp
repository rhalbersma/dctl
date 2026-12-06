//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <dctl/core/board/direction.hpp>        // direction, reverse
#include <boost/test/unit_test.hpp>             // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE, BOOST_CHECK
#include <algorithm>                            // all_of
#include <array>                                // array

namespace {

using namespace dctl::core;

BOOST_AUTO_TEST_SUITE(Direction)

constexpr auto compass = std::array{
        direction::N, direction::NE, direction::E, direction::SE,
        direction::S, direction::SW, direction::W, direction::NW
};

BOOST_AUTO_TEST_CASE(ReverseIsAnInvolutionWithoutFixedPoints)
{
        static_assert(std::ranges::all_of(compass, [](auto d) { return reverse(reverse(d)) == d and reverse(d) != d; }));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()

}       // namespace
