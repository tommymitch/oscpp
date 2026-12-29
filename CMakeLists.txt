cmake_minimum_required (VERSION 3.12)
project (oscpp VERSION 0.1.0)

set (CMAKE_CXX_STANDARD 17)

option (BUILD_TESTS "Build tests" OFF)

add_subdirectory (Source)

if (BUILD_TESTS)
    enable_testing()
    add_subdirectory (Tests)
endif (BUILD_TESTS)

set (CMAKE_SUPPRESS_REGENERATION true)

