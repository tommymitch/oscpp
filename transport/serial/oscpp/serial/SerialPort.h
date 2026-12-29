#pragma once

#include <oscpp/connection/Connection.h>

#include <chrono>
#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace osc
{

/**
 * A serial port that sends and receives plain bytes. To send and receive OSC, use SerialConnection.
 *
 * One thread can read while another writes, but don't do anything else from two threads at once.
 */
class SerialPort
{
public:
    enum class Parity       { NoParity, Even, Odd };
    enum class StopBits     { One, Two };
    enum class FlowControl  { NoFlowControl, Hardware, Software };

    struct Settings
    {
        /** One of the names from getAvailablePorts(), such as "/dev/cu.usbmodem101" or "COM3". */
        std::string portName;

        /** Any rate can be used on macOS and Windows if the device supports it. Linux only allows the
            standard ones. */
        int baudRate = 115200;

        int dataBits = 8;
        Parity parity = Parity::NoParity;
        StopBits stopBits = StopBits::One;
        FlowControl flowControl = FlowControl::NoFlowControl;
    };

    /** Returns the names of the serial ports on this computer, including any that are already in use. */
    static std::vector<std::string> getAvailablePorts();

    SerialPort();
    ~SerialPort();

    SerialPort (const SerialPort&) = delete;
    SerialPort& operator= (const SerialPort&) = delete;

    /** Opens a port so that nothing else can use it, after closing any that is already open. */
    Status open (const Settings& settings);

    /** Closes the port, after waiting briefly for anything already written to be sent. */
    void close();

    bool isOpen() const noexcept;

    /** Waits until something arrives, or for up to the timeout. Returns the number of bytes read, which
        can be zero, or nothing if the port has stopped working, such as by being unplugged. */
    std::optional<size_t> read (char* destination, size_t maximumSize, std::chrono::milliseconds timeout, std::string& errorMessage);

    /** Writes all of the data, waiting if the port is busy. Returns false if there was an error or the
        port stopped accepting data, in which case some of it might have been sent. */
    bool write (const char* data, size_t size);

private:
    struct Implementation;
    std::unique_ptr<Implementation> implementation; // nullptr if no port is open
};

} // namespace osc
