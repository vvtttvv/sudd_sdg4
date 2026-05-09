#include <Arduino.h>
#include <SPI.h>

#include "config.h"
#include "drivers/rfid_driver.h"
#include "services/attendance_service.h"
#include "time/clock.h"

RfidDriver rfidDriver(RFID_SELECT_PIN, RFID_RESET_PIN);
Clock clockService(START_HOURS, START_MINUTES, START_SECONDS);
AttendanceService attendanceService(clockService, userList, userCount);

void setup() {
    Serial.begin(9600);
    SPI.begin();
    clockService.start();
    rfidDriver.begin();
    attendanceService.begin();
}

void loop() {
    String uid = "";
    if (!rfidDriver.readCardUid(uid)) {
        return;
    }

    attendanceService.handleCard(uid);
    rfidDriver.halt();
    delay(1000);
}
