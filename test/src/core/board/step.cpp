//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <core/board/sequence.hpp>       // BoardSequence
#include <dctl/core/board/direction.hpp> // direction, direction_c, directions_c, reverse
#include <dctl/core/board/mask.hpp>      // basic_mask
#include <dctl/util/type_traits.hpp>     // set_t
#include <boost/test/unit_test.hpp>      // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_CHECK
#include <tabula/tuple.hpp>              // all_of
#include <algorithm>                     // all_of

namespace {

using namespace dctl::core;

BOOST_AUTO_TEST_SUITE(Step)

constexpr auto compass = directions_c<direction::N, direction::NE, direction::E, direction::SE, direction::S, direction::SW, direction::W, direction::NW>;

BOOST_AUTO_TEST_CASE_TEMPLATE(AStepInTheReverseDirectionStepsBack, T, BoardSequence)
{
        using mask_type = basic_mask<T>;
        static_assert(tabula::all_of(compass, [](auto dir) {
                using R = direction_c<reverse(decltype(dir)::value)>;
                return std::ranges::all_of(set_t<mask_type>{mask_type::squares}, [=](auto sq) {
                        return mask_type::step(R{}, mask_type::step(dir, sq)) == sq and mask_type::step(dir, sq, -1) == mask_type::step(R{}, sq);
                });
        }));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE_TEMPLATE(AnOrthogonalStepIsTwoDiagonalSteps, T, BoardSequence)
{
        using mask_type   = basic_mask<T>;
        constexpr auto N  = direction_c<direction::N>{};
        constexpr auto NE = direction_c<direction::NE>{};
        constexpr auto E  = direction_c<direction::E>{};
        constexpr auto NW = direction_c<direction::NW>{};
        static_assert(std::ranges::all_of(set_t<mask_type>{mask_type::squares}, [=](auto sq) {
                return mask_type::step(N, sq) == mask_type::step(NW, mask_type::step(NE, sq)) and mask_type::step(E, sq) == mask_type::step(NW, mask_type::step(NE, sq), -1);
        }));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
