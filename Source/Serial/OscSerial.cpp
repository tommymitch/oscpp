/*
  ==============================================================================

    OscSerial.cpp
    Created: 25 May 2018 1:40:07pm
    Author:  Tom Mitchell

  ==============================================================================
*/

#include "OscSerial.h"
#include "../OscBundle.h"

OscSerial::OscSerial()
{
    serialPort.addListener (this);
}

OscSerial::~OscSerial()
{
    serialPort.removeListener(this);
    serialPort.closeAllPorts();
}

const std::string& OscSerial::getPortName()
{
    return portName;
}

bool OscSerial::portExists (const String& portNameToCheck)
{
    
    StringArray ports;
    for (auto p : SerialPort::getDevicePathList())
        ports.add (p);

    return ports.contains (portNameToCheck);
}


bool OscSerial::connect (const OscConnection::Settings& s)
{
    jassert (s.isSerialConnection());
    
    return serialPort.openPort (portName = s.portName);
}

void OscSerial::disconnect()
{
    serialPort.closeAllPorts();
}

void OscSerial::send (const OscMessage& message)
{
    if (serialPort.isReading())
    {
        std::vector<char> encodedMessage (message.getEncodedSize());
        [[maybe_unused]] const size_t encodedSize = message.encode (encodedMessage.data(), encodedMessage.size());
        jassert (encodedSize == message.getEncodedSize());
        
        const size_t slipSize = message.getSlipEncodedSize (encodedMessage.data(), encodedMessage.size());
        std::vector<char> slipEncodedMessage (slipSize);
        const size_t slipEncodedSize = message.slipEncode (encodedMessage.data(), encodedMessage.size(), slipEncodedMessage.data());
        jassert (slipEncodedSize == slipSize);
        
        serialPort.writeToPort (portName, slipEncodedMessage.data(), slipEncodedMessage.size());
    }
}

void OscSerial::send (const OscBundle& bundle)
{
    if (serialPort.isReading())
    {
        std::vector<char> encodedBundle (bundle.getEncodedSize());
        [[maybe_unused]] const size_t encodedSize = bundle.encode (encodedBundle.data(), encodedBundle.size());
        jassert (encodedSize == bundle.getEncodedSize());
        
        const size_t slipSize = bundle.getSlipEncodedSize (encodedBundle.data(), encodedBundle.size());
        std::vector<char> slipEncodedBundle (slipSize);
        const size_t slipEncodedSize = bundle.slipEncode (encodedBundle.data(), encodedBundle.size(), slipEncodedBundle.data());
        jassert (slipEncodedSize == slipSize);
        
        serialPort.writeToPort (portName, slipEncodedBundle.data(), slipEncodedBundle.size());
    }
}

void OscSerial::serialDataRecieved (const std::string& portName, const char* bytes, size_t size)
{
    if (size > buffer.size()) //something's gone seriously wrong.
    {
        DBG ("Problem with data read - Disconnecting\n");
        MessageManager::callAsync ([this](){disconnect();});
    }
    for (int i = 0; i < size; i++)
    {
        buffer[bufferIndex] = bytes[i];
        
        if (++bufferIndex >= buffer.size())
        {
            bufferIndex = 0;
            return;
        }
        
        if (OscContent::isSlipEndCharacter (buffer[bufferIndex - 1]))
        {
            const size_t decodeSize = OscContent::getSlipDecodedSize (buffer.data(), bufferIndex);
            std::vector<char> decodedData (decodeSize);
            
            if (decodeSize > 0 && OscContent::slipDecode (buffer.data(), bufferIndex, decodedData.data()) == decodeSize)
            {
                if (OscContent::encodedContentIsBundle (decodedData.data()))
                {
                    notifyBundle (OscBundle::createFromEncodedData (decodedData.data(), decodedData.size()));
                }
                else if (OscContent::encodedContentIsMessage (decodedData.data()))
                {
                    notifyMessage (OscMessage::createFromEncodedData (decodedData.data(), decodedData.size()));
                }
            }
            bufferIndex = 0;
        }
    }
}

void OscSerial::serialConnectionStateChanged (const std::string& portName, bool isConnected, const std::string& errorMessage)
{
    auto state = isConnected ? OscConnection::State::ConnectedSerial : OscConnection::State::Disconnected;
    std::lock_guard<std::mutex> lg (listenerLock);
    listeners.call (&OscConnection::Listener::oscConnectionStateChanged, state, errorMessage);
}

void OscSerial::serialPortTimeout()
{
    
}

void OscSerial::notifyMessage (const OscMessage& m)
{
    if (! m.isValid())
        return;
    
    std::lock_guard<std::mutex> lg (listenerLock);
    listeners.call (&OscConnection::Listener::oscMessageReceived, m);
}

void OscSerial::notifyBundle (const OscBundle& b)
{
    if (! b.isValid())
        return;
    
    for (auto& c : b)
    {
        if (c->isMessage())
            notifyMessage (c->getAsMessage());
        else if (c->isBundle())
            notifyBundle (c->getAsBundle());
    }
}


