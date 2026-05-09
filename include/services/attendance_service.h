#pragma once

#include <Arduino.h>

#include "models/user_data.h"
#include "time/clock.h"

class AttendanceService {
public:
    AttendanceService(Clock &clockRef, UserData *users, int usersCount);
    void begin();
    void handleCard(const String &uid);

private:
    struct UnknownCard {
        String uid;
        String lastTimeIn;
        bool isInside;
    };

    int findUserIndex(const String &uid) const;
    int findUnknownIndex(const String &uid) const;
    int ensureUnknownIndex(const String &uid);

    Clock &clock;
    UserData *userList;
    int userCount;
    int serialCounter;
    static const int unknownCapacity = 16;
    UnknownCard unknownCards[unknownCapacity];
    int unknownCount;
};
