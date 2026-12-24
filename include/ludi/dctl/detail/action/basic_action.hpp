//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_ACTION_BASIC_ACTION_HPP
#define LUDI_DCTL_DETAIL_ACTION_BASIC_ACTION_HPP

#include <ludi/dctl/detail/board/mask.hpp>                   // basic_mask
#include <ludi/dctl/detail/state/piece.hpp>                  // pawn, king
#include <ludi/dctl/detail/util/type_traits.hpp>             // index_t, set_t
#include <boost/integer.hpp>                                 // uint_value_t
#include <xstd/bits/bit_set/bit_fixed_set.hpp>               // basic_bit_fixed_set
#include <xstd/bits/bit_set/bit_key_mapping.hpp>             // bit_key_mapping
#include <xstd/bits/bit_type_traits/bit_least.hpp>           // bit_least
#include <xstd/misc/type_traits/conditional_data_member.hpp> // XSTD_NO_UNIQUE_ADDRESS, conditional_data_member_t
#include <cassert>                                           // assert
#include <compare>                                           // strong_ordering
#include <cstddef>                                           // size_t
#include <functional>                                        // greater

namespace ludi::dctl {

template<class Rules, class Board>
class basic_action
{
public:
        using rules_type = Rules;
        using board_type = Board;
        using mask_type  = basic_mask<Board>;
        using set_type   = set_t<mask_type>;
        using index_type = index_t<mask_type>;

        // A count of captured kings, as narrow as the board allows.
        using count_type = boost::uint_value_t<set_type::max_size()>::least;

        // The captured kings by capture order: max_size() - 1 - n when the n-th captured piece is a king. Ordered by
        // std::greater, the set compares its largest elements first, as an unsigned number does, so the capture that
        // takes a king soonest is the largest, which is the one the precedence tuple keeps (Art. 6.9).
        using piece_order_type = xstd::bit_least<xstd::basic_bit_fixed_set<std::size_t, std::size_t, set_type::max_size(), xstd::bit_key_mapping<std::size_t>, std::greater<>>>;

private:
        set_type m_captured_pieces;
        index_type m_from;
        index_type m_dest;
        piece m_with;
        piece m_into;

        // One tag per member, so that two absent members are distinct empty types and still take no room.
        struct num_captured_kings_tag
        {};

        struct piece_order_tag
        {};

        [[XSTD_NO_UNIQUE_ADDRESS]] xstd::conditional_data_member_t<Rules::tracks_num_captured_kings, count_type, num_captured_kings_tag> m_num_captured_kings{};
        [[XSTD_NO_UNIQUE_ADDRESS]] xstd::conditional_data_member_t<Rules::tracks_piece_order, piece_order_type, piece_order_tag> m_piece_order;

        [[nodiscard]] constexpr auto is_demotion() const noexcept
        {
                return m_with != piece::pawn and m_into == piece::pawn;
        }

        [[nodiscard]] constexpr auto assert_invariants() const noexcept
        {
                assert(m_from != m_dest or is_jump());
                assert(not is_demotion());
        }

        // The position of the next captured king in the piece order, counted down from the highest bit.
        [[nodiscard]] constexpr auto reverse_index() const noexcept
                -> std::size_t
        {
                return piece_order_type::max_size() - 1 - m_captured_pieces.size();
        }

public:
        basic_action()                                                      = default;
        auto operator==(basic_action const&) const -> bool                  = default;
        auto operator<=>(basic_action const&) const -> std::strong_ordering = default;

        [[nodiscard]] constexpr basic_action(index_type src, index_type dst, bool is_promotion) noexcept
                : m_captured_pieces()
                , m_from(src)
                , m_dest(dst)
                , m_with(piece::pawn)
                , m_into(is_promotion ? piece::king : piece::pawn)
        {
                assert_invariants();
        }

        [[nodiscard]] constexpr basic_action(index_type src, index_type dst) noexcept
                : m_captured_pieces()
                , m_from(src)
                , m_dest(dst)
                , m_with(piece::king)
                , m_into(piece::king)
        {
                assert_invariants();
        }

        [[nodiscard]] constexpr auto capture(index_type sq, bool is_king [[maybe_unused]])
        {
                assert(mask_type::squares.contains(sq));
                if constexpr (rules_type::tracks_num_captured_kings or rules_type::tracks_piece_order) {
                        if (is_king) {
                                if constexpr (Rules::tracks_num_captured_kings) {
                                        ++m_num_captured_kings;
                                }
                                if constexpr (Rules::tracks_piece_order) {
                                        m_piece_order |= piece_order_type{reverse_index()};
                                }
                        }
                }
                m_captured_pieces |= sq;
        }

        // NOLINTNEXTLINE(bugprone-exception-escape): reverse_index is a key in range, as one of at most as many pieces
        [[nodiscard]] constexpr auto release(index_type sq, bool is_king [[maybe_unused]]) noexcept
        {
                assert(mask_type::squares.contains(sq));
                m_captured_pieces -= sq;
                if constexpr (rules_type::tracks_num_captured_kings or rules_type::tracks_piece_order) {
                        if (is_king) {
                                if constexpr (Rules::tracks_piece_order) {
                                        m_piece_order -= piece_order_type{reverse_index()};
                                }
                                if constexpr (Rules::tracks_num_captured_kings) {
                                        --m_num_captured_kings;
                                }
                        }
                }
        }

        [[nodiscard]] constexpr auto captured_pieces() const noexcept
        {
                return m_captured_pieces;
        }

        [[nodiscard]] constexpr auto num_captured_pieces() const noexcept
        {
                return m_captured_pieces.size();
        }

        [[nodiscard]] constexpr auto from(index_type sq) noexcept
        {
                assert(mask_type::squares.contains(sq));
                m_from = sq;
        }

        [[nodiscard]] constexpr auto from() const noexcept
        {
                return m_from;
        }

        [[nodiscard]] constexpr auto dest(index_type sq) noexcept
        {
                assert(mask_type::squares.contains(sq));
                m_dest = sq;
        }

        [[nodiscard]] constexpr auto dest() const noexcept
        {
                return m_dest;
        }

        [[nodiscard]] constexpr auto with(piece p) noexcept
        {
                m_with = p;
        }

        [[nodiscard]] constexpr auto with() const noexcept
        {
                return m_with;
        }

        [[nodiscard]] constexpr auto into(piece p) noexcept
        {
                m_into = p;
        }

        [[nodiscard]] constexpr auto into() const noexcept
        {
                return m_into;
        }

        [[nodiscard]] constexpr auto is_with_king() const noexcept
        {
                return m_with == piece::king;
        }

        [[nodiscard]] constexpr auto is_jump() const noexcept
        {
                return not m_captured_pieces.empty();
        }

        [[nodiscard]] constexpr auto is_promotion() const noexcept
        {
                return m_with == piece::pawn and m_into != piece::pawn;
        }

        [[nodiscard]] constexpr auto is_reversible() const noexcept
        {
                return is_with_king() and not is_jump();
        }

        [[nodiscard]] constexpr auto num_captured_kings() const noexcept
                requires Rules::tracks_num_captured_kings
        {
                return m_num_captured_kings;
        }

        [[nodiscard]] constexpr auto piece_order() const noexcept
                requires Rules::tracks_piece_order
        {
                return m_piece_order;
        }
};

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_ACTION_BASIC_ACTION_HPP
