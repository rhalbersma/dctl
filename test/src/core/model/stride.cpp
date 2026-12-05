//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <dctl/core/model/detail/stride.hpp>    // is_left_shift_v, signed_stride_v
#include <core/board/sequence.hpp>              // BoardSequence
#include <dctl/core/board/direction.hpp>        // direction, direction_c, reverse
#include <boost/test/unit_test.hpp>             // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_CHECK
#include <tabula/tuple.hpp>                     // all_of
#include <tuple>                                // tuple

using namespace dctl::core;

BOOST_AUTO_TEST_SUITE(ActionsStride)

constexpr auto compass = directions_c<
        direction::N, direction::NE, direction::E, direction::SE,
        direction::S, direction::SW, direction::W, direction::NW
>;

BOOST_AUTO_TEST_CASE_TEMPLATE(ReverseDirectionStepsBackByTheSameStride, T, BoardSequence)
{
        static_assert(tabula::all_of(compass, [](auto dir) {
                using D = decltype(dir);
                using R = direction_c<reverse(D::value)>;
                return signed_stride_v<T, R> == -signed_stride_v<T, D> && is_left_shift_v<T, R> != is_left_shift_v<T, D>;
        }));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE_TEMPLATE(OrthogonalStepIsTwoDiagonalSteps, T, BoardSequence)
{
        constexpr auto NE = signed_stride_v<T, direction_c<direction::NE>>;
        constexpr auto NW = signed_stride_v<T, direction_c<direction::NW>>;
        static_assert(signed_stride_v<T, direction_c<direction::N>> == NE + NW);
        static_assert(signed_stride_v<T, direction_c<direction::E>> == NE - NW);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()
