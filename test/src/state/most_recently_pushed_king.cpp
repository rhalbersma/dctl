//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/transition.hpp>   // basic_successor
#include <ludi/dctl/ui/pdn/state.hpp> // read, write
#include <ludi/dctl/variant.hpp>      // variants
#include <boost/test/unit_test.hpp>   // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                  // any_of
#include <string>                     // string

namespace {

using namespace ludi::dctl;

using transition = basic_successor<variants::frisian>;
using state_type = transition::state_type;

auto read(std::string const& fen)
        -> state_type
{
        return pdn::read<variants::frisian>{}(fen);
}

auto write(state_type const& s)
        -> std::string
{
        return pdn::write<>{}(s);
}

// Whether a side to move has an action that leads to a position, its counted king moves included.
auto leads_to(state_type const& s, std::string const& fen)
        -> bool
{
        return std::ranges::any_of(transition::actions(s), [&](auto const& a) -> bool { return write(transition::result(s, a)) == fen; });
}

BOOST_AUTO_TEST_SUITE(MostRecentlyPushedKing)

BOOST_AUTO_TEST_CASE(ReadAndWriteKeepTheCount)
{
        for (auto const* const fen : {"W:BK43:W28,K46", "W:BK43:W28,K46^2", "W:B7,K43^1:W28,K46^3"}) {
                BOOST_CHECK_EQUAL(write(read(fen)), fen);
        }
        BOOST_CHECK(read("W:BK43:W28,K46^2") != read("W:BK43:W28,K46^1"));
}

BOOST_AUTO_TEST_CASE(TheSameKingIsCounted)
{
        BOOST_CHECK(leads_to(read("W:BK43:W28,K46"), "B:BK43:W28,K41^1"));
        BOOST_CHECK(leads_to(read("W:BK43:W28,K46^2"), "B:BK43:W28,K41^3"));
        BOOST_CHECK(leads_to(read("W:BK43:W28,K46^2,K1"), "B:BK43:WK7^1,28,K46"));
}

BOOST_AUTO_TEST_CASE(AKingAtTheLimitMayNotMove)
{
        auto const limited = read("W:BK43:W28,K46^3");
        BOOST_CHECK_EQUAL(transition::size(limited), 2);
        BOOST_CHECK(not leads_to(limited, "B:BK43:W28,K41^3"));
        BOOST_CHECK(leads_to(limited, "B:BK43:W22,K46"));
        BOOST_CHECK(leads_to(limited, "B:BK43:W23,K46"));
}

// A side whose other pieces are all blocked has no move left, which loses (Art. 20f).
BOOST_AUTO_TEST_CASE(WithNothingElseToMoveThereIsNoMove)
{
        BOOST_CHECK(not transition::empty(read("W:B1:W6,K46^2")));
        BOOST_CHECK(transition::empty(read("W:B1:W6,K46^3")));
}

BOOST_AUTO_TEST_CASE(ASideWithoutPawnsIsNotCounted)
{
        BOOST_CHECK(leads_to(read("B:BK43:W28,K46"), "W:BK48:W28,K46"));
        BOOST_CHECK(leads_to(read("W:BK50:W6,K46^2"), "B:BK50:WK1,K46"));
}

BOOST_AUTO_TEST_CASE(ACaptureEndsTheCount)
{
        // The king at the limit captures, which is always allowed, and is not counted afterwards.
        BOOST_CHECK(leads_to(read("W:B37:W6,K46^3"), "B:W6,K32"));
        // The last pawn is captured, so that the king left is not counted.
        BOOST_CHECK(leads_to(read("B:BK43:W38,K1^2"), "W:BK27:WK1"));
        // The counted king itself is captured.
        BOOST_CHECK(leads_to(read("B:BK43:W6,K38^2"), "W:BK27:W6"));
        // Any other capture leaves the other side's count alone.
        BOOST_CHECK(leads_to(read("B:BK43:W6,38,K5^2"), "W:BK27:WK5^2,6"));
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
