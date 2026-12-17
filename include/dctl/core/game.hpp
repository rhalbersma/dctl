//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_GAME_HPP
#define DCTL_CORE_GAME_HPP

#include <dctl/core/model/basic_transition.hpp> // basic_transition
#include <dctl/core/state/basic_state.hpp>      // basic_state
#include <dctl/core/state/color.hpp>            // color
#include <dctl/core/variant.hpp>                // variant

namespace dctl::core {

// What the end of play is worth: the side to move with no action left loses, or wins in a misère game.
struct objective
{
        bool is_misere = false;

        [[nodiscard]] friend auto operator==(objective const&, objective const&) -> bool = default;
};

namespace objectives {

inline constexpr auto standard = objective{};
inline constexpr auto giveaway = objective{.is_misere = true};

} // namespace objectives

// A game of draughts: a variant's transition and initial state, and an objective that scores where play ends.
template<variant const& V, objective O = objectives::standard>
class basic_game
{
public:
        using transition_type = basic_transition<V>; // NOLINT(readability-redundant-parentheses): clang-tidy 23 sees parentheses around a reference template argument
        using state_type      = basic_state<V>;      // NOLINT(readability-redundant-parentheses): clang-tidy 23 sees parentheses around a reference template argument

        [[nodiscard]] constexpr auto transition() const noexcept
                -> transition_type
        {
                return {};
        }

        [[nodiscard]] constexpr auto initial() const noexcept
                -> state_type
        {
                return state_type::initial();
        }

        [[nodiscard]] constexpr auto is_terminal(state_type const& s) const noexcept
                -> bool
        {
                return transition().empty(s);
        }

        [[nodiscard]] constexpr auto utility(state_type const& s, color p) const noexcept
                -> int
        {
                if (not is_terminal(s)) {
                        return 0;
                }
                return ((p == s.to_move()) != O.is_misere) ? -1 : +1;
        }
};

} // namespace dctl::core

#endif // DCTL_CORE_GAME_HPP
