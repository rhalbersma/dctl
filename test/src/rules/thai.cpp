//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/rules/thai.hpp>      // thai
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE_END

namespace {

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(RulesThai)

using T = thai;

BOOST_AUTO_TEST_CASE(RuleTraits)
{
        static_assert(not T::is_backward_pawn_jump);
        static_assert(T::is_long_ranged_king);

        static_assert(T::initial_position_gap == 4);
        static_assert(T::is_land_behind_piece);
        static_assert(T::is_passing_capture);
        static_assert(T::jumpsep == '-');

        static_assert(T::is_trivial_precedence);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
