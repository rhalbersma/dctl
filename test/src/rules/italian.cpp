//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <rules/precedence.hpp>                  // is_strictly_sorted
#include <ludi/dctl/rules/italian.hpp>           // italian
#include <ludi/dctl/rules/type_traits.hpp>       // to_precedence
#include <ludi/dctl/state/piece.hpp>             // king, pawn
#include <xstd/bits/bit_set/bit_fixed_set.hpp>   // basic_bit_fixed_set
#include <xstd/bits/bit_set/bit_key_mapping.hpp> // bit_key_mapping
#include <boost/test/unit_test.hpp>              // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE_END
#include <cstddef>                               // size_t
#include <functional>                            // greater
#include <initializer_list>                      // initializer_list
#include <ranges>                                // transform
#include <vector>                                // vector

namespace {

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(RulesItalian)

using T = italian;

BOOST_AUTO_TEST_CASE(RuleTraits)
{
        static_assert(not T::is_backward_pawn_jump);
        static_assert(not T::is_long_ranged_king);

        static_assert(T::is_superior_rank_jump);

        static_assert(not T::is_trivial_precedence);
        static_assert(T::is_quantity_precedence);
        static_assert(T::is_modality_precedence);
        static_assert(T::is_contents_precedence);
        static_assert(T::is_ordering_precedence);

        // As basic_action keeps it: max_size - 1 - n when the n-th captured piece is a king, ordered by std::greater.
        static constexpr auto max_size = std::size_t{64};
        using piece_order_type         = xstd::basic_bit_fixed_set<std::size_t, std::size_t, max_size, xstd::bit_key_mapping<std::size_t>, std::greater<>>;
        auto const kings               = [](std::initializer_list<std::size_t> positions) -> piece_order_type {
                auto result = piece_order_type{};
                for (auto const n : positions) {
                        result.insert(max_size - 1 - n);
                }
                return result;
        };

        struct Action
        {
                using rules_type [[maybe_unused]] = T;
                std::size_t m_num_captured_pieces;
                std::size_t m_num_captured_kings;
                piece m_with;
                piece_order_type m_piece_order;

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
                {.m_num_captured_pieces = 1, .m_num_captured_kings = 0, .m_with = piece::pawn, .m_piece_order = kings({})},
                {.m_num_captured_pieces = 1, .m_num_captured_kings = 0, .m_with = piece::king, .m_piece_order = kings({})},
                {.m_num_captured_pieces = 1, .m_num_captured_kings = 1, .m_with = piece::king, .m_piece_order = kings({0})},
                {.m_num_captured_pieces = 2, .m_num_captured_kings = 0, .m_with = piece::pawn, .m_piece_order = kings({})},
                {.m_num_captured_pieces = 2, .m_num_captured_kings = 0, .m_with = piece::king, .m_piece_order = kings({})},
                {.m_num_captured_pieces = 2, .m_num_captured_kings = 1, .m_with = piece::king, .m_piece_order = kings({1})},
                {.m_num_captured_pieces = 2, .m_num_captured_kings = 1, .m_with = piece::king, .m_piece_order = kings({0})},
                {.m_num_captured_pieces = 2, .m_num_captured_kings = 2, .m_with = piece::king, .m_piece_order = kings({0, 1})},
                {.m_num_captured_pieces = 3, .m_num_captured_kings = 0, .m_with = piece::pawn, .m_piece_order = kings({})},
                {.m_num_captured_pieces = 3, .m_num_captured_kings = 0, .m_with = piece::king, .m_piece_order = kings({})},
                {.m_num_captured_pieces = 3, .m_num_captured_kings = 1, .m_with = piece::king, .m_piece_order = kings({2})},
                {.m_num_captured_pieces = 3, .m_num_captured_kings = 1, .m_with = piece::king, .m_piece_order = kings({1})},
                {.m_num_captured_pieces = 3, .m_num_captured_kings = 1, .m_with = piece::king, .m_piece_order = kings({0})},
                {.m_num_captured_pieces = 3, .m_num_captured_kings = 2, .m_with = piece::king, .m_piece_order = kings({1, 2})},
                {.m_num_captured_pieces = 3, .m_num_captured_kings = 2, .m_with = piece::king, .m_piece_order = kings({0, 2})},
                {.m_num_captured_pieces = 3, .m_num_captured_kings = 2, .m_with = piece::king, .m_piece_order = kings({0, 1})},
                {.m_num_captured_pieces = 4, .m_num_captured_kings = 2, .m_with = piece::king, .m_piece_order = kings({1, 2})},
                {.m_num_captured_pieces = 4, .m_num_captured_kings = 2, .m_with = piece::king, .m_piece_order = kings({0, 3})},
        };

        BOOST_CHECK(is_strictly_sorted(jumps | std::views::transform(to_precedence)));
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
