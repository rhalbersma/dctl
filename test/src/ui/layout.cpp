//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <board/sequence.hpp>
#include <ludi/dctl/action.hpp>
#include <ludi/dctl/board.hpp> // basic_board
#include <ludi/dctl/rules.hpp>
#include <ludi/dctl/state.hpp>
#include <ludi/dctl/state/color.hpp>      // color
#include <ludi/dctl/state/piece.hpp>      // piece
#include <ludi/dctl/util/type_traits.hpp> // board_t, set_t
#include <ludi/dctl/variant.hpp>          // variant, variants
#include <boost/test/unit_test.hpp>       // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE_TEMPLATE
#include <print>                          // print, println
#include <tuple>                          // tuple

namespace {

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(SetupLayout)

template<variant const& V>
struct variant_c
{
        static constexpr auto const& value = V; // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
};

template<class Board>
inline constexpr auto international_on = variant{.rules = rule_sets::international, .board = Board::spec};

using VSequence = std::tuple<
        variant_c<variants::checkers>,
        variant_c<variants::czech>,
        variant_c<variants::frisian>,
        variant_c<variants::international>,
        variant_c<variants::italian>,
        variant_c<variants::pool>,
        variant_c<variants::russian>,
        variant_c<variants::spanish>,
        variant_c<variants::thai>>;

BOOST_AUTO_TEST_CASE_TEMPLATE(initial, T, BoardSequence)
{
        auto const s = basic_state<international_on<T>>::initial();
        std::print("{}", s);
        std::print("W = {}, H = {}, P = {}, squares = {}\n\n", T::width, T::height, T::parity(), T::squares());
}

BOOST_AUTO_TEST_CASE_TEMPLATE(ActionSize, V, VSequence)
{
        using T = basic_rules<V::value.rules>;
        using A = basic_action<T, basic_board<V::value.board>>;
        std::println("sizeof(Action) = {}", sizeof(A));
        if constexpr (not T::tracks_num_captured_kings and not T::tracks_piece_order) {
                using mask = basic_mask<basic_board<V::value.board>>;
                // Both precedence members absent: their two empty types take no room beside the members held.
                auto const held = sizeof(set_t<mask>) + (2 * sizeof(square_t<mask>)) + (2 * sizeof(piece));
                BOOST_CHECK_EQUAL(sizeof(A), (held + alignof(A) - 1) / alignof(A) * alignof(A));
        }
}

BOOST_AUTO_TEST_CASE_TEMPLATE(StateSize, V, VSequence)
{
        using T     = basic_rules<V::value.rules>;
        using state = basic_state<V::value>;
        std::println("sizeof(state) = {}({})", sizeof(state), sizeof(square_t<basic_mask<board_t<state>>>));
        if constexpr (not T::is_restricted_king_move) {
                // The king-move counter absent: its empty type takes no room beside the position and the side to move.
                auto const held = sizeof(typename state::position_type) + sizeof(color);
                BOOST_CHECK_EQUAL(sizeof(state), (held + alignof(state) - 1) / alignof(state) * alignof(state));
        }
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
