#pragma once

#include "SerialPort.h"

#include <oscpp/connection/Connection.h>

namespace osc
{

/**
 * Sends and receives OSC over a serial port, using SLIP to mark where each packet starts and ends.
 *
 * @code
 * osc::SerialConnection connection;
 * connection.addListener (listener);
 *
 * // 115200 baud, 8 data bits, no parity and 1 stop bit unless the settings say otherwise
 * if (const auto status = connection.connect ({ "/dev/cu.usbmodem101" }))
 *     connection.send (osc::Message ("/led", 1));
 * else
 *     std::cerr << status.getErrorMessage();
 * @endcode
 *
 * Sending waits for the port to accept the data. If the device stops accepting any, it gives up after
 * around a second and returns false.
 *
 * If the device is unplugged then listeners' connectionChanged() functions are called with an error. It
 * doesn't reconnect by itself.
 */
class SerialConnection : public Connection
{
public:
    using Settings = SerialPort::Settings;

    SerialConnection() = default;
    ~SerialConnection() override;

    /** Closes any existing connection and opens a new one. */
    Status connect (const Settings& settings);

    /** Returns the names that can be used in the settings. */
    static std::vector<std::string> getAvailablePorts()    { return SerialPort::getAvailablePorts(); }
};

} // namespace osc
