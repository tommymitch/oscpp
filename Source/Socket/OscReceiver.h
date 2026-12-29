/*
  ==============================================================================

    OscReceiver.h
    Created: 15 May 2018 5:49:15pm
    Author:  Tom Mitchell

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "../OscMessage.h"
#include "../OscBundle.h"


class OscReceiver : private Thread
{
public:
    /** Constructor */
    OscReceiver();
    
    /** Destructor */
    ~OscReceiver();
    
    /** Binds to the specified port number and listens for incoming messages. 
        @returns true if the connection was successful, false otherwise.    */
    bool listen (uint16 portNumber);
    
    /** stops listening on the specified port */
    void stopListening();
    
    /**  checks to see if we are connected to a remote host */
    bool isConnected() const;
    
    /** Base class for recieving OSC messages  */
    class Listener
    {
    public:
        /** Destructor */
        virtual ~Listener() {}
        
        /** Called when an OSC message has been received */
        virtual void oscMessageReceived (const OscMessage& message) = 0;
    };
    
    /** Add a listener to this connection */
    void addListener (Listener* listener);
    
    /** Remove a listener from this connection */
    void removeListener (Listener* listener);
    
    /** gets the current local port number*/
    uint16 getListenPort() const;
    
private:
    // Thread
    virtual void run() override;
    void notifyMessage (const OscMessage& m);
    void notifyBundle (const OscBundle& b);
    
    uint16 listenPort;   // port number for incoming messages
    
    std::unique_ptr<DatagramSocket> receiveSocket;
    
    CriticalSection listenerLock;
    ListenerList<Listener> listeners;
};
