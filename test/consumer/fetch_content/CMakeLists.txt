#          Copyright Rein Halbersma 2010-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

cmake_minimum_required(VERSION 3.28)
project(consumer_fetch_content LANGUAGES CXX)

include(FetchContent)

# The repository root, found by walking up rather than through the
# environment, so this consumer configures outside CI too.
get_filename_component(dctl_root "${CMAKE_CURRENT_SOURCE_DIR}/../../.." ABSOLUTE)

FetchContent_Declare(ludi-dctl SOURCE_DIR "${dctl_root}")
FetchContent_MakeAvailable(ludi-dctl)

add_executable(main ../main.cpp)
target_link_libraries(main PRIVATE ludi::dctl)
