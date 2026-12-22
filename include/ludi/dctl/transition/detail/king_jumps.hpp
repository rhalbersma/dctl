//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_TRANSITION_DETAIL_KING_JUMPS_HPP
#define LUDI_DCTL_TRANSITION_DETAIL_KING_JUMPS_HPP

#include <ludi/dctl/board/direction.hpp>               // direction, direction_set, remove_if, reverse
#include <ludi/dctl/board/mask.hpp>                    // basic_mask
#include <ludi/dctl/state/color.hpp>                   // color, color_
#include <ludi/dctl/state/piece.hpp>                   // king_
#include <ludi/dctl/transition/detail/orientation.hpp> // is_up, oriented
#include <ludi/dctl/transition/detail/pattern.hpp>     // jump_from, jump_targets
#include <ludi/dctl/transition/detail/raii.hpp>        // capture, lift, set_king_jump
#include <ludi/dctl/transition/detail/tables.hpp>      // king_jumps, king_moves
#include <ludi/dctl/transition/detail/unroll.hpp>      // any_of, any_of_all, for_each
#include <ludi/dctl/util/type_traits.hpp>              // action_t, board_t, rules_t, set_t
#include <algorithm>                              // any_of
#include <cassert>                                // assert
#include <cstddef>                                // size_t

namespace ludi::dctl::detail {

template<class...>
class king_jumps;

template<class Rules, class Board, color Side>
class king_jumps<Rules, Board, color_<Side>>
{
        using rules_type = Rules;
        using board_type = Board;
        using mask_type  = basic_mask<board_type>;
        using set_type   = set_t<mask_type>;

        static constexpr auto king_jump_directions = rules_type::king_jump_directions;

public:
        [[nodiscard]] static constexpr auto detect(set_type const& kings, set_type const& targets, set_type const& empty) noexcept
        {
                return std::ranges::any_of(kings, [&](auto from_sq) {
                        return any_of<king_jump_directions>([&](auto dir) {
                                if constexpr (rules_type::is_long_ranged_king) {
                                        auto const blockers = king_jump<rules_type, board_type>(dir, from_sq, empty);
                                        if (blockers.empty()) {
                                                return false;
                                        }
                                        auto const first = basic_mask<board_type>::nearest(dir, blockers);
                                        return jump_targets<board_type>(dir, targets, empty).contains(first);
                                } else {
                                        return jump_from<board_type>(dir, targets, empty).contains(from_sq);
                                }
                        });
                });
        }

        static constexpr auto generate(auto& builder)
        {
                builder.with(piece::king);
                builder.into(piece::king);
                for (auto from_sq : builder.pieces(color_c<Side>, king_c)) {
                        raii::lift const lift_guard{from_sq, builder};
                        for_each<king_jump_directions>([&](auto dir) {
                                if constexpr (rules_type::is_long_ranged_king) {
                                        auto const blockers = king_jump<rules_type, board_type>(dir, from_sq, builder.pieces(empty_c));
                                        if (blockers.empty()) {
                                                return;
                                        }
                                        auto const first = basic_mask<board_type>::nearest(dir, blockers);
                                        if (not jump_targets<board_type>(dir, builder.targets(), builder.pieces(empty_c)).contains(first)) {
                                                return;
                                        }
                                        capture(dir, basic_mask<board_type>::step(dir, first), builder);
                                } else {
                                        if (not jump_from<board_type>(dir, builder.targets(), builder.pieces(empty_c)).contains(from_sq)) {
                                                return;
                                        }
                                        capture(dir, basic_mask<board_type>::step(dir, from_sq, 2), builder);
                                }
                        });
                }
        }

        [[nodiscard]] static constexpr auto next_target_passing_promotion(auto dir, std::size_t sq, auto& builder) noexcept
        {
                static_assert(rules_type::is_passing_promotion);
                assert(builder.with() == piece::pawn);
                builder.into(piece::king);
                constexpr auto king_scan_directions = remove_if(king_jump_directions, [](direction d) -> bool {
                        return is_up(oriented<Side == color::black>(d));
                });
                if constexpr (rules_type::is_reverse_king_jump) {
                        return scan<king_scan_directions>(sq, builder);
                } else {
                        constexpr auto king_turn_directions = remove_if(king_scan_directions, [](direction d) -> bool {
                                return d == reverse(decltype(dir)::value);
                        });
                        return scan<king_turn_directions>(sq, builder);
                }
        }

private:
        static constexpr auto capture(auto dir, std::size_t sq, auto& builder)
                -> void
        {
                raii::capture const guard{basic_mask<board_type>::step(dir, sq, -1), builder};
                if (not next_target(dir, sq, builder)) {
                        if constexpr (rules_type::is_long_ranged_king and not rules_type::is_land_behind_piece and rules_type::is_halt_behind_king) {
                                if (builder.is_last_jumped_king(basic_mask<board_type>::step(dir, sq, -1))) {
                                        return builder.finalize(sq);
                                }
                                return add_sliding_jumps(dir, sq, builder);
                        }
                        if constexpr (rules_type::is_long_ranged_king and not rules_type::is_land_behind_piece and not rules_type::is_halt_behind_king) {
                                return add_sliding_jumps(dir, sq, builder);
                        }
                        if constexpr (not rules_type::is_long_ranged_king or rules_type::is_land_behind_piece) {
                                return builder.finalize(sq);
                        }
                }
        }

        [[nodiscard]] static constexpr auto add_sliding_jumps(direction const dir, std::size_t sq, auto& builder)
        {
                // The landing ray ends at the first square that holds a piece or lies off the board.
                auto const empty = builder.pieces(empty_c);
                do {
                        builder.finalize(sq);
                        sq = basic_mask<board_type>::step(dir, sq);
                } while (empty.contains(sq));
        }

        [[nodiscard]] static constexpr auto next_target(auto dir, std::size_t sq, auto& builder) noexcept
        {
                constexpr auto king_scan_directions [[maybe_unused]] = remove_if(king_jump_directions, [](direction d) -> bool {
                        return d == reverse(decltype(dir)::value);
                });
                constexpr auto king_turn_directions [[maybe_unused]] = remove_if(king_scan_directions, [](direction d) -> bool {
                        return d == decltype(dir)::value;
                });
                if constexpr (rules_type::is_reverse_king_jump) {
                        return scan<king_jump_directions>(sq, builder);
                } else if constexpr (not rules_type::is_long_ranged_king or rules_type::is_land_behind_piece) {
                        return scan<king_scan_directions>(sq, builder);
                } else {
                        auto found_next  = scan<king_scan_directions>(sq, builder);
                        auto const empty = builder.pieces(empty_c);
                        for (sq = basic_mask<board_type>::step(dir, sq); empty.contains(sq); sq = basic_mask<board_type>::step(dir, sq)) {
                                found_next |= scan<king_turn_directions>(sq, builder);
                        }
                        return found_next;
                }
        }

        template<direction_set Directions>
        [[nodiscard]] static constexpr auto scan(std::size_t sq, auto& builder) noexcept // NOLINT(bugprone-exception-escape): a move list holds the most moves a position has
                -> bool
        {
                return any_of_all<Directions>([&](auto dir) {
                        if constexpr (rules_type::is_long_ranged_king) {
                                auto const blockers = king_jump<rules_type, board_type>(dir, sq, builder.pieces(empty_c));
                                if (blockers.empty()) {
                                        return false;
                                }
                                auto const first = basic_mask<board_type>::nearest(dir, blockers);
                                if (not jump_targets<board_type>(dir, builder.targets(), builder.pieces(empty_c)).contains(first)) {
                                        return false;
                                }
                                capture(dir, basic_mask<board_type>::step(dir, first), builder);
                        } else {
                                if (not jump_from<board_type>(dir, builder.targets(), builder.pieces(empty_c)).contains(sq)) {
                                        return false;
                                }
                                capture(dir, basic_mask<board_type>::step(dir, sq, 2), builder);
                        }
                        return true;
                });
        }
};

} // namespace ludi::dctl::detail

#endif // LUDI_DCTL_TRANSITION_DETAIL_KING_JUMPS_HPP
