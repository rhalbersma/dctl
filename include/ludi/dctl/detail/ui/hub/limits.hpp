//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_UI_HUB_LIMITS_HPP
#define LUDI_DCTL_DETAIL_UI_HUB_LIMITS_HPP

#include <ludi/dctl/detail/ui/hub/line.hpp> // line
#include <algorithm>                        // max, min
#include <charconv>                         // from_chars
#include <chrono>                           // milliseconds, seconds
#include <cstddef>                          // size_t
#include <limits>                           // numeric_limits
#include <optional>                         // nullopt, optional
#include <string_view>                      // string_view
#include <system_error>                     // errc

namespace ludi::dctl::hub {

template<class T>
[[nodiscard]] auto read_number(std::string_view text)
        -> std::optional<T>
{
        auto value              = T();
        auto const [last, code] = std::from_chars(text.data(), text.data() + text.size(), value);
        return code == std::errc() and last == text.data() + text.size() ? std::optional(value) : std::nullopt;
}

// Some thirty years: longer than any search, and short enough to compare with a clock that counts nanoseconds.
inline constexpr auto max_time = std::chrono::seconds(1'000'000'000);

// Reads a real number of seconds, to the millisecond. A clock that has run out may be below zero, and counts as zero.
[[nodiscard]] inline auto read_seconds(std::string_view text)
        -> std::optional<std::chrono::milliseconds>
{
        constexpr auto base   = 10;
        constexpr auto digits = 3UZ;

        auto const is_negative = text.starts_with('-');
        text.remove_prefix(is_negative ? 1 : 0);
        auto const point    = std::min(text.find('.'), text.size());
        auto const whole    = text.substr(0, point);
        auto const fraction = text.substr(std::min(point + 1, text.size()));
        if (whole.empty() and fraction.empty()) {
                return std::nullopt;
        }
        auto const seconds = whole.empty() ? std::optional(0ULL) : read_number<unsigned long long>(whole);
        if (not seconds or fraction.find_first_not_of("0123456789") != std::string_view::npos) {
                return std::nullopt;
        }
        auto milliseconds = 0LL;
        for (auto i = 0UZ; i < digits; ++i) {
                milliseconds = (base * milliseconds) + (i < fraction.size() ? fraction[i] - '0' : 0);
        }
        auto const time = std::chrono::seconds(std::min<unsigned long long>(*seconds, max_time.count())) + std::chrono::milliseconds(milliseconds);
        return is_negative ? std::chrono::milliseconds::zero() : time;
}

// How far a search may go: whichever of the limits it comes to first. Without any, it goes on until it is told to stop.
struct limits
{
        static constexpr auto max_depth = 100;

        int depth                      = max_depth;
        std::size_t nodes              = std::numeric_limits<std::size_t>::max();
        std::chrono::milliseconds time = max_time;

        [[nodiscard]] friend auto operator==(limits const&, limits const&) -> bool = default;
};

// The time for one action, out of what is left for a number of them, each of which adds an increment first. One action
// never takes all that is left, as the clock runs on while a message is under way.
[[nodiscard]] constexpr auto time_per_action(std::chrono::milliseconds left, std::chrono::milliseconds increment, int num_actions) noexcept
        -> std::chrono::milliseconds
{
        auto const n = std::max(num_actions, 1);
        return std::min((left + (n - 1) * increment) / n, left * 9 / 10); // NOLINT(readability-magic-numbers): nine tenths
}

// Reads what a level command allows; there is none where a number is not one.
[[nodiscard]] inline auto read_limits(line const& l)
        -> std::optional<limits>
{
        // How many more actions a game is taken to last where the level does not say.
        constexpr auto default_num_actions = 30;

        auto result = limits();
        auto valid  = true;

        // Hands the value of an argument that is there to a function, as what read makes of it.
        auto const with = [&](std::string_view name, auto read, auto use) -> void {
                if (auto const text = l.find(name); text) {
                        auto const value = read(*text);
                        valid            = valid and value.has_value();
                        if (value) {
                                use(*value);
                        }
                }
        };

        with("depth", read_number<int>, [&](int n) -> void { result.depth = std::clamp(n, 1, limits::max_depth); });
        with("nodes", read_number<std::size_t>, [&](std::size_t n) -> void { result.nodes = n; });
        with("move-time", read_seconds, [&](auto t) -> void { result.time = t; });

        auto num_actions = default_num_actions;
        auto increment   = std::chrono::milliseconds::zero();
        with("moves", read_number<int>, [&](int n) -> void { num_actions = n; });
        with("inc", read_seconds, [&](auto t) -> void { increment = t; });
        with("time", read_seconds, [&](auto t) -> void { result.time = std::min(result.time, time_per_action(t, increment, num_actions)); });
        return valid ? std::optional(result) : std::nullopt;
}

} // namespace ludi::dctl::hub

#endif // LUDI_DCTL_DETAIL_UI_HUB_LIMITS_HPP
