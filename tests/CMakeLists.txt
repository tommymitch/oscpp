add_executable (Tests
    main.cpp
    ConnectionTestHelpers.h
    TestHelpers.h
    Test_Address.cpp
    Test_Argument.cpp
    Test_Bundle.cpp
    Test_Connection.cpp
    Test_Decoding.cpp
    Test_Message.cpp
    Test_Serial.cpp
    Test_Slip.cpp
    Test_TimeTag.cpp
    Test_Udp.cpp
)

target_include_directories (Tests SYSTEM PRIVATE doctest)
target_link_libraries (Tests PRIVATE oscpp::serial oscpp::slip oscpp::udp)
# between them these run every test, and they can run at the same time with ctest -j
add_test (NAME Core COMMAND Tests --test-suite-exclude=Connection,Serial,Udp)
add_test (NAME Connections COMMAND Tests --test-suite=Connection,Serial,Udp)
