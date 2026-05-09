#pragma once

#include <Arduino.h>

#include "models/user_data.h"

constexpr uint8_t RFID_RESET_PIN = 9;
constexpr uint8_t RFID_SELECT_PIN = 10;

constexpr int START_HOURS = 12;
constexpr int START_MINUTES = 55;
constexpr int START_SECONDS = 50;

extern UserData userList[];
extern const int userCount;
