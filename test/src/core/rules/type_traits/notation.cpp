//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <dctl/core/rules.hpp>                  // checkers, czech, frisian, international, italian, pool, russian, spanish, thai
#include <dctl/core/rules/type_traits.hpp>      // pushsep, jumpsep
#include <boost/test/unit_test.hpp>             // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE_TEMPLATE
#include <tuple>                                // tuple

namespace {

using namespace dctl::core;

BOOST_AUTO_TEST_SUITE(PushSep)

        using VariantsHyphen = std::tuple
        <
                checkers, czech, frisian, international, italian, pool, russian, spanish, thai
        >;

        BOOST_AUTO_TEST_CASE_TEMPLATE(IsHyphen, T, VariantsHyphen)
        {
                static_assert(pushsep_v<T> == '-');
        }

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(JumpSep)

        using VariantsCross = std::tuple
        <
                checkers, frisian, international, italian, pool, spanish
        >;

        BOOST_AUTO_TEST_CASE_TEMPLATE(IsCross, T, VariantsCross)
        {
                static_assert(jumpsep_v<T> == 'x');
        }

        using VariantsColon = std::tuple
        <
                czech, russian
        >;

        BOOST_AUTO_TEST_CASE_TEMPLATE(IsColon, T, VariantsColon)
        {
                static_assert(jumpsep_v<T> == ':');
        }

        using VariantsHyphen = std::tuple
        <
                thai
        >;

        BOOST_AUTO_TEST_CASE_TEMPLATE(IsHyphen, T, VariantsHyphen)
        {
                static_assert(jumpsep_v<T> == '-');
        }

BOOST_AUTO_TEST_SUITE_END()

}       // namespace
