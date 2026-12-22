//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/rules.hpp>           // checkers, czech, frisian, international, italian, pool, russian, spanish, thai
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE_TEMPLATE
#include <tuple>                    // tuple

namespace {

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(IsBackwardPawnJump)

using VariantsFalse = std::tuple<
        checkers, czech, italian, spanish, thai>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsFalse, T, VariantsFalse)
{
        static_assert(not T::is_backward_pawn_jump);
}

using VariantsTrue = std::tuple<
        frisian, international, pool, russian>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsTrue, T, VariantsTrue)
{
        static_assert(T::is_backward_pawn_jump);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(IsOrthogonalJumps)

using VariantsFalse = std::tuple<
        checkers, czech, international, italian, pool, russian, spanish, thai>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsFalse, T, VariantsFalse)
{
        static_assert(not T::is_orthogonal_jumps);
}

using VariantsTrue = std::tuple<
        frisian>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsTrue, T, VariantsTrue)
{
        static_assert(T::is_orthogonal_jumps);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(IsPawnsJumpKings)

using VariantsTrue = std::tuple<
        checkers, czech, frisian, international, pool, russian, spanish, thai>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsFalse, T, VariantsTrue)
{
        static_assert(not T::is_superior_rank_jump);
}

using VariantsFalse = std::tuple<
        italian>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsTrue, T, VariantsFalse)
{
        static_assert(T::is_superior_rank_jump);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(JumpRemovalCategory)

using VariantsStoppedJumpRemovalTag = std::tuple<
        checkers, czech, frisian, international, italian, pool, russian, spanish>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsStoppedJumpRemovalTag, T, VariantsStoppedJumpRemovalTag)
{
        static_assert(not T::is_passing_capture);
}

using VariantsPassingJumpRemovalTag = std::tuple<
        thai>;

BOOST_AUTO_TEST_CASE_TEMPLATE(IsPassingJumpRemovalTag, T, VariantsPassingJumpRemovalTag)
{
        static_assert(T::is_passing_capture);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
