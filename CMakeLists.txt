#          Copyright Rein Halbersma 2010-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

cmake_minimum_required(VERSION 3.30)
project(
    dctl
    HOMEPAGE_URL https://github.com/rhalbersma/dctl
    LANGUAGES CXX
)

include(FetchContent)

# Each dependency is taken from an installed package when one is found, and otherwise fetched at a pinned commit.
# A local checkout overrides the pin with -DFETCHCONTENT_SOURCE_DIR_<NAME>=<path>, as for a branch not yet merged.
# SYSTEM keeps their headers out of this project's warnings, as an installed package's already are.
find_package(xstd-ints 0.2.1 CONFIG QUIET)
if(NOT xstd-ints_FOUND)
    FetchContent_Declare(
        xstd-ints
        GIT_REPOSITORY https://github.com/rhalbersma/xstd-ints.git
        GIT_TAG d17d66f2e70433499d8abfe87ff740df85756f80 # v0.2.1
        SYSTEM
    )
    FetchContent_MakeAvailable(xstd-ints)
endif()

find_package(xstd-misc 0.2.0 CONFIG QUIET)
if(NOT xstd-misc_FOUND)
    FetchContent_Declare(
        xstd-misc
        GIT_REPOSITORY https://github.com/rhalbersma/xstd-misc.git
        GIT_TAG 02a2477a7fd09b44b3db8eff5e45b73eea084d9d # v0.2.0
        SYSTEM
    )
    FetchContent_MakeAvailable(xstd-misc)
endif()

find_package(xstd-bits CONFIG QUIET)
if(NOT xstd-bits_FOUND)
    FetchContent_Declare(
        xstd-bits
        GIT_REPOSITORY https://github.com/rhalbersma/xstd-bits.git
        GIT_TAG 0d11e0790afb6a7a53aa81c4d0f8a551362490d3 # main
        SYSTEM
    )
    FetchContent_MakeAvailable(xstd-bits)
endif()

find_package(tabula CONFIG QUIET)
if(NOT tabula_FOUND)
    FetchContent_Declare(
        tabula
        GIT_REPOSITORY https://github.com/rhalbersma/tabula.git
        GIT_TAG 7ed242e0ea83a444e06678cc078fb79dcc78260b # main
        SYSTEM
    )
    FetchContent_MakeAvailable(tabula)
endif()

find_package(Boost 1.83 CONFIG REQUIRED)

add_library(
    ${PROJECT_NAME} INTERFACE
)

target_include_directories(
    ${PROJECT_NAME} INTERFACE
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(
    ${PROJECT_NAME} INTERFACE
    Boost::headers
    tabula::tabula
    xstd::bits
    xstd::ints
    xstd::misc
)

target_compile_features(
    ${PROJECT_NAME} INTERFACE
    cxx_std_26
)

include(CTest)
add_subdirectory(test)
add_subdirectory(example)
