//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_TRANSITION_KING_JUMPS_HPP
#define LUDI_DCTL_DETAIL_TRANSITION_KING_JUMPS_HPP

#include <ludi/dctl/detail/board/direction.hpp>        // compass, compass_set, remove_if, reverse
#include <ludi/dctl/detail/board/mask.hpp>             // basic_mask
#include <ludi/dctl/detail/state/color.hpp>            // color, color_
#include <ludi/dctl/detail/state/piece.hpp>            // empty_c, king_c
#include <ludi/dctl/detail/transition/orientation.hpp> // is_up, oriented
#include <ludi/dctl/detail/transition/raii.hpp>        // capture, lift, set_king_jump
#include <ludi/dctl/detail/transition/tables.hpp>      // king_jumps, king_moves
#include <ludi/geom/fold.hpp>                          // any_of, fold_or, for_each
#include <ludi/dctl/detail/util/type_traits.hpp>       // action_t, board_t, rules_t, set_t
#include <ludi/geom/bit_board.hpp>                     // hop_from, hop_over, nearest
#include <ludi/geom/step.hpp>                          // step
#include <algorithm>                                   // any_of
#include <cassert>                                     // assert
#include <cstddef>                                     // size_t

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
                        return ludi::geom::any_of<king_jump_directions>([&](auto dir) {
                                if constexpr (rules_type::is_long_ranged_king) {
                                        auto const blockers = king_jump<rules_type, board_type>(dir, from_sq, empty);
                                        if (blockers.empty()) {
                                                return false;
                                        }
                                        auto const first = ludi::geom::nearest<dir()>(blockers);
                                        return ludi::geom::hop_over<dir()>(targets, empty).contains(first);
                                } else {
                                        return ludi::geom::hop_from<dir()>(targets, empty).contains(from_sq);
                                }
                        });
                });
        }

        static constexpr auto generate(auto& builder)
        {
                builder.with(piece::king);
                builder.into(piece::king);
                for (index_t<mask_type> const from_sq : builder.pieces(color_c<Side>, king_c)) {
                        raii::lift const lift_guard{from_sq, builder};
                        ludi::geom::for_each<king_jump_directions>([&](auto dir) {
                                if constexpr (rules_type::is_long_ranged_king) {
                                        auto const blockers = king_jump<rules_type, board_type>(dir, from_sq, builder.pieces(empty_c));
                                        if (blockers.empty()) {
                                                return;
                                        }
                                        auto const first = ludi::geom::nearest<dir()>(blockers);
                                        if (not ludi::geom::hop_over<dir()>(builder.targets(), builder.pieces(empty_c)).contains(first)) {
                                                return;
                                        }
                                        capture(dir, ludi::geom::step<dir()>(first), builder);
                                } else {
                                        if (not ludi::geom::hop_from<dir()>(builder.targets(), builder.pieces(empty_c)).contains(from_sq)) {
                                                return;
                                        }
                                        capture(dir, ludi::geom::step<dir(), 2>(from_sq), builder);
                                }
                        });
                }
        }

        [[nodiscard]] static constexpr auto next_target_passing_promotion(auto dir, auto sq, auto& builder) noexcept
        {
                static_assert(rules_type::is_passing_promotion);
                assert(builder.with() == piece::pawn);
                builder.into(piece::king);
                constexpr auto king_scan_directions = remove_if(king_jump_directions, [](compass d) -> bool {
                        return is_up(oriented<Side == color::black>(d));
                });
                if constexpr (rules_type::is_reverse_king_jump) {
                        return scan<king_scan_directions>(sq, builder);
                } else {
                        constexpr auto king_turn_directions = remove_if(king_scan_directions, [](compass d) -> bool {
                                return d == reverse(decltype(dir)::value);
                        });
                        return scan<king_turn_directions>(sq, builder);
                }
        }

private:
        static constexpr auto capture(auto dir, auto sq, auto& builder)
                -> void
        {
                raii::capture const guard{ludi::geom::step<dir(), -1>(sq), builder};
                if (not next_target(dir, sq, builder)) {
                        if constexpr (rules_type::is_long_ranged_king and not rules_type::is_land_behind_piece and rules_type::is_halt_behind_king) {
                                if (builder.is_last_jumped_king(ludi::geom::step<dir(), -1>(sq))) {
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

        [[nodiscard]] static constexpr auto add_sliding_jumps(auto dir, auto sq, auto& builder)
        {
                // The landing ray ends at the first square that holds a piece or lies off the board.
                auto const empty = builder.pieces(empty_c);
                do {
                        builder.finalize(sq);
                        sq = ludi::geom::step<dir()>(sq);
                } while (empty.contains(sq));
        }

        [[nodiscard]] static constexpr auto next_target(auto dir, auto sq, auto& builder) noexcept
        {
                constexpr auto king_scan_directions [[maybe_unused]] = remove_if(king_jump_directions, [](compass d) -> bool {
                        return d == reverse(decltype(dir)::value);
                });
                constexpr auto king_turn_directions [[maybe_unused]] = remove_if(king_scan_directions, [](compass d) -> bool {
                        return d == decltype(dir)::value;
                });
                if constexpr (rules_type::is_reverse_king_jump) {
                        return scan<king_jump_directions>(sq, builder);
                } else if constexpr (not rules_type::is_long_ranged_king or rules_type::is_land_behind_piece) {
                        return scan<king_scan_directions>(sq, builder);
                } else {
                        auto found_next  = scan<king_scan_directions>(sq, builder);
                        auto const empty = builder.pieces(empty_c);
                        for (sq = ludi::geom::step<dir()>(sq); empty.contains(sq); sq = ludi::geom::step<dir()>(sq)) {
                                found_next |= scan<king_turn_directions>(sq, builder);
                        }
                        return found_next;
                }
        }

        template<compass_set Directions>
        [[nodiscard]] static constexpr auto scan(auto sq, auto& builder) noexcept // NOLINT(bugprone-exception-escape): a move list holds the most moves a position has
                -> bool
        {
                return ludi::geom::fold_or<Directions>([&](auto dir) {
                        if constexpr (rules_type::is_long_ranged_king) {
                                auto const blockers = king_jump<rules_type, board_type>(dir, sq, builder.pieces(empty_c));
                                if (blockers.empty()) {
                                        return false;
                                }
                                auto const first = ludi::geom::nearest<dir()>(blockers);
                                if (not ludi::geom::hop_over<dir()>(builder.targets(), builder.pieces(empty_c)).contains(first)) {
                                        return false;
                                }
                                capture(dir, ludi::geom::step<dir()>(first), builder);
                        } else {
                                if (not ludi::geom::hop_from<dir()>(builder.targets(), builder.pieces(empty_c)).contains(sq)) {
                                        return false;
                                }
                                capture(dir, ludi::geom::step<dir(), 2>(sq), builder);
                        }
                        return true;
                });
        }
};

} // namespace ludi::dctl::detail

#endif // LUDI_DCTL_DETAIL_TRANSITION_KING_JUMPS_HPP
