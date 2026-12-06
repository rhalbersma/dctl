//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_TYPE_TRAITS_HPP
#define DCTL_CORE_RULES_TYPE_TRAITS_HPP

#include <dctl/core/board/basic_board.hpp> // basic_board
#include <dctl/core/board/direction.hpp>   // direction, directions_c
#include <dctl/util/tti.hpp>               // PP_TTI_STATIC_MEMBER
#include <dctl/util/type_traits.hpp>       // rules_t
#include <tabula/games/draughts.hpp>       // draughts
#include <algorithm>                       // min, max
#include <concepts>                        // same_as
#include <cstdint>                         // uint8_t
#include <tuple>                           // make_tuple
#include <type_traits>                     // conditional_t, decay_t, false_type, true_type
#include <utility>                         // forward

namespace dctl::core {

// The board a rules type names, else the 8x8 board that most rules are played on.
template<class Rules>
struct rules_board
{
        using type = tabula::draughts::checkers;
};

template<class Rules>
        requires requires { typename Rules::board; }
struct rules_board<Rules>
{
        using type = Rules::board;
};

template<class Rules>
using default_board_t = basic_board<typename rules_board<Rules>::type>;

PP_TTI_STATIC_MEMBER(is_orthogonal_jumps, false)

template<class Board>
inline constexpr auto is_placeable_v = std::min(Board::width, Board::height) >= 1 and (Board::parity() or std::max(Board::width, Board::height) > 1);

template<class Board>
inline constexpr auto is_pushable_v = std::min(Board::width, Board::height) >= 2;

template<class Board>
inline constexpr auto is_jumpable_v = std::min(Board::width, Board::height) >= 3 and (Board::parity() or std::max(Board::width, Board::height) > 3);

PP_TTI_STATIC_MEMBER(initial_position_gap, 2)

PP_TTI_STATIC_MEMBER(is_long_ranged_king, false)

struct short_ranged_tag : std::false_type
{};

struct long_ranged_tag : std::true_type
{};

template<class Rules>
using king_range_category_t = std::conditional_t<
        is_long_ranged_king_v<Rules>,
        long_ranged_tag,
        short_ranged_tag>;

PP_TTI_STATIC_MEMBER(is_land_behind_piece, false)
PP_TTI_STATIC_MEMBER(is_halt_behind_king, false)
PP_TTI_STATIC_MEMBER(is_backward_pawn_jump, false)
PP_TTI_STATIC_MEMBER(is_superior_rank_jump, false)
PP_TTI_STATIC_MEMBER(is_passing_promotion, false)
PP_TTI_STATIC_MEMBER(is_passing_capture, false)

template<class Rules>
inline constexpr auto is_reverse_king_jump_v = is_long_ranged_king_v<Rules> and is_passing_capture_v<Rules>;

template<class Rules>
inline constexpr auto large_jump_v =
        ((is_orthogonal_jumps_v<Rules> and is_backward_pawn_jump_v<Rules>) or
         (is_orthogonal_jumps_v<Rules> and is_reverse_king_jump_v<Rules>) or
         (is_reverse_king_jump_v<Rules> and is_backward_pawn_jump_v<Rules>))
                ? 3
                : 4;

template<class Rules>
inline constexpr auto is_unambiguous_pawn_jump_v =
        not(is_backward_pawn_jump_v<Rules> or is_passing_promotion_v<Rules> or
            (is_orthogonal_jumps_v<Rules> and is_reverse_king_jump_v<Rules>));

PP_TTI_STATIC_MEMBER(is_quantity_precedence, false)
PP_TTI_STATIC_MEMBER(is_contents_precedence, false)
PP_TTI_STATIC_MEMBER(is_modality_precedence, false)
PP_TTI_STATIC_MEMBER(is_ordering_precedence, false)

inline constexpr auto trivial_precedence_c = [](auto&&) {
        return std::make_tuple();
};

PP_TTI_STATIC_MEMBER(precedence, trivial_precedence_c)

template<class Rules>
inline constexpr auto is_trivial_precedence_v = std::same_as<
        decltype(precedence_v<Rules>),
        decltype(trivial_precedence_c)>;

template<class Action, class Rules = rules_t<Action>, auto Order = precedence_v<Rules>>
struct precedence
{
        Action const& m_action;

        constexpr auto operator<=>(precedence const& other) const noexcept
        {
                return Order(this->m_action) <=>
                       Order(other.m_action);
        }
};

template<class Action>
precedence(Action) -> precedence<Action, rules_t<Action>, precedence_v<rules_t<Action>>>;

inline constexpr auto to_precedence = [](auto&& action) {
        return precedence{std::forward<decltype(action)>(action)};
};

struct keep_duplicates_tag : std::false_type
{};

struct drop_duplicates_tag : std::true_type
{};

PP_TTI_STATIC_MEMBER(max_same_king_move, 0)

template<class Rules>
inline constexpr auto is_restricted_king_move_v = max_same_king_move_v<Rules> != 0;

PP_TTI_STATIC_MEMBER(max_reversible_moves, 0)

template<class Rules>
inline constexpr auto is_restricted_reversible_moves_v = max_reversible_moves_v<Rules> != 0;

PP_TTI_STATIC_MEMBER(pushsep, '-')
PP_TTI_STATIC_MEMBER(jumpsep, 'x')

PP_TTI_STATIC_MEMBER(is_algebraic_notation, false)

enum class notation : std::uint8_t
{
        /* zero is reserved */
        algebraic = 1,
        numeric   = 2,
};

template<class Rules>
inline constexpr auto notation_v =
        is_algebraic_notation_v<Rules> ? notation::algebraic : notation::numeric;

PP_TTI_STATIC_MEMBER(pawn_move_directions, (directions_c<direction::NE, direction::NW>))
PP_TTI_STATIC_MEMBER(pawn_jump_directions, (directions_c<direction::NE, direction::NW>))
PP_TTI_STATIC_MEMBER(king_move_directions, (directions_c<direction::NE, direction::NW, direction::SW, direction::SE>))
PP_TTI_STATIC_MEMBER(king_jump_directions, (directions_c<direction::NE, direction::NW, direction::SW, direction::SE>))

} // namespace dctl::core

#endif // DCTL_CORE_RULES_TYPE_TRAITS_HPP
