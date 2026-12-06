//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <dctl/core/rules.hpp>                  // checkers, czech, frisian, international, italian, pool, russian, spanish, thai
#include <dctl/core/rules/type_traits.hpp>      // is_trivial, is_ordering, is_absolute_modality
#include <boost/test/unit_test.hpp>             // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE_TEMPLATE
#include <tuple>                                // tuple

namespace {

using namespace dctl::core;

BOOST_AUTO_TEST_SUITE(IsTrivialPrecedence)

        using VariantsTrue = std::tuple
        <
                checkers, pool, russian, thai
        >;

        BOOST_AUTO_TEST_CASE_TEMPLATE(IsTrue, T, VariantsTrue)
        {
                static_assert(is_trivial_precedence_v<T>);
        }

        using VariantsFalse = std::tuple
        <
                czech, frisian, international, italian, spanish
        >;

        BOOST_AUTO_TEST_CASE_TEMPLATE(IsFalse, T, VariantsFalse)
        {
                static_assert( not is_trivial_precedence_v<T>);
        }

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(IsQuantityPrecedence)

        using VariantsFalse = std::tuple
        <
                checkers, czech, pool, russian, thai
        >;

        BOOST_AUTO_TEST_CASE_TEMPLATE(IsFalse, T, VariantsFalse)
        {
                static_assert( not is_quantity_precedence_v<T>);
        }

        using VariantsTrue = std::tuple
        <
                frisian, international, italian, spanish
        >;

        BOOST_AUTO_TEST_CASE_TEMPLATE(IsTrue, T, VariantsTrue)
        {
                static_assert(is_quantity_precedence_v<T>);
        }

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(IsContentsPrecedence)

        using VariantsFalse = std::tuple
        <
                checkers, czech, international, pool, russian, thai
        >;

        BOOST_AUTO_TEST_CASE_TEMPLATE(IsFalse, T, VariantsFalse)
        {
                static_assert( not is_contents_precedence_v<T>);
        }

        using VariantsTrue = std::tuple
        <
                frisian, italian, spanish
        >;

        BOOST_AUTO_TEST_CASE_TEMPLATE(IsTrue, T, VariantsTrue)
        {
                static_assert(is_contents_precedence_v<T>);
        }

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(IsModalityPrecedence)

        using VariantsFalse = std::tuple
        <
                checkers, international, pool, russian, spanish, thai
        >;

        BOOST_AUTO_TEST_CASE_TEMPLATE(IsFalse, T, VariantsFalse)
        {
                static_assert( not is_modality_precedence_v<T>);
        }

        using VariantsTrue = std::tuple
        <
                czech, frisian, italian
        >;

        BOOST_AUTO_TEST_CASE_TEMPLATE(IsTrue, T, VariantsTrue)
        {
                static_assert(is_modality_precedence_v<T>);
        }

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(IsOrderingPrecedence)

        using VariantsFalse = std::tuple
        <
                checkers, czech, frisian, international, pool, russian, spanish, thai
        >;

        BOOST_AUTO_TEST_CASE_TEMPLATE(IsFalse, T, VariantsFalse)
        {
                static_assert( not is_ordering_precedence_v<T>);
        }

        using VariantsTrue = std::tuple
        <
                italian
        >;

        BOOST_AUTO_TEST_CASE_TEMPLATE(IsTrue, T, VariantsTrue)
        {
                static_assert(is_ordering_precedence_v<T>);
        }

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(PrecedenceTrivialIsConsistentWithTraits)

        using VariantsTrue = std::tuple
        <
                checkers, czech, frisian, international, italian, pool, russian, spanish, thai
        >;

        BOOST_AUTO_TEST_CASE_TEMPLATE(IsTrue, T, VariantsTrue)
        {
                static_assert((
                         is_quantity_precedence_v<T> or
                         is_contents_precedence_v<T>  or
                         is_modality_precedence_v<T> or
                         is_ordering_precedence_v<T> ) ==
                        not is_trivial_precedence_v<T>
                );
        }

BOOST_AUTO_TEST_SUITE_END()

}       // namespace
