//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_UI_SCANNER_HPP
#define LUDI_DCTL_DETAIL_UI_SCANNER_HPP

#include <algorithm>   // min
#include <charconv>    // from_chars
#include <cstddef>     // size_t
#include <string_view> // string_view

namespace ludi::dctl::detail {

// Reads characters and numbers off the front of a text, passing over the white space before each.
class scanner
{
        std::string_view m_text;

        constexpr void skip_space() noexcept
        {
                m_text.remove_prefix(std::min(m_text.find_first_not_of(" \t\n\v\f\r"), m_text.size()));
        }

public:
        constexpr explicit scanner(std::string_view text) noexcept
                : m_text(text)
        {
                skip_space();
        }

        [[nodiscard]] constexpr auto empty() const noexcept
                -> bool
        {
                return m_text.empty();
        }

        // The next character, left in place; a null one at the end.
        [[nodiscard]] constexpr auto peek() const noexcept
                -> char
        {
                return empty() ? '\0' : m_text.front();
        }

        // The next character; a null one at the end.
        constexpr auto next() noexcept
                -> char
        {
                auto const ch = peek();
                if (not empty()) {
                        m_text.remove_prefix(1);
                        skip_space();
                }
                return ch;
        }

        // The number that comes next, or zero where none does.
        template<class T>
        constexpr auto number() noexcept
                -> T
        {
                auto value      = T{0};
                auto const last = std::from_chars(m_text.data(), m_text.data() + m_text.size(), value).ptr;
                m_text.remove_prefix(static_cast<std::size_t>(last - m_text.data()));
                skip_space();
                return value;
        }
};

} // namespace ludi::dctl::detail

#endif // LUDI_DCTL_DETAIL_UI_SCANNER_HPP
