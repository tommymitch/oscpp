include_directories (doctest)
include_directories (${oscpp_SOURCE_DIR}/Source)

add_executable (Tests 
    main.cpp 
    Test_OscArgument.cpp
    Test_OscBundle.cpp
    Test_OscMessage.cpp
    Test_OscSlip.cpp
    )

target_link_libraries (Tests oscpp)
target_compile_features (Tests PRIVATE cxx_std_17)
add_test (NAME Tests COMMAND Tests)