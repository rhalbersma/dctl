//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_GAME_OBJECTIVE_HPP
#define LUDI_DCTL_DETAIL_GAME_OBJECTIVE_HPP

#include <cstdint> // uint8_t

namespace ludi::dctl {

enum class goal : std::uint8_t
{
        no_action_left, // the first side to run out of actions loses
        first_king,     // the first side to get a king wins, and running out of actions still loses
};

// What a game is played for. In a misère game, whoever would win loses instead.
struct objective
{
        dctl::goal goal = goal::no_action_left;
        bool is_misere  = false;

        [[nodiscard]] friend auto operator==(objective const&, objective const&) -> bool = default;
};

namespace objectives {

inline constexpr auto standard     = objective();
inline constexpr auto giveaway     = objective{.is_misere = true};
inline constexpr auto breakthrough = objective{.goal = goal::first_king};

} // namespace objectives

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_GAME_OBJECTIVE_HPP
