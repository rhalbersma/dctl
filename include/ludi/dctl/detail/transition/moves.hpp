//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_TRANSITION_MOVES_HPP
#define LUDI_DCTL_DETAIL_TRANSITION_MOVES_HPP

#include <ludi/dctl/detail/action/basic_action.hpp>   // basic_action
#include <ludi/dctl/detail/state/color.hpp>           // color, color_
#include <ludi/dctl/detail/state/piece.hpp>           // empty_c, king_c, pawn_c
#include <ludi/dctl/detail/transition/king_moves.hpp> // king_moves
#include <ludi/dctl/detail/transition/pawn_moves.hpp> // pawn_moves
#include <ludi/dctl/detail/util/type_traits.hpp>      // board_t, mask_t, rules_t
#include <cstdint>                                    // uint8_t

namespace ludi::dctl::detail {

// The moves without a capture: all of them, or one stage of them.
enum class move_stage : std::uint8_t
{
        all,
        promotions,
        pawn_moves, // that do not promote
        king_moves,
};

template<class Color, class ReverseGenerator, move_stage Stage = move_stage::all>
class moves;

template<color Side, class ReverseGenerator, move_stage Stage>
class moves<color_<Side>, ReverseGenerator, Stage>
{
        static constexpr auto has_pawns = Stage != move_stage::king_moves;
        static constexpr auto has_kings = Stage == move_stage::all or Stage == move_stage::king_moves;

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

        // The empty squares that a stage's pawns move to.
        template<class State>
        [[nodiscard]] static constexpr auto destinations(State const& s) noexcept
        {
                if constexpr (Stage == move_stage::promotions) {
                        return s.pieces(empty_c) & mask_t<State>::promotion(Side);
                } else if constexpr (Stage == move_stage::pawn_moves) {
                        return s.pieces(empty_c) - mask_t<State>::promotion(Side);
                } else {
                        return s.pieces(empty_c);
                }
        }

public:
        template<class State>
        [[nodiscard]] static constexpr auto detect(State const& s) noexcept
        {
                return (has_pawns and pawn_moves<State>::detect(s.pieces(color_c<Side>, pawn_c), destinations(s))) or
                       (has_kings and king_moves<State>::detect(kings(s), s.pieces(empty_c)));
        }

        template<class State>
        [[nodiscard]] static constexpr auto count(State const& s) noexcept
        {
                return (has_pawns ? pawn_moves<State>::count(s.pieces(color_c<Side>, pawn_c), destinations(s)) : 0) +
                       (has_kings ? king_moves<State>::count(kings(s), s.pieces(empty_c)) : 0);
        }

        // Whether a predicate holds for every move, which are made one at a time, up to the first one it fails for.
        template<class State>
        [[nodiscard]] static constexpr auto all_of(State const& s, auto&& pred)
                -> bool
        {
                return visit(s, [&](auto... args) -> bool { return pred(basic_action<rules_t<State>, board_t<State>>(args...)); });
        }

        template<class State>
        static constexpr auto generate(State const& s, auto& actions) noexcept // NOLINT(bugprone-exception-escape): a move list holds the most moves a position has
        {
                static_cast<void>(visit(s, [&](auto... args) -> bool {
                        actions.emplace_back(args...);
                        return true;
                }));
        }

private:
        // The constructor arguments of every move, for a list to construct the move in place.
        template<class State>
        [[nodiscard]] static constexpr auto visit(State const& s, auto pred)
                -> bool
        {
                return (not has_pawns or pawn_moves<State>::all_of(s.pieces(color_c<Side>, pawn_c), destinations(s), pred)) and
                       (not has_kings or king_moves<State>::all_of(kings(s), s.pieces(empty_c), pred));
        }
};

} // namespace ludi::dctl::detail

#endif // LUDI_DCTL_DETAIL_TRANSITION_MOVES_HPP
