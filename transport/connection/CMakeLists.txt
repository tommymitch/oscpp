# The interface shared by every type of connection.
find_package (Threads REQUIRED)

add_library (oscpp_connection STATIC
    oscpp/connection/Connection.cpp
    oscpp/connection/Connection.h
)
add_library (oscpp::connection ALIAS oscpp_connection)

target_include_directories (oscpp_connection PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries (oscpp_connection PUBLIC oscpp::core Threads::Threads)
oscpp_enable_warnings (oscpp_connection)
