//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <dctl/core/state/color.hpp> // color
#include <dctl/core/state/piece.hpp> // piece
#include <dctl/util/type_traits.hpp> // board_t, set_t, square_t
#include <core/board/sequence.hpp>
#include <dctl/core/action.hpp>
#include <dctl/core/board.hpp>          // basic_board
#include <dctl/core/rules.hpp>
#include <dctl/core/state.hpp>
#include <boost/test/unit_test.hpp>     // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE_TEMPLATE
#include <iostream>
#include <tuple>                        // tuple

namespace {

using namespace dctl::core;

BOOST_AUTO_TEST_SUITE(SetupLayout)

using RSequence = std::tuple
<
        checkers,
        czech,
        frisian,
        international,
        italian,
        pool,
        russian,
        spanish,
        thai
>;

BOOST_AUTO_TEST_CASE_TEMPLATE(initial, T, BoardSequence)
{
        auto const s = basic_state<international, T>::initial();
        std::cout << diag << s;
        std::cout << "W = " << T::width << ", H = " << T::height << ", P = " << T::parity() << ", bits = " << T::bits() << "\n\n";
}

BOOST_AUTO_TEST_CASE_TEMPLATE(ActionSize, T, RSequence)
{
        using A = basic_action<T, default_board_t<T>>;
        std::cout << "sizeof(Action) = " << sizeof(A) << "\n";
        if constexpr (not is_contents_precedence_v<T> and not is_ordering_precedence_v<T>) {
                using mask = basic_mask<default_board_t<T>>;
                // Both precedence members absent: their two empty types take no room beside the members held.
                auto const held = sizeof(set_t<mask>) + (2 * sizeof(square_t<mask>)) + (2 * sizeof(piece));
                BOOST_CHECK_EQUAL(sizeof(A), (held + alignof(A) - 1) / alignof(A) * alignof(A));
        }
}

BOOST_AUTO_TEST_CASE_TEMPLATE(StateSize, T, RSequence)
{
        using state = basic_state<T, default_board_t<T>>;
        std::cout << "sizeof(state) = " << sizeof(state) << "(" << sizeof(square_t<basic_mask<board_t<state>>>) << ")" << "\n";
        if constexpr (not is_restricted_king_move_v<T>) {
                // The king-move counter absent: its empty type takes no room beside the position and the side to move.
                auto const held = sizeof(typename state::position_type) + sizeof(color);
                BOOST_CHECK_EQUAL(sizeof(state), (held + alignof(state) - 1) / alignof(state) * alignof(state));
        }
}

BOOST_AUTO_TEST_SUITE_END()

}       // namespace
