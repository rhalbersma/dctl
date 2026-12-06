//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_TYPE_TRAITS_HPP
#define DCTL_CORE_RULES_TYPE_TRAITS_HPP

#include <dctl/core/board/basic_board.hpp> // basic_board
#include <dctl/core/board/board.hpp>       // board, boards
#include <dctl/util/type_traits.hpp>       // rules_t
#include <algorithm>                       // min, max
#include <type_traits>                     // false_type, true_type
#include <utility>                         // forward

namespace dctl::core {

// The board a rules type is played on, else the 8x8 board that most rules are played on.
template<class Rules>
inline constexpr board rules_board_v = boards::checkers;

template<class Rules>
using default_board_t = basic_board<rules_board_v<Rules>>;

template<class Board>
inline constexpr auto is_placeable_v = std::min(Board::width, Board::height) >= 1 and (Board::parity() or std::max(Board::width, Board::height) > 1);

template<class Board>
inline constexpr auto is_pushable_v = std::min(Board::width, Board::height) >= 2;

template<class Board>
inline constexpr auto is_jumpable_v = std::min(Board::width, Board::height) >= 3 and (Board::parity() or std::max(Board::width, Board::height) > 3);

template<class Action, class Rules = rules_t<Action>, auto Order = Rules::precedence>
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
precedence(Action) -> precedence<Action, rules_t<Action>, rules_t<Action>::precedence>;

inline constexpr auto to_precedence = [](auto&& action) {
        return precedence{std::forward<decltype(action)>(action)};
};

struct keep_duplicates_tag : std::false_type
{};

struct drop_duplicates_tag : std::true_type
{};

} // namespace dctl::core

#endif // DCTL_CORE_RULES_TYPE_TRAITS_HPP
