#include "UbloxNEO6M.hpp"

UbloxNEO6M::UbloxNEO6M(): 
    Serial2(2),
    mux(portMUX_INITIALIZER_UNLOCKED)
{
    messagesHistory.reserve(NMEA_MESSAGES_HISTORY_MAX_SIZE);
    currentMessage.reserve(MAX_NMEA_MESSAGE_LENGTH);
}

void UbloxNEO6M::begin(const int RXpin, const int TXpin) {
    Serial2.begin(baudRate, SERIAL_8N1, RXpin, TXpin);
}

void UbloxNEO6M::update() {
    while (Serial2.available() > 0) {
        const char character = static_cast<char>(Serial2.read());
        NMEAparser.encode(character);

        if (character == '\n') {
            if (!currentMessage.empty() && currentMessage.back() == '\r') {currentMessage.pop_back();} // Strip trailing '\r' from standard NMEA CRLF line endings

            if (!currentMessage.empty()) {
                portENTER_CRITICAL(&mux);
                if (messagesHistory.size() >= NMEA_MESSAGES_HISTORY_MAX_SIZE) {messagesHistory.erase(messagesHistory.begin());}
                messagesHistory.push_back(currentMessage);
                newMessageFlag = true;
                portEXIT_CRITICAL(&mux);
            }

            // Reset line buffer for the next NMEA message
            currentMessage.clear();
        } 
        else if (currentMessage.size() < MAX_NMEA_MESSAGE_LENGTH - 1) {currentMessage.push_back(character);} 
        else {currentMessage.clear(); } // Line exceeded max NMEA length without '\n'; discard and reset
    }
}

bool UbloxNEO6M::hasNewMessage() {
    bool flag = false;
    portENTER_CRITICAL(&mux);
    flag = newMessageFlag;
    if (flag) {newMessageFlag = false;} // Clear the flag after checking
    portEXIT_CRITICAL(&mux);
    return flag;
}

std::string UbloxNEO6M::getLastNMEAmessage() {
    std::string lastMessage;
    portENTER_CRITICAL(&mux);
    if (!messagesHistory.empty()) {
        lastMessage = messagesHistory.back();
    }
    portEXIT_CRITICAL(&mux);
    return lastMessage;
}