//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <core/rules/precedence.hpp>         // is_strictly_sorted
#include <dctl/core/rules/international.hpp> // international
#include <dctl/core/rules/type_traits.hpp>   // to_precedence
#include <boost/test/unit_test.hpp>          // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE_END
#include <cstddef>                           // size_t
#include <ranges>                            // transform
#include <vector>                            // vector

namespace {

using namespace dctl::core;

BOOST_AUTO_TEST_SUITE(RulesInternational)

using T = international;

BOOST_AUTO_TEST_CASE(RuleTraits)
{
        static_assert(T::is_backward_pawn_jump);
        static_assert(T::is_long_ranged_king);

        static_assert(not T::is_trivial_precedence);
        static_assert(T::is_quantity_precedence);

        struct Action
        {
                using rules_type [[maybe_unused]] = T;
                std::size_t m_num_captured_pieces;

                [[nodiscard]] constexpr auto num_captured_pieces() const noexcept
                {
                        return m_num_captured_pieces;
                }
        };

        auto const jumps = std::vector<Action>{
                {1},
                {2},
                {3},
        };

        BOOST_CHECK(is_strictly_sorted(jumps | std::views::transform(to_precedence)));
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
