//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/game.hpp>        // draw_sets, draw_type, objectives, record, terminal
#include <ludi/dctl/rules.hpp>       // drop_duplicates_tag, keep_duplicates_tag
#include <ludi/dctl/state.hpp>       // basic_state
#include <ludi/dctl/state/color.hpp> // color
#include <ludi/dctl/transition.hpp>  // basic_successor
#include <ludi/dctl/ui/hub.hpp>      // read_action, write_action
#include <ludi/dctl/ui/pdn.hpp>      // read
#include <ludi/dctl/variant.hpp>     // variants
#include <boost/test/unit_test.hpp>  // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_REQUIRE_EQUAL
#include <algorithm>                 // contains, copy_if, count, max, none_of, sort, unique
#include <array>                     // array
#include <iterator>                  // back_inserter
#include <cctype>                    // toupper
#include <cstddef>                   // size_t
#include <format>                    // format
#include <random>                    // mt19937, uniform_int_distribution
#include <ranges>                    // split
#include <set>                       // set
#include <string>                    // string
#include <string_view>               // string_view
#include <utility>                   // move
#include <vector>                    // vector

// The library against the rules of the World Checkers Draughts Federation, which the American Checker Federation plays by.
// https://wcdf.net/rules/rules_of_checkers_english.pdf

namespace {

using namespace ludi::dctl;

using state_type = basic_state<variants::checkers>;
using each_path  = basic_successor<variants::checkers, keep_duplicates_tag>;
using each_move  = basic_successor<variants::checkers, drop_duplicates_tag>;

// A second opinion: the rules as they read, on an array of squares, without any of the library.
class referee
{
        static constexpr auto num_squares = 32; // 1.5
        static constexpr auto per_row     = 4;
        static constexpr auto num_rows    = 8;

        struct place
        {
                int row    = 0;
                int column = 0;
        };

        std::string m_board; // the piece on each square: r and w for men, R and W for kings
        char m_to_move;
        std::vector<std::string> m_positions; // since the start of the game
        std::vector<bool> m_is_progress;      // whether each move advanced a man or removed a piece

        [[nodiscard]] static auto to_place(int square)
                -> place
        {
                auto const row = (square - 1) / per_row;
                return {.row = row, .column = (2 * ((square - 1) % per_row)) + (row % 2 == 0 ? 1 : 0)};
        }

        // The square at some distance along a diagonal, or 0 off the board.
        [[nodiscard]] static auto neighbor(int square, int down, int right)
                -> int
        {
                auto const [row, column] = to_place(square);
                auto const r             = row + down;
                auto const c             = column + right;
                return 0 <= r and r < num_rows and 0 <= c and c < num_rows ? (r * per_row) + (c / 2) + 1 : 0;
        }

        [[nodiscard]] static auto at(std::string const& board, int square)
                -> char
        {
                return board[static_cast<std::size_t>(square - 1)];
        }

        static void put(std::string& board, int square, char piece)
        {
                board[static_cast<std::size_t>(square - 1)] = piece;
        }

        [[nodiscard]] static auto is_king(char piece)
                -> bool
        {
                return piece == 'R' or piece == 'W';
        }

        [[nodiscard]] static auto side(char piece)
                -> char
        {
                return piece == 'R' ? 'r' : piece == 'W' ? 'w'
                                                         : piece;
        }

        [[nodiscard]] auto is_opponent(char piece) const
                -> bool
        {
                return piece != '.' and side(piece) != m_to_move;
        }

        // 1.15, 1.17, 1.18, 1.21: a man goes forward, which is down for Red, and a king both ways.
        [[nodiscard]] static auto directions(char piece)
                -> std::vector<int>
        {
                if (is_king(piece)) {
                        return {-1, +1};
                }
                return {piece == 'r' ? +1 : -1};
        }

        [[nodiscard]] static auto is_king_row(char piece, int square)
                -> bool
        {
                return to_place(square).row == (piece == 'r' ? num_rows - 1 : 0);
        }

public:
        struct move
        {
                std::string text;  // the first and last square, and the captured ones in order
                std::string board; // after it
                bool is_progress = false;
        };

private:
        void jump(std::string const& board, int from, int square, char piece, std::vector<int> const& captured, std::vector<move>& moves) const
        {
                auto can_go_on = false;
                for (auto const down : directions(piece)) {
                        for (auto const right : {-1, +1}) {
                                auto const over = neighbor(square, down, right);
                                auto const to   = neighbor(square, 2 * down, 2 * right);
                                if (to == 0 or not is_opponent(at(board, over)) or std::ranges::contains(captured, over) or at(board, to) != '.') { // 1.18, 1.20
                                        continue;
                                }
                                can_go_on = true;
                                auto next = captured;
                                next.push_back(over);
                                if (not is_king(piece) and is_king_row(piece, to)) { // 1.19: no further jumps
                                        finish(board, from, to, piece, next, moves);
                                } else {
                                        jump(board, from, to, piece, next, moves);
                                }
                        }
                }
                if (not can_go_on and not captured.empty()) { // 1.19, 1.20: a jump goes on to its end
                        finish(board, from, square, piece, captured, moves);
                }
        }

        static void finish(std::string board, int from, int to, char piece, std::vector<int> captured, std::vector<move>& moves)
        {
                std::ranges::sort(captured);
                auto text = std::format("{}{}{}", from, captured.empty() ? '-' : 'x', to);
                for (auto const square : captured) { // 1.19: at the end, all are removed
                        put(board, square, '.');
                        text += std::format("x{}", square);
                }
                put(board, from, '.');
                put(board, to, is_king_row(piece, to) and not is_king(piece) ? static_cast<char>(std::toupper(piece)) : piece); // 1.16
                moves.push_back({.text = std::move(text), .board = std::move(board), .is_progress = not captured.empty() or not is_king(piece)});
        }

        void remember()
        {
                m_positions.push_back(m_to_move + m_board);
        }

public:
        // 1.11, 1.13: Red has squares 1 to 12, White has 21 to 32, and Red starts.
        referee()
                : referee("rrrrrrrrrrrr........wwwwwwwwwwww", 'r')
        {}

        referee(std::string board, char to_move)
                : m_board(std::move(board))
                , m_to_move(to_move)
        {
                remember();
        }

        // 1.20: jumps are compulsory, and any of them will do.
        [[nodiscard]] auto moves() const
                -> std::vector<move>
        {
                auto result = std::vector<move>();
                for (auto from = 1; from <= num_squares; ++from) {
                        if (auto const piece = at(m_board, from); side(piece) == m_to_move) {
                                auto lifted = m_board;
                                put(lifted, from, '.');
                                jump(lifted, from, from, piece, {}, result);
                        }
                }
                if (not result.empty()) {
                        return result;
                }
                for (auto from = 1; from <= num_squares; ++from) {
                        auto const piece = at(m_board, from);
                        if (side(piece) != m_to_move) {
                                continue;
                        }
                        for (auto const down : directions(piece)) {
                                for (auto const right : {-1, +1}) {
                                        if (auto const to = neighbor(from, down, right); to != 0 and at(m_board, to) == '.') {
                                                finish(m_board, from, to, piece, {}, result);
                                        }
                                }
                        }
                }
                return result;
        }

        void play(move const& m)
        {
                m_board   = m.board;
                m_to_move = m_to_move == 'r' ? 'w' : 'r';
                m_is_progress.push_back(m.is_progress);
                remember();
        }

        // 1.32.1: the same position for the third time.
        [[nodiscard]] auto is_third_time() const
                -> bool
        {
                return std::ranges::count(m_positions, m_positions.back()) >= 3;
        }

        // 1.32.2: neither player advanced a man or removed a piece during their own previous 40 moves.
        [[nodiscard]] auto is_without_progress() const
                -> bool
        {
                constexpr auto both = 2UZ * 40UZ;
                return m_is_progress.size() >= both and std::none_of(m_is_progress.end() - both, m_is_progress.end(), [](bool b) -> bool { return b; });
        }

        [[nodiscard]] auto fen() const
                -> std::string
        {
                auto const pieces = [&](char man) -> std::string {
                        auto text = std::string();
                        for (auto square = 1; square <= num_squares; ++square) {
                                if (auto const piece = at(m_board, square); side(piece) == man) {
                                        text += std::format("{}{}{}", text.empty() ? "" : ",", is_king(piece) ? "K" : "", square);
                                }
                        }
                        return text;
                };
                return std::format("{}:B{}:W{}", m_to_move == 'r' ? 'B' : 'W', pieces('r'), pieces('w'));
        }
};

[[nodiscard]] auto texts_of(auto const& actions)
        -> std::vector<std::string>
{
        auto result = std::vector<std::string>();
        for (auto const& a : actions) {
                result.push_back(hub::write_action(a));
        }
        std::ranges::sort(result);
        return result;
}

[[nodiscard]] auto texts_of(std::vector<referee::move> const& moves)
        -> std::vector<std::string>
{
        auto result = std::vector<std::string>();
        for (auto const& m : moves) {
                result.push_back(m.text);
        }
        std::ranges::sort(result);
        return result;
}

[[nodiscard]] auto unique(std::vector<std::string> texts)
        -> std::vector<std::string>
{
        texts.erase(std::ranges::unique(texts).begin(), texts.end());
        return texts;
}

// How often each thing that the rules speak of came up, so that no test passes for want of it.
struct coverage
{
        std::size_t states          = 0;
        std::size_t jumps           = 0;
        std::size_t longest_jump    = 0;
        std::size_t several_paths   = 0;
        std::size_t losses          = 0;
        std::size_t repetitions     = 0;
        std::size_t without_advance = 0;
};

// How a side chooses among its moves: just any, or one that changes nothing and gives nothing away, if there is such a move.
enum class temper : unsigned char
{
        random,
        patient,
};

[[nodiscard]] auto choose(referee const& r, temper t, std::mt19937& generator)
        -> referee::move
{
        auto moves = r.moves();
        if (t == temper::patient) {
                auto quiet = std::vector<referee::move>();
                std::ranges::copy_if(moves, std::back_inserter(quiet), [&](auto const& m) -> bool {
                        auto next = r;
                        next.play(m);
                        return not m.is_progress and not next.is_third_time() and std::ranges::none_of(next.moves(), [](auto const& reply) -> bool { return reply.text.contains('x'); });
                });
                if (not quiet.empty()) {
                        moves = std::move(quiet);
                }
        }
        return moves[std::uniform_int_distribution<std::size_t>(0, moves.size() - 1)(generator)];
}

// Whether the library and the referee agree on the position and on the moves it has.
void check_moves(state_type const& s, referee const& r, std::vector<std::string> const& paths)
{
        BOOST_REQUIRE(s == pdn::read<variants::checkers>{}(r.fen()));
        BOOST_REQUIRE(texts_of(each_path::actions(s)) == paths);
        BOOST_REQUIRE(texts_of(each_move::actions(s)) == unique(paths));
}

// Whether the game is over, which the library and the referee have to agree on.
[[nodiscard]] auto check_end(record<state_type> const& game, referee const& r, bool is_blocked, coverage& c)
        -> bool
{
        // 1.30: whoever has no move loses. That comes before a draw.
        BOOST_REQUIRE_EQUAL(terminal<objectives::standard>()(each_move(), game.state()).has_value(), is_blocked);
        if (is_blocked) {
                ++c.losses;
                return true;
        }
        auto const draw = game.draw(each_move());
        BOOST_REQUIRE_EQUAL(draw.has_value(), r.is_third_time() or r.is_without_progress());
        if (draw) {
                BOOST_REQUIRE_EQUAL(*draw == draw_type::repetition, r.is_third_time());
                ++(*draw == draw_type::repetition ? c.repetitions : c.without_advance);
        }
        return draw.has_value();
}

void count_jumps(std::vector<std::string> const& paths, coverage& c)
{
        auto const num_captured = static_cast<std::size_t>(std::ranges::count(paths.front(), 'x'));
        if (num_captured != 0) {
                ++c.jumps;
                c.longest_jump = std::ranges::max(c.longest_jump, num_captured - 1);
        }
        if (unique(paths).size() != paths.size()) {
                ++c.several_paths;
        }
}

// Plays a game to its end, with both the library and the referee.
void play(referee r, temper t, std::mt19937& generator, coverage& c)
{
        auto game  = record<state_type>(pdn::read<variants::checkers>{}(r.fen()), draw_sets::checkers);
        auto paths = texts_of(r.moves());
        check_moves(game.state(), r, paths);
        ++c.states;
        while (not check_end(game, r, paths.empty(), c)) {
                count_jumps(paths, c);
                auto const m = choose(r, t, generator);
                auto const a = hub::read_action(each_path::actions(game.state()), m.text);
                BOOST_REQUIRE(a.has_value());
                if (a) {
                        game.make(each_move(), *a);
                }
                r.play(m);
                paths = texts_of(r.moves());
                check_moves(game.state(), r, paths);
                ++c.states;
        }
}

// The 156 openings of the Three-Move Deck.
// https://www.usacheckers.com/156deck3moverankings.pdf
constexpr auto three_move_deck = std::array<std::string_view, 156>{
        "9-13 21-17 5-9",
        "9-13 21-17 6-9",
        "9-13 22-17 13-22",
        "9-13 22-18 6-9",
        "9-13 22-18 10-14",
        "9-13 22-18 10-15",
        "9-13 22-18 11-15",
        "9-13 22-18 11-16",
        "9-13 22-18 12-16",
        "9-13 23-18 5-9",
        "9-13 23-18 6-9",
        "9-13 23-18 10-15",
        "9-13 23-18 11-15",
        "9-13 23-18 11-16",
        "9-13 23-18 12-16",
        "9-13 23-19 5-9",
        "9-13 23-19 6-9",
        "9-13 23-19 10-14",
        "9-13 23-19 10-15",
        "9-13 23-19 11-16",
        "9-13 24-19 5-9",
        "9-13 24-19 6-9",
        "9-13 24-19 10-14",
        "9-13 24-19 11-15",
        "9-13 24-19 11-16",
        "9-13 24-20 5-9",
        "9-13 24-20 6-9",
        "9-13 24-20 10-14",
        "9-13 24-20 10-15",
        "9-13 24-20 11-15",
        "9-13 24-20 11-16",
        "9-14 22-17 5-9",
        "9-14 22-17 6-9",
        "9-14 22-17 11-15",
        "9-14 22-17 11-16",
        "9-14 22-18 5-9",
        "9-14 22-18 10-15",
        "9-14 22-18 11-15",
        "9-14 22-18 11-16",
        "9-14 23-18 14-23",
        "9-14 23-19 5-9",
        "9-14 23-19 11-16",
        "9-14 23-19 14-18",
        "9-14 24-19 5-9",
        "9-14 24-19 11-15",
        "9-14 24-19 11-16",
        "9-14 24-20 5-9",
        "9-14 24-20 10-15",
        "9-14 24-20 11-15",
        "9-14 24-20 11-16",
        "10-14 22-17 7-10",
        "10-14 22-17 9-13",
        "10-14 22-17 11-15",
        "10-14 22-17 11-16",
        "10-14 22-17 14-18",
        "10-14 22-18 6-10",
        "10-14 22-18 7-10",
        "10-14 22-18 11-15",
        "10-14 22-18 11-16",
        "10-14 22-18 12-16",
        "10-14 23-18 14-23",
        "10-14 23-19 6-10",
        "10-14 23-19 7-10",
        "10-14 23-19 11-15",
        "10-14 23-19 11-16",
        "10-14 23-19 14-18",
        "10-14 24-19 6-10",
        "10-14 24-19 7-10",
        "10-14 24-19 11-16",
        "10-14 24-19 14-18",
        "10-14 24-20 6-10",
        "10-14 24-20 7-10",
        "10-14 24-20 11-15",
        "10-14 24-20 11-16",
        "10-14 24-20 14-18",
        "10-15 21-17 6-10",
        "10-15 21-17 7-10",
        "10-15 21-17 9-13",
        "10-15 21-17 11-16",
        "10-15 21-17 15-18",
        "10-15 22-17 6-10",
        "10-15 22-17 7-10",
        "10-15 22-17 9-13",
        "10-15 22-17 11-16",
        "10-15 22-17 15-19",
        "10-15 22-18 15-22",
        "10-15 23-18 6-10",
        "10-15 23-18 7-10",
        "10-15 23-18 9-14",
        "10-15 23-18 11-16",
        "10-15 23-18 12-16",
        "10-15 23-19 6-10",
        "10-15 23-19 7-10",
        "10-15 23-19 11-16",
        "10-15 24-19 15-24",
        "10-15 24-20 6-10",
        "10-15 24-20 7-10",
        "10-15 24-20 15-19",
        "11-15 21-17 8-11",
        "11-15 21-17 9-13",
        "11-15 21-17 9-14",
        "11-15 21-17 15-19",
        "11-15 22-17 8-11",
        "11-15 22-17 9-13",
        "11-15 22-17 15-18",
        "11-15 22-17 15-19",
        "11-15 22-18 15-22",
        "11-15 23-18 8-11",
        "11-15 23-18 9-14",
        "11-15 23-18 10-14",
        "11-15 23-18 12-16",
        "11-15 23-18 15-19",
        "11-15 23-19 8-11",
        "11-15 23-19 9-13",
        "11-15 23-19 9-14",
        "11-15 24-19 15-24",
        "11-15 24-20 8-11",
        "11-15 24-20 12-16",
        "11-15 24-20 15-18",
        "11-16 21-17 7-11",
        "11-16 21-17 8-11",
        "11-16 21-17 9-13",
        "11-16 21-17 9-14",
        "11-16 21-17 16-20",
        "11-16 22-17 7-11",
        "11-16 22-17 8-11",
        "11-16 22-17 9-13",
        "11-16 22-17 16-20",
        "11-16 22-18 7-11",
        "11-16 22-18 8-11",
        "11-16 22-18 16-19",
        "11-16 22-18 16-20",
        "11-16 23-18 7-11",
        "11-16 23-18 8-11",
        "11-16 23-18 9-14",
        "11-16 23-18 10-14",
        "11-16 23-18 16-20",
        "11-16 23-19 16-23",
        "11-16 24-19 7-11",
        "11-16 24-19 8-11",
        "11-16 24-19 16-20",
        "11-16 24-20 7-11",
        "11-16 24-20 16-19",
        "12-16 21-17 9-13",
        "12-16 21-17 9-14",
        "12-16 21-17 16-19",
        "12-16 21-17 16-20",
        "12-16 22-17 16-19",
        "12-16 22-17 16-20",
        "12-16 22-18 16-19",
        "12-16 22-18 16-20",
        "12-16 23-18 16-19",
        "12-16 23-18 16-20",
        "12-16 24-19 16-20",
        "12-16 24-20 8-12",
        "12-16 24-20 10-15",
};

BOOST_AUTO_TEST_SUITE(AmericanCheckerFederation)

BOOST_AUTO_TEST_CASE(RedHasSquaresOneToTwelveAndMovesFirst)
{
        auto const s = state_type::initial();
        BOOST_CHECK(s == pdn::read<variants::checkers>{}(referee().fen()));
        BOOST_CHECK(s.to_move() == color::black);
        BOOST_CHECK(basic_state<variants::pool>::initial().to_move() == color::black);
        BOOST_CHECK(basic_state<variants::international>::initial().to_move() == color::white);
}

BOOST_AUTO_TEST_CASE(EveryOpeningOfTheThreeMoveDeckCanBePlayed)
{
        auto states = std::set<state_type>();
        for (auto const opening : three_move_deck) {
                auto s = state_type::initial();
                for (auto const part : std::views::split(opening, ' ')) {
                        // The deck writes a jump as any other move.
                        auto const text    = std::string_view(part);
                        auto const actions = each_move::actions(s);
                        auto num_played    = 0;
                        for (auto const& a : actions) {
                                auto action = hub::write_action(a);
                                if (a.is_jump()) {
                                        action                   = action.substr(0, action.find('x', action.find('x') + 1));
                                        action[action.find('x')] = '-';
                                }
                                if (action == text) {
                                        s = each_move::result(s, a);
                                        ++num_played;
                                        break;
                                }
                        }
                        BOOST_REQUIRE_EQUAL(num_played, 1);
                }
                states.insert(s);
        }
        BOOST_CHECK_EQUAL(states.size(), three_move_deck.size());
}

BOOST_AUTO_TEST_CASE(TheRefereeAgreesOnRandomGames)
{
        constexpr auto num_games = 200;
        auto generator           = std::mt19937(); // NOLINT(cert-msc32-c,cert-msc51-cpp,bugprone-random-generator-seed): the same games every run
        auto c                   = coverage();
        for (auto i = 0; i < num_games; ++i) {
                play(referee(), temper::random, generator, c);
        }
        BOOST_TEST_MESSAGE(std::format("{} states, {} with jumps, {} losses, {} repetitions, {} without progress", c.states, c.jumps, c.losses, c.repetitions, c.without_advance));
        BOOST_CHECK(c.losses != 0 and c.repetitions != 0);
}

// Sides that shuffle their kings until 40 moves each have gone by. A man that moves in between starts the count again.
BOOST_AUTO_TEST_CASE(TheRefereeAgreesOnGamesWithoutProgress)
{
        constexpr auto num_games = 50;
        auto generator           = std::mt19937(); // NOLINT(cert-msc32-c,cert-msc51-cpp,bugprone-random-generator-seed): the same games every run
        auto c                   = coverage();
        for (auto i = 0; i < num_games; ++i) {
                play(referee("RR..r.......................w.WW", i % 2 == 0 ? 'r' : 'w'), temper::patient, generator, c);
        }
        BOOST_TEST_MESSAGE(std::format("{} states, {} losses, {} repetitions, {} without progress", c.states, c.losses, c.repetitions, c.without_advance));
        BOOST_CHECK(c.without_advance != 0);
}

// Kings among many pieces jump around in circles, which games hardly ever show.
BOOST_AUTO_TEST_CASE(TheRefereeAgreesOnRandomPositions)
{
        constexpr auto num_games   = 1'500;
        constexpr auto num_squares = 32UZ;
        constexpr auto per_row     = 4UZ;
        constexpr auto pieces      = std::string_view("......rwRRWW");
        auto generator             = std::mt19937(); // NOLINT(cert-msc32-c,cert-msc51-cpp,bugprone-random-generator-seed): the same games every run
        auto c                     = coverage();
        for (auto i = 0; i < num_games; ++i) {
                auto board = std::string(num_squares, '.');
                for (auto n = 0UZ; n < num_squares; ++n) {
                        auto const piece = pieces[std::uniform_int_distribution<std::size_t>(0, pieces.size() - 1)(generator)];
                        if ((piece != 'r' or n < num_squares - per_row) and (piece != 'w' or n >= per_row)) { // a man on the king-row would be a king
                                board[n] = piece;
                        }
                }
                play(referee(board, i % 2 == 0 ? 'r' : 'w'), temper::random, generator, c);
        }
        BOOST_TEST_MESSAGE(std::format("{} states, {} with jumps up to {} pieces, {} with several paths", c.states, c.jumps, c.longest_jump, c.several_paths));
        BOOST_CHECK(c.several_paths != 0 and c.longest_jump > 5);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
