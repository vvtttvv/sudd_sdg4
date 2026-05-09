#pragma once

#include <Arduino.h>
#include <MFRC522.h>

class RfidDriver {
public:
    RfidDriver(uint8_t selectPin, uint8_t resetPin);
    void begin();
    bool readCardUid(String &uid);
    void halt();

private:
    MFRC522 reader;
};
