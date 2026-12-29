# Sends and receives OSC over UDP.
add_library (oscpp_udp STATIC
    oscpp/udp/UdpChannel.cpp
    oscpp/udp/UdpChannel.h
    oscpp/udp/UdpConnection.cpp
    oscpp/udp/UdpConnection.h
    oscpp/udp/UdpSender.cpp
    oscpp/udp/UdpSender.h
)
add_library (oscpp::udp ALIAS oscpp_udp)

target_include_directories (oscpp_udp PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries (oscpp_udp PUBLIC oscpp::connection)
if (WIN32)
    target_link_libraries (oscpp_udp PRIVATE ws2_32)
endif()
oscpp_enable_warnings (oscpp_udp)
