//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_STATE_FORMAT_HPP
#define LUDI_DCTL_DETAIL_STATE_FORMAT_HPP

#include <ludi/dctl/detail/state/basic_state.hpp> // basic_state
#include <ludi/dctl/detail/ui/diagram.hpp>        // diagram
#include <ludi/dctl/detail/ui/pdn/state.hpp>      // token_set, write
#include <ludi/dctl/detail/variant.hpp>           // variant
#include <ludi/geom/bit_board/format.hpp>         // IWYU pragma: keep; formatter
#include <format>                                 // format_error, format_to, formatter

// A state renders as a diagram of its board, the letter d saying so, and with the letter f as its FEN.
template<ludi::dctl::variant const& V>
// NOLINTNEXTLINE(bugprone-std-namespace-modification): permitted by [namespace.std]/2 for a program-defined type
struct std::formatter<ludi::dctl::basic_state<V>> // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
{
        char spec = 'd';

        constexpr auto parse(auto& ctx)
        {
                auto it = ctx.begin();
                switch (it == ctx.end() ? '}' : *it) {
                        case '}':
                                return it;
                        case 'd':
                        case 'f':
                                spec = *it++;
                                break;
                        default:
                                throw std::format_error("a state's format spec is d or f");
                }
                if (it != ctx.end() and *it != '}') {
                        throw std::format_error("a state's format spec is a single letter");
                }
                return it;
        }

        auto format(ludi::dctl::basic_state<V> const& s, auto& ctx) const // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
        {
                switch (spec) {
                        case 'f':
                                return std::format_to(ctx.out(), "{}", ludi::dctl::pdn::write<>()(s));
                        case 'd':
                        default:
                                return std::format_to(ctx.out(), "{}", ludi::dctl::diagram<ludi::dctl::pdn::token_set>(s));
                }
        }
};

#endif // LUDI_DCTL_DETAIL_STATE_FORMAT_HPP
