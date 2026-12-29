# SLIP framing, for sending packets over streams of bytes. No dependencies, not even oscpp::core.
add_library (oscpp_slip STATIC
    oscpp/slip/Slip.cpp
    oscpp/slip/Slip.h
)
add_library (oscpp::slip ALIAS oscpp_slip)

target_include_directories (oscpp_slip PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features (oscpp_slip PUBLIC cxx_std_17)
oscpp_enable_warnings (oscpp_slip)
