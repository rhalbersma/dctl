//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_UI_HUB_LINE_HPP
#define LUDI_DCTL_DETAIL_UI_HUB_LINE_HPP

#include <algorithm>   // find, min
#include <optional>    // nullopt, optional
#include <string>      // string
#include <string_view> // string_view
#include <utility>     // pair
#include <vector>      // vector

namespace ludi::dctl::hub {

// A line of the Hub protocol, version 2: a command, and arguments that are a name with a value, name=value, or a name
// alone, whose value is empty. A value between double quotes may hold spaces. It refers to the text it was read from.
// https://github.com/rhalbersma/hub/blob/master/protocol.txt
class line
{
        std::string_view m_command;
        std::vector<std::pair<std::string_view, std::string_view>> m_arguments;

        static constexpr auto space = std::string_view(" \t\r\n");

        // Takes the text up to any of the characters off its front.
        [[nodiscard]] static constexpr auto take_until(std::string_view& text, std::string_view characters)
                -> std::string_view
        {
                auto const word = text.substr(0, text.find_first_of(characters));
                text.remove_prefix(word.size());
                return word;
        }

        static constexpr void skip_space(std::string_view& text)
        {
                text.remove_prefix(std::min(text.find_first_not_of(space), text.size()));
        }

        [[nodiscard]] static constexpr auto take_value(std::string_view& text)
                -> std::string_view
        {
                if (not text.starts_with('"')) {
                        return take_until(text, space);
                }
                text.remove_prefix(1);
                auto const value = take_until(text, "\"");
                text.remove_prefix(text.empty() ? 0 : 1);
                return value;
        }

public:
        [[nodiscard]] constexpr explicit line(std::string_view text)
        {
                skip_space(text);
                m_command = take_until(text, space);
                for (skip_space(text); not text.empty(); skip_space(text)) {
                        auto const name = take_until(text, " \t\r\n=");
                        auto value      = std::string_view();
                        if (text.starts_with('=')) {
                                text.remove_prefix(1);
                                value = take_value(text);
                        }
                        m_arguments.emplace_back(name, value);
                }
        }

        [[nodiscard]] constexpr auto command() const noexcept
                -> std::string_view
        {
                return m_command;
        }

        // The value of the first argument of a name.
        [[nodiscard]] constexpr auto find(std::string_view name) const
                -> std::optional<std::string_view>
        {
                auto const it = std::ranges::find(m_arguments, name, &std::pair<std::string_view, std::string_view>::first);
                return it != m_arguments.end() ? std::optional(it->second) : std::nullopt;
        }

        [[nodiscard]] constexpr auto contains(std::string_view name) const
                -> bool
        {
                return find(name).has_value();
        }
};

// A value as an argument spells it: between quotes where it is empty, or holds a space or an equals sign. The protocol has
// no way to write a quote within a value, so none is left.
[[nodiscard]] inline auto quoted(std::string_view value)
        -> std::string
{
        auto text = std::string(value);
        std::erase(text, '"');
        return text.empty() or text.find_first_of(" \t=") != std::string::npos ? '"' + text + '"' : text;
}

} // namespace ludi::dctl::hub

#endif // LUDI_DCTL_DETAIL_UI_HUB_LINE_HPP
