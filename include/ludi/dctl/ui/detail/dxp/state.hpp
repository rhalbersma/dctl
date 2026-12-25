//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_UI_DETAIL_DXP_STATE_HPP
#define LUDI_DCTL_UI_DETAIL_DXP_STATE_HPP

#include <ludi/dctl/detail/board/basic_board.hpp> // basic_board
#include <ludi/dctl/detail/board/mask.hpp>        // basic_mask
#include <ludi/dctl/detail/rules/basic_rules.hpp> // basic_rules
#include <ludi/dctl/detail/state/basic_state.hpp>
#include <ludi/dctl/detail/state/color.hpp>
#include <ludi/dctl/detail/ui/basic_token_set.hpp> // basic_token_set
#include <ludi/dctl/detail/ui/color.hpp>           // read_color, write_color
#include <ludi/dctl/detail/ui/diagram.hpp>         // diagram
#include <ludi/dctl/ui/detail/string.hpp>          // string
#include <ludi/dctl/detail/util/type_traits.hpp>   // set_t
#include <ludi/dctl/detail/variant.hpp>            // variant
#include <array>                                   // array
#include <cassert>                                 // assert
#include <cctype>                                  // islower, isupper, tolower, toupper
#include <sstream>                                 // stringstream
#include <string>                                  // string

namespace ludi::dctl::dxp::inline v1 {

using token_set = basic_token_set<'Z', 'W', 'e'>;

template<variant const& V, class Token = token_set>
struct read
{
        using Rules = basic_rules<V.rules>; // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
        using Board = basic_board<V.board>; // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized

        auto operator()(std::string const& s) const
                -> basic_state<V> // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
        {
                using mask_type = basic_mask<Board>;
                using set_type  = set_t<mask_type>;
                std::array<std::array<set_type, 2>, 2> by_color_piece{};
                auto p_side = color::black;

                assert(by_color_piece[0][0].empty());
                assert(by_color_piece[0][1].empty());
                assert(by_color_piece[1][0].empty());
                assert(by_color_piece[1][1].empty());

                // do not attempt to parse empty strings
                if (s.empty()) {
                        return {{by_color_piece[0][0], by_color_piece[1][0], by_color_piece[0][1], by_color_piece[1][1]}, p_side};
                }

                std::stringstream sstr(s);
                char ch;
                sstr >> ch;
                p_side = read_color<Token>(ch);

                for (auto const sq : mask_type::squares) {
                        sstr >> ch;
                        if (std::islower(ch) and ch == std::tolower(Token::black)) {
                                by_color_piece[0][0] |= sq;
                        } else if (std::isupper(ch) and ch == std::toupper(Token::black)) {
                                by_color_piece[0][1] |= sq;
                        } else if (std::islower(ch) and ch == std::tolower(Token::white)) {
                                by_color_piece[1][0] |= sq;
                        } else if (std::isupper(ch) and ch == std::toupper(Token::white)) {
                                by_color_piece[1][1] |= sq;
                        } else if (ch != Token::empty) {
                                assert(false);
                        }
                }
                return {{by_color_piece[0][0], by_color_piece[1][0], by_color_piece[0][1], by_color_piece[1][1]}, p_side};
        }
};

template<class Token = token_set>
struct write
{
        template<class State>
        auto operator()(State const& s) const
        {
                using board_type = board_t<State>;

                std::stringstream sstr;
                sstr << write_color<Token>(s.to_move());
                auto const pieces   = diagram<Token>(s);
                auto const occupied = pieces.squares();
                sstr << string<board_type>{}([&](auto const n) -> char { return occupied[n] ? pieces[n] : Token::empty; });
                sstr << '\n';
                return sstr.str();
        }
};

} // namespace ludi::dctl::dxp::inline v1

#endif // LUDI_DCTL_UI_DETAIL_DXP_STATE_HPP
