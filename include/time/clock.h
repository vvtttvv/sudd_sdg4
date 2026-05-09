#pragma once

#include <Arduino.h>

class Clock {
public:
    Clock(int hours, int minutes, int seconds);
    void start();
    String nowString() const;

private:
    unsigned long startMillis;
    int baseHours;
    int baseMinutes;
    int baseSeconds;
};
