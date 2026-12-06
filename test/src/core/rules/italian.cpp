//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <core/rules/precedence.hpp>       // is_strictly_sorted
#include <dctl/core/rules/italian.hpp>     // italian
#include <dctl/core/rules/type_traits.hpp> // is_backward_pawn_jump, king_range_category, long_ranged_tag, is_trivial_precedence, is_superior_rank_jump, is_ordering, to_precedence
#include <dctl/core/state/piece.hpp>       // king, pawn
#include <boost/test/unit_test.hpp>        // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE_END
#include <cstddef>                         // size_t
#include <ranges>                          // transform
#include <vector>                          // vector

namespace {

using namespace dctl::core;

BOOST_AUTO_TEST_SUITE(RulesItalian)

using T = italian;

BOOST_AUTO_TEST_CASE(RuleTraits)
{
        static_assert(not is_backward_pawn_jump_v<T>);
        static_assert(not is_long_ranged_king_v<T>);

        static_assert(is_superior_rank_jump_v<T>);

        static_assert(not is_trivial_precedence_v<T>);
        static_assert(is_quantity_precedence_v<T>);
        static_assert(is_modality_precedence_v<T>);
        static_assert(is_contents_precedence_v<T>);
        static_assert(is_ordering_precedence_v<T>);

        struct Action
        {
                using rules_type [[maybe_unused]] = T;
                std::size_t m_num_captured_pieces;
                std::size_t m_num_captured_kings;
                piece m_with;
                std::vector<int> m_piece_order;

                [[nodiscard]] auto num_captured_pieces() const noexcept
                {
                        return m_num_captured_pieces;
                }

                [[nodiscard]] auto num_captured_kings() const noexcept
                {
                        return m_num_captured_kings;
                }

                [[nodiscard]] auto is_with_king() const noexcept
                {
                        return m_with == piece::king;
                }

                [[nodiscard]] auto piece_order() const noexcept -> auto const&
                {
                        return m_piece_order;
                }
        };

        auto const jumps = std::vector<Action>{
                {.m_num_captured_pieces = 1, .m_num_captured_kings = 0, .m_with = piece::pawn, .m_piece_order = {}},
                {.m_num_captured_pieces = 1, .m_num_captured_kings = 0, .m_with = piece::king, .m_piece_order = {}},
                {.m_num_captured_pieces = 1, .m_num_captured_kings = 1, .m_with = piece::king, .m_piece_order = {0}},
                {.m_num_captured_pieces = 2, .m_num_captured_kings = 0, .m_with = piece::pawn, .m_piece_order = {}},
                {.m_num_captured_pieces = 2, .m_num_captured_kings = 0, .m_with = piece::king, .m_piece_order = {}},
                {.m_num_captured_pieces = 2, .m_num_captured_kings = 1, .m_with = piece::king, .m_piece_order = {0}},
                {.m_num_captured_pieces = 2, .m_num_captured_kings = 1, .m_with = piece::king, .m_piece_order = {1}},
                {.m_num_captured_pieces = 2, .m_num_captured_kings = 2, .m_with = piece::king, .m_piece_order = {0, 1}},
                {.m_num_captured_pieces = 3, .m_num_captured_kings = 0, .m_with = piece::pawn, .m_piece_order = {}},
                {.m_num_captured_pieces = 3, .m_num_captured_kings = 0, .m_with = piece::king, .m_piece_order = {}},
                {.m_num_captured_pieces = 3, .m_num_captured_kings = 1, .m_with = piece::king, .m_piece_order = {0}},
                {.m_num_captured_pieces = 3, .m_num_captured_kings = 1, .m_with = piece::king, .m_piece_order = {1}},
                {.m_num_captured_pieces = 3, .m_num_captured_kings = 1, .m_with = piece::king, .m_piece_order = {2}},
                {.m_num_captured_pieces = 3, .m_num_captured_kings = 2, .m_with = piece::king, .m_piece_order = {0, 1}},
                {.m_num_captured_pieces = 3, .m_num_captured_kings = 2, .m_with = piece::king, .m_piece_order = {0, 2}},
                {.m_num_captured_pieces = 3, .m_num_captured_kings = 2, .m_with = piece::king, .m_piece_order = {1, 2}},
        };

        BOOST_CHECK(is_strictly_sorted(jumps | std::views::transform(to_precedence)));
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
