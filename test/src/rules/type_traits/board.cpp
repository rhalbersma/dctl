//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/rules.hpp>           // checkers, czech, frisian, international, italian, pool, russian, spanish, thai
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE_TEMPLATE
#include <tuple>                    // tuple

namespace {

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(InitialStateGap)

using VariantsTwo = std::tuple<
        checkers, czech, frisian, international, italian, pool, russian, spanish>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsTwo, T, VariantsTwo)
{
        static_assert(T::initial_position_gap == 2);
}

using VariantsFour = std::tuple<
        thai>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsFour, T, VariantsFour)
{
        static_assert(T::initial_position_gap == 4);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
