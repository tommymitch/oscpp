#pragma once

#include <cstddef>
#include <utility>
#include <vector>

/**
 * SLIP framing, which marks where each packet starts and ends when sending OSC over a stream of
 * bytes such as a serial port.
 *
 * @see https://www.rfc-editor.org/rfc/rfc1055
 */
namespace osc::slip
{

constexpr char end        = static_cast<char> (0xC0);
constexpr char escape     = static_cast<char> (0xDB);
constexpr char escapedEnd = static_cast<char> (0xDC);
constexpr char escapedEsc = static_cast<char> (0xDD);

/** Returns the packet as a SLIP frame. As OSC 1.1 requires, there is an END byte both before and
    after the packet, so that any noise received before it is discarded. */
std::vector<char> encode (const char* packet, size_t size);

/**
 * Extracts packets from a stream of SLIP encoded bytes, which can arrive in pieces of any size.
 * Frames that are too long or contain an invalid escape sequence are dropped.
 */
class Decoder
{
public:
    explicit Decoder (size_t maximumPacketSizeToAccept = 65536) : maximumPacketSize (maximumPacketSizeToAccept) {}

    /** Handles some received bytes, calling callback (const char* packet, size_t size) for each
        packet they complete. The packet is only valid during the callback. */
    template <typename Callback>
    void push (const char* bytes, size_t size, Callback&& callback)
    {
        for (size_t i = 0; i < size; ++i)
            if (push (bytes[i]))
                callback (static_cast<const char*> (packet.data()), packet.size());
    }

    /** Forgets any partly received packet. */
    void reset() noexcept;

private:
    /** Returns true if this byte completes a packet. */
    bool push (char byte);

    enum class State { StartOfPacket, InPacket, AfterEscape, Dropping };

    std::vector<char> packet;
    size_t maximumPacketSize;
    State state = State::StartOfPacket;
};

} // namespace osc::slip
