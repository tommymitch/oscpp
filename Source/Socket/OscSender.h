/*
  ==============================================================================

    OscSender.h
    Created: 15 May 2018 5:48:23pm
    Author:  Tom Mitchell

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "../OscMessage.h"
#include "../OscBundle.h"
#include "../OscContent.h"

class OscSender
{
public:
    
    /** Constructor */
    OscSender();
    
    /** Destructor */
    ~OscSender();
    
    /** Opens a connection to the speicifed hostname and port number */
    void connect (const String& sendHostname, uint16 sendPort);
    
    /** Writes the provided OscMessage to the output socket */
    bool send (const OscMessage& message);
    
    /** Writes the provided OscMessage to the output socket */
    bool send (const OscMessage& message, const String& ipToSendTo, int portToSendTo);
    
    /** Writes the provided OscBundle to the output socket */
    bool send (const OscBundle& bundle);
    
    /** Writes the provided OscBundle to the output socket */
    bool send (const OscBundle& bundle, const String& ipToSendTo, int portToSendTo);
    
    /** Writes the provided OscContent to the output socket */
    bool send (const OscContent* content, const String& ipToSendTo, int portToSendTo);
    
    /** gets the current send port number */
    uint16 getSendPort() const;
    
    /** gets the current send port number */
    const String& getSendHostname() const;
    
    /** sets the current send port number */
    void setSendPort (uint16 newPortNumber);
    
    /** sets the current send port number */
    void setSendHostname (const String& newHostname);
    
private:
    uint16 sendPort;     // port for outgoing messages
    String sendHostname; // name for remote host
    
    DatagramSocket sendSocket;
};
