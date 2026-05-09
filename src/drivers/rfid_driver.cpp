#include "drivers/rfid_driver.h"

RfidDriver::RfidDriver(uint8_t selectPin, uint8_t resetPin)
    : reader(selectPin, resetPin) {}

void RfidDriver::begin() {
    reader.PCD_Init();
}

bool RfidDriver::readCardUid(String &uid) {
    if (!reader.PICC_IsNewCardPresent() || !reader.PICC_ReadCardSerial()) {
        return false;
    }

    uid = "";
    uid.reserve(reader.uid.size * 2);

    for (byte i = 0; i < reader.uid.size; i++) {
        byte value = reader.uid.uidByte[i];
        if (value < 0x10) {
            uid += "0";
        }
        uid += String(value, HEX);
    }

    uid.toLowerCase();
    return true;
}

void RfidDriver::halt() {
    reader.PICC_HaltA();
    reader.PCD_StopCrypto1();
}
