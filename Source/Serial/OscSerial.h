/*
  ==============================================================================

    OscSerial.h
    Created: 25 May 2018 1:40:07pm
    Author:  Tom Mitchell

  ==============================================================================
*/

#include "serialport/SerialPort.h"
#include "../OscConnection.h"
#include "../OscMessage.h"

#pragma once

class OscSerial :   public OscConnection,
                    private SerialPort::Listener
{
public:
    OscSerial();
    ~OscSerial();
    
    const std::string& getPortName();
    static bool portExists (const String& portNameToCheck);
    
    //OscConnection
    bool connect (const OscConnection::Settings& s) override;
    void disconnect() override;
    void send (const OscMessage& message) override;
    void send (const OscBundle& bundle) override;
    
    //SerialPort::Listener
    virtual void serialDataRecieved (const std::string& portName, const char* bytes, size_t size) override;
    virtual void serialConnectionStateChanged (const std::string& portName, bool isConnected, const std::string& errorMessage) override;
    void serialPortTimeout() override;
private:
    void notifyMessage (const OscMessage& m);
    void notifyBundle (const OscBundle& b);
    
    SerialPort serialPort;
    std::string portName;
    
    size_t bufferIndex {0};
    std::array<char, 65535> buffer;
};
