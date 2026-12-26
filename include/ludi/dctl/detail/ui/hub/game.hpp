//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_UI_HUB_GAME_HPP
#define LUDI_DCTL_DETAIL_UI_HUB_GAME_HPP

#include <ludi/dctl/detail/search/objective.hpp> // goal, search_objective
#include <ludi/dctl/detail/variant.hpp>          // variants
#include <concepts>                              // convertible_to
#include <string_view>                           // string_view

namespace ludi::dctl::hub {

// A variant that is played for an objective, under the one name that the protocol has for the two.
template<class T>
concept game = requires {
        { T::name } -> std::convertible_to<std::string_view>;
        { T::variant } -> std::convertible_to<dctl::variant>;
        { T::objective } -> std::convertible_to<search_objective>;
};

namespace games {

// The protocol's own.

struct normal
{
        static constexpr auto name           = std::string_view("normal");
        static constexpr auto const& variant = variants::international;
        static constexpr auto objective      = search_objective();
};

struct killer
{
        static constexpr auto name           = std::string_view("killer");
        static constexpr auto const& variant = variants::killer;
        static constexpr auto objective      = search_objective();
};

struct breakthrough
{
        static constexpr auto name           = std::string_view("bt");
        static constexpr auto const& variant = variants::international;
        static constexpr auto objective      = search_objective{.goal = goal::kingscourt};
};

struct frisian
{
        static constexpr auto name           = std::string_view("frisian");
        static constexpr auto const& variant = variants::frisian;
        static constexpr auto objective      = search_objective();
};

struct losing
{
        static constexpr auto name           = std::string_view("losing");
        static constexpr auto const& variant = variants::international;
        static constexpr auto objective      = search_objective{.is_misere = true};
};

} // namespace games
} // namespace ludi::dctl::hub

#endif // LUDI_DCTL_DETAIL_UI_HUB_GAME_HPP
