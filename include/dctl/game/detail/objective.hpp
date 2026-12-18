//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_GAME_DETAIL_OBJECTIVE_HPP
#define DCTL_GAME_DETAIL_OBJECTIVE_HPP

namespace dctl {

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

} // namespace dctl

#endif // DCTL_GAME_DETAIL_OBJECTIVE_HPP
