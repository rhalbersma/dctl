//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/rules.hpp>           // checkers, czech, frisian, international, italian, pool, russian, spanish, thai, basic_rules, with_halt_behind_king
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE_TEMPLATE
#include <tuple>                    // tuple

namespace {

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(KingRangeCategory)

using VariantsShortRangedTag = std::tuple<
        checkers, italian>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsSameAsShortRangedTag, T, VariantsShortRangedTag)
{
        static_assert(not T::is_long_ranged_king);
}

using VariantsLongRangedTag = std::tuple<
        czech, frisian, international, pool, russian, spanish, thai>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsSameAsLongRangedTag, T, VariantsLongRangedTag)
{
        static_assert(T::is_long_ranged_king);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(IsLandBehindPieceOr)

using VariantsFalse = std::tuple<
        checkers, czech, frisian, international, italian, pool, russian, spanish>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsFalse, T, VariantsFalse)
{
        static_assert(not T::is_land_behind_piece);
}

using VariantsTrue = std::tuple<
        thai>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsTrue, T, VariantsTrue)
{
        static_assert(T::is_land_behind_piece);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(IsHaltBehindKingOr)

using Variants = std::tuple<
        checkers, czech, frisian, international, italian, pool, russian, spanish, thai>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsFalseT, T, Variants)
{
        static_assert(not T::is_halt_behind_king);
}

BOOST_AUTO_TEST_CASE_TEMPLATE(IsTrueKillerT, T, Variants)
{
        static_assert(basic_rules<with_halt_behind_king(T::spec)>::is_halt_behind_king);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
