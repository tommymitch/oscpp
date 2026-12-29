#include "SerialConnection.h"

#include <oscpp/slip/Slip.h>

#include <array>

namespace osc
{

namespace
{
    class SerialChannel : public Channel
    {
    public:
        Status open (const SerialPort::Settings& settings)    { return port.open (settings); }

        bool receive (std::chrono::milliseconds timeout, const PacketHandler& handler, std::string& errorMessage) override
        {
            const auto size = port.read (buffer.data(), buffer.size(), timeout, errorMessage);

            if (! size)
                return false;

            decoder.push (buffer.data(), *size, handler);
            return true;
        }

        bool send (const char* data, size_t size) override
        {
            const auto frame = slip::encode (data, size);
            const std::lock_guard<std::mutex> lock (sendLock); // so that packets don't get mixed together
            return port.write (frame.data(), frame.size());
        }

    private:
        SerialPort port;
        std::mutex sendLock;

        // these are only used by the receive thread
        std::array<char, 4096> buffer {};
        slip::Decoder decoder;
    };
}

SerialConnection::~SerialConnection()
{
    disconnect(); // while this is still a SerialConnection, as listeners might be using it
}

Status SerialConnection::connect (const Settings& settings)
{
    if (isReceiveThread()) // check this first, as disconnecting would stop the connection
        return Status::failed ("A connection can't be connected from its own receive thread");

    disconnect(); // so that the same port can be opened again

    const auto newChannel = std::make_shared<SerialChannel>();

    if (auto status = newChannel->open (settings); ! status)
        return status;

    return start (newChannel);
}

} // namespace osc
