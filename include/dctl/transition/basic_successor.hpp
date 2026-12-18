//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_TRANSITION_BASIC_SUCCESSOR_HPP
#define DCTL_TRANSITION_BASIC_SUCCESSOR_HPP

#include <dctl/action/basic_action.hpp>                   // basic_action
#include <dctl/rules/type_traits.hpp>                     // drop_duplicates_tag
#include <dctl/state/basic_state.hpp>                     // basic_state
#include <dctl/transition/container.hpp>                  // default_container
#include <dctl/transition/detail/successor_generator.hpp> // successor_generator
#include <dctl/util/type_traits.hpp>                      // board_t, rules_t
#include <dctl/variant.hpp>                               // variant
#include <cstddef>                                        // size_t

namespace dctl {

// The legal actions of a variant's states, with duplicate captures kept or dropped, and the state each one leads to.
template<variant const& V, class DuplicatesPolicy = drop_duplicates_tag>
class basic_successor
{
        using generator = detail::successor_generator<DuplicatesPolicy>;

public:
        using state_type  = basic_state<V>; // NOLINT(readability-redundant-parentheses): clang-tidy 23 sees parentheses around a reference template argument
        using action_type = basic_action<rules_t<state_type>, board_t<state_type>>;

        [[nodiscard]] static constexpr auto generate(state_type const& s)
                -> default_container<action_type>
        {
                return generator::generate(s);
        }

        [[nodiscard]] static constexpr auto size(state_type const& s)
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
                t.make(a);
                return t;
        }
};

} // namespace dctl

#endif // DCTL_TRANSITION_BASIC_SUCCESSOR_HPP
