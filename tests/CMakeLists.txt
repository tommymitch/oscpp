add_executable (Tests
    main.cpp
    TestHelpers.h
    Test_Address.cpp
    Test_Argument.cpp
    Test_Bundle.cpp
    Test_Decoding.cpp
    Test_Message.cpp
    Test_Slip.cpp
    Test_TimeTag.cpp
)

target_include_directories (Tests SYSTEM PRIVATE doctest)
target_link_libraries (Tests PRIVATE oscpp::core oscpp::slip)
add_test (NAME Tests COMMAND Tests)
