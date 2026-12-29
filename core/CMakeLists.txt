# OSC messages, bundles, and addresses. No dependencies.
add_library (oscpp_core STATIC
    oscpp/Address.cpp
    oscpp/Address.h
    oscpp/Argument.cpp
    oscpp/Argument.h
    oscpp/Bundle.cpp
    oscpp/Bundle.h
    oscpp/ByteOrder.h
    oscpp/Error.cpp
    oscpp/Error.h
    oscpp/Message.cpp
    oscpp/Message.h
    oscpp/TimeTag.h
)
add_library (oscpp::core ALIAS oscpp_core)

target_include_directories (oscpp_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features (oscpp_core PUBLIC cxx_std_17)
oscpp_enable_warnings (oscpp_core)
