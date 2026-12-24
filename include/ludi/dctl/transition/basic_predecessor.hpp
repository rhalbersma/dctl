//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_TRANSITION_BASIC_PREDECESSOR_HPP
#define LUDI_DCTL_TRANSITION_BASIC_PREDECESSOR_HPP

#include <ludi/dctl/detail/action/basic_action.hpp>              // basic_action
#include <ludi/dctl/detail/state/basic_state.hpp>                // basic_state
#include <ludi/dctl/detail/transition/container.hpp>             // default_container
#include <ludi/dctl/transition/detail/predecessor_generator.hpp> // predecessor_generator
#include <ludi/dctl/detail/util/type_traits.hpp>                 // board_t, rules_t
#include <ludi/dctl/detail/variant.hpp>                          // variant
#include <concepts>                                              // predicate
#include <cstddef>                                               // size_t

namespace ludi::dctl {

// The quiet moves that lead into a variant's states, retracted by the side not to move, and the state each comes from.
template<variant const& V>
class basic_predecessor
{
        using generator = detail::predecessor_generator;

public:
        using state_type  = basic_state<V>; // NOLINT(readability-redundant-parentheses): clang-tidy 23 sees parentheses around a reference template argument
        using action_type = basic_action<rules_t<state_type>, board_t<state_type>>;

        [[nodiscard]] static constexpr auto actions(state_type const& s)
                -> default_container<action_type>
        {
                return generator::generate(s);
        }

        // Whether a predicate holds for every retraction, in the order of actions(s), up to the first one it fails for.
        [[nodiscard]] static constexpr auto all_of(state_type const& s, std::predicate<action_type const&> auto pred)
                -> bool
        {
                return generator::all_of(s, pred);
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

        [[nodiscard]] static constexpr auto result(state_type const& s, action_type const& a) noexcept
                -> state_type
        {
                auto t = s;
                t.retract(a);
                return t;
        }
};

} // namespace ludi::dctl

#endif // LUDI_DCTL_TRANSITION_BASIC_PREDECESSOR_HPP
