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
#include <ludi/dctl/detail/state/most_recently_pushed_king.hpp> // most_recently_pushed_king
#include <ludi/dctl/detail/state/piece.hpp>
#include <ludi/dctl/detail/ui/basic_token_set.hpp> // basic_token_set
#include <ludi/dctl/detail/ui/color.hpp>           // read_color, write_color
#include <ludi/dctl/detail/ui/scanner.hpp>         // scanner
#include <ludi/dctl/detail/util/type_traits.hpp>   // set_t
#include <ludi/dctl/detail/variant.hpp>            // variant
#include <ludi/geom/labels.hpp>                    // from_numeric, to_numeric
#include <ludi/geom/point.hpp>                     // point
#include <array>                                   // array
#include <cassert>                                 // assert
#include <cctype>                                  // isdigit
#include <cstddef>                                 // size_t
#include <format>                                  // format_to
#include <iterator>                                // back_inserter
#include <string>                                  // string
#include <string_view>                             // string_view
#include <type_traits>                             // conditional_t
#include <utility>                                 // to_underlying
#include <variant>                                 // monostate

namespace ludi::dctl::pdn {

struct token_set :
        public basic_token_set<'B', 'W', '.'>
{
        static constexpr auto king  = 'K';
        static constexpr auto colon = ':';
        static constexpr auto comma = ',';
        static constexpr auto count = '^'; // the moves in a row a king has made, after its square
};

template<variant const& V, class Token = token_set>
struct read
{
        using Rules = basic_rules<V.rules>; // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
        using Board = basic_board<V.board>; // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized

        constexpr auto operator()(std::string_view s) const
                -> basic_state<V> // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
        {
                using set_type      = set_t<basic_mask<Board>>;
                auto by_color_piece = std::array<std::array<set_type, 2>, 2>{};
                auto p_side         = color::black;
                auto pushed_king    = std::conditional_t<Rules::is_restricted_king_move, most_recently_pushed_king<Rules, Board>, std::monostate>(); // NOLINT(misc-const-correctness): set where the rules count king moves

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

                auto text = detail::scanner(s);
                while (not text.empty()) {
                        auto const ch = text.peek();
                        if (std::isdigit(static_cast<unsigned char>(ch)) == 0) {
                                text.next();
                        }
                        switch (std::toupper(static_cast<unsigned char>(ch))) {
                                case Token::black:
                                case Token::white:
                                        p_side = read_color<Token>(ch);
                                        break;
                                case Token::colon:
                                        setup_color = read_color<Token>(text.next());
                                        break;
                                case Token::king: // setup king
                                        setup_piece = piece::king;
                                        break;
                                default:
                                        if (std::isdigit(static_cast<unsigned char>(ch)) != 0) {
                                                auto const square = square_t<basic_mask<Board>>(ludi::geom::from_numeric(Board::spec, text.number<std::size_t>()));
                                                by_color_piece[std::to_underlying(setup_color)][std::to_underlying(setup_piece)] |= square;
                                                if constexpr (Rules::is_restricted_king_move) {
                                                        if (text.peek() == Token::count) {
                                                                text.next();
                                                                pushed_king.set(setup_color, square, text.number<int>());
                                                        }
                                                }
                                        }
                                        setup_piece = piece::pawn;
                                        break;
                        }
                }
                auto const position = typename basic_state<V>::position_type({by_color_piece[0][0], by_color_piece[1][0], by_color_piece[0][1], by_color_piece[1][1]}); // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
                if constexpr (Rules::is_restricted_king_move) {
                        return {position, p_side, pushed_king};
                } else {
                        return {position, p_side};
                }
        }
};

template<class Token = token_set>
struct write
{
        template<class State>
        constexpr auto operator()(State const& s) const
        {
                using board_type = board_t<State>;

                auto text = std::string();
                text += write_color<Token>(s.to_move()); // side to move
                for (auto i = 0; i < 2; ++i) {
                        auto const c = i ? color::white : color::black;
                        if (not s.pieces(c).empty()) {
                                text += Token::colon;                        // colon
                                text += Token::color[std::to_underlying(c)]; // color tag
                        }
                        auto const bb = s.pieces(c);
                        auto n        = static_cast<std::size_t>(0);
                        for (auto const sq : bb) {
                                if (s.pieces(king_c)[sq]) {
                                        text += Token::king; // king tag
                                }
                                std::format_to(std::back_inserter(text), "{}", ludi::geom::to_numeric(board_type::spec, static_cast<ludi::geom::point>(sq))); // square number
                                if constexpr (rules_t<State>::is_restricted_king_move) {
                                        if (auto const& k = s.pushed_king(); k.count(c) != 0 and k.square(c) == sq) {
                                                std::format_to(std::back_inserter(text), "{}{}", Token::count, k.count(c));
                                        }
                                }
                                if (++n != bb.size()) {       // still pieces remaining
                                        text += Token::comma; // comma separator
                                }
                        }
                }
                return text;
        }
};

} // namespace ludi::dctl::pdn

#endif // LUDI_DCTL_DETAIL_UI_PDN_STATE_HPP
