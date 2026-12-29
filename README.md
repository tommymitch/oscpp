# OSC++

A portable C++17 library for [Open Sound Control](https://opensoundcontrol.stanford.edu/spec-1_0.html). It encodes and decodes OSC 1.0 messages and bundles, including all of the optional argument types, matches address patterns, and sends and receives over UDP and serial.

## Using it

```cpp
#include <oscpp/Bundle.h>

// Encoding
osc::Message message ("/synth/filter", 440.0f, "lowpass", 2);
std::vector<char> data = message.encode();

// Decoding a message or bundle
if (auto packet = osc::Packet::decode (data.data(), data.size()))
    packet->forEachMessage ([] (const osc::Message& m, osc::TimeTag timeTag)
    {
        if (m.matches ("/synth/filter") && m.getNumberOfArguments() > 0 && m[0].isFloat32())
            setFilter (m[0].getFloat32());
    });
else
    std::cerr << osc::getDescription (packet.getError());
```

Check an argument's type before reading it: reading the wrong type throws `std::bad_variant_access`.

`matches()` handles all of the OSC wildcards, so a message sent to `/synth/*` or `/{synth,mixer}/filter` also matches `/synth/filter`. It includes the `//` wildcard from OSC 1.1.

Sending and receiving over UDP:

```cpp
#include <oscpp/udp/UdpConnection.h>

struct Printer : osc::Connection::Listener
{
    // called on the connection's receive thread
    void messageReceived (const osc::Message& message, osc::TimeTag) override
    {
        std::cout << message.toString() << std::endl;
    }
};

Printer printer;
osc::UdpConnection connection;
connection.addListener (printer);

// send to port 8000 on this computer, and receive on port 9000
if (const auto status = connection.connect ({ "127.0.0.1", 8000, 9000 }))
    connection.send (osc::Message ("/hello", 1));
else
    std::cerr << status.getErrorMessage();
```

To only receive, use `connection.connect (osc::UdpConnection::receiveOnly (9000))`. To only send, use `osc::UdpSender`, which doesn't need a thread:

```cpp
#include <oscpp/udp/UdpSender.h>

osc::UdpSender sender;

if (const auto status = sender.connect ("127.0.0.1", 8000))
    sender.send (osc::Message ("/hello", 1));
```

Serial works in the same way as `UdpConnection`, and uses 115200 baud, 8 data bits, no parity and 1 stop bit unless you change the settings:

```cpp
#include <oscpp/serial/SerialConnection.h>

osc::SerialConnection connection;
connection.addListener (printer);

for (const auto& name : osc::SerialConnection::getAvailablePorts())
    std::cout << name << std::endl;

if (const auto status = connection.connect ({ "/dev/cu.usbmodem101" })) // or "COM3" on Windows
    connection.send (osc::Message ("/led", 1));
```

With CMake:

```cmake
add_subdirectory (oscpp)
target_link_libraries (your_target PRIVATE oscpp::udp oscpp::serial) # or just oscpp::core
```

## Layout

- `core/` - messages, bundles, arguments and addresses. No dependencies. CMake target: `oscpp::core`
- `transport/slip/` - SLIP framing, for sending packets over streams such as serial. No dependencies, so it can be used on its own. CMake target: `oscpp::slip`
- `transport/connection/` - the interface shared by every type of connection. CMake target: `oscpp::connection`
- `transport/udp/` - UDP connections. CMake target: `oscpp::udp`
- `transport/serial/` - serial connections, using SLIP. CMake target: `oscpp::serial`
- `examples/` - example programs
- `tests/` - unit tests

## Trying it out

`osctool` prints the messages that arrive over UDP or serial, and sends the ones that you type. It's useful for testing a device, and its source in `examples/osctool.cpp` shows how to use the library.

```
cmake -S . -B build -DBUILD_EXAMPLES=ON
cmake --build build

build/examples/osctool ports
build/examples/osctool serial /dev/cu.usbmodem101
build/examples/osctool udp 127.0.0.1 8000 9000
```

With Visual Studio, the program is in `build/examples/Debug` instead. Once it's connected, type a message such as `/led 1` and press Enter to send it.

## Running the tests

```
cmake -S . -B build -DBUILD_TESTS=ON
cmake --build build
ctest --test-dir build -C Debug --output-on-failure
```

Add `-DOSCPP_SANITIZE=ON` to check for memory errors and undefined behaviour with GCC or Clang.

## Credits

OSC++ was originally written by Tom Mitchell and Adam Stark for [MiMU Gloves](https://mimugloves.com). It was inspired by Seb Madgwick's [OSC99](https://github.com/xioTechnologies/OSC99), which the original address matching came from.

The tests use [doctest](https://github.com/doctest/doctest) by Viktor Kirilov.
