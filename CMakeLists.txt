#          Copyright Rein Halbersma 2010-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

cmake_minimum_required(VERSION 3.28)
project(
    dctl
    VERSION 0.1.0
    DESCRIPTION "Draughts and Checkers Template Library"
    HOMEPAGE_URL "https://github.com/rhalbersma/ludi-dctl"
    LANGUAGES CXX
)

include(GNUInstallDirs)

# Keep every target created by this project in the strictly conforming C++ dialect.
set(CMAKE_CXX_EXTENSIONS OFF)

# Each dependency is taken from an installed package when one is found, and otherwise fetched at a pinned commit.
# A local checkout overrides the pin with -DFETCHCONTENT_SOURCE_DIR_<NAME>=<path>, as for a branch not yet merged.
# SYSTEM keeps their headers out of this project's warnings, as an installed package's already are.
include(FetchContent)

find_package(xstd-ints 0.4.0 CONFIG QUIET)
if(NOT xstd-ints_FOUND)
    FetchContent_Declare(
        xstd-ints
        GIT_REPOSITORY https://github.com/rhalbersma/xstd-ints.git
        GIT_TAG cc82a9f5b691826b5a4028433319ec1ac5c3dd43 # v0.4.0
        SYSTEM
    )
    FetchContent_MakeAvailable(xstd-ints)
endif()

find_package(xstd-misc 0.3.0 CONFIG QUIET)
if(NOT xstd-misc_FOUND)
    FetchContent_Declare(
        xstd-misc
        GIT_REPOSITORY https://github.com/rhalbersma/xstd-misc.git
        GIT_TAG c1e6218a82756b292c9e1f5ea3e0e1475585a57a # v0.3.0
        SYSTEM
    )
    FetchContent_MakeAvailable(xstd-misc)
endif()

find_package(xstd-bits 0.2.0 CONFIG QUIET)
if(NOT xstd-bits_FOUND)
    FetchContent_Declare(
        xstd-bits
        GIT_REPOSITORY https://github.com/rhalbersma/xstd-bits.git
        GIT_TAG 69e9aa6eafac331640b46b6008f0007cc36bb115 # v0.2.0
        SYSTEM
    )
    FetchContent_MakeAvailable(xstd-bits)
endif()

find_package(tabula 0.4.0 CONFIG QUIET)
if(NOT tabula_FOUND)
    FetchContent_Declare(
        tabula
        GIT_REPOSITORY https://github.com/rhalbersma/tabula.git
        GIT_TAG ecacd1d1e9323dc750db45a7ed00a8d8aa503bb9 # v0.4.0
        SYSTEM
    )
    FetchContent_MakeAvailable(tabula)
endif()

find_package(Boost 1.92 CONFIG REQUIRED)

add_library(
    ${PROJECT_NAME} INTERFACE
)
add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

target_link_libraries(
    ${PROJECT_NAME} INTERFACE
    Boost::headers
    tabula::tabula
    xstd::bits
    xstd::ints
    xstd::misc
)

# No target_include_directories: the HEADERS file set adds its base directory to the build interface, and
# install(TARGETS ... FILE_SET) adds the install destination to the install interface.
target_compile_features(
    ${PROJECT_NAME} INTERFACE
    cxx_std_23
)

target_sources(
    ${PROJECT_NAME} INTERFACE
    FILE_SET HEADERS
    BASE_DIRS include
    FILES
        include/dctl.hpp
        include/dctl/action.hpp
        include/dctl/action/basic_action.hpp
        include/dctl/action/ostream.hpp
        include/dctl/algo.hpp
        include/dctl/algo/detail/node.hpp
        include/dctl/algo/detail/search/bound.hpp
        include/dctl/algo/detail/search/objective.hpp
        include/dctl/algo/detail/search/ply.hpp
        include/dctl/algo/detail/search/score.hpp
        include/dctl/algo/detail/search/transposition.hpp
        include/dctl/algo/detail/search/variation.hpp
        include/dctl/algo/node.hpp
        include/dctl/algo/search/bound.hpp
        include/dctl/algo/search/objective.hpp
        include/dctl/algo/search/ply.hpp
        include/dctl/algo/search/root.hpp
        include/dctl/algo/search/score.hpp
        include/dctl/algo/search/transposition.hpp
        include/dctl/algo/search/variation.hpp
        include/dctl/algo/traversal/root.hpp
        include/dctl/algo/traversal/transposition.hpp
        include/dctl/board.hpp
        include/dctl/board/basic_board.hpp
        include/dctl/board/board.hpp
        include/dctl/board/direction.hpp
        include/dctl/board/mask.hpp
        include/dctl/detail/action/basic_action.hpp
        include/dctl/detail/action/ostream.hpp
        include/dctl/detail/board/basic_board.hpp
        include/dctl/detail/board/board.hpp
        include/dctl/detail/board/direction.hpp
        include/dctl/detail/board/mask.hpp
        include/dctl/detail/eval/delta.hpp
        include/dctl/detail/eval/feature.hpp
        include/dctl/detail/eval/score.hpp
        include/dctl/detail/eval/weight.hpp
        include/dctl/detail/rules/basic_rules.hpp
        include/dctl/detail/rules/checkers.hpp
        include/dctl/detail/rules/czech.hpp
        include/dctl/detail/rules/frisian.hpp
        include/dctl/detail/rules/international.hpp
        include/dctl/detail/rules/italian.hpp
        include/dctl/detail/rules/killer.hpp
        include/dctl/detail/rules/pool.hpp
        include/dctl/detail/rules/rules.hpp
        include/dctl/detail/rules/russian.hpp
        include/dctl/detail/rules/spanish.hpp
        include/dctl/detail/rules/thai.hpp
        include/dctl/detail/rules/type_traits.hpp
        include/dctl/detail/state/basic_state.hpp
        include/dctl/detail/state/color.hpp
        include/dctl/detail/state/ostream.hpp
        include/dctl/detail/state/piece.hpp
        include/dctl/detail/state/position.hpp
        include/dctl/detail/state/position/bwk.hpp
        include/dctl/detail/state/position/bwke.hpp
        include/dctl/detail/state/position/c2p2e.hpp
        include/dctl/detail/state/position/cp22e.hpp
        include/dctl/detail/state/position/legal.hpp
        include/dctl/detail/state/position/wpo.hpp
        include/dctl/detail/transition/basic_successor.hpp
        include/dctl/detail/transition/builder.hpp
        include/dctl/detail/transition/container.hpp
        include/dctl/detail/transition/jumps.hpp
        include/dctl/detail/transition/king_jumps.hpp
        include/dctl/detail/transition/king_moves.hpp
        include/dctl/detail/transition/moves.hpp
        include/dctl/detail/transition/orientation.hpp
        include/dctl/detail/transition/pattern.hpp
        include/dctl/detail/transition/pawn_jumps.hpp
        include/dctl/detail/transition/pawn_moves.hpp
        include/dctl/detail/transition/raii.hpp
        include/dctl/detail/transition/successor_generator.hpp
        include/dctl/detail/transition/tables.hpp
        include/dctl/detail/transition/unroll.hpp
        include/dctl/detail/ui/basic_token_set.hpp
        include/dctl/detail/ui/color.hpp
        include/dctl/detail/ui/content.hpp
        include/dctl/detail/ui/diagram.hpp
        include/dctl/detail/ui/pdn/state.hpp
        include/dctl/detail/util/hash/extract.hpp
        include/dctl/detail/util/hash/map.hpp
        include/dctl/detail/util/hash/replace.hpp
        include/dctl/detail/util/statistics.hpp
        include/dctl/detail/util/stopwatch.hpp
        include/dctl/detail/util/type_traits.hpp
        include/dctl/detail/util/units.hpp
        include/dctl/detail/variant.hpp
        include/dctl/egdb.hpp
        include/dctl/egdb/binomial.hpp
        include/dctl/egdb/build.hpp
        include/dctl/egdb/database.hpp
        include/dctl/egdb/detail/binomial.hpp
        include/dctl/egdb/detail/index.hpp
        include/dctl/egdb/divide.hpp
        include/dctl/egdb/index.hpp
        include/dctl/eval.hpp
        include/dctl/eval/delta.hpp
        include/dctl/eval/feature.hpp
        include/dctl/eval/score.hpp
        include/dctl/eval/weight.hpp
        include/dctl/game.hpp
        include/dctl/game/basic_game.hpp
        include/dctl/game/detail/objective.hpp
        include/dctl/game/detail/terminal.hpp
        include/dctl/game/detail/utility.hpp
        include/dctl/game/objective.hpp
        include/dctl/game/terminal.hpp
        include/dctl/game/utility.hpp
        include/dctl/rules.hpp
        include/dctl/rules/basic_rules.hpp
        include/dctl/rules/checkers.hpp
        include/dctl/rules/czech.hpp
        include/dctl/rules/frisian.hpp
        include/dctl/rules/international.hpp
        include/dctl/rules/italian.hpp
        include/dctl/rules/killer.hpp
        include/dctl/rules/pool.hpp
        include/dctl/rules/rules.hpp
        include/dctl/rules/russian.hpp
        include/dctl/rules/spanish.hpp
        include/dctl/rules/thai.hpp
        include/dctl/rules/type_traits.hpp
        include/dctl/state.hpp
        include/dctl/state/basic_state.hpp
        include/dctl/state/color.hpp
        include/dctl/state/ostream.hpp
        include/dctl/state/piece.hpp
        include/dctl/state/position.hpp
        include/dctl/state/position/bwk.hpp
        include/dctl/state/position/bwke.hpp
        include/dctl/state/position/c2p2e.hpp
        include/dctl/state/position/cp22e.hpp
        include/dctl/state/position/legal.hpp
        include/dctl/state/position/wpo.hpp
        include/dctl/transition.hpp
        include/dctl/transition/basic_predecessor.hpp
        include/dctl/transition/basic_successor.hpp
        include/dctl/transition/container.hpp
        include/dctl/transition/detail/predecessor_generator.hpp
        include/dctl/ui/basic_token_set.hpp
        include/dctl/ui/color.hpp
        include/dctl/ui/content.hpp
        include/dctl/ui/detail/dxp/message.hpp
        include/dctl/ui/detail/dxp/state.hpp
        include/dctl/ui/detail/string.hpp
        include/dctl/ui/diagram.hpp
        include/dctl/ui/dxp.hpp
        include/dctl/ui/dxp/message.hpp
        include/dctl/ui/dxp/state.hpp
        include/dctl/ui/pdn.hpp
        include/dctl/ui/pdn/state.hpp
        include/dctl/ui/string.hpp
        include/dctl/util/hash/dual_map.hpp
        include/dctl/util/hash/extract.hpp
        include/dctl/util/hash/map.hpp
        include/dctl/util/hash/replace.hpp
        include/dctl/util/statistics.hpp
        include/dctl/util/stopwatch.hpp
        include/dctl/util/type_traits.hpp
        include/dctl/util/units.hpp
        include/dctl/util/zobrist/accumulate.hpp
        include/dctl/variant.hpp
)

# Tests and examples, and their Boost.Test dependency, only exist when dctl itself is being developed.
if(PROJECT_IS_TOP_LEVEL)
    include(CTest)
    if(BUILD_TESTING)
        add_subdirectory(test)
        add_subdirectory(example)
    endif()
endif()

install(
    TARGETS ${PROJECT_NAME}
    EXPORT ${PROJECT_NAME}Targets
    FILE_SET HEADERS
)
install(
    EXPORT ${PROJECT_NAME}Targets
    NAMESPACE ${PROJECT_NAME}::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)

# Package config and version files, so consumers can locate the installed package with find_package(dctl CONFIG).
include(CMakePackageConfigHelpers)
configure_package_config_file(
    cmake/${PROJECT_NAME}Config.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
    COMPATIBILITY SameMinorVersion
    ARCH_INDEPENDENT
)
install(
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)
