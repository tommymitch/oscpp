# Sends and receives OSC over serial ports, using SLIP.
add_library (oscpp_serial STATIC
    oscpp/serial/SerialConnection.cpp
    oscpp/serial/SerialConnection.h
    oscpp/serial/SerialPort.h
)
add_library (oscpp::serial ALIAS oscpp_serial)

target_include_directories (oscpp_serial PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries (oscpp_serial PUBLIC oscpp::connection PRIVATE oscpp::slip)

if (WIN32)
    target_sources (oscpp_serial PRIVATE oscpp/serial/SerialPort_windows.cpp)
    target_link_libraries (oscpp_serial PRIVATE advapi32)
else()
    target_sources (oscpp_serial PRIVATE oscpp/serial/SerialPort_posix.cpp)
endif()

if (APPLE)
    target_link_libraries (oscpp_serial PRIVATE "-framework IOKit" "-framework CoreFoundation")
endif()

oscpp_enable_warnings (oscpp_serial)
