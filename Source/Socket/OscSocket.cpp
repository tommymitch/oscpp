/*
  ==============================================================================

    OscSocket.cpp
    Created: 28 Jun 2018 5:31:23pm
    Author:  Tom Mitchell

  ==============================================================================
*/

#include "OscSocket.h"

OscSocket::OscSocket()
{
    receiver.addListener (this);
}

OscSocket::~OscSocket()
{
    receiver.removeListener (this);
}

//OscConnection
bool OscSocket::connect (const OscConnection::Settings& s)
{
    jassert (s.isSocketConnection());
    
    sendIp = s.sendIp.toString();
    sendPort = s.sendPort;
    
    bool wasSuccessful = receiver.listen (s.receivePort);
    const String errorMessage (wasSuccessful ? "" : "Socket error: failed to connect to port: " + String (s.receivePort));
    std::lock_guard<std::mutex> lg (listenerLock);
    listeners.call (&OscConnection::Listener::oscConnectionStateChanged,
                    wasSuccessful ? OscConnection::State::ConnectedSocket : OscConnection::State::Disconnected,
                    errorMessage);
    return wasSuccessful;
}

void OscSocket::disconnect()
{
    receiver.stopListening();
    std::lock_guard<std::mutex> lg (listenerLock);
    listeners.call (&OscConnection::Listener::oscConnectionStateChanged, OscConnection::State::Disconnected, "");
}

void OscSocket::send (const OscMessage& message)
{
    sender.send (message, sendIp, sendPort);
}

void OscSocket::send (const OscBundle& bundle)
{
    sender.send (bundle, sendIp, sendPort);
}

void OscSocket::oscMessageReceived (const OscMessage& message)
{
    std::lock_guard<std::mutex> lg (listenerLock);
    listeners.call (&OscConnection::Listener::oscMessageReceived, message);
}
