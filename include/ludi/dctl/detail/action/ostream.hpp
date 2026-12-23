//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_ACTION_OSTREAM_HPP
#define LUDI_DCTL_DETAIL_ACTION_OSTREAM_HPP

#include <ludi/dctl/detail/action/basic_action.hpp> // basic_action
#include <ludi/dctl/detail/rules/basic_rules.hpp>   // notation
#include <ludi/dctl/detail/util/type_traits.hpp>    // board_t, rules_t
#include <ludi/geom/labels.hpp>                     // to_algebraic, to_numeric
#include <ludi/geom/square.hpp>                     // square
#include <cassert>                                  // assert
#include <format>                                   // format
#include <ios>                                      // ios_base
#include <ostream>                                  // basic_ostream
#include <sstream>                                  // stringstream
#include <stdexcept>                                // runtime_error
#include <utility>                                  // to_underlying

namespace ludi::dctl {

class setpushsep
{
        char m_iword;

public:
        explicit setpushsep(char c) noexcept
                : m_iword{c}
        {}

        [[nodiscard]] auto iword() const noexcept
        {
                return m_iword;
        }

        static auto index()
        {
                static auto const i = std::ios_base::xalloc();
                return i;
        }
};

inline auto operator<<(std::ios_base& str, setpushsep const& manip) -> auto&
{
        str.iword(ludi::dctl::setpushsep::index()) = static_cast<unsigned char>(manip.iword());
        return str;
}

class setjumpsep
{
        char m_iword;

public:
        explicit setjumpsep(char c) noexcept
                : m_iword{c}
        {}

        [[nodiscard]] auto iword() const noexcept
        {
                return m_iword;
        }

        static auto index()
        {
                static auto const i = std::ios_base::xalloc();
                return i;
        }
};

inline auto operator<<(std::ios_base& str, setjumpsep const& manip) -> auto&
{
        str.iword(ludi::dctl::setjumpsep::index()) = static_cast<unsigned char>(manip.iword());
        return str;
}

namespace detail {

template<class Action>
auto separator(std::ios_base& str, Action const& a)
{
        using rules_type = rules_t<Action>;
        if (a.is_jump()) {
                if (auto const iword = str.iword(setpushsep::index()); iword) {
                        return static_cast<char>(iword);
                }
                return rules_type::jumpsep;
        }
        if (auto const iword = str.iword(setpushsep::index()); iword) {
                return static_cast<char>(iword);
        }
        return rules_type::pushsep;
}

inline auto setnotation()
{
        static auto const i = std::ios_base::xalloc();
        return i;
}

template<class Action>
auto getnotation(std::ios_base& str, Action const&)
{
        using rules_type = rules_t<Action>;
        if (auto const iword = str.iword(setnotation()); iword) {
                return static_cast<notation>(iword);
        }
        return rules_type::notation;
}

template<class CharT, class Traits, class Action>
auto print_algebraic(std::basic_ostream<CharT, Traits>& ostr, Action const& a) -> auto&
{
        ostr << ludi::geom::to_algebraic(static_cast<ludi::geom::square>(a.from()));
        ostr << separator(ostr, a);
        ostr << ludi::geom::to_algebraic(static_cast<ludi::geom::square>(a.dest()));
        return ostr;
}

template<class CharT, class Traits, class Action>
auto print_numeric(std::basic_ostream<CharT, Traits>& ostr, Action const& a) -> auto&
{
        using board_type = board_t<Action>;
        ostr << std::format("{:02}", ludi::geom::to_numeric(board_type::spec, static_cast<ludi::geom::square>(a.from())));
        ostr << separator(ostr, a);
        ostr << std::format("{:02}", ludi::geom::to_numeric(board_type::spec, static_cast<ludi::geom::square>(a.dest())));
        return ostr;
}

} // namespace detail

template<class Action>
auto str_algebraic(Action const& a)
{
        std::stringstream sstr;
        detail::print_algebraic(sstr, a);
        return sstr.str();
}

template<class Action>
auto str_numeric(Action const& a)
{
        std::stringstream sstr;
        detail::print_numeric(sstr, a);
        return sstr.str();
}

template<class CharT, class Traits, class Rules, class Board>
auto operator<<(std::basic_ostream<CharT, Traits>& ostr, basic_action<Rules, Board> const& a) -> auto&
{
        switch (detail::getnotation(ostr, a)) {
                case notation::algebraic:
                        return detail::print_algebraic(ostr, a);
                case notation::numeric:
                        return detail::print_numeric(ostr, a);
                default:
                        throw std::runtime_error("Invalid notation");
        }
}

inline auto algebraic(std::ios_base& str) -> auto&
{
        str.iword(detail::setnotation()) = std::to_underlying(notation::algebraic);
        return str;
}

inline auto numeric(std::ios_base& str) -> auto&
{
        str.iword(detail::setnotation()) = std::to_underlying(notation::numeric);
        return str;
}

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_ACTION_OSTREAM_HPP
