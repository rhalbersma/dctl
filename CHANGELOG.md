# Changelog

Each release of ludi-dctl (dctl before it joined the ludi family), newest first. A version is a tag `vX.Y.Z` matching
`project(VERSION)` in [CMakeLists.txt](CMakeLists.txt), and an entry is grouped by what a user of the library meets. The
numbers are this repository's pull requests.

## Unreleased

The first release, 0.1.0. What it changes from dctl as it stood before December 2026:

### Renamed

- dctl is ludi-dctl, one library of the ludi family beside ludi-geom and ludi-tree. Its headers are `<ludi/dctl/...>`,
  its namespace is `ludi::dctl`, its target is `ludi::dctl`, and its options are spelled `LUDI_DCTL_...` (#59).

### Libraries underneath

- Boards, directions, bit boards and rays come from ludi-geom (#59, #62).
- Perft and the search come from ludi-tree, whose search `<ludi/dctl/search.hpp>` reports on in draughts notation (#64).
- The endgame database code is out of the build, shelved in `old/` until ludi-egdb takes its place (#59).

### Rules

- A variant states its capture precedence as an ordered list of criteria (#61).
- Italian ordering precedence prefers the capture that takes a king soonest, as Art. 6.9 has it (#60). An action keeps
  the order of its captured kings as an array of `bool`, whose lexicographic order that is.
- Black starts a game of checkers and of pool checkers, as their rules have it; White used to. The first side is
  `first_to_move` in `rules`.
- A Frisian state tracks the consecutive moves of the same king, which the rules limit to three (#64).

### Moves and states

- Up to 128 actions are held in place, and generating them is `noexcept` (#63).
- The actions can be generated in stages, by kind of piece and kind of move, and `all_of` stops as soon as one
  fails (#64).
- `diagram<Token>(position)` lays the pieces over one another as `ludi::geom` layers. It takes the place of `content` and
  of a `diagram` that called a function for each square.
- `std::format` prints a state as its diagram, `{:d}`, or its FEN, `{:f}`, and an action in the notation of its rules,
  `{}`, or in algebraic, `{:a}`, or numeric notation, `{:n}`. The library no longer uses iostreams: `operator<<`, the
  manipulators `diag`, `fen`, `algebraic`, `numeric`, `setpushsep` and `setjumpsep`, and `str_numeric` and
  `str_algebraic` are gone.
- `<ludi/dctl/ui/hub.hpp>` is new: an engine for version 2 of the Hub protocol, over any channel that gives it lines,
  and `example/hub.cpp` for one over the standard input and output. `hub::basic_engine` plays any list of games, each a
  name, a variant, an objective and its draws.
- `objective` has a `goal`, and `objectives::breakthrough` is new: the first king wins. The game and the search share the
  one definition of where play ends and who has won. The search used to know the giveaway only at the end of play, and
  now also has it evaluate a state: fewer pieces are better.
- `draws` is new, a choice next to the board, the rules and the objective: repetition, moves without progress, a lone king
  each, and limits on endgames against a lone king, more than one of which can count at a time. The numbers have moved there from `rules`. `draw_sets` has those of the
  rulebooks, and `official_draws` finds them for a game. Those of Czech, Russian, Brazilian and
  Portuguese/Spanish draughts are new.
- `record` is new: the states of a game so far, which tell whether it is drawn. `search::deepen` takes one instead of a
  state to search with an eye to draws, as the Hub engine does.
- The evaluation reads its weights within bounds on boards of more than ten rows.
- `search::deepen` hands over what it finds at each depth, and can be stopped. `analyze` is built on it.
- `search::remember_line` puts a line into the hash table, for the next search to try first.
- States and actions have Boost.Hash2 hooks. The search hashes a state by Zobrist hashing, updated by what an action
  changes (#64).
- In C++26, GCC no longer writes over the unused storage of a list of actions.
- Perft counts are 64 bits wide on every target.

### Project

- CI runs on workflows rendered from rhalbersma/cpp-ci (#58), among them 32-bit x86 builds and builds against hardened
  standard libraries. It runs the perft suites, and weekly the search suites, lints both, and holds coverage to a
  minimum.
