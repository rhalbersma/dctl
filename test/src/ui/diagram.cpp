//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/board.hpp>            // basic_board, boards
#include <ludi/dctl/state/position.hpp>   // position
#include <ludi/dctl/ui/diagram.hpp>       // diagram
#include <ludi/dctl/ui/pdn.hpp>           // token_set
#include <ludi/dctl/util/type_traits.hpp> // mask_t, set_t
#include <ludi/geom/bit_board/format.hpp> // IWYU pragma: keep; formatter
#include <boost/test/unit_test.hpp>       // BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK_EQUAL
#include <cstddef>                        // size_t
#include <format>                         // format
#include <initializer_list>               // initializer_list
#include <tuple>                          // tuple

namespace {

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(Diagram)

using board_type = basic_board<boards::international>;

using Positions = std::tuple<
        bwk::position<board_type>,
        bwke::position<board_type>,
        c2p2e::position<board_type>,
        cp22e::position<board_type>,
        wpo::position<board_type>>;

BOOST_AUTO_TEST_CASE_TEMPLATE(EveryLayoutOfAPositionPrintsAlike, Position, Positions)
{
        auto const pieces = [](std::initializer_list<std::size_t> numbers) -> auto {
                auto bb = set_t<mask_t<Position>>();
                for (auto const n : numbers) {
                        bb |= board_type::from_numeric(n);
                }
                return bb;
        };
        // NOLINTNEXTLINE(readability-magic-numbers): square numbers
        auto const p = Position(pieces({2, 8, 13}), pieces({37, 42}), pieces({5}), pieces({28}));
        BOOST_CHECK_EQUAL(
                std::format("{}", diagram<pdn::token_set>(p)),
                "   .   b   .   .   B\n"
                " .   .   b   .   .  \n"
                "   .   .   b   .   .\n"
                " .   .   .   .   .  \n"
                "   .   .   .   .   .\n"
                " .   .   W   .   .  \n"
                "   .   .   .   .   .\n"
                " .   w   .   .   .  \n"
                "   .   w   .   .   .\n"
                " .   .   .   .   .  \n"
        );
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
