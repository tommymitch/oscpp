/*
  ==============================================================================

    OscReceiver.cpp
    Created: 15 May 2018 5:49:15pm
    Author:  Tom Mitchell

  ==============================================================================
*/

#include "OscReceiver.h"


OscReceiver::OscReceiver() :  Thread ("OscReceiver")
{

}

OscReceiver::~OscReceiver()
{
    stopListening();
}

bool OscReceiver::listen (uint16 portNumber)
{
    stopListening();
    listenPort = portNumber;
    
    receiveSocket = std::make_unique<DatagramSocket>();
    
    if (receiveSocket->bindToPort (listenPort) == false)
        return false;

    startThread (Priority::normal);
    return true;
}


void OscReceiver::stopListening()
{
    if (isThreadRunning())
    {
        signalThreadShouldExit();
        if (receiveSocket)
            receiveSocket->shutdown();
        stopThread (10000);
        receiveSocket.reset();
    }
}


bool OscReceiver::isConnected() const
{
    return isThreadRunning();
}


void OscReceiver::run()
{
    const int size = 65535; //max theoretical message size
    char buffer[65535];
    
    String senderIp;
    int senderPort;
    
    while (! threadShouldExit())
    {
        const int ready = receiveSocket->waitUntilReady (true, 100);
        
        if (ready == -1) // error
        {
#if (JUCE_DEBUG)
            if (! threadShouldExit())//Don't show this if stopListening() has been called.
                DBG ("Listen socket error on port: " << static_cast<int> (listenPort));
#endif
            break;
        }
        else if (ready == 1) //success
        {
            int bytesRead = receiveSocket->read (buffer, size, false, senderIp, senderPort);
            
            if (bytesRead < 0)
            {
                DBG ("Error reading from socket on port: " << static_cast<int> (listenPort));
                break;
            }
            else
            {
                if (OscContent::encodedContentIsMessage (buffer))
                {
                    OscMessage m (OscMessage::createFromEncodedData (buffer, bytesRead));
                    notifyMessage (m);
                }
                else if (OscContent::encodedContentIsBundle (buffer))
                {
                    OscBundle b (OscBundle::createFromEncodedData (buffer, bytesRead));
                    notifyBundle (b);
                }
                else
                {
                    DBG ("Data received on port: " << static_cast<int> (listenPort) << " is not valid OSC");
                }
            }
        }
    }
}

void OscReceiver::addListener (OscReceiver::Listener *listenerToAdd)
{
    if (listenerToAdd != nullptr)
    {
        ScopedLock sl (listenerLock);
        listeners.add (listenerToAdd);
    }
}

void OscReceiver::removeListener (OscReceiver::Listener *listenerToRemove)
{
    if (listenerToRemove != nullptr)
    {
        ScopedLock sl (listenerLock);
        listeners.remove (listenerToRemove);
    }
}

uint16 OscReceiver::getListenPort() const
{
    return listenPort;
}

void OscReceiver::notifyMessage (const OscMessage& m)
{
    ScopedLock sl (listenerLock);
    listeners.call (&Listener::oscMessageReceived, m);
}

void OscReceiver::notifyBundle (const OscBundle& b)
{
    for (auto& c : b)
    {
        if (c->isMessage())
            notifyMessage (c->getAsMessage());
        else if (c->isBundle())
            notifyBundle (c->getAsBundle());
    }
}
