#pragma once

#include <string>
#include <vector>

#include <HardwareSerial.h>
#include <TinyGPS++.h>

class UbloxNEO6M {
    private:
        HardwareSerial Serial2; // UART protocol
        TinyGPSPlus NMEAparser;
        std::vector<std::string> messagesHistory;
        std::string currentMessage;
        portMUX_TYPE mux;

        // const int MAX_NMEA_MESSAGE_LENGTH = 82; // standard maximum NMEA message length
        const int MAX_NMEA_MESSAGE_LENGTH = 100; // use this one to ensure messages fit?
        const int NMEA_MESSAGES_HISTORY_MAX_SIZE = 5;
        static const int baudRate = 9600;
        bool newMessageFlag = false;
        
    public:
        UbloxNEO6M();
        void begin(const int RXpin, const int TXpin);
        void update();

        bool hasNewMessage();
        std::string getLastNMEAmessage();
};