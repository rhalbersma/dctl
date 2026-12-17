#          Copyright Rein Halbersma 2010-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

cmake_minimum_required(VERSION 3.30)
project(
    dctl
    VERSION 0.1.0
    DESCRIPTION "Draughts and Checkers Template Library"
    HOMEPAGE_URL "https://github.com/rhalbersma/dctl"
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

find_package(Boost 1.83 CONFIG REQUIRED)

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
        include/dctl/algo.hpp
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
        include/dctl/core.hpp
        include/dctl/core/action.hpp
        include/dctl/core/action/basic_action.hpp
        include/dctl/core/action/ostream.hpp
        include/dctl/core/board.hpp
        include/dctl/core/board/basic_board.hpp
        include/dctl/core/board/board.hpp
        include/dctl/core/board/direction.hpp
        include/dctl/core/board/mask.hpp
        include/dctl/core/game.hpp
        include/dctl/core/model.hpp
        include/dctl/core/model/basic_model.hpp
        include/dctl/core/model/basic_retro_model.hpp
        include/dctl/core/model/basic_retro_transition.hpp
        include/dctl/core/model/basic_transition.hpp
        include/dctl/core/model/container.hpp
        include/dctl/core/model/detail/builder.hpp
        include/dctl/core/model/detail/jumps.hpp
        include/dctl/core/model/detail/king_jumps.hpp
        include/dctl/core/model/detail/king_moves.hpp
        include/dctl/core/model/detail/moves.hpp
        include/dctl/core/model/detail/orientation.hpp
        include/dctl/core/model/detail/pattern.hpp
        include/dctl/core/model/detail/pawn_jumps.hpp
        include/dctl/core/model/detail/pawn_moves.hpp
        include/dctl/core/model/detail/raii.hpp
        include/dctl/core/model/detail/tables.hpp
        include/dctl/core/model/detail/unroll.hpp
        include/dctl/core/model/successor.hpp
        include/dctl/core/rules.hpp
        include/dctl/core/rules/basic_rules.hpp
        include/dctl/core/rules/checkers.hpp
        include/dctl/core/rules/czech.hpp
        include/dctl/core/rules/frisian.hpp
        include/dctl/core/rules/international.hpp
        include/dctl/core/rules/italian.hpp
        include/dctl/core/rules/killer.hpp
        include/dctl/core/rules/pool.hpp
        include/dctl/core/rules/rules.hpp
        include/dctl/core/rules/russian.hpp
        include/dctl/core/rules/spanish.hpp
        include/dctl/core/rules/thai.hpp
        include/dctl/core/rules/type_traits.hpp
        include/dctl/core/state.hpp
        include/dctl/core/variant.hpp
        include/dctl/core/state/basic_state.hpp
        include/dctl/core/state/color.hpp
        include/dctl/core/state/ostream.hpp
        include/dctl/core/state/piece.hpp
        include/dctl/core/state/position.hpp
        include/dctl/core/state/position/bwk.hpp
        include/dctl/core/state/position/bwke.hpp
        include/dctl/core/state/position/c2p2e.hpp
        include/dctl/core/state/position/cp22e.hpp
        include/dctl/core/state/position/legal.hpp
        include/dctl/core/state/position/wpo.hpp
        include/dctl/core/ui/basic_token_set.hpp
        include/dctl/core/ui/color.hpp
        include/dctl/core/ui/content.hpp
        include/dctl/core/ui/diagram.hpp
        include/dctl/core/ui/dxp.hpp
        include/dctl/core/ui/dxp/message.hpp
        include/dctl/core/ui/dxp/state.hpp
        include/dctl/core/ui/pdn.hpp
        include/dctl/core/ui/pdn/state.hpp
        include/dctl/core/ui/string.hpp
        include/dctl/egdb.hpp
        include/dctl/egdb/binomial.hpp
        include/dctl/egdb/build.hpp
        include/dctl/egdb/database.hpp
        include/dctl/egdb/divide.hpp
        include/dctl/egdb/index.hpp
        include/dctl/eval.hpp
        include/dctl/eval/delta.hpp
        include/dctl/eval/feature.hpp
        include/dctl/eval/score.hpp
        include/dctl/eval/weight.hpp
        include/dctl/util/hash/dual_map.hpp
        include/dctl/util/hash/extract.hpp
        include/dctl/util/hash/map.hpp
        include/dctl/util/hash/replace.hpp
        include/dctl/util/statistics.hpp
        include/dctl/util/stopwatch.hpp
        include/dctl/util/type_traits.hpp
        include/dctl/util/units.hpp
        include/dctl/util/zobrist/accumulate.hpp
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
