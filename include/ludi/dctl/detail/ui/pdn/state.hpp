//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_UI_PDN_STATE_HPP
#define LUDI_DCTL_DETAIL_UI_PDN_STATE_HPP

#include <ludi/dctl/detail/board/basic_board.hpp> // basic_board
#include <ludi/dctl/detail/board/mask.hpp>        // basic_mask
#include <ludi/dctl/detail/rules/basic_rules.hpp> // basic_rules
#include <ludi/dctl/detail/state/basic_state.hpp>
#include <ludi/dctl/detail/state/color.hpp>
#include <ludi/dctl/detail/state/piece.hpp>
#include <ludi/dctl/detail/ui/basic_token_set.hpp> // basic_token_set
#include <ludi/dctl/detail/ui/color.hpp>           // read_color, write_color
#include <ludi/dctl/detail/util/type_traits.hpp>   // set_t
#include <ludi/dctl/detail/variant.hpp>            // variant
#include <array>                                   // array
#include <cassert>                                 // assert
#include <cctype>                                  // isdigit
#include <cstddef>                                 // size_t
#include <sstream>                                 // stringstream
#include <string>                                  // string
#include <utility>                                 // to_underlying

namespace ludi::dctl::pdn {

struct token_set :
        public basic_token_set<'B', 'W', '.'>
{
        static constexpr auto king  = 'K';
        static constexpr auto colon = ':';
        static constexpr auto comma = ',';
};

template<variant const& V, class Token = token_set>
struct read
{
        using Rules = basic_rules<V.rules>; // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
        using Board = basic_board<V.board>; // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized

        constexpr auto operator()(std::string const& s) const
                -> basic_state<V> // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
        {
                using set_type      = set_t<basic_mask<Board>>;
                auto by_color_piece = std::array<std::array<set_type, 2>, 2>{};
                auto p_side         = color::black;

                assert(by_color_piece[0][0].empty());
                assert(by_color_piece[0][1].empty());
                assert(by_color_piece[1][0].empty());
                assert(by_color_piece[1][1].empty());

                // do not attempt to parse empty strings
                if (s.empty()) {
                        return {{by_color_piece[0][0], by_color_piece[1][0], by_color_piece[0][1], by_color_piece[1][1]}, p_side};
                }

                auto setup_color = p_side;
                auto setup_piece = piece::pawn;

                std::stringstream sstr(s);
                char ch;
                std::size_t sq;

                for (sstr >> ch; sstr; sstr >> ch) {
                        switch (std::toupper(ch)) {
                                case Token::black:
                                case Token::white:
                                        p_side = read_color<Token>(ch);
                                        break;
                                case Token::colon:
                                        sstr >> ch;
                                        setup_color = read_color<Token>(ch);
                                        break;
                                case Token::king: // setup king
                                        setup_piece = piece::king;
                                        break;
                                default:
                                        if (std::isdigit(ch) != 0) {
                                                sstr.putback(ch);
                                                sstr >> sq; // read square
                                                // assert(Board::is_valid(sq - 1));
                                                auto const b = Board::embedding1(sq); // convert square to bit
                                                by_color_piece[std::to_underlying(setup_color)][std::to_underlying(setup_piece)].insert(b);
                                        }
                                        setup_piece = piece::pawn;
                                        break;
                        }
                }
                return {{by_color_piece[0][0], by_color_piece[1][0], by_color_piece[0][1], by_color_piece[1][1]}, p_side};
        }
};

template<class Token = token_set>
struct write
{
        template<class State>
        constexpr auto operator()(State const& s) const noexcept
        {
                using board_type = board_t<State>;

                std::stringstream sstr;
                sstr << write_color<Token>(s.to_move()); // side to move
                for (auto i = 0; i < 2; ++i) {
                        auto const c = i ? color::white : color::black;
                        if (not s.pieces(c).empty()) {
                                sstr << Token::colon;                        // colon
                                sstr << Token::color[std::to_underlying(c)]; // color tag
                        }
                        auto const bs = s.pieces(c);
                        auto n        = static_cast<std::size_t>(0);
                        for (auto const sq : bs) {
                                if (s.pieces(king_c).contains(sq)) {
                                        sstr << Token::king; // king tag
                                }
                                sstr << board_type::numeric1(sq); // square number
                                // if (p.is_counted(c) && p.index(c) == sq)
                                //         sstr << "^" << p.count(c);
                                if (++n != bs.size()) {       // still pieces remaining
                                        sstr << Token::comma; // comma separator
                                }
                        }
                }
                return sstr.str();
        }
};

} // namespace ludi::dctl::pdn

#endif // LUDI_DCTL_DETAIL_UI_PDN_STATE_HPP
