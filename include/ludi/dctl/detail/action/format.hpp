//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_ACTION_FORMAT_HPP
#define LUDI_DCTL_DETAIL_ACTION_FORMAT_HPP

#include <ludi/dctl/detail/action/basic_action.hpp> // basic_action
#include <ludi/dctl/detail/rules/basic_rules.hpp>   // notation
#include <ludi/geom/labels.hpp>                     // to_algebraic, to_numeric
#include <ludi/geom/point.hpp>                      // point
#include <format>                                   // format_error, format_to, formatter

// An action renders as its first and its last square, a jump's apart from a push's by the rules' separators. The letters
// are those of ludi-geom's labels: a for algebraic and n for numeric, and none for what the rules prescribe.
template<class Rules, class Board>
// NOLINTNEXTLINE(bugprone-std-namespace-modification): permitted by [namespace.std]/2 for a program-defined type
struct std::formatter<ludi::dctl::basic_action<Rules, Board>>
{
        ludi::dctl::notation notation = Rules::notation;

        constexpr auto parse(auto& ctx)
        {
                auto it = ctx.begin();
                switch (it == ctx.end() ? '}' : *it) {
                        case '}':
                                return it;
                        case 'a':
                                notation = ludi::dctl::notation::algebraic;
                                break;
                        case 'n':
                                notation = ludi::dctl::notation::numeric;
                                break;
                        default:
                                throw std::format_error("an action's format spec is a or n");
                }
                ++it;
                if (it != ctx.end() and *it != '}') {
                        throw std::format_error("an action's format spec is a single letter");
                }
                return it;
        }

        auto format(ludi::dctl::basic_action<Rules, Board> const& a, auto& ctx) const
        {
                auto const from      = static_cast<ludi::geom::point>(a.from());
                auto const dest      = static_cast<ludi::geom::point>(a.dest());
                auto const separator = a.is_jump() ? Rules::jumpsep : Rules::pushsep;
                if (notation == ludi::dctl::notation::algebraic) {
                        return std::format_to(ctx.out(), "{}{}{}", ludi::geom::to_algebraic(from), separator, ludi::geom::to_algebraic(dest));
                }
                return std::format_to(ctx.out(), "{:02}{}{:02}", ludi::geom::to_numeric(Board::spec, from), separator, ludi::geom::to_numeric(Board::spec, dest));
        }
};

#endif // LUDI_DCTL_DETAIL_ACTION_FORMAT_HPP
