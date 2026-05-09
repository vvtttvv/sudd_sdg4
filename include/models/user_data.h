#pragma once

#include <Arduino.h>

struct UserData {
    const char *cardUID;
    const char *rollNumber;
    const char *firstName;
    const char *lastName;
    const char *role;
    const char *group;
    String lastTimeIn;
    bool isInside;
};
