//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_GAME_DRAWS_HPP
#define LUDI_DCTL_DETAIL_GAME_DRAWS_HPP

#include <array> // array

namespace ludi::dctl {

// How long a side has to win against a lone king, once it has no more than so many pieces, of which at least so many kings.
struct endgame
{
        int num_pieces = 0;
        int min_kings  = 0;
        int max_moves  = 0; // of both sides together

        bool is_on_main_diagonal = false; // whether that is only while the lone king is there

        [[nodiscard]] friend auto operator==(endgame const&, endgame const&) -> bool = default;
};

// When a game ends undecided. That is a choice of its own, next to the board, the rules and the objective: a tournament may
// have other draws than the rulebook. Left at 0, a number is no limit.
struct draws
{
        int max_repetitions      = 0;     // how often the same state may occur, the last time ending the game
        int max_reversible_moves = 0;     // of both sides together, by kings and without a capture
        bool is_lone_kings_draw  = false; // one king each, where neither can capture or has to give itself up

        // By the number of pieces, the fewest first.
        std::array<endgame, 2> endgames = {}; // NOLINT(readability-redundant-member-init)

        [[nodiscard]] friend auto operator==(draws const&, draws const&) -> bool = default;
};

namespace draw_sets {

inline constexpr auto none = draws();

// http://www.fmjd.org/docs/Annex%201%20official%20FMJD%20rules%20of%20international%20draughts.doc
inline constexpr auto international = draws{
        .max_repetitions      = 3,  // 6.1
        .max_reversible_moves = 50, // 6.2
        .endgames             = {
                endgame{.num_pieces = 2, .min_kings = 1, .max_moves = 10}, // 6.4
                endgame{.num_pieces = 3, .min_kings = 1, .max_moves = 32}, // 6.3
        },
};

// It says nothing of repetition.
// https://www.frisiandraughts.com/spagina/104/7/rules-of-the-game.html
inline constexpr auto frisian = draws{
        .is_lone_kings_draw = true,
        .endgames           = {endgame{.num_pieces = 2, .min_kings = 2, .max_moves = 14}},
};

// http://www.usacheckers.com/rulesofcheckers.php
// Each side counts its own previous 40 moves, so both have to have made them.
inline constexpr auto checkers = draws{.max_repetitions = 3, .max_reversible_moves = 80}; // 1.32.1, 1.32.2

// The edition of January 2025; that of 2008 asked for a fourth repetition. The 40 moves of each side also ask for a king on
// each side, which there is when both have moved nothing but kings.
// https://www.federdama.org/cms/index.php/federazione-1/statuti-e-regolamenti/regolamento-tecnico
inline constexpr auto italian = draws{.max_repetitions = 3, .max_reversible_moves = 80}; // 1.1.9.3, 1.1.10.4

// Article 6, paragraph by paragraph. The second does not say whose 15 moves it counts. We take them to be of each side, as in
// the other two: else those would never be reached. The third gives three kings 15 moves each against a lone king off the main
// diagonal, which come to an end no sooner than those of the second.
// http://www.damweb.cz/pravidla/cdfull.html
inline constexpr auto czech = draws{
        .max_repetitions      = 3,  // 6.1
        .max_reversible_moves = 30, // 6.2, 6.3
        .endgames             = {
                endgame{.num_pieces = 2, .min_kings = 1, .max_moves = 10},                              // 6.4
                endgame{.num_pieces = 3, .min_kings = 3, .max_moves = 10, .is_on_main_diagonal = true}, // 6.4
        },
};

// http://americanpoolcheckers.us/americanpoolcheckers/index.php/history/apca-tournament-rules-of-play
inline constexpr auto pool = draws{.max_repetitions = 3, .max_reversible_moves = 30}; // 26

} // namespace draw_sets

// The parent draws, with a game ending where a state occurs so many times.
[[nodiscard]] constexpr auto with_repetitions(draws parent, int max_repetitions) noexcept
        -> draws
{
        parent.max_repetitions = max_repetitions;
        return parent;
}

// The parent draws, without any against a lone king. It is no disadvantage where a side wants to lose its pieces.
[[nodiscard]] constexpr auto without_endgames(draws parent) noexcept
        -> draws
{
        parent.is_lone_kings_draw = false;
        parent.endgames           = {};
        return parent;
}

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_GAME_DRAWS_HPP
