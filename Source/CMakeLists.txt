include_directories (${CMAKE_CURRENT_SOURCE_DIR}/Source)

add_library (
    oscpp STATIC
    OscAddress.cpp
    OscAddress.h
    OscArgument.cpp
    OscArgument.h
    OscBundle.cpp
    OscBundle.h
    OscCommon.h
    #OscConnection.cpp
    #OscConnection.h
    OscContent.cpp
    OscContent.h
    OscError.cpp
    OscError.h
    OscMessage.cpp
    OscMessage.h
)

#source_group (Source Source)

#target_compile_definitions (osc PUBLIC -DUSE_KISS_FFT)