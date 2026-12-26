#          Copyright Rein Halbersma 2010-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

cmake_minimum_required(VERSION 3.28)
project(
    ludi-dctl
    VERSION 0.1.0
    DESCRIPTION "Draughts and Checkers Template Library"
    # Spelled out: project() expands its arguments before it sets PROJECT_NAME, so ${PROJECT_NAME} here is empty.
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

find_package(xstd-ints 0.5.1 CONFIG QUIET)
if(NOT xstd-ints_FOUND)
    FetchContent_Declare(
        xstd-ints
        GIT_REPOSITORY https://github.com/rhalbersma/xstd-ints.git
        GIT_TAG 6563c57574edc72d916505d4d79721043a1df52a # v0.5.3
        SYSTEM
    )
    FetchContent_MakeAvailable(xstd-ints)
endif()

find_package(xstd-misc 0.3.0 CONFIG QUIET)
if(NOT xstd-misc_FOUND)
    FetchContent_Declare(
        xstd-misc
        GIT_REPOSITORY https://github.com/rhalbersma/xstd-misc.git
        GIT_TAG 7cc8b62973bbbd28ef0552b08b9b134507daaab5 # XSTD_INDETERMINATE, after v0.4.1
        SYSTEM
    )
    FetchContent_MakeAvailable(xstd-misc)
endif()

find_package(xstd-bits 0.3.0 CONFIG QUIET)
if(NOT xstd-bits_FOUND)
    FetchContent_Declare(
        xstd-bits
        GIT_REPOSITORY https://github.com/rhalbersma/xstd-bits.git
        GIT_TAG 5a6d5ae416c464a67bd033b7972034b356f36972 # v0.3.1
        SYSTEM
    )
    FetchContent_MakeAvailable(xstd-bits)
endif()

find_package(ludi-geom 0.5.0 CONFIG QUIET)
if(NOT ludi-geom_FOUND)
    FetchContent_Declare(
        ludi-geom
        GIT_REPOSITORY https://github.com/rhalbersma/ludi-geom.git
        GIT_TAG f3fb0c4bdae7d6d735983ed4631e1f8d98e36075 # for v0.6.0
        SYSTEM
    )
    FetchContent_MakeAvailable(ludi-geom)
endif()

find_package(ludi-tree 0.1.0 CONFIG QUIET)
if(NOT ludi-tree_FOUND)
    FetchContent_Declare(
        ludi-tree
        GIT_REPOSITORY https://github.com/rhalbersma/ludi-tree.git
        GIT_TAG a2f014654d6764de89c18d4e00b76632b7c13370 # v0.2.0
        SYSTEM
    )
    FetchContent_MakeAvailable(ludi-tree)
endif()

find_package(Boost 1.92 CONFIG REQUIRED)

add_library(
    ${PROJECT_NAME} INTERFACE
)
# Consumed as ludi::dctl: the package keeps the repository's name (find_package(ludi-dctl)) while the target is a component of one umbrella namespace, as ludi::geom and ludi::tree are. The alias spells what EXPORT_NAME exports, so add_subdirectory and find_package consumers name it alike.
set_target_properties(${PROJECT_NAME} PROPERTIES EXPORT_NAME dctl)
add_library(ludi::dctl ALIAS ${PROJECT_NAME})

target_link_libraries(
    ${PROJECT_NAME} INTERFACE
    Boost::headers
    ludi::geom
    ludi::tree
    xstd::bits
    xstd::ints
    xstd::misc
)

# std::print writes to a Windows console through libstdc++'s experimental library.
if(MINGW)
    target_link_libraries(${PROJECT_NAME} INTERFACE stdc++exp)
endif()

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
        include/ludi/dctl.hpp
        include/ludi/dctl/action.hpp
        include/ludi/dctl/action/basic_action.hpp
        include/ludi/dctl/action/format.hpp
        include/ludi/dctl/board.hpp
        include/ludi/dctl/board/basic_board.hpp
        include/ludi/dctl/board/board.hpp
        include/ludi/dctl/board/direction.hpp
        include/ludi/dctl/board/mask.hpp
        include/ludi/dctl/detail/action/basic_action.hpp
        include/ludi/dctl/detail/action/format.hpp
        include/ludi/dctl/detail/board/basic_board.hpp
        include/ludi/dctl/detail/board/board.hpp
        include/ludi/dctl/detail/board/direction.hpp
        include/ludi/dctl/detail/board/mask.hpp
        include/ludi/dctl/detail/eval/delta.hpp
        include/ludi/dctl/detail/eval/feature.hpp
        include/ludi/dctl/detail/eval/score.hpp
        include/ludi/dctl/detail/eval/weight.hpp
        include/ludi/dctl/detail/game/draw.hpp
        include/ludi/dctl/detail/game/draws.hpp
        include/ludi/dctl/detail/game/objective.hpp
        include/ludi/dctl/detail/game/official_draws.hpp
        include/ludi/dctl/detail/game/record.hpp
        include/ludi/dctl/detail/game/terminal.hpp
        include/ludi/dctl/detail/game/utility.hpp
        include/ludi/dctl/detail/perft/report.hpp
        include/ludi/dctl/detail/rules/basic_rules.hpp
        include/ludi/dctl/detail/rules/checkers.hpp
        include/ludi/dctl/detail/rules/czech.hpp
        include/ludi/dctl/detail/rules/frisian.hpp
        include/ludi/dctl/detail/rules/international.hpp
        include/ludi/dctl/detail/rules/italian.hpp
        include/ludi/dctl/detail/rules/killer.hpp
        include/ludi/dctl/detail/rules/pool.hpp
        include/ludi/dctl/detail/rules/rules.hpp
        include/ludi/dctl/detail/rules/russian.hpp
        include/ludi/dctl/detail/rules/spanish.hpp
        include/ludi/dctl/detail/rules/thai.hpp
        include/ludi/dctl/detail/rules/type_traits.hpp
        include/ludi/dctl/detail/search/draw.hpp
        include/ludi/dctl/detail/search/iteration.hpp
        include/ludi/dctl/detail/search/report.hpp
        include/ludi/dctl/detail/search/search.hpp
        include/ludi/dctl/detail/search/table.hpp
        include/ludi/dctl/detail/search/terminal_value.hpp
        include/ludi/dctl/detail/state/basic_state.hpp
        include/ludi/dctl/detail/state/color.hpp
        include/ludi/dctl/detail/state/hash.hpp
        include/ludi/dctl/detail/state/most_recently_pushed_king.hpp
        include/ludi/dctl/detail/state/format.hpp
        include/ludi/dctl/detail/state/piece.hpp
        include/ludi/dctl/detail/state/position.hpp
        include/ludi/dctl/detail/state/position/bwk.hpp
        include/ludi/dctl/detail/state/position/bwke.hpp
        include/ludi/dctl/detail/state/position/c2p2e.hpp
        include/ludi/dctl/detail/state/position/cp22e.hpp
        include/ludi/dctl/detail/state/position/legal.hpp
        include/ludi/dctl/detail/state/position/wpo.hpp
        include/ludi/dctl/detail/transition/basic_successor.hpp
        include/ludi/dctl/detail/transition/builder.hpp
        include/ludi/dctl/detail/transition/container.hpp
        include/ludi/dctl/detail/transition/jumps.hpp
        include/ludi/dctl/detail/transition/king_jumps.hpp
        include/ludi/dctl/detail/transition/king_moves.hpp
        include/ludi/dctl/detail/transition/moves.hpp
        include/ludi/dctl/detail/transition/orientation.hpp
        include/ludi/dctl/detail/transition/pawn_jumps.hpp
        include/ludi/dctl/detail/transition/pawn_moves.hpp
        include/ludi/dctl/detail/transition/raii.hpp
        include/ludi/dctl/detail/transition/successor_generator.hpp
        include/ludi/dctl/detail/transition/tables.hpp
        include/ludi/dctl/detail/ui/basic_token_set.hpp
        include/ludi/dctl/detail/ui/color.hpp
        include/ludi/dctl/detail/ui/diagram.hpp
        include/ludi/dctl/detail/ui/hub/action.hpp
        include/ludi/dctl/detail/ui/hub/engine.hpp
        include/ludi/dctl/detail/ui/hub/game.hpp
        include/ludi/dctl/detail/ui/hub/limits.hpp
        include/ludi/dctl/detail/ui/hub/line.hpp
        include/ludi/dctl/detail/ui/hub/player.hpp
        include/ludi/dctl/detail/ui/pdn/state.hpp
        include/ludi/dctl/detail/ui/scanner.hpp
        include/ludi/dctl/detail/ui/squares.hpp
        include/ludi/dctl/detail/util/hash/map.hpp
        include/ludi/dctl/detail/util/hash/replace.hpp
        include/ludi/dctl/detail/util/statistics.hpp
        include/ludi/dctl/detail/util/stopwatch.hpp
        include/ludi/dctl/detail/util/type_traits.hpp
        include/ludi/dctl/detail/util/units.hpp
        include/ludi/dctl/detail/variant.hpp
        include/ludi/dctl/eval.hpp
        include/ludi/dctl/eval/delta.hpp
        include/ludi/dctl/eval/feature.hpp
        include/ludi/dctl/eval/score.hpp
        include/ludi/dctl/eval/weight.hpp
        include/ludi/dctl/game.hpp
        include/ludi/dctl/game/basic_game.hpp
        include/ludi/dctl/game/draws.hpp
        include/ludi/dctl/game/objective.hpp
        include/ludi/dctl/game/official_draws.hpp
        include/ludi/dctl/game/record.hpp
        include/ludi/dctl/game/terminal.hpp
        include/ludi/dctl/game/utility.hpp
        include/ludi/dctl/perft.hpp
        include/ludi/dctl/rules.hpp
        include/ludi/dctl/rules/basic_rules.hpp
        include/ludi/dctl/rules/checkers.hpp
        include/ludi/dctl/rules/czech.hpp
        include/ludi/dctl/rules/frisian.hpp
        include/ludi/dctl/rules/international.hpp
        include/ludi/dctl/rules/italian.hpp
        include/ludi/dctl/rules/killer.hpp
        include/ludi/dctl/rules/pool.hpp
        include/ludi/dctl/rules/rules.hpp
        include/ludi/dctl/rules/russian.hpp
        include/ludi/dctl/rules/spanish.hpp
        include/ludi/dctl/rules/thai.hpp
        include/ludi/dctl/rules/type_traits.hpp
        include/ludi/dctl/search.hpp
        include/ludi/dctl/state.hpp
        include/ludi/dctl/state/basic_state.hpp
        include/ludi/dctl/state/color.hpp
        include/ludi/dctl/state/hash.hpp
        include/ludi/dctl/state/format.hpp
        include/ludi/dctl/state/piece.hpp
        include/ludi/dctl/state/position.hpp
        include/ludi/dctl/state/position/bwk.hpp
        include/ludi/dctl/state/position/bwke.hpp
        include/ludi/dctl/state/position/c2p2e.hpp
        include/ludi/dctl/state/position/cp22e.hpp
        include/ludi/dctl/state/position/legal.hpp
        include/ludi/dctl/state/position/wpo.hpp
        include/ludi/dctl/transition.hpp
        include/ludi/dctl/transition/basic_predecessor.hpp
        include/ludi/dctl/transition/basic_successor.hpp
        include/ludi/dctl/transition/container.hpp
        include/ludi/dctl/transition/detail/basic_stage.hpp
        include/ludi/dctl/transition/detail/predecessor_generator.hpp
        include/ludi/dctl/transition/stages.hpp
        include/ludi/dctl/ui/basic_token_set.hpp
        include/ludi/dctl/ui/color.hpp
        include/ludi/dctl/ui/detail/dxp/message.hpp
        include/ludi/dctl/ui/detail/dxp/state.hpp
        include/ludi/dctl/ui/detail/string.hpp
        include/ludi/dctl/ui/diagram.hpp
        include/ludi/dctl/ui/dxp.hpp
        include/ludi/dctl/ui/dxp/message.hpp
        include/ludi/dctl/ui/dxp/state.hpp
        include/ludi/dctl/ui/hub.hpp
        include/ludi/dctl/ui/pdn.hpp
        include/ludi/dctl/ui/pdn/state.hpp
        include/ludi/dctl/ui/string.hpp
        include/ludi/dctl/util/hash/map.hpp
        include/ludi/dctl/util/hash/replace.hpp
        include/ludi/dctl/util/statistics.hpp
        include/ludi/dctl/util/stopwatch.hpp
        include/ludi/dctl/util/type_traits.hpp
        include/ludi/dctl/util/units.hpp
        include/ludi/dctl/util/zobrist/accumulate.hpp
        include/ludi/dctl/variant.hpp
)

# Tests and examples, and their Boost.Test dependency, only exist when ludi-dctl itself is being developed.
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
    NAMESPACE ludi::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)

# Package config and version files, so consumers can locate the installed package with find_package(ludi-dctl CONFIG).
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
