#include "services/attendance_service.h"

static String normalizeUid(const String &uid) {
    String normalized = "";
    normalized.reserve(uid.length());

    for (size_t i = 0; i < uid.length(); i++) {
        char c = uid[i];
        if (c >= '0' && c <= '9') {
            normalized += c;
        } else if (c >= 'a' && c <= 'f') {
            normalized += c;
        } else if (c >= 'A' && c <= 'F') {
            normalized += char(c - 'A' + 'a');
        }
    }

    while (normalized.length() > 1 && normalized[0] == '0') {
        normalized.remove(0, 1);
    }

    return normalized;
}

AttendanceService::AttendanceService(Clock &clockRef, UserData *users, int usersCount)
    : clock(clockRef), userList(users), userCount(usersCount), serialCounter(1), unknownCount(0) {}

void AttendanceService::begin() {
    Serial.println("Serial Number,RFID Card Number,Roll Number,First Name,Last Name,Role,Group,Time In,Time Out,Status");
}

int AttendanceService::findUserIndex(const String &uid) const {
    String normalizedUid = normalizeUid(uid);

    for (int i = 0; i < userCount; i++) {
        String storedUid = normalizeUid(String(userList[i].cardUID));
        if (normalizedUid == storedUid) {
            return i;
        }
    }
    return -1;
}

int AttendanceService::findUnknownIndex(const String &uid) const {
    String normalizedUid = normalizeUid(uid);

    for (int i = 0; i < unknownCount; i++) {
        if (normalizeUid(unknownCards[i].uid) == normalizedUid) {
            return i;
        }
    }

    return -1;
}

int AttendanceService::ensureUnknownIndex(const String &uid) {
    int index = findUnknownIndex(uid);
    if (index != -1) {
        return index;
    }

    if (unknownCount >= unknownCapacity) {
        return -1;
    }

    unknownCards[unknownCount].uid = uid;
    unknownCards[unknownCount].lastTimeIn = "";
    unknownCards[unknownCount].isInside = false;
    unknownCount++;
    return unknownCount - 1;
}

void AttendanceService::handleCard(const String &uid) {
    String currentTime = clock.nowString();
    String timeIn = "-";
    String timeOut = "-";
    String status = "Unknown";

    int userIndex = findUserIndex(uid);

    if (userIndex != -1) {
        UserData &user = userList[userIndex];

        if (!user.isInside) {
            user.lastTimeIn = currentTime;
            user.isInside = true;
            timeIn = user.lastTimeIn;
            status = "STUDENT ENTERED";
        } else {
            timeIn = user.lastTimeIn;
            timeOut = currentTime;
            user.isInside = false;
            status = "STUDENT EXITED";
        }

        Serial.print(serialCounter++);
        Serial.print(",");
        Serial.print(uid);
        Serial.print(",");
        Serial.print(user.rollNumber);
        Serial.print(",");
        Serial.print(user.firstName);
        Serial.print(",");
        Serial.print(user.lastName);
        Serial.print(",");
        Serial.print(user.role);
        Serial.print(",");
        Serial.print(user.group);
        Serial.print(",");
        Serial.print(timeIn);
        Serial.print(",");
        Serial.print(timeOut);
        Serial.print(",");
        Serial.println(status);
    } else {
        int unknownIndex = ensureUnknownIndex(uid);
        String unknownTimeIn = currentTime;
        String unknownTimeOut = "-";
        String unknownStatus = "STUDENT ENTERED";

        if (unknownIndex != -1) {
            UnknownCard &unknown = unknownCards[unknownIndex];
            if (!unknown.isInside) {
                unknown.lastTimeIn = currentTime;
                unknown.isInside = true;
                unknownTimeIn = unknown.lastTimeIn;
            } else {
                unknownTimeIn = unknown.lastTimeIn;
                unknownTimeOut = currentTime;
                unknown.isInside = false;
                unknownStatus = "STUDENT EXITED";
            }
        }

        Serial.print(serialCounter++);
        Serial.print(",");
        Serial.print(uid);
        Serial.print(",");
        Serial.print("Unknown");
        Serial.print(",");
        Serial.print("Unknown");
        Serial.print(",");
        Serial.print("Unknown");
        Serial.print(",");
        Serial.print("Unknown");
        Serial.print(",");
        Serial.print("Unknown");
        Serial.print(",");
        Serial.print(unknownTimeIn);
        Serial.print(",");
        Serial.print(unknownTimeOut);
        Serial.print(",");
        Serial.println(unknownStatus);
    }
}
