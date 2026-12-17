//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_MODEL_BASIC_TRANSITION_HPP
#define DCTL_CORE_MODEL_BASIC_TRANSITION_HPP

#include <dctl/core/action/basic_action.hpp> // basic_action
#include <dctl/core/model/basic_model.hpp>   // basic_model
#include <dctl/core/model/container.hpp>     // default_container
#include <dctl/core/model/successor.hpp>     // successor
#include <dctl/core/rules/type_traits.hpp>   // drop_duplicates_tag
#include <dctl/core/state/basic_state.hpp>   // basic_state
#include <dctl/core/variant.hpp>             // variant
#include <dctl/util/type_traits.hpp>         // board_t, rules_t
#include <cstddef>                           // size_t

namespace dctl::core {

// The legal actions of a variant's states, with duplicate captures kept or dropped, and the state each one leads to.
template<variant const& V, class DuplicatesPolicy = drop_duplicates_tag>
class basic_transition
{
        using model = basic_model<DuplicatesPolicy>;

public:
        using state_type  = basic_state<V>; // NOLINT(readability-redundant-parentheses): clang-tidy 23 sees parentheses around a reference template argument
        using action_type = basic_action<rules_t<state_type>, board_t<state_type>>;

        [[nodiscard]] constexpr auto generate(state_type const& s) const
                -> default_container<action_type>
        {
                return model::generate(s);
        }

        [[nodiscard]] constexpr auto size(state_type const& s) const
                -> std::size_t
        {
                return static_cast<std::size_t>(model::count(s));
        }

        [[nodiscard]] constexpr auto empty(state_type const& s) const noexcept
                -> bool
        {
                return not model::detect(s);
        }

        [[nodiscard]] constexpr auto apply(state_type const& s, action_type const& a) const noexcept
                -> state_type
        {
                return successor(s, a);
        }
};

// The transition over a state's variant that a move generator's duplicate policy picks.
template<class State, class DuplicatesPolicy>
[[nodiscard]] constexpr auto transition_for(basic_model<DuplicatesPolicy> /* model */) noexcept
        -> basic_transition<State::spec, DuplicatesPolicy>
{
        return {};
}

} // namespace dctl::core

#endif // DCTL_CORE_MODEL_BASIC_TRANSITION_HPP
