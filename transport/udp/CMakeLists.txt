# Sends and receives OSC over UDP.
add_library (oscpp_udp STATIC
    oscpp/udp/UdpConnection.cpp
    oscpp/udp/UdpConnection.h
)
add_library (oscpp::udp ALIAS oscpp_udp)

target_include_directories (oscpp_udp PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries (oscpp_udp PUBLIC oscpp::connection)
if (WIN32)
    target_link_libraries (oscpp_udp PRIVATE ws2_32)
endif()
oscpp_enable_warnings (oscpp_udp)
