cmake_minimum_required (VERSION 3.13)
project (oscpp VERSION 0.2.0 LANGUAGES CXX)

option (BUILD_TESTS "Build tests" OFF)
option (BUILD_EXAMPLES "Build examples" OFF)
option (OSCPP_SANITIZE "Build with the address and undefined behaviour sanitizers (GCC and Clang)" OFF)

if (OSCPP_SANITIZE)
    add_compile_options (-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
    add_link_options (-fsanitize=address,undefined)
endif()

function (oscpp_enable_warnings target)
    if (MSVC)
        target_compile_options (${target} PRIVATE /W4)
    else()
        target_compile_options (${target} PRIVATE -Wall -Wextra -Wshadow)
    endif()
endfunction()

add_subdirectory (core)
add_subdirectory (transport)

if (BUILD_EXAMPLES)
    add_subdirectory (examples)
endif()

if (BUILD_TESTS)
    enable_testing()
    add_subdirectory (tests)
endif()
