//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/action.hpp>     // IWYU pragma: keep; formatter
#include <ludi/dctl/state.hpp>      // IWYU pragma: keep; formatter
#include <ludi/dctl/transition.hpp> // basic_successor
#include <ludi/dctl/ui/pdn.hpp>     // read
#include <ludi/dctl/variant.hpp>    // variants
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK_EQUAL, BOOST_CHECK_THROW, BOOST_REQUIRE_EQUAL
#include <format>                   // format, format_error, make_format_args, vformat

namespace {

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(Format)

BOOST_AUTO_TEST_CASE(AStateIsADiagramOrAFen)
{
        auto const s = pdn::read<variants::checkers>{}("W:WK32:B1,K10");
        BOOST_CHECK_EQUAL(
                std::format("{}", s),
                "   b   .   .   .\n"
                " .   .   .   .  \n"
                "   .   B   .   .\n"
                " .   .   .   .  \n"
                "   .   .   .   .\n"
                " .   .   .   .  \n"
                "   .   .   .   .\n"
                " .   .   .   W  \n"
        );
        BOOST_CHECK_EQUAL(std::format("{:d}", s), std::format("{}", s));
        BOOST_CHECK_EQUAL(std::format("{:f}", s), "W:B1,K10:WK32");
}

BOOST_AUTO_TEST_CASE(AnActionIsInTheNotationOfItsRulesUnlessAskedOtherwise)
{
        auto const push = basic_successor<variants::international>::actions(pdn::read<variants::international>{}("W:W46"));
        BOOST_REQUIRE_EQUAL(push.size(), 1U);
        BOOST_CHECK_EQUAL(std::format("{0} {0:n} {0:a}", push[0]), "46-41 46-41 a1-b2");

        auto const jump = basic_successor<variants::russian>::actions(pdn::read<variants::russian>{}("W:W22:B18"));
        BOOST_REQUIRE_EQUAL(jump.size(), 1U);
        BOOST_CHECK_EQUAL(std::format("{0} {0:a} {0:n}", jump[0]), "c3:e5 c3:e5 22:15");
}

BOOST_AUTO_TEST_CASE(AnyOtherSpecOfAStateIsAnError)
{
        auto const s = pdn::read<variants::international>{}("W:W46");
        for (auto const* const spec : {"{:x}", "{:ff}"}) {
                BOOST_CHECK_THROW(static_cast<void>(std::vformat(spec, std::make_format_args(s))), std::format_error);
        }
}

BOOST_AUTO_TEST_CASE(AnyOtherSpecOfAnActionIsAnError)
{
        auto const actions = basic_successor<variants::international>::actions(pdn::read<variants::international>{}("W:W46"));
        auto const& a      = actions[0];
        for (auto const* const spec : {"{:x}", "{:nn}"}) {
                BOOST_CHECK_THROW(static_cast<void>(std::vformat(spec, std::make_format_args(a))), std::format_error);
        }
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
