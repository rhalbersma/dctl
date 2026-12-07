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
#include <dctl/core/model/detail/tables.hpp>      // king_jumps, king_moves
#include <dctl/core/state/color.hpp>              // color, color_
#include <dctl/core/state/piece.hpp>              // king_
#include <dctl/util/type_traits.hpp>              // action_t, board_t, rules_t, set_t
#include <tabula/tuple.hpp>                       // any_of, any_of_all, bool_c, for_each, remove_if
#include <algorithm>                              // any_of
#include <cassert>                                // assert
#include <cstddef>                                // size_t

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

        static constexpr auto king_jump_directions = rules_type::king_jump_directions;

public:
        [[nodiscard]] static constexpr auto detect(set_type const& kings, set_type const& targets, set_type const& empty) noexcept
        {
                return std::ranges::any_of(kings, [&](auto from_sq) {
                        return tabula::any_of(king_jump_directions, [&](auto dir) {
                                using direction_t = decltype(dir);
                                if constexpr (rules_type::is_long_ranged_king) {
                                        auto const blockers = king_jump<rules_type, board_type, direction_t>(from_sq, empty);
                                        if (blockers.empty()) {
                                                return false;
                                        }
                                        auto const first = basic_mask<board_type>::nearest(direction_t{}, blockers);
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
                                if constexpr (rules_type::is_long_ranged_king) {
                                        auto const blockers = king_jump<rules_type, board_type, direction_t>(from_sq, builder.pieces(empty_c));
                                        if (blockers.empty()) {
                                                return;
                                        }
                                        auto const first = basic_mask<board_type>::nearest(direction_t{}, blockers);
                                        if (not jump_targets<board_type, direction_t>{}(builder.targets(), builder.pieces(empty_c)).contains(first)) {
                                                return;
                                        }
                                        capture<direction_t>(basic_mask<board_type>::step(direction_t{}, first), builder);
                                } else {
                                        if (not jump_from<board_type, direction_t>{}(builder.targets(), builder.pieces(empty_c)).contains(from_sq)) {
                                                return;
                                        }
                                        capture<direction_t>(basic_mask<board_type>::step(direction_t{}, from_sq, 2), builder);
                                }
                        });
                }
        }

        template<class Direction>
        [[nodiscard]] static constexpr auto next_target_passing_promotion(std::size_t sq, auto& builder) noexcept
        {
                static_assert(rules_type::is_passing_promotion);
                assert(builder.with() == piece::pawn);
                builder.into(piece::king);
                constexpr auto king_scan_directions = tabula::remove_if(king_jump_directions, [](auto dir) {
                        return tabula::bool_c<is_up(oriented<Side == color::black>(decltype(dir)::value))>;
                });
                if constexpr (rules_type::is_reverse_king_jump) {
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
                raii::capture const guard{basic_mask<board_type>::step(Direction{}, sq, -1), builder};
                if (not next_target<Direction>(sq, builder)) {
                        if constexpr (rules_type::is_long_ranged_king and not rules_type::is_land_behind_piece and rules_type::is_halt_behind_king) {
                                if (builder.is_last_jumped_king(basic_mask<board_type>::step(Direction{}, sq, -1))) {
                                        return builder.finalize(sq);
                                }
                                return add_sliding_jumps<Direction>(sq, builder);
                        }
                        if constexpr (rules_type::is_long_ranged_king and not rules_type::is_land_behind_piece and not rules_type::is_halt_behind_king) {
                                return add_sliding_jumps<Direction>(sq, builder);
                        }
                        if constexpr (not rules_type::is_long_ranged_king or rules_type::is_land_behind_piece) {
                                return builder.finalize(sq);
                        }
                }
        }

        template<class Direction>
        [[nodiscard]] static constexpr auto add_sliding_jumps(std::size_t sq, auto& builder)
        {
                // The landing ray ends at the first square that holds a piece or lies off the board.
                auto const empty = builder.pieces(empty_c);
                do {
                        builder.finalize(sq);
                        sq = basic_mask<board_type>::step(Direction{}, sq);
                } while (empty.contains(sq));
        }

        template<class Direction>
        [[nodiscard]] static constexpr auto next_target(std::size_t sq, auto& builder) noexcept
        {
                constexpr auto king_scan_directions [[maybe_unused]] = tabula::remove_if(king_jump_directions, [](auto dir) {
                        return dir == direction_c<reverse(Direction::value)>{};
                });
                constexpr auto king_turn_directions [[maybe_unused]] = tabula::remove_if(king_scan_directions, [](auto dir) {
                        return dir == Direction{};
                });
                if constexpr (rules_type::is_reverse_king_jump) {
                        return scan(king_jump_directions, sq, builder);
                } else if constexpr (not rules_type::is_long_ranged_king or rules_type::is_land_behind_piece) {
                        return scan(king_scan_directions, sq, builder);
                } else {
                        auto found_next  = scan(king_scan_directions, sq, builder);
                        auto const empty = builder.pieces(empty_c);
                        for (sq = basic_mask<board_type>::step(Direction{}, sq); empty.contains(sq); sq = basic_mask<board_type>::step(Direction{}, sq)) {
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
                        if constexpr (rules_type::is_long_ranged_king) {
                                auto const blockers = king_jump<rules_type, board_type, direction_t>(sq, builder.pieces(empty_c));
                                if (blockers.empty()) {
                                        return false;
                                }
                                auto const first = basic_mask<board_type>::nearest(direction_t{}, blockers);
                                if (not jump_targets<board_type, direction_t>{}(builder.targets(), builder.pieces(empty_c)).contains(first)) {
                                        return false;
                                }
                                capture<direction_t>(basic_mask<board_type>::step(direction_t{}, first), builder);
                        } else {
                                if (not jump_from<board_type, direction_t>{}(builder.targets(), builder.pieces(empty_c)).contains(sq)) {
                                        return false;
                                }
                                capture<direction_t>(basic_mask<board_type>::step(direction_t{}, sq, 2), builder);
                        }
                        return true;
                });
        }
};

} // namespace dctl::core::detail

#endif // DCTL_CORE_MODEL_DETAIL_KING_JUMPS_HPP
