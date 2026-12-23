//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_STATE_OSTREAM_HPP
#define LUDI_DCTL_DETAIL_STATE_OSTREAM_HPP

#include <ludi/dctl/detail/state/basic_state.hpp>
#include <ludi/dctl/detail/ui/content.hpp> // content
#include <ludi/dctl/detail/ui/diagram.hpp> // diagram
#include <ludi/dctl/detail/ui/pdn/state.hpp>
#include <ludi/dctl/detail/util/type_traits.hpp> // board_t
#include <ludi/dctl/detail/variant.hpp>          // variant
#include <cassert>
#include <cstdint>   // uint8_t
#include <ios>       // ios_base
#include <ostream>   // basic_ostream
#include <stdexcept> // runtime_error
#include <utility>   // to_underlying

namespace ludi::dctl {
namespace detail {

enum class stateformat : std::uint8_t
{
        /* zero is reserved */
        diag = 1,
        fen  = 2,
};

inline auto setstateformat()
{
        static auto const i = std::ios_base::xalloc();
        return i;
}

inline auto getstateformat(std::ios_base& str)
{
        if (auto const iword = str.iword(setstateformat()); iword) {
                return static_cast<stateformat>(iword);
        }
        return stateformat::diag;
}

} // namespace detail

template<class CharT, class Traits, variant const& V>
auto operator<<(std::basic_ostream<CharT, Traits>& ostr, basic_state<V> const& s) -> auto& // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
{
        switch (detail::getstateformat(ostr)) {
                case detail::stateformat::diag:
                        return ostr << diagram<board_t<basic_state<V>>>{}([&](auto const n) { return content<pdn::token_set>(s, n); }); // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
                case detail::stateformat::fen:
                        return ostr << pdn::write<>{}(s);
                default:
                        throw std::runtime_error("Invalid stateformat");
        }
}

inline auto diag(std::ios_base& str) -> auto&
{
        str.iword(detail::setstateformat()) = std::to_underlying(detail::stateformat::diag);
        return str;
}

inline auto fen(std::ios_base& str) -> auto&
{
        str.iword(detail::setstateformat()) = std::to_underlying(detail::stateformat::fen);
        return str;
}

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_STATE_OSTREAM_HPP
