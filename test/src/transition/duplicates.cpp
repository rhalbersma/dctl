//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/rules.hpp>        // drop_duplicates_tag, keep_duplicates_tag
#include <ludi/dctl/transition.hpp>   // basic_successor
#include <ludi/dctl/ui/pdn/state.hpp> // read
#include <ludi/dctl/variant.hpp>      // international
#include <boost/test/unit_test.hpp>   // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_CASE, BOOST_CHECK_EQUAL, BOOST_AUTO_TEST_SUITE_END
#include <cstddef>                    // size_t

namespace {

using namespace ludi::dctl;

auto check_actions(char const* const fen, std::size_t with_duplicates, std::size_t without_duplicates)
        -> void
{
        auto const state      = pdn::read<variants::international>{}(fen);
        using keep_duplicates = basic_successor<variants::international, keep_duplicates_tag>;
        using drop_duplicates = basic_successor<variants::international, drop_duplicates_tag>;
        static_assert(noexcept(keep_duplicates::actions(state)) and noexcept(keep_duplicates::size(state)));
        static_assert(noexcept(drop_duplicates::actions(state)) and noexcept(drop_duplicates::size(state)));
        BOOST_CHECK_EQUAL(keep_duplicates::size(state), with_duplicates);
        BOOST_CHECK_EQUAL(keep_duplicates::actions(state).size(), with_duplicates);
        BOOST_CHECK_EQUAL(drop_duplicates::size(state), without_duplicates);
        BOOST_CHECK_EQUAL(drop_duplicates::actions(state).size(), without_duplicates);
}

BOOST_AUTO_TEST_SUITE(SuccessorDuplicates)

// Rein Halbersma on the FMJD forum, 8 July 2008: eighteen kings with 124 moves, none a capture, so none a duplicate.
// http://damforum.nl/bb3/viewtopic.php?p=65170#p65170
BOOST_AUTO_TEST_CASE(EighteenKings124)
{
        auto const* const fen         = "W:WK1,K2,K3,K4,K6,K10,K15,K16,K25,K26,K35,K36,K45,K46,K47,K48,K49,K50:B5";
        auto const with_duplicates    = 124UZ;
        auto const without_duplicates = 124UZ;
        check_actions(fen, with_duplicates, without_duplicates);
}

// Ed Gilbert's 2007 position less the white king on 8, as he posted it on the FMJD forum on 6 July 2008.
// http://damforum.nl/bb3/viewtopic.php?p=65046#p65046
BOOST_AUTO_TEST_CASE(Random178)
{
        auto const* const fen         = "B:W6,9,10,11,20,21,22,23,30,K31,33,37,41,42,43,44,46:BK17,K24";
        auto const with_duplicates    = 178UZ;
        auto const without_duplicates = 14UZ;
        check_actions(fen, with_duplicates, without_duplicates);
}

// Franck Laurent on the FFJD forum, 19 March 2013: 126 distinct captures, near the 128 that move lists are often sized for.
// https://www.ffjd.fr/forum/sujet.php?id_sujet=55881
BOOST_AUTO_TEST_CASE(ThreeKings282)
{
        auto const* const fen         = "W:WK15,K47,K49:B11,14,17,19,22,23,32,33,37,39";
        auto const with_duplicates    = 282UZ;
        auto const without_duplicates = 126UZ;
        check_actions(fen, with_duplicates, without_duplicates);
}

// Ed Gilbert's random generator, 2007: two black kings take the same pieces, white king on 8 included, in many orders.
BOOST_AUTO_TEST_CASE(Random530)
{
        auto const* const fen         = "B:W6,K8,9,10,11,20,21,22,23,30,K31,33,37,41,42,43,44,46:BK17,K24";
        auto const with_duplicates    = 530UZ;
        auto const without_duplicates = 17UZ;
        check_actions(fen, with_duplicates, without_duplicates);
}

// Gérard Taille on the FFJD forum, 15 March 2013: one king, 18 distinct captures, and the most duplicates known.
// https://www.ffjd.fr/forum/sujet.php?id_sujet=55830
BOOST_AUTO_TEST_CASE(OneKing626)
{
        auto const* const fen         = "W:WK13:B7,8,9,10,17,18,19,20,21,30,31,32,33,34,41,42,43,44";
        auto const with_duplicates    = 626UZ;
        auto const without_duplicates = 18UZ;
        check_actions(fen, with_duplicates, without_duplicates);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
