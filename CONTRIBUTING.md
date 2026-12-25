# Contributing to ludi-dctl

## Workflow

When adding or changing a public component:

1. Add or update the relevant header under `include/ludi/dctl/`.
2. Add or update matching tests under `test/src/`; CMake creates one test executable per `.cpp` file there. The perft suites under `test/src/perft/` run for minutes each, so CMake builds them only with `-DLUDI_DCTL_BUILD_SLOW_TESTS=ON`, and the search suites under `test/src/search/` only with `-DLUDI_DCTL_BUILD_SEARCH_TESTS=ON`. The GCC workflow's perft leg sets the first, in Release, and outside pull requests the second as well.
3. Build and test locally (see below).
4. Add an entry to [CHANGELOG.md](CHANGELOG.md) for a change that a user of the library meets.
5. Update the feature table and examples in [README.md](README.md) when the public API changes.

## What a PR must satisfy before it can merge

This repository enforces its quality bar through CI rather than through review discretion. A PR is mergeable once every required check below is green:

- **The supported compiler/platform legs pass.** The [README's compiler table](README.md) is the current matrix: GCC, Clang with libstdc++, Clang with libc++, MinGW, Apple Clang, Clang-CL and MSVC. Each includes every listed `Stable`, `Qualification` and `Development` leg (`17-SVN`, `24-SVN`, and Clang-CL's `2026-Preview`): ludi-dctl tracks the development channel deliberately and none of those legs are advisory.
- **`clang-tidy` is clean.** The [Clang-Tidy workflow](.github/workflows/clang-tidy.yml) runs the checks in [`.clang-tidy`](.clang-tidy) with `WarningsAsErrors: '*'` over the public headers and the tests, the perft and search suites included, so any finding fails the job outright.
- **Coverage does not regress.** The [Coverage workflow](.github/workflows/coverage.yml) measures line and branch coverage with gcovr, and fails below 96% of lines or 89% of branches. The target is 100% of both, and the minimum rises with the coverage, so new code should include tests for every line and meaningful branch it adds. The report excludes `assert(...)` contract checks, compiler-synthesized `= default;` members, exception-unwinding branches, and unreachable branches, none of which are meaningful coverage requirements for correct tests.
- **The move generator matches the published perft counts, and the search the published endgame results.** The perft leg of the [GCC workflow](.github/workflows/gcc.yml) runs every suite under `test/src/perft/` in Release. The suites under `test/src/search/` take longer still, so a pull request leaves them out: a full `tools/ci-local.sh` runs them before a branch is queued, and the weekly canary runs them on `main`.
- **No sanitizer failures.** The [Sanitizers workflow](.github/workflows/sanitizers.yml) runs AddressSanitizer and UndefinedBehaviorSanitizer; both jobs must stay green.
- **The public headers stay self-sufficient.** Each header is compiled as its own translation unit (see `test/CMakeLists.txt`); don't rely on include order from another header.
- **Workflow files pass `actionlint`.** The [Actionlint workflow](.github/workflows/actionlint.yml) validates GitHub Actions syntax and expressions.
- **The documented consumption methods work.** The [Consumption workflow](.github/workflows/consumption.yml) builds a consumer using `find_package`, `add_subdirectory`, and `FetchContent`.
- **CodeQL analysis is clean.** The [CodeQL workflow](.github/workflows/codeql.yml) runs the C/C++ `security-extended` query suite.

The scheduled Toolchain Canary re-runs the compiler workflows weekly, and Scorecard runs on pushes and its own schedule; neither is a pull-request job. Match the surrounding code's style by eye, including the Boost Software License header comment at the top of every source and workflow file.

## Test suite requirements

The library depends on Boost and on xstd-ints, xstd-misc, xstd-bits, ludi-geom and ludi-tree, which CMake fetches at pinned commits when no installed package is found - see [README.md](README.md). Its test suite needs more, none of which is needed to *use* ludi-dctl:

| Tool | Needed for | Notes |
| :--- | :--------- | :---- |
| A conforming C++23 compiler | everything | Same requirement as the library; see the table in [README.md](README.md) for the versions under CI |
| [CMake](https://cmake.org/) 3.28+ | configuring and building | `cmake_minimum_required` in [`CMakeLists.txt`](CMakeLists.txt); CTest ships with it |
| [Boost.Test](https://www.boost.io/) | the unit tests under `test/src/` | Declared, with the library's Boost dependencies, in the checked-in [`vcpkg.json`](vcpkg.json) manifest; the `*-vcpkg` presets pick it up from a `VCPKG_ROOT`-configured vcpkg, or install it with your system package manager |
| [gcovr](https://gcovr.com/) | reproducing the coverage gate | Only for the workflow below; `pip install gcovr` |
| `clang-tidy` and `run-clang-tidy` | reproducing the clang-tidy gate | Only for the workflow below |

## Building and testing locally

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The repository also provides CMake presets for common local configurations:

```sh
cmake --preset dev
cmake --build --preset dev
ctest --preset dev
```

The `*-vcpkg` presets additionally resolve Boost through vcpkg, using the toolchain at `VCPKG_ROOT`:

```sh
cmake --preset dev-vcpkg
cmake --build --preset dev-vcpkg
ctest --preset dev-vcpkg
```

To run the perft and search suites as well, in Release:

```sh
cmake -S . -B build/perft -DCMAKE_BUILD_TYPE=Release -DLUDI_DCTL_BUILD_SLOW_TESTS=ON -DLUDI_DCTL_BUILD_SEARCH_TESTS=ON
cmake --build build/perft
ctest --test-dir build/perft -R '^(perft|search)[.]' --output-on-failure
```

### Reproducing the coverage report

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_COMPILER=g++-15 \
  -DCMAKE_CXX_FLAGS="--coverage -O0 -g" -DCMAKE_EXE_LINKER_FLAGS="--coverage"
cmake --build build
ctest --test-dir build --output-on-failure
gcovr --root . --gcov-executable gcov-15 \
  --exclude 'test/.*' --exclude 'example/.*' --exclude 'build/.*' \
  --exclude-lines-by-pattern '^\s*assert\(' \
  --exclude-lines-by-pattern '=\s*default;' \
  --exclude-branches-by-pattern '^\s*assert\(' \
  --exclude-branches-by-pattern '^\s*.*=\s*default;' \
  --exclude-throw-branches --exclude-unreachable-branches \
  --print-summary --fail-under-line 96 --fail-under-branch 89
```

### Reproducing the clang-tidy gate

```sh
cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
run-clang-tidy-22 -quiet -p build "$PWD/build/test/header_self_sufficiency/.*"
```

## License

By contributing, you agree that your contributions will be licensed under the [Boost Software License, Version 1.0](LICENSE_1_0.txt), the same license that covers the rest of this repository.
