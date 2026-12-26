# DCTL: Draughts and Checkers Template Library

[![Language](https://img.shields.io/badge/language-C++-blue.svg)](https://isocpp.org/)
[![Standard](https://img.shields.io/badge/c%2B%2B-26-blue.svg)](https://en.wikipedia.org/wiki/C%2B%2B#Standardization)
[![License](https://img.shields.io/badge/license-Boost-blue.svg)](https://opensource.org/licenses/BSL-1.0)
[![GCC](https://github.com/rhalbersma/ludi-dctl/actions/workflows/gcc.yml/badge.svg)](https://github.com/rhalbersma/ludi-dctl/actions/workflows/gcc.yml)
[![MinGW](https://github.com/rhalbersma/ludi-dctl/actions/workflows/mingw.yml/badge.svg)](https://github.com/rhalbersma/ludi-dctl/actions/workflows/mingw.yml)
[![Clang](https://github.com/rhalbersma/ludi-dctl/actions/workflows/clang.yml/badge.svg)](https://github.com/rhalbersma/ludi-dctl/actions/workflows/clang.yml)
[![Clang-libc++](https://github.com/rhalbersma/ludi-dctl/actions/workflows/clang-libc%2B%2B.yml/badge.svg)](https://github.com/rhalbersma/ludi-dctl/actions/workflows/clang-libc%2B%2B.yml)
[![Apple Clang](https://github.com/rhalbersma/ludi-dctl/actions/workflows/apple-clang.yml/badge.svg)](https://github.com/rhalbersma/ludi-dctl/actions/workflows/apple-clang.yml)
[![Clang-CL](https://github.com/rhalbersma/ludi-dctl/actions/workflows/clang-cl.yml/badge.svg)](https://github.com/rhalbersma/ludi-dctl/actions/workflows/clang-cl.yml)
[![MSVC](https://github.com/rhalbersma/ludi-dctl/actions/workflows/msvc.yml/badge.svg)](https://github.com/rhalbersma/ludi-dctl/actions/workflows/msvc.yml)
[![Coverage](https://codecov.io/gh/rhalbersma/ludi-dctl/branch/main/graph/badge.svg)](https://codecov.io/gh/rhalbersma/ludi-dctl)
[![OpenSSF Scorecard](https://api.scorecard.dev/projects/github.com/rhalbersma/ludi-dctl/badge)](https://scorecard.dev/viewer/?uri=github.com/rhalbersma/ludi-dctl)
[![Lines of Code](https://tokei.rs/b1/github/rhalbersma/ludi-dctl?category=code)](https://github.com/rhalbersma/ludi-dctl)

A [C++](http://isocpp.org) template library for the games of [draughts](http://en.wikipedia.org/wiki/Draughts) and [checkers](http://en.wikipedia.org/wiki/Checkers_(disambiguation)), supporting almost all known rules variations, board sizes and game objectives.

## Disclaimer

> This library is currently in a [pre-alpha](https://en.wikipedia.org/wiki/Software_release_life_cycle#Pre-alpha) stage. All code is subject to change without prior notice.

## Introduction

Draughts is a family of related board games played in many [regions](http://alemanni.pagesperso-orange.fr/geography.html) across the world:

* There are many country-specific game rules such as International/Brazilian/Canadian, American/English, Russian, Italian, Spanish/Portugese, Czech, Thai, and Frisian draughts.
* Draughts is played on checkered boards of dimensions 8x8, 10x10 and 12x12.
* The common game objective is "the first player to have no moves left, **loses**". A less common variation is so-called misère play ("first to have no moves left, **wins**"), also known as "suicide", "giveaway", or "qui-perd-gagné".

Many draughts variants have an official governing body, such as the [Fédération Mondiale du Jeu de Dames](htpp://fmjd.org) (FMJD, World Draughts Federation).

## Scope

The DCTL supports all above mentioned draughts variants with official rules, on all board sizes up to 18x18. Most existing draughts variants have a high percentage of draws when played between experienced players. Historically, many small tweaks to the game rules have been proposed. Even former world champions such as [Herman Hoogland](http://en.wikipedia.org/wiki/Herman_Hoogland) proposed new variants. The DCTL supports some of these variants. In particular, the recently proposed [Killer Draughts](http://www.killerdraughts.org/) is actively supported.

## Usage

The DCTL provides a series of [C++ templates](http://en.wikipedia.org/wiki/Template_(C%2B%2B)) to define the board geometry and game rules of draughts variants. With these templates, one can read and write draughts positions from so-called FEN strings using [Portable Draughts Notation](http://www.10x10.dse.nl/pdn/introduction.html). Once a position variable has been initialized with such a FEN string, the DCTL provides further templates to analyze them using a search algorithm, which is supported by a typical board game [engine infrastructure](http://chessprogramming.wikispaces.com/) of e.g. a move generator, evaluation function and hash table.

## Tip

> Consult the test-suite sources (under the `test` directory) for concrete usage examples.

## Road-map

The library has an engine that a graphical interface can play against: `example/hub.cpp` speaks version 2 of the [Hub protocol](https://github.com/rhalbersma/hub/blob/master/protocol.txt), for international draughts and its killer, breakthrough, Frisian and losing variants. Functionality being planned includes:

* [x] support for the [Hub protocol](https://github.com/rhalbersma/hub/blob/master/protocol.txt)
* [ ] support for the [DamExchange protocol](http://www.mesander.nl/damexchange/edxpmain.htm)
* [ ] support for games in [PDN](https://pdn.fmjd.org/)
* [ ] support for the [CheckerBoard interface](http://www.fierz.ch/cbdeveloper.php)
* [x] draws by repetition, and by the other rules of each variant
* [ ] endgame databases, from ludi-egdb

## Requirements

These header-only libraries depend on the C++ Standard Library, [Boost](http://boost.org), and five sibling libraries: [xstd-ints](https://github.com/rhalbersma/xstd-ints), [xstd-misc](https://github.com/rhalbersma/xstd-misc), [xstd-bits](https://github.com/rhalbersma/xstd-bits), [ludi-geom](https://github.com/rhalbersma/ludi-geom), which supplies the board geometry, and [ludi-tree](https://github.com/rhalbersma/ludi-tree), which supplies the game tree's algorithms. They require C++23 and CMake 3.28 or later.

### Continuously tested toolchains

ludi-dctl is continuously tested with the compilers below, on the same three channels as its sibling libraries: the established release, the newest release still being qualified, and the current development branch. Every leg is required. The GCC ladder's perft leg runs every perft suite in Release on GCC 15, and in the weekly canary every search suite as well.

<!-- cpp-ci: begin of what renders from .github/cpp-ci.toml -->

| Platform | Compiler | Standard Library | Stable | Qualification | Development | Status |
| :------- | :------- | :--------------- | :----- | :------------ | :---------- | :----- |
| Linux | GCC | libstdc++ | 15 | 16 | 17-SVN | [![GCC](https://github.com/rhalbersma/ludi-dctl/actions/workflows/gcc.yml/badge.svg)](https://github.com/rhalbersma/ludi-dctl/actions/workflows/gcc.yml) |
| Windows | MinGW | libstdc++ | 15 | 16 | — | [![MinGW](https://github.com/rhalbersma/ludi-dctl/actions/workflows/mingw.yml/badge.svg)](https://github.com/rhalbersma/ludi-dctl/actions/workflows/mingw.yml) |
| Linux | Clang | libstdc++ | 22 (libstdc++ 15) | 23 (libstdc++ 16) | 24-SVN (libstdc++ 17-SVN) | [![Clang](https://github.com/rhalbersma/ludi-dctl/actions/workflows/clang.yml/badge.svg)](https://github.com/rhalbersma/ludi-dctl/actions/workflows/clang.yml) |
| Linux | Clang | libc++ | 22 | 23 | 24-SVN | [![Clang libc++](https://github.com/rhalbersma/ludi-dctl/actions/workflows/clang-libc%2B%2B.yml/badge.svg)](https://github.com/rhalbersma/ludi-dctl/actions/workflows/clang-libc%2B%2B.yml) |
| macOS | Apple Clang | libc++ | 17.0.0 (Xcode 16.4) | 21.0.0 (Xcode 26.6) | — | [![Apple Clang](https://github.com/rhalbersma/ludi-dctl/actions/workflows/apple-clang.yml/badge.svg)](https://github.com/rhalbersma/ludi-dctl/actions/workflows/apple-clang.yml) |
| Windows | Clang-CL | MSVC | 19.1.5 (VS 2022) | 20.1.8 (VS 2026) | 20.1.8 (VS 2026-Preview) | [![Clang-CL](https://github.com/rhalbersma/ludi-dctl/actions/workflows/clang-cl.yml/badge.svg)](https://github.com/rhalbersma/ludi-dctl/actions/workflows/clang-cl.yml) |
| Windows | MSVC | MSVC | 2022 | 2026 | 2026-Preview | [![MSVC](https://github.com/rhalbersma/ludi-dctl/actions/workflows/msvc.yml/badge.svg)](https://github.com/rhalbersma/ludi-dctl/actions/workflows/msvc.yml) |

Beyond the three rungs, each of these targets builds with one toolchain release and runs the tests where the target runs:

| Target | Compiler | Standard Library | Release | Tests run under | Status |
| :----- | :------- | :--------------- | :------ | :-------------- | :----- |
| s390x | GCC | libstdc++ | 15 | `qemu-s390x` | [![s390x](https://github.com/rhalbersma/ludi-dctl/actions/workflows/s390x.yml/badge.svg)](https://github.com/rhalbersma/ludi-dctl/actions/workflows/s390x.yml) |
| WebAssembly | Emscripten | libc++ | 6.0.12 | node | [![Emscripten](https://github.com/rhalbersma/ludi-dctl/actions/workflows/emscripten.yml/badge.svg)](https://github.com/rhalbersma/ludi-dctl/actions/workflows/emscripten.yml) |
| Android | Clang | libc++ | NDK r30 | API 35, 36, 37, under `qemu-aarch64` | [![Android](https://github.com/rhalbersma/ludi-dctl/actions/workflows/android.yml/badge.svg)](https://github.com/rhalbersma/ludi-dctl/actions/workflows/android.yml) |
| iOS | Apple Clang | libc++ | Xcode 26.3, 26.6, 27 | iOS 18, 26, 27, in the Simulator | [![iOS](https://github.com/rhalbersma/ludi-dctl/actions/workflows/ios.yml/badge.svg)](https://github.com/rhalbersma/ludi-dctl/actions/workflows/ios.yml) |

<!-- cpp-ci: end of what renders from .github/cpp-ci.toml -->

## Installation

### Download

Clone the `ludi-dctl` repository to a directory of your choice:

      cd ~/projects/
      git clone https://github.com/rhalbersma/ludi-dctl.git

CMake takes xstd-ints, xstd-misc, xstd-bits, ludi-geom and ludi-tree from an installed package where it finds one, and otherwise fetches each at the commit `CMakeLists.txt` pins. To build against a local checkout instead, pass its path as `-DFETCHCONTENT_SOURCE_DIR_<NAME>=<path>`, as in `-DFETCHCONTENT_SOURCE_DIR_LUDI-GEOM=~/projects/ludi-geom`.

### Test-suite

The unit tests live under `test/`. To build and run them (where `-j N` builds on `N` cores in parallel):

      cd ludi-dctl
      cmake -S . -B build
      cmake --build build -j N
      ctest --test-dir build

The perft and search suites under `test/src/perft/` and `test/src/search/` run for minutes each in Release and for hours in Debug, so they are built only on request. [CONTRIBUTING.md](CONTRIBUTING.md) shows how, and what a pull request must pass.

## Contribute

Any feature requests, ideas and contributions are much appreciated! The recommended way to contribute code is through GitHub pull requests.

## Acknowledgments

Special thanks to Aart Bik, Ed Gilbert, Fabien Letouzey, Walter Thoen and Wieger Wesselink for encouragement, testing, and exchange of ideas.

## License

Copyright Rein Halbersma 2010-2026.
Distributed under the [Boost Software License, Version 1.0](http://www.boost.org/users/license.html).
(See accompanying file LICENSE_1_0.txt or copy at [http://www.boost.org/LICENSE_1_0.txt](http://www.boost.org/LICENSE_1_0.txt))
