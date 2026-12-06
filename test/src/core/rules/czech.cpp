//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <core/rules/precedence.hpp>       // is_strictly_sorted
#include <dctl/core/rules/czech.hpp>       // czech
#include <dctl/core/rules/type_traits.hpp> // to_precedence
#include <dctl/core/state/piece.hpp>       // king, pawn
#include <boost/test/unit_test.hpp>        // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE_END
#include <ranges>                          // transform
#include <vector>                          // vector

namespace {

using namespace dctl::core;

BOOST_AUTO_TEST_SUITE(RulesCzech)

using T = czech;

BOOST_AUTO_TEST_CASE(RuleTraits)
{
        static_assert(not T::is_backward_pawn_jump);
        static_assert(T::is_long_ranged_king);

        static_assert(T::jumpsep == ':');

        static_assert(not T::is_trivial_precedence);
        static_assert(T::is_modality_precedence);

        struct Action
        {
                using rules_type [[maybe_unused]] = T;
                piece m_with;

                [[nodiscard]] constexpr auto is_with_king() const noexcept
                {
                        return m_with == piece::king;
                }
        };

        auto const jumps = std::vector<Action>{
                {piece::pawn},
                {piece::king},
        };

        BOOST_CHECK(is_strictly_sorted(jumps | std::views::transform(to_precedence)));
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
