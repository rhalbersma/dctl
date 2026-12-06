//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_KILLER_HPP
#define DCTL_CORE_RULES_KILLER_HPP

#include <dctl/core/rules/rules.hpp> // rules

namespace dctl::core {

// The parent rules, under which a capture halts on the square behind a captured king.
[[nodiscard]] constexpr auto with_halt_behind_king(rules parent) noexcept
        -> rules
{
        parent.is_halt_behind_king = true;
        return parent;
}

} // namespace dctl::core

#endif // DCTL_CORE_RULES_KILLER_HPP
