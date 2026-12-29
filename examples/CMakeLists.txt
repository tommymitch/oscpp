add_executable (osctool osctool.cpp)
target_link_libraries (osctool PRIVATE oscpp::serial oscpp::udp)
oscpp_enable_warnings (osctool)
