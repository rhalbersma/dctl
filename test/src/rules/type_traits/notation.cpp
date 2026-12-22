//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/rules.hpp>           // checkers, czech, frisian, international, italian, pool, russian, spanish, thai
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE_TEMPLATE
#include <tuple>                    // tuple

namespace {

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(PushSep)

using VariantsHyphen = std::tuple<
        checkers, czech, frisian, international, italian, pool, russian, spanish, thai>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsHyphen, T, VariantsHyphen)
{
        static_assert(T::pushsep == '-');
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(JumpSep)

using VariantsCross = std::tuple<
        checkers, frisian, international, italian, pool, spanish>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsCross, T, VariantsCross)
{
        static_assert(T::jumpsep == 'x');
}

using VariantsColon = std::tuple<
        czech, russian>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsColon, T, VariantsColon)
{
        static_assert(T::jumpsep == ':');
}

using VariantsHyphen = std::tuple<
        thai>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsHyphen, T, VariantsHyphen)
{
        static_assert(T::jumpsep == '-');
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
