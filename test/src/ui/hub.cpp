//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/game.hpp>       // draw_sets, objectives, with_repetitions, without_endgames
#include <ludi/dctl/transition.hpp> // basic_successor
#include <ludi/dctl/ui/hub.hpp>     // basic_engine, engine, limits, line, max_time, quoted, read_action, read_limits, read_seconds, time_per_action, write_action
#include <ludi/dctl/ui/pdn.hpp>     // read
#include <ludi/dctl/variant.hpp>    // variants
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_TEST_CONTEXT
#include <algorithm>                // contains, count_if
#include <chrono>                   // milliseconds
#include <cstddef>                  // ptrdiff_t, size_t
#include <deque>                    // deque
#include <initializer_list>         // initializer_list
#include <optional>                 // nullopt, optional
#include <string>                   // string
#include <string_view>              // string_view
#include <utility>                  // move
#include <vector>                   // vector

namespace {

using namespace ludi::dctl;

// Has its lines ready from the start. Those that follow a go command are heard during the search, but only from the
// given poll on, and a channel that does not close waits for a line that never comes, which a test would hang on.
class script
{
        std::deque<std::string> m_before;
        std::deque<std::string> m_during;
        int m_polls_to_wait = 0;
        bool m_closes       = false;

public:
        std::vector<std::string> sent;

        script(std::initializer_list<std::string> before, std::initializer_list<std::string> during, int polls_to_wait = 0, bool closes = false)
                : m_before(before)
                , m_during(during)
                , m_polls_to_wait(polls_to_wait)
                , m_closes(closes)
        {}

        [[nodiscard]] auto receive()
                -> std::optional<std::string>
        {
                return pop(m_before);
        }

        [[nodiscard]] auto poll()
                -> std::optional<std::string>
        {
                return m_polls_to_wait-- > 0 ? std::nullopt : pop(m_during);
        }

        [[nodiscard]] auto is_closed() const
                -> bool
        {
                return m_closes and m_polls_to_wait <= 0;
        }

        void send(std::string_view text)
        {
                sent.emplace_back(text);
        }

private:
        [[nodiscard]] static auto pop(std::deque<std::string>& lines)
                -> std::optional<std::string>
        {
                if (lines.empty()) {
                        return std::nullopt;
                }
                auto text = std::move(lines.front());
                lines.pop_front();
                return text;
        }
};

[[nodiscard]] auto run(script s)
        -> std::vector<std::string>
{
        hub::engine(&s).run();
        return s.sent;
}

[[nodiscard]] auto count(std::vector<std::string> const& sent, std::string_view command)
        -> std::ptrdiff_t
{
        return std::ranges::count_if(sent, [&](std::string const& text) -> bool { return hub::line(text).command() == command; });
}

[[nodiscard]] constexpr auto ms(int n)
        -> std::chrono::milliseconds
{
        return std::chrono::milliseconds(n);
}

[[nodiscard]] auto limits_of(std::string_view level)
        -> std::optional<hub::limits>
{
        return hub::read_limits(hub::line(level));
}

// Games that the protocol has no names for.

struct russian
{
        static constexpr auto name           = std::string_view("russian");
        static constexpr auto const& variant = variants::russian;
        static constexpr auto objective      = objectives::standard;
        static constexpr auto draws          = with_repetitions(draw_sets::none, 3);
};

struct italian_losing
{
        static constexpr auto name           = std::string_view("italian-losing");
        static constexpr auto const& variant = variants::italian;
        static constexpr auto objective      = objectives::giveaway;
        static constexpr auto draws          = draw_sets::italian;
};

struct canadian_breakthrough
{
        static constexpr auto name           = std::string_view("canadian-bt");
        static constexpr auto const& variant = variants::canadian;
        static constexpr auto objective      = objectives::breakthrough;
        static constexpr auto draws          = without_endgames(draw_sets::international);
};

[[nodiscard]] auto other_games(script s)
        -> std::vector<std::string>
{
        hub::basic_engine<script, russian, italian_losing, canadian_breakthrough>(&s).run();
        return s.sent;
}

constexpr auto initial = "pos pos=Wbbbbbbbbbbbbbbbbbbbbeeeeeeeeeewwwwwwwwwwwwwwwwwwww";

BOOST_AUTO_TEST_SUITE(Hub)

BOOST_AUTO_TEST_CASE(ALineIsACommandWithArguments)
{
        auto const l = hub::line(R"(  level moves=9  time=291.587 infinite pv="32-28 17-22" empty="" open="a b)");
        BOOST_CHECK_EQUAL(l.command(), "level");
        BOOST_CHECK(l.find("moves") == "9");
        BOOST_CHECK(l.find("time") == "291.587");
        BOOST_CHECK(l.find("infinite") == "");
        BOOST_CHECK(l.find("pv") == "32-28 17-22");
        BOOST_CHECK(l.find("empty") == "");
        BOOST_CHECK(l.find("open") == "a b");
        BOOST_CHECK(not l.contains("depth"));
        BOOST_CHECK_EQUAL(hub::line("").command(), "");
}

BOOST_AUTO_TEST_CASE(AValueIsQuotedWhereItHasTo)
{
        BOOST_CHECK_EQUAL(hub::quoted("frisian"), "frisian");
        BOOST_CHECK_EQUAL(hub::quoted("a b"), R"("a b")");
        BOOST_CHECK_EQUAL(hub::quoted("a=b"), R"("a=b")");
        BOOST_CHECK_EQUAL(hub::quoted(R"("a")"), "a");
        BOOST_CHECK_EQUAL(hub::quoted(""), R"("")");
}

BOOST_AUTO_TEST_CASE(SecondsAreRealNumbers)
{
        BOOST_CHECK(hub::read_seconds("1") == ms(1000));
        BOOST_CHECK(hub::read_seconds("291.587") == ms(291587));
        BOOST_CHECK(hub::read_seconds("0.05") == ms(50));
        BOOST_CHECK(hub::read_seconds(".5") == ms(500));
        BOOST_CHECK(hub::read_seconds("2.") == ms(2000));
        BOOST_CHECK(hub::read_seconds("1.23456") == ms(1234));
        BOOST_CHECK(hub::read_seconds("-3.2") == ms(0));
        BOOST_CHECK(hub::read_seconds("99999999999999") == hub::max_time);
        for (auto const* const text : {"", ".", "-", "x", "1x", "1.x", "1,5"}) {
                BOOST_TEST_CONTEXT(text)
                {
                        BOOST_CHECK(not hub::read_seconds(text));
                }
        }
}

BOOST_AUTO_TEST_CASE(ALevelLimitsTheSearch)
{
        BOOST_CHECK(limits_of("level infinite") == hub::limits());
        BOOST_CHECK(limits_of("level depth=9") == hub::limits{.depth = 9});
        BOOST_CHECK(limits_of("level depth=1000") == hub::limits());
        BOOST_CHECK(limits_of("level nodes=5000") == hub::limits{.nodes = 5000});
        BOOST_CHECK(limits_of("level move-time=1.5") == hub::limits{.time = ms(1500)});
        BOOST_CHECK(limits_of("level moves=10 time=60") == hub::limits{.time = ms(6000)});
        BOOST_CHECK(limits_of("level time=60") == hub::limits{.time = ms(2000)});
        BOOST_CHECK(not limits_of("level depth=deep"));
}

// The clock never runs out on an action, not even the last one, nor where the increment is most of the time there is.
BOOST_AUTO_TEST_CASE(AnActionLeavesSomeTime)
{
        BOOST_CHECK(hub::time_per_action(ms(10000), ms(0), 1) == ms(9000));
        BOOST_CHECK(hub::time_per_action(ms(10000), ms(0), 0) == ms(9000));
        BOOST_CHECK(hub::time_per_action(ms(1000), ms(10000), 30) == ms(900));
        BOOST_CHECK(hub::time_per_action(ms(60000), ms(1000), 30) == ms(2966));
        BOOST_CHECK(hub::time_per_action(ms(0), ms(0), 30) == ms(0));
}

BOOST_AUTO_TEST_CASE(AnActionListsWhatItCaptures)
{
        using successor   = basic_successor<variants::international>;
        auto const read   = pdn::read<variants::international>{};
        auto const pushes = successor::actions(read("W:W32:B1"));
        auto const jumps  = successor::actions(read("W:W32:B19,28"));
        BOOST_REQUIRE_EQUAL(jumps.size(), 1U);
        BOOST_CHECK_EQUAL(hub::write_action(jumps[0]).substr(0, 5), "32x14");
        BOOST_CHECK(hub::read_action(jumps, "32x14x19x28") == jumps[0]);
        BOOST_CHECK(hub::read_action(jumps, "32x14x28x19") == jumps[0]);
        BOOST_CHECK(hub::read_action(jumps, hub::write_action(jumps[0])) == jumps[0]);
        BOOST_CHECK(hub::read_action(pushes, "32-28"));
        for (auto const* const text : {"", "32", "32-", "32-29", "32-28x", "32-28 ", "0-28", "32-51", "32+28", "x32-28"}) {
                BOOST_TEST_CONTEXT(text)
                {
                        BOOST_CHECK_EQUAL(hub::read_action(pushes, text).has_value(), std::string_view(text) == "32-28 ");
                }
        }
        for (auto const* const text : {"32x14", "32x14x28", "32x14x28x19x20", "32x14x28x0", "32-14x28x19"}) {
                BOOST_TEST_CONTEXT(text)
                {
                        BOOST_CHECK(not hub::read_action(jumps, text));
                }
        }
}

BOOST_AUTO_TEST_CASE(AnEngineIntroducesItself)
{
        auto const sent = run({{"hub", "set-param name=variant value=frisian", "set-param name=hash value=1", "init", "ping", "quit", "ping"}, {}});
        BOOST_CHECK_EQUAL(count(sent, "id"), 1);
        BOOST_CHECK_EQUAL(count(sent, "param"), 2);
        BOOST_CHECK_EQUAL(count(sent, "pong"), 1);
        BOOST_CHECK_EQUAL(count(sent, "error"), 0);
        BOOST_REQUIRE_EQUAL(sent.size(), 6U);
        BOOST_CHECK_EQUAL(sent[3], "wait");
        BOOST_CHECK_EQUAL(sent[4], "ready");
}

BOOST_AUTO_TEST_CASE(EveryVariantPlays)
{
        for (auto const* const variant : {"normal", "killer", "bt", "frisian", "losing"}) {
                BOOST_TEST_CONTEXT(variant)
                {
                        auto const sent = run({{std::string("set-param name=variant value=") + variant, "set-param name=hash value=1", "init", "new-game", initial, "level depth=4", "go think"}, {}});
                        BOOST_CHECK_EQUAL(count(sent, "info"), 4);
                        BOOST_CHECK_EQUAL(count(sent, "done"), 1);
                        BOOST_CHECK_EQUAL(count(sent, "error"), 0);
                        BOOST_CHECK(hub::line(sent.back()).contains("move"));
                        BOOST_CHECK(hub::line(sent.back()).contains("ponder"));
                }
        }
}

// It takes the capture that wins at once, and stops there.
BOOST_AUTO_TEST_CASE(AWinEndsTheSearch)
{
        constexpr auto position = "pos pos=Weeeeeeeeeeeeeeeeeeeeeeeeeeebeeeweeeeeeeeeeeeeeeeee";
        auto const sent         = run({{"init", position, "go analyze"}, {}});
        BOOST_CHECK_EQUAL(sent.back(), "done move=32x23x28");
        BOOST_CHECK_EQUAL(count(sent, "info"), 1);
        BOOST_CHECK(hub::line(sent[1]).find("score") == "999.00");
        BOOST_CHECK(hub::line(sent[1]).find("pv") == "32x23x28");
}

BOOST_AUTO_TEST_CASE(ThePositionTakesTheMovesThatFollow)
{
        // Two kings, neither of which the other can capture before or after the moves, and a black man.
        constexpr auto position = R"(pos pos=WbeeeBeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeWee moves="48-43 5-10")";
        auto const sent         = run({{"init", position, "level depth=3", "go think"}, {}});
        BOOST_CHECK_EQUAL(count(sent, "error"), 0);
        BOOST_CHECK_EQUAL(count(sent, "done"), 1);
}

BOOST_AUTO_TEST_CASE(ASearchHearsWhatIsSaid)
{
        auto const setup = std::initializer_list<std::string>{"init", initial, "level infinite", "go think"};
        auto const sent  = run({setup, {"ping", "unknown", "stop"}, 5});
        BOOST_CHECK_EQUAL(count(sent, "pong"), 1);
        BOOST_CHECK_EQUAL(count(sent, "done"), 1);
}

// The engine's own time begins with the hit: until then, a level without any time does not stop it.
BOOST_AUTO_TEST_CASE(ThePonderHitStartsTheClock)
{
        auto const sent = run({{"init", initial, "level move-time=0", "go ponder"}, {"ping", "ponder-hit"}, 5});
        BOOST_CHECK_EQUAL(count(sent, "pong"), 1);
        BOOST_CHECK_EQUAL(count(sent, "done"), 1);
        BOOST_CHECK_GT(count(sent, "info"), 1);
}

BOOST_AUTO_TEST_CASE(QuittingEndsASearch)
{
        auto const setup = std::initializer_list<std::string>{"init", initial, "level infinite", "go ponder", "ping"};
        BOOST_CHECK_EQUAL(count(run({setup, {"quit"}, 5}), "pong"), 0);
        BOOST_CHECK_EQUAL(count(run({setup, {}, 5, true}), "pong"), 0);
}

BOOST_AUTO_TEST_CASE(NodesAndTimeEndASearch)
{
        for (auto const* const level : {"level nodes=10000", "level move-time=0.05", "level moves=1 time=0.05"}) {
                BOOST_TEST_CONTEXT(level)
                {
                        BOOST_CHECK_EQUAL(count(run({{"init", initial, level, "go think"}, {}}), "done"), 1);
                }
        }
}

BOOST_AUTO_TEST_CASE(MistakesAreErrors)
{
        for (auto const& lines : {
                     std::initializer_list<std::string>{"go think"},
                     std::initializer_list<std::string>{initial},
                     std::initializer_list<std::string>{"set-param name=variant value=chess", "init"},
                     std::initializer_list<std::string>{"set-param name=hash value=big"},
                     std::initializer_list<std::string>{"level depth=deep"},
                     std::initializer_list<std::string>{"init", "go think"},
                     std::initializer_list<std::string>{"init", "pos"},
                     std::initializer_list<std::string>{"init", "pos pos=W"},
                     std::initializer_list<std::string>{"init", "pos pos=" + std::string(51, 'e')},
                     std::initializer_list<std::string>{"init", "pos pos=W" + std::string(50, 'x')},
                     std::initializer_list<std::string>{"init", "pos pos=W" + std::string(50, 'w')},
                     std::initializer_list<std::string>{"init", "pos pos=W" + std::string(50, 'e'), "go think"},
                     std::initializer_list<std::string>{"init", std::string(initial) + " moves=32-27x"}
             }) {
                BOOST_CHECK_EQUAL(count(run({lines, {}}), "error"), 1);
        }
        BOOST_CHECK_EQUAL(count(run({{"hello", ""}, {}}), "error"), 0);
}

BOOST_AUTO_TEST_CASE(AnEngineNamesTheGamesItPlays)
{
        BOOST_CHECK(std::ranges::contains(run({{"hub"}, {}}), R"(param name=variant value=normal type=enum values="normal killer bt frisian losing")"));
        BOOST_CHECK(std::ranges::contains(other_games({{"hub"}, {}}), R"(param name=variant value=russian type=enum values="russian italian-losing canadian-bt")"));
        BOOST_CHECK_EQUAL(count(other_games({{"set-param name=variant value=normal", "init"}, {}}), "error"), 1);
}

BOOST_AUTO_TEST_CASE(OtherGamesHaveTheirOwnBoardsRulesAndObjectives)
{
        auto const board = [](std::size_t side, std::size_t empty) -> std::string {
                return "pos pos=W" + std::string(side, 'b') + std::string(empty, 'e') + std::string(side, 'w');
        };
        BOOST_CHECK_EQUAL(count(other_games({{"init", board(12, 8), "level depth=3", "go think"}, {}}), "done"), 1);
        BOOST_CHECK_EQUAL(count(other_games({{"set-param name=variant value=italian-losing", "init", board(12, 8), "level depth=3", "go think"}, {}}), "done"), 1);
        BOOST_CHECK_EQUAL(count(other_games({{"set-param name=variant value=canadian-bt", "init", board(30, 12), "level depth=3", "go think"}, {}}), "done"), 1);
        BOOST_CHECK_EQUAL(count(other_games({{"init", initial}, {}}), "error"), 1); // the board of another game
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
