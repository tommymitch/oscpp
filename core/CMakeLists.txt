# OSC messages, bundles, addresses and SLIP framing. No dependencies.
add_library (oscpp_core STATIC
    OscAddress.cpp
    OscAddress.h
    OscArgument.cpp
    OscArgument.h
    OscBundle.cpp
    OscBundle.h
    OscCommon.h
    OscContent.cpp
    OscContent.h
    OscError.cpp
    OscError.h
    OscMessage.cpp
    OscMessage.h
)
add_library (oscpp::core ALIAS oscpp_core)

target_include_directories (oscpp_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features (oscpp_core PUBLIC cxx_std_17)
