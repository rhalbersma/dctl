//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_TRANSITION_MOVES_HPP
#define LUDI_DCTL_DETAIL_TRANSITION_MOVES_HPP

#include <ludi/dctl/detail/state/color.hpp>           // color, color_
#include <ludi/dctl/detail/state/piece.hpp>           // empty_c, king_c, pawn_c
#include <ludi/dctl/detail/transition/king_moves.hpp> // king_moves
#include <ludi/dctl/detail/transition/pawn_moves.hpp> // pawn_moves
#include <ludi/dctl/detail/util/type_traits.hpp>      // board_t, rules_t

namespace ludi::dctl::detail {

template<class...>
class moves;

template<color Side, class ReverseGenerator>
class moves<color_<Side>, ReverseGenerator>
{
        template<class State>
        using pawn_moves = detail::pawn_moves<rules_t<State>, board_t<State>, color_<Side>, ReverseGenerator>;
        template<class State>
        using king_moves = detail::king_moves<rules_t<State>, board_t<State>>;

        // Any king may have made the move that a retraction takes back, but not every king may move again.
        template<class State>
        [[nodiscard]] static constexpr auto kings(State const& s) noexcept
        {
                if constexpr (ReverseGenerator::value) {
                        return s.pieces(color_c<Side>, king_c);
                } else {
                        return s.movable_kings(color_c<Side>);
                }
        }

public:
        template<class State>
        [[nodiscard]] static constexpr auto detect(State const& s) noexcept
        {
                return pawn_moves<State>::detect(s.pieces(color_c<Side>, pawn_c), s.pieces(empty_c)) or
                       king_moves<State>::detect(kings(s), s.pieces(empty_c));
        }

        template<class State>
        [[nodiscard]] static constexpr auto count(State const& s) noexcept
        {
                return pawn_moves<State>::count(s.pieces(color_c<Side>, pawn_c), s.pieces(empty_c)) +
                       king_moves<State>::count(kings(s), s.pieces(empty_c));
        }

        template<class State>
        static constexpr auto generate(State const& s, auto& actions) noexcept
        {
                pawn_moves<State>::generate(s.pieces(color_c<Side>, pawn_c), s.pieces(empty_c), actions);
                king_moves<State>::generate(kings(s), s.pieces(empty_c), actions);
        }
};

} // namespace ludi::dctl::detail

#endif // LUDI_DCTL_DETAIL_TRANSITION_MOVES_HPP
