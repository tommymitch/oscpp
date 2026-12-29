#include "Slip.h"

namespace osc::slip
{

std::vector<char> encode (const char* packet, size_t size)
{
    std::vector<char> frame;
    frame.reserve (size + size / 8 + 2);
    frame.push_back (end);

    for (size_t i = 0; i < size; ++i)
    {
        if (packet[i] == end)
        {
            frame.push_back (escape);
            frame.push_back (escapedEnd);
        }
        else if (packet[i] == escape)
        {
            frame.push_back (escape);
            frame.push_back (escapedEsc);
        }
        else
        {
            frame.push_back (packet[i]);
        }
    }

    frame.push_back (end);
    return frame;
}

void Decoder::reset() noexcept
{
    packet.clear();
    state = State::StartOfPacket;
}

bool Decoder::push (char byte)
{
    if (state == State::StartOfPacket)
    {
        packet.clear();

        if (byte == end) // the END before a packet, or an empty frame
            return false;

        state = State::InPacket;
    }

    if (byte == end)
    {
        const auto isComplete = state == State::InPacket;
        state = State::StartOfPacket;
        return isComplete;
    }

    if (state == State::Dropping)
        return false;

    if (state == State::AfterEscape)
    {
        if (byte != escapedEnd && byte != escapedEsc)
        {
            state = State::Dropping;
            return false;
        }

        byte = byte == escapedEnd ? end : escape;
        state = State::InPacket;
    }
    else if (byte == escape)
    {
        state = State::AfterEscape;
        return false;
    }

    if (packet.size() >= maximumPacketSize)
    {
        state = State::Dropping;
        return false;
    }

    packet.push_back (byte);
    return false;
}

} // namespace osc::slip
