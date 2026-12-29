cmake_minimum_required (VERSION 3.12)
project (oscpp VERSION 0.1.0 LANGUAGES CXX)

option (BUILD_TESTS "Build tests" OFF)

add_subdirectory (core)

# transport/ is not built yet: it still depends on JUCE.

if (BUILD_TESTS)
    enable_testing()
    add_subdirectory (tests)
endif()
