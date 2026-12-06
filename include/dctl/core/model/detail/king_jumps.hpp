//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_MODEL_DETAIL_KING_JUMPS_HPP
#define DCTL_CORE_MODEL_DETAIL_KING_JUMPS_HPP

#include <dctl/core/board/direction.hpp>          // direction_c, reverse
#include <dctl/core/board/mask.hpp>               // basic_mask
#include <dctl/core/model/detail/orientation.hpp> // is_up, oriented
#include <dctl/core/model/detail/pattern.hpp>     // jump_from, jump_targets
#include <dctl/core/model/detail/raii.hpp>        // capture, lift, set_king_jump
#include <dctl/core/model/detail/stride.hpp>      // advance, next, prev
#include <dctl/core/model/detail/tables.hpp>      // king_jumps, king_moves
#include <dctl/core/rules/type_traits.hpp>        // is_reversible_king_jump_direction_t, is_long_ranged_king_t, is_long_ranged_land_after_piece_t, is_halt_behind_final_king_t
#include <dctl/core/state/color.hpp>              // color, color_
#include <dctl/core/state/piece.hpp>              // king_
#include <dctl/util/type_traits.hpp>              // action_t, board_t, rules_t, set_t
#include <tabula/tuple.hpp>
#include <algorithm> // any_of
#include <cassert>   // assert
#include <cstddef>   // size_t

namespace dctl::core::detail {

template<class...>
class king_jumps;

template<class Rules, class Board, color Side>
class king_jumps<Rules, Board, color_<Side>>
{
        using rules_type = Rules;
        using board_type = Board;
        using mask_type  = basic_mask<board_type>;
        using set_type   = set_t<mask_type>;

        static constexpr auto king_jump_directions = king_jump_directions_v<rules_type>;

public:
        [[nodiscard]] static constexpr auto detect(set_type const& kings, set_type const& targets, set_type const& empty) noexcept
        {
                return std::ranges::any_of(kings, [&](auto from_sq) {
                        return tabula::any_of(king_jump_directions, [&](auto dir) {
                                using direction_t = decltype(dir);
                                if constexpr (is_long_ranged_king_v<rules_type>) {
                                        auto const blockers = king_jump<rules_type, board_type, direction_t>(from_sq, empty);
                                        if (blockers.empty()) {
                                                return false;
                                        }
                                        auto const first = find_first<board_type, direction_t>(blockers);
                                        return jump_targets<board_type, direction_t>{}(targets, empty).contains(first);
                                } else {
                                        return jump_from<board_type, direction_t>{}(targets, empty).contains(from_sq);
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
                        tabula::for_each(king_jump_directions, [&](auto dir) {
                                using direction_t = decltype(dir);
                                if constexpr (is_long_ranged_king_v<rules_type>) {
                                        auto const blockers = king_jump<rules_type, board_type, direction_t>(from_sq, builder.pieces(empty_c));
                                        if (blockers.empty()) {
                                                return;
                                        }
                                        auto const first = find_first<board_type, direction_t>(blockers);
                                        if (not jump_targets<board_type, direction_t>{}(builder.targets(), builder.pieces(empty_c)).contains(first)) {
                                                return;
                                        }
                                        capture<direction_t>(next<board_type, direction_t>{}(first), builder);
                                } else {
                                        if (not jump_from<board_type, direction_t>{}(builder.targets(), builder.pieces(empty_c)).contains(from_sq)) {
                                                return;
                                        }
                                        capture<direction_t>(next<board_type, direction_t, 2>{}(from_sq), builder);
                                }
                        });
                }
        }

        template<class Direction>
        [[nodiscard]] static constexpr auto next_target_passing_promotion(std::size_t sq, auto& builder) noexcept
        {
                static_assert(is_passing_promotion_v<rules_type>);
                assert(builder.with() == piece::pawn);
                builder.into(piece::king);
                constexpr auto king_scan_directions = tabula::remove_if(king_jump_directions, [](auto dir) {
                        return tabula::bool_c<is_up(oriented<Side == color::black>(decltype(dir)::value))>;
                });
                if constexpr (is_reverse_king_jump_v<rules_type>) {
                        return scan(king_scan_directions, sq, builder);
                } else {
                        constexpr auto is_reverse = [](auto dir) {
                                return dir == direction_c<reverse(Direction::value)>{};
                        };
                        return scan(tabula::remove_if(king_scan_directions, is_reverse), sq, builder);
                }
        }

private:
        template<class Direction>
        static constexpr auto capture(std::size_t sq, auto& builder)
                -> void
        {
                raii::capture const guard{prev<board_type, Direction>{}(sq), builder};
                auto const n [[maybe_unused]] = king_slide<rules_type, board_type, Direction>(prev<board_type, Direction>{}(sq), builder.pieces(empty_c)).size();
                if (not next_target<Direction>(sq, n, builder)) {
                        if constexpr (is_long_ranged_king_v<rules_type> and not is_land_behind_piece_v<rules_type> and is_halt_behind_king_v<rules_type>) {
                                if (builder.is_last_jumped_king(prev<board_type, Direction>{}(sq))) {
                                        return builder.finalize(sq);
                                }
                                return add_sliding_jumps<Direction>(sq, n, builder);
                        }
                        if constexpr (is_long_ranged_king_v<rules_type> and not is_land_behind_piece_v<rules_type> and not is_halt_behind_king_v<rules_type>) {
                                return add_sliding_jumps<Direction>(sq, n, builder);
                        }
                        if constexpr (not is_long_ranged_king_v<rules_type> or is_land_behind_piece_v<rules_type>) {
                                return builder.finalize(sq);
                        }
                }
        }

        template<class Direction>
        [[nodiscard]] static constexpr auto add_sliding_jumps(std::size_t sq, std::size_t n, auto& builder)
        {
                do {
                        builder.finalize(sq);
                        advance<board_type, Direction>{}(sq);
                } while (--n);
        }

        template<class Direction>
        [[nodiscard]] static constexpr auto next_target(std::size_t sq, std::size_t n [[maybe_unused]], auto& builder) noexcept
        {
                constexpr auto king_scan_directions [[maybe_unused]] = tabula::remove_if(king_jump_directions, [](auto dir) {
                        return dir == direction_c<reverse(Direction::value)>{};
                });
                constexpr auto king_turn_directions [[maybe_unused]] = tabula::remove_if(king_scan_directions, [](auto dir) {
                        return dir == Direction{};
                });
                if constexpr (is_reverse_king_jump_v<rules_type>) {
                        return scan(king_jump_directions, sq, builder);
                } else if constexpr (not is_long_ranged_king_v<rules_type> or is_land_behind_piece_v<rules_type>) {
                        return scan(king_scan_directions, sq, builder);
                } else {
                        auto found_next = scan(king_scan_directions, sq, builder);
                        while (--n) {
                                advance<board_type, Direction>{}(sq);
                                found_next |= scan(king_turn_directions, sq, builder);
                        }
                        return found_next;
                }
        }

        template<class Directions>
        [[nodiscard]] static constexpr auto scan(Directions directions, std::size_t sq, auto& builder) noexcept
                -> bool
        {
                return tabula::any_of_all(directions, [&](auto dir) {
                        using direction_t = decltype(dir);
                        if constexpr (is_long_ranged_king_v<rules_type>) {
                                auto const blockers = king_jump<rules_type, board_type, direction_t>(sq, builder.pieces(empty_c));
                                if (blockers.empty()) {
                                        return false;
                                }
                                auto const first = find_first<board_type, direction_t>(blockers);
                                if (not jump_targets<board_type, direction_t>{}(builder.targets(), builder.pieces(empty_c)).contains(first)) {
                                        return false;
                                }
                                capture<direction_t>(next<board_type, direction_t>{}(first), builder);
                        } else {
                                if (not jump_from<board_type, direction_t>{}(builder.targets(), builder.pieces(empty_c)).contains(sq)) {
                                        return false;
                                }
                                capture<direction_t>(next<board_type, direction_t, 2>{}(sq), builder);
                        }
                        return true;
                });
        }
};

} // namespace dctl::core::detail

#endif // DCTL_CORE_MODEL_DETAIL_KING_JUMPS_HPP
