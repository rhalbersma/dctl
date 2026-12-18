//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_TRANSITION_BASIC_PREDECESSOR_HPP
#define DCTL_TRANSITION_BASIC_PREDECESSOR_HPP

#include <dctl/detail/action/basic_action.hpp>              // basic_action
#include <dctl/detail/state/basic_state.hpp>                // basic_state
#include <dctl/detail/transition/container.hpp>             // default_container
#include <dctl/detail/util/type_traits.hpp>                 // board_t, rules_t
#include <dctl/detail/variant.hpp>                          // variant
#include <dctl/transition/detail/predecessor_generator.hpp> // predecessor_generator
#include <cstddef>                                          // size_t

namespace dctl {

// The quiet moves that lead into a variant's states, retracted by the side not to move, and the state each comes from.
template<variant const& V>
class basic_predecessor
{
        using generator = detail::predecessor_generator;

public:
        using state_type  = basic_state<V>; // NOLINT(readability-redundant-parentheses): clang-tidy 23 sees parentheses around a reference template argument
        using action_type = basic_action<rules_t<state_type>, board_t<state_type>>;

        [[nodiscard]] static constexpr auto generate(state_type const& s)
                -> default_container<action_type>
        {
                return generator::generate(s);
        }

        [[nodiscard]] static constexpr auto size(state_type const& s) noexcept
                -> std::size_t
        {
                return static_cast<std::size_t>(generator::count(s));
        }

        [[nodiscard]] static constexpr auto empty(state_type const& s) noexcept
                -> bool
        {
                return not generator::detect(s);
        }

        [[nodiscard]] static constexpr auto apply(state_type const& s, action_type const& a) noexcept
                -> state_type
        {
                auto t = s;
                t.retract(a);
                return t;
        }
};

} // namespace dctl

#endif // DCTL_TRANSITION_BASIC_PREDECESSOR_HPP
