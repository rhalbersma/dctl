//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_TRANSITION_DETAIL_PAWN_JUMPS_HPP
#define LUDI_DCTL_TRANSITION_DETAIL_PAWN_JUMPS_HPP

#include <ludi/dctl/board/direction.hpp>               // direction, remove_if, reverse, transform
#include <ludi/dctl/board/mask.hpp>                    // basic_mask
#include <ludi/dctl/state/color.hpp>                   // color, color_
#include <ludi/dctl/state/piece.hpp>                   // pawn_, king_
#include <ludi/dctl/transition/detail/king_jumps.hpp>  // promote_en_passant
#include <ludi/dctl/transition/detail/orientation.hpp> // oriented
#include <ludi/dctl/transition/detail/pattern.hpp>     // jump_from, jump_targets
#include <ludi/dctl/transition/detail/raii.hpp>        // capture, lift
#include <ludi/dctl/transition/detail/unroll.hpp>      // any_of, any_of_all, for_each
#include <ludi/dctl/util/type_traits.hpp>              // action_t, board_t, rules_t, set_t
#include <cassert>                                // assert
#include <cstddef>                                // size_t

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
                return any_of<pawn_jump_directions>([&](auto dir) {
                        return not jump_targets<board_type>(dir, pawns, targets, empty).empty();
                });
        }

        [[nodiscard]] static constexpr auto generate(auto& builder) noexcept // NOLINT(bugprone-exception-escape): a move list holds the most moves a position has
        {
                builder.with(piece::pawn);
                raii::king_targets const guard1{builder};
                for_each<pawn_jump_directions>([&](auto dir) {
                        for (auto const from_sq : jump_from<board_type>(dir, builder.pieces(color_c<Side>, pawn_c), builder.targets(), builder.pieces(empty_c))) {
                                raii::lift const guard2{from_sq, builder};
                                capture(dir, basic_mask<board_type>::step(dir, from_sq, 2), builder);
                        }
                });
        }

private:
        static constexpr auto capture(auto dir, std::size_t sq, auto& builder)
                -> void
        {
                raii::capture const guard1{basic_mask<board_type>::step(dir, sq, -1), builder};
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

        [[nodiscard]] static constexpr auto next_target(auto dir, std::size_t sq, auto& builder) noexcept // NOLINT(bugprone-exception-escape): a move list holds the most moves a position has
        {
                constexpr auto scan_directions = remove_if(pawn_jump_directions, [](direction d) -> bool {
                        return d == reverse(decltype(dir)::value);
                });

                return any_of_all<scan_directions>([&](auto next) {
                        if (not jump_from<board_type>(next, builder.targets(), builder.pieces(empty_c)).contains(sq)) {
                                return false;
                        }
                        capture(next, basic_mask<board_type>::step(next, sq, 2), builder);
                        return true;
                });
        }
};

} // namespace ludi::dctl::detail

#endif // LUDI_DCTL_TRANSITION_DETAIL_PAWN_JUMPS_HPP
