//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <core/rules/precedence.hpp>       // is_strictly_sorted
#include <dctl/core/rules/spanish.hpp>     // spanish
#include <dctl/core/rules/type_traits.hpp> // is_backward_pawn_jump, is_long_ranged_king, is_trivial_precedence, to_precedence
#include <boost/test/unit_test.hpp>        // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE_END
#include <cstddef>                         // size_t
#include <ranges>                          // transform
#include <vector>                          // vector

namespace {

using namespace dctl::core;

BOOST_AUTO_TEST_SUITE(RulesSpanish)

using T = spanish;

BOOST_AUTO_TEST_CASE(RuleTraits)
{
        static_assert(not is_backward_pawn_jump_v<T>);
        static_assert(is_long_ranged_king_v<T>);

        static_assert(not is_trivial_precedence_v<T>);
        static_assert(is_quantity_precedence_v<T>);
        static_assert(is_contents_precedence_v<T>);

        struct Action
        {
                using rules_type [[maybe_unused]] = T;
                std::size_t m_num_captured_pieces;
                std::size_t m_num_captured_kings;

                [[nodiscard]] constexpr auto num_captured_pieces() const noexcept
                {
                        return m_num_captured_pieces;
                }

                [[nodiscard]] constexpr auto num_captured_kings() const noexcept
                {
                        return m_num_captured_kings;
                }
        };

        auto const jumps = std::vector<Action>{
                {.m_num_captured_pieces = 1, .m_num_captured_kings = 0},
                {.m_num_captured_pieces = 1, .m_num_captured_kings = 1},
                {.m_num_captured_pieces = 2, .m_num_captured_kings = 0},
                {.m_num_captured_pieces = 2, .m_num_captured_kings = 1},
                {.m_num_captured_pieces = 2, .m_num_captured_kings = 2},
        };

        BOOST_CHECK(is_strictly_sorted(jumps | std::views::transform(to_precedence)));
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
