// Prints the OSC messages that arrive over UDP or serial, and sends the ones that you type.

#include <oscpp/serial/SerialConnection.h>
#include <oscpp/udp/UdpConnection.h>

#include <iomanip>
#include <iostream>
#include <limits>
#include <optional>
#include <sstream>
#include <string>

namespace
{
    constexpr auto usage = R"(Usage:
  osctool ports                                  list the serial ports
  osctool serial <port name> [baud rate]         connect to a serial port (115200 baud by default)
  osctool udp <host> <port> [local port]         send to a port and receive on another

Then type messages to send them, such as:
  /synth/filter 440.0 "low pass" 2 true

Numbers are sent as int32 or, if they have a decimal point, float32. Use quotes to send a number as text or
for text that contains spaces. Press Ctrl+D, or Ctrl+Z then Enter on Windows, to quit.
)";

    /** Prints everything that happens. These are called on the connection's receive thread. */
    class Printer : public osc::Connection::Listener
    {
    public:
        void messageReceived (const osc::Message& message, osc::TimeTag timeTag) override
        {
            std::string types;

            for (const auto& argument : message)
                types += static_cast<char> (argument.getType());

            print ("< " + message.toString() + "  [" + types + "]"
                    + (timeTag.isImmediately() ? "" : " time tag " + std::to_string (timeTag.value)));
        }

        void connectionChanged (bool isConnected, const std::string& errorMessage) override
        {
            print ((isConnected ? "Connected" : "Disconnected") + (errorMessage.empty() ? "" : ": " + errorMessage));
        }

        void invalidPacketReceived (osc::Error error) override
        {
            print (std::string ("Received something invalid: ") + osc::getDescription (error));
        }

    private:
        static void print (const std::string& text)    { std::cout << text + "\n" << std::flush; }
    };

    /** Returns nothing if the text isn't entirely a number of this type. */
    template <typename Number>
    std::optional<Number> parseNumber (const std::string& text)
    {
        std::istringstream stream (text);
        Number number {};

        if (stream >> std::noskipws >> number && stream.peek() == std::istringstream::traits_type::eof())
            return number;

        return {};
    }

    std::optional<uint16_t> parsePort (const std::string& text)
    {
        const auto number = parseNumber<int> (text);

        if (number && *number >= 0 && *number <= std::numeric_limits<uint16_t>::max())
            return static_cast<uint16_t> (*number);

        return {};
    }

    osc::Argument parseArgument (const std::string& text)
    {
        if (text == "true")     return true;
        if (text == "false")    return false;

        if (const auto number = parseNumber<int32_t> (text))    return *number;
        if (const auto number = parseNumber<float> (text))      return *number;

        return text;
    }

    osc::Message parseMessage (const std::string& line)
    {
        std::istringstream stream (line);
        std::string word;
        stream >> word;
        osc::Message message (word);

        while (stream >> std::ws && ! stream.eof())
        {
            const auto isQuoted = stream.peek() == '"';
            stream >> std::quoted (word);
            message.addArgument (isQuoted ? osc::Argument (word) : parseArgument (word));
        }

        return message;
    }

    int run (osc::Connection& connection, const osc::Status& status)
    {
        if (! status)
        {
            std::cerr << status.getErrorMessage() << std::endl;
            return 1;
        }

        for (std::string line; std::getline (std::cin, line);)
        {
            if (line.find_first_not_of (" \t\r") == std::string::npos)
                continue;

            const auto message = parseMessage (line);

            if (! message.isValid())
                std::cerr << "Messages must start with an address, such as /synth/filter" << std::endl;
            else if (! connection.send (message))
                std::cerr << "Couldn't send the message" << std::endl;

            if (! connection.isConnected())
                return 1;
        }

        connection.disconnect();
        return 0;
    }

    int showUsage()
    {
        std::cerr << usage;
        return 1;
    }
}

int main (int argc, char* argv[])
{
    const std::vector<std::string> arguments (argv + 1, argv + argc);
    const auto command = arguments.empty() ? std::string() : arguments[0];
    Printer printer; // declared before the connections, so that it outlives them

    if (command == "ports" && arguments.size() == 1)
    {
        for (const auto& name : osc::SerialConnection::getAvailablePorts())
            std::cout << name << "\n";

        return 0;
    }

    if (command == "serial" && (arguments.size() == 2 || arguments.size() == 3))
    {
        osc::SerialConnection::Settings settings;
        settings.portName = arguments[1];

        if (arguments.size() == 3)
        {
            const auto baudRate = parseNumber<int> (arguments[2]);

            if (! baudRate)
                return showUsage();

            settings.baudRate = *baudRate;
        }

        osc::SerialConnection connection;
        connection.addListener (printer);
        return run (connection, connection.connect (settings));
    }

    if (command == "udp" && (arguments.size() == 3 || arguments.size() == 4))
    {
        const auto remotePort = parsePort (arguments[2]);
        const auto localPort = arguments.size() == 4 ? parsePort (arguments[3]) : uint16_t { 0 };

        if (! remotePort || ! localPort)
            return showUsage();

        osc::UdpConnection connection;
        connection.addListener (printer);
        const auto status = connection.connect ({ arguments[1], *remotePort, *localPort });

        if (status)
            std::cout << "Receiving on port " + std::to_string (connection.getLocalPort()) + "\n" << std::flush;

        return run (connection, status);
    }

    return showUsage();
}
