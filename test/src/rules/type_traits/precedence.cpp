//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/rules.hpp>           // checkers, czech, frisian, international, italian, pool, russian, spanish, thai
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE_TEMPLATE
#include <tuple>                    // tuple

namespace {

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(IsTrivialPrecedence)

using VariantsTrue = std::tuple<
        checkers, pool, russian, thai>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsTrue, T, VariantsTrue)
{
        static_assert(T::is_trivial_precedence);
}

using VariantsFalse = std::tuple<
        czech, frisian, international, italian, spanish>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsFalse, T, VariantsFalse)
{
        static_assert(not T::is_trivial_precedence);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(IsQuantityPrecedence)

using VariantsFalse = std::tuple<
        checkers, czech, pool, russian, thai>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsFalse, T, VariantsFalse)
{
        static_assert(not T::is_quantity_precedence);
}

using VariantsTrue = std::tuple<
        frisian, international, italian, spanish>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsTrue, T, VariantsTrue)
{
        static_assert(T::is_quantity_precedence);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(IsContentsPrecedence)

using VariantsFalse = std::tuple<
        checkers, czech, international, pool, russian, thai>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsFalse, T, VariantsFalse)
{
        static_assert(not T::is_contents_precedence);
}

using VariantsTrue = std::tuple<
        frisian, italian, spanish>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsTrue, T, VariantsTrue)
{
        static_assert(T::is_contents_precedence);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(IsModalityPrecedence)

using VariantsFalse = std::tuple<
        checkers, international, pool, russian, spanish, thai>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsFalse, T, VariantsFalse)
{
        static_assert(not T::is_modality_precedence);
}

using VariantsTrue = std::tuple<
        czech, frisian, italian>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsTrue, T, VariantsTrue)
{
        static_assert(T::is_modality_precedence);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(IsOrderingPrecedence)

using VariantsFalse = std::tuple<
        checkers, czech, frisian, international, pool, russian, spanish, thai>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsFalse, T, VariantsFalse)
{
        static_assert(not T::is_ordering_precedence);
}

using VariantsTrue = std::tuple<
        italian>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsTrue, T, VariantsTrue)
{
        static_assert(T::is_ordering_precedence);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(PrecedenceTrivialIsConsistentWithTraits)

using VariantsTrue = std::tuple<
        checkers, czech, frisian, international, italian, pool, russian, spanish, thai>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsTrue, T, VariantsTrue)
{
        static_assert((T::is_quantity_precedence or T::is_contents_precedence or T::is_modality_precedence or T::is_ordering_precedence) == not T::is_trivial_precedence);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
