#          Copyright Rein Halbersma 2010-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

add_library(ludi_dctl_test_options INTERFACE)
option(LUDI_DCTL_WARNINGS_AS_ERRORS "Treat warnings as errors in ludi-dctl tests" ${PROJECT_IS_TOP_LEVEL})
# A perft suite runs for minutes in Release and for hours in Debug, so only a build that asks for them has them.
option(LUDI_DCTL_BUILD_SLOW_TESTS "Build the perft suites under test/src/perft" OFF)
# A search suite searches endgames to their end, for minutes in Release, so it too is built only on request.
option(LUDI_DCTL_BUILD_SEARCH_TESTS "Build the search suites under test/src/search" OFF)

# clang-cl reports CXX_COMPILER_ID Clang but only understands its MSVC-style driver flags, not GNU-style ones.
if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    set(ludi_dctl_is_clang_cl ON)
else()
    set(ludi_dctl_is_clang_cl OFF)
endif()

set(cxx_compile_definitions
    BOOST_CONFIG_SUPPRESS_OUTDATED_MESSAGE  # https://github.com/boostorg/config/issues/207
    BOOST_ALL_NO_LIB
    BOOST_TEST_MAIN
    $<$<CXX_COMPILER_ID:MSVC>:
        _SCL_SECURE_NO_WARNINGS
    >
)

set(cxx_compile_options_warnings
    $<$<CXX_COMPILER_ID:MSVC>:
        /W4
        /permissive-
        /bigobj
        /wd4244                             # triggered by 32/64 bit incompatibilities
        /wd4458                             # triggered by types hiding data members
        /wd4459                             # triggered by Boost.Accumulators
        /wd4805                             # triggered by bit-wise XOR on booleans
    >
    $<$<CXX_COMPILER_ID:Clang>:
        -Weverything
        -Wno-unknown-warning-option         # forward compatibility for new Clang warnings
        -Wno-c++98-compat
        -Wno-c++98-compat-pedantic
        -Wno-c++20-compat                   # clang-cl from VS 2022 reports C++20 syntax such as implicit typename as incompatible with earlier standards
        -Wno-c++20-compat-pedantic
        -Wno-c++20-extensions
        -Wno-bitwise-instead-of-logical
        -Wno-covered-switch-default
        -Wno-ctad-maybe-unsupported
        -Wno-padded
        -Wno-unsafe-buffer-usage
        -Wno-nrvo                           # constexpr IIFE table init: no runtime cost either way
        -Wno-c2y-extensions                 # triggered by Boost.Test's use of __COUNTER__
        -Wno-disabled-macro-expansion       # triggered by Boost.Test
        -Wno-global-constructors            # triggered by Boost.Test
        -Wno-used-but-marked-unused         # triggered by Boost.Test
        -Wno-zero-as-null-pointer-constant  # triggered by Boost.Test
        -Wno-lifetime-safety-intra-tu-suggestions             # Clang 23+; suggests [[clang::lifetimebound]], which GCC would reject as unknown
        -Wno-lifetime-safety-intra-tu-constructor-suggestions # ditto, for constructors
        -Wno-lifetime-safety-lifetimebound-violation          # can't verify chained operator<< returns its stream
        -Wno-lifetime-safety-invalidation                     # Clang 23+; flags a container's own clear() as invalidating it
        -Wno-lifetime-safety-experimental-invalidation        # the same warning, as Clang 24-SVN renames it
    >
    $<$<CXX_COMPILER_ID:GNU>:
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wshadow
        -Wsign-compare
        -Wsign-conversion
        -Wsign-promo
    >
    $<$<AND:$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:GNU>>,$<NOT:$<BOOL:${ludi_dctl_is_clang_cl}>>>:
        -pedantic-errors
    >
)

target_compile_definitions(
    ludi_dctl_test_options INTERFACE
    ${cxx_compile_definitions}
)
target_compile_options(
    ludi_dctl_test_options INTERFACE
    ${cxx_compile_options_warnings}
    $<$<AND:$<BOOL:${LUDI_DCTL_WARNINGS_AS_ERRORS}>,$<CXX_COMPILER_ID:MSVC>>:/WX>
    $<$<AND:$<BOOL:${LUDI_DCTL_WARNINGS_AS_ERRORS}>,$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:GNU>>>:-Werror>
    # Pre-empts MinGW's 32-byte aligned stores to a 16-byte aligned stack, which bite the moment AVX is enabled.
    $<$<AND:$<CXX_COMPILER_ID:GNU>,$<PLATFORM_ID:Windows>>:-Wa$<COMMA>-muse-unaligned-vector-move>
    $<$<AND:$<CXX_COMPILER_ID:GNU>,$<PLATFORM_ID:Windows>>:-Wa$<COMMA>-mbig-obj>
)

# The perft and search suites measure the move generator, so they build for the machine they run on.
add_library(ludi_dctl_slow_test_options INTERFACE)
target_compile_options(
    ludi_dctl_slow_test_options INTERFACE
    # Not on Windows, whose x64 ABI aligns the stack to 16 bytes, which GCC's 32-byte AVX spills assume it exceeds.
    $<$<AND:$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:GNU>>,$<NOT:$<PLATFORM_ID:Windows>>>:-march=native>
    # A perft unit inlines past GCC's default budget: at the default, GCC 15 runs board_large 1.9 times slower.
    $<$<CXX_COMPILER_ID:GNU>:--param=inline-unit-growth=200>
    # The king capture's recursion sits at GCC's per-function limit, where a few instructions decide whether it inlines.
    $<$<CXX_COMPILER_ID:GNU>:--param=max-inline-insns-single=400>
)

# Each public header is compiled as its own translation unit, with the unit tests' warnings, proving it self-sufficient.
set(public_header_dir ${PROJECT_SOURCE_DIR}/include)
file(
    GLOB_RECURSE public_headers
    CONFIGURE_DEPENDS
    RELATIVE ${public_header_dir}
    ${public_header_dir}/ludi/dctl/*.hpp
    ${public_header_dir}/ludi/dctl.hpp
)
file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/header_self_sufficiency)

foreach(h ${public_headers})
    string(REPLACE "/" "." header_test_id ${h})
    string(REGEX REPLACE "[.]hpp$" "" header_test_id ${header_test_id})
    set(header_test_source ${CMAKE_CURRENT_BINARY_DIR}/header_self_sufficiency/${header_test_id}.cpp)
    # An IWYU pragma because misc-include-cleaner sees the one include as unused; a trailing return type for main.
    file(
        WRITE ${header_test_source}
        "#include <${h}> // IWYU pragma: keep\nauto main() -> int {}\n"
    )

    add_executable(header.${header_test_id} ${header_test_source})
    target_link_libraries(
        header.${header_test_id} PRIVATE
        ludi::dctl
        ludi_dctl_test_options
    )
    add_test(NAME header.${header_test_id} COMMAND header.${header_test_id})
endforeach()

if(NOT DEFINED Boost_USE_STATIC_LIBS)
    set(Boost_USE_STATIC_LIBS ON)
endif()

find_package(
    Boost CONFIG REQUIRED COMPONENTS
    unit_test_framework
)

set(current_include_dir ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(current_source_dir ${CMAKE_CURRENT_SOURCE_DIR}/src)
file(
    GLOB_RECURSE targets
    CONFIGURE_DEPENDS
    RELATIVE ${current_source_dir}
    ${current_source_dir}/*.cpp
)

foreach(t ${targets})
    cmake_path(GET t PARENT_PATH target_path)
    cmake_path(GET t STEM target_name_we)
    string(REPLACE "/" "." target_id ${target_path}/${target_name_we})
    string(REGEX REPLACE "^[.]" "" target_id ${target_id})

    set(is_slow OFF)
    if(target_id MATCHES "^(perft|search)[.]")
        set(is_slow ON)
    endif()
    if(target_id MATCHES "^perft[.]" AND NOT LUDI_DCTL_BUILD_SLOW_TESTS)
        continue()
    endif()
    if(target_id MATCHES "^search[.]" AND NOT LUDI_DCTL_BUILD_SEARCH_TESTS)
        continue()
    endif()

    # A program with its own main must not link the framework, whose main object wasm-ld pulls in regardless.
    file(READ ${current_source_dir}/${t} test_source)
    string(FIND "${test_source}" "<boost/test/unit_test.hpp>" unit_test_include)
    set(uses_unit_test OFF)
    if(unit_test_include GREATER_EQUAL 0)
        set(uses_unit_test ON)
    endif()

    add_executable(${target_id} src/${t})

    target_include_directories(
        ${target_id} PRIVATE
        ${current_include_dir}
    )

    target_link_libraries(
        ${target_id} PRIVATE
        ludi::dctl
        $<$<BOOL:${uses_unit_test}>:Boost::unit_test_framework>
        ludi_dctl_test_options
        $<$<BOOL:${is_slow}>:ludi_dctl_slow_test_options>
    )

    add_test(NAME ${target_id} COMMAND ${target_id})
    if(is_slow)
        # In seconds, where CTest's own limit of 1500 would stop the longest endgames on a slow machine.
        set_tests_properties(${target_id} PROPERTIES TIMEOUT 5400)
    endif()
endforeach()
