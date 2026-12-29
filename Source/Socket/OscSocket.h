/*
  ==============================================================================

    OscSocket.h
    Created: 28 Jun 2018 5:31:41pm
    Author:  Tom Mitchell

  ==============================================================================
*/

#include "../OscConnection.h"
#include "OscSender.h"
#include "OscReceiver.h"

#pragma once

class OscSocket :   public OscConnection,
                    private OscReceiver::Listener
{
public:
    OscSocket();
    ~OscSocket();
    
    //OscConnection
    bool connect (const OscConnection::Settings& s) override;
    void disconnect() override;
    void send (const OscMessage& message) override;
    void send (const OscBundle& bundle) override;
    
    //OscReceiver::Listener
    void oscMessageReceived (const OscMessage& message) override;

private:
    OscSender sender;
    OscReceiver receiver;
    
    String sendIp;
    int sendPort {9000};
    
};
