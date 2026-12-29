add_executable (Tests
    main.cpp
    Test_OscArgument.cpp
    Test_OscBundle.cpp
    Test_OscMessage.cpp
    Test_OscSlip.cpp
)

target_include_directories (Tests SYSTEM PRIVATE doctest)
target_link_libraries (Tests PRIVATE oscpp::core)
add_test (NAME Tests COMMAND Tests)
