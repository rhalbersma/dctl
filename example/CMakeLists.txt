#          Copyright Rein Halbersma 2010-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

set(current_source_dir ${CMAKE_CURRENT_SOURCE_DIR})
file(
    GLOB targets
    CONFIGURE_DEPENDS
    RELATIVE ${current_source_dir}
    ${current_source_dir}/*.cpp
)

find_package(Threads REQUIRED)

foreach(t ${targets})
    cmake_path(GET t STEM target_id)
    add_executable(example.${target_id} ${t})
    target_link_libraries(
        example.${target_id} PRIVATE
        ludi::dctl
        ludi_dctl_test_options
        Threads::Threads
    )
endforeach()
