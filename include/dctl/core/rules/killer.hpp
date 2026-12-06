//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_KILLER_HPP
#define DCTL_CORE_RULES_KILLER_HPP

#include <dctl/core/board/board.hpp>       // board
#include <dctl/core/rules/basic_rules.hpp> // basic_rules
#include <dctl/core/rules/rules.hpp>       // rules
#include <dctl/core/rules/type_traits.hpp> // rules_board_v

namespace dctl::core {

// The parent rules, under which a capture halts on the square behind a captured king.
[[nodiscard]] constexpr auto with_halt_behind_king(rules parent) noexcept
        -> rules
{
        parent.is_halt_behind_king = true;
        return parent;
}

template<class Parent>
struct killer :
        basic_rules<with_halt_behind_king(Parent::spec)>
{};

template<class Parent>
inline constexpr board rules_board_v<killer<Parent>> = rules_board_v<Parent>;

} // namespace dctl::core

#endif // DCTL_CORE_RULES_KILLER_HPP
