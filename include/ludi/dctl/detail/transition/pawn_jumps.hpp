//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_TRANSITION_PAWN_JUMPS_HPP
#define LUDI_DCTL_DETAIL_TRANSITION_PAWN_JUMPS_HPP

#include <ludi/dctl/detail/board/direction.hpp>        // compass, remove_if, reverse, transform
#include <ludi/dctl/detail/board/mask.hpp>             // basic_mask
#include <ludi/dctl/detail/state/color.hpp>            // color, color_
#include <ludi/dctl/detail/state/piece.hpp>            // empty_c, pawn_c
#include <ludi/dctl/detail/transition/king_jumps.hpp>  // king_jumps
#include <ludi/dctl/detail/transition/orientation.hpp> // oriented
#include <ludi/dctl/detail/transition/raii.hpp>        // capture, lift
#include <ludi/geom/fold.hpp>                          // any_of, fold_or, for_each
#include <ludi/dctl/detail/util/type_traits.hpp>       // action_t, board_t, rules_t, set_t
#include <ludi/geom/bit_board.hpp>                     // hop_from, hop_over, step
#include <ludi/geom/step.hpp>                          // step
#include <cassert>                                     // assert
#include <cstddef>                                     // size_t

namespace ludi::dctl::detail {

template<class...>
class pawn_jumps;

template<class Rules, class Board, color Side>
class pawn_jumps<Rules, Board, color_<Side>>
{
        using rules_type = Rules;
        using board_type = Board;
        using mask_type  = basic_mask<board_type>;
        using set_type   = set_t<mask_type>;
        using king_jumps = detail::king_jumps<rules_type, board_type, color_<Side>>;

        static constexpr auto pawn_jump_directions = transform(rules_type::pawn_jump_directions, oriented<Side == color::black>);

public:
        [[nodiscard]] static constexpr auto detect(set_type const& pawns, set_type const& targets, set_type const& empty) noexcept
        {
                return ludi::geom::any_of<pawn_jump_directions>([&](auto dir) {
                        return not(ludi::geom::step<dir()>(pawns) & ludi::geom::hop_over<dir()>(targets, empty)).empty();
                });
        }

        [[nodiscard]] static constexpr auto generate(auto& builder) noexcept // NOLINT(bugprone-exception-escape): a move list holds the most moves a position has
        {
                builder.with(piece::pawn);
                raii::king_targets const guard1{builder};
                ludi::geom::for_each<pawn_jump_directions>([&](auto dir) {
                        for (index_t<mask_type> const from_sq : (builder.pieces(color_c<Side>, pawn_c) & ludi::geom::hop_from<dir()>(builder.targets(), builder.pieces(empty_c)))) {
                                raii::lift const guard2{from_sq, builder};
                                capture(dir, ludi::geom::step<dir(), 2>(from_sq), builder);
                        }
                });
        }

private:
        static constexpr auto capture(auto dir, auto sq, auto& builder)
                -> void
        {
                raii::capture const guard1{ludi::geom::step<dir(), -1>(sq), builder};
                if constexpr (rules_type::is_passing_promotion) {
                        if (mask_type::promotion(Side).contains(sq)) {
                                raii::king_targets const guard2{builder};
                                if (not king_jumps::next_target_passing_promotion(dir, sq, builder)) {
                                        builder.finalize(sq, piece::king);
                                }
                        } else {
                                if (next_target(dir, sq, builder)) {
                                        return;
                                }
                                builder.finalize(sq, piece::pawn);
                        }
                } else {
                        if (next_target(dir, sq, builder)) {
                                return;
                        }
                        builder.finalize(sq, mask_type::promotion(Side).contains(sq) ? piece::king : piece::pawn);
                }
        }

        [[nodiscard]] static constexpr auto next_target(auto dir, auto sq, auto& builder) noexcept // NOLINT(bugprone-exception-escape): a move list holds the most moves a position has
        {
                constexpr auto scan_directions = remove_if(pawn_jump_directions, [](compass d) -> bool {
                        return d == reverse(decltype(dir)::value);
                });

                return ludi::geom::fold_or<scan_directions>([&](auto next) {
                        if (not ludi::geom::hop_from<next()>(builder.targets(), builder.pieces(empty_c)).contains(sq)) {
                                return false;
                        }
                        capture(next, ludi::geom::step<next(), 2>(sq), builder);
                        return true;
                });
        }
};

} // namespace ludi::dctl::detail

#endif // LUDI_DCTL_DETAIL_TRANSITION_PAWN_JUMPS_HPP
