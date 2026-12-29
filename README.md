# OSC++ #


OSC++ is a portable modern C++ OSC library implementing the OSC 1.0 specification including all optional argument types. The library also includes SLIP helpers for encoding and decoding OSC packets via unframed protocols such as UART/serial as required by the OSC 1.1 specification.

The following definitions may be modified in OscCommon.h as required by the user application: LITTLE_ENDIAN_PLATFORM, MAX_TRANSPORT_SIZE, OSC_ERROR_MESSAGES_ENABLED.

Inspired by Seb Madgwick's OSC99
https://github.com/xioTechnologies/OSC99


## To Run Tests

To run the tests via cmake...

	mkdir build && cd build
    cmake .. -DBUILD_TESTS=ON 
    cmake --build .
    ctest -C Debug -VV