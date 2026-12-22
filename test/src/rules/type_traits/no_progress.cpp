//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/rules.hpp>           // checkers, czech, frisian, international, italian, pool, russian, spanish, thai
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE_TEMPLATE
#include <tuple>                    // tuple

namespace {

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(MaxSameKingMove)

using VariantsZero = std::tuple<
        checkers, czech, international, italian, pool, russian, spanish, thai>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsZero, T, VariantsZero)
{
        static_assert(T::max_same_king_move == 0);
}

using VariantsThree = std::tuple<
        frisian>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsThree, T, VariantsThree)
{
        static_assert(T::max_same_king_move == 3);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
