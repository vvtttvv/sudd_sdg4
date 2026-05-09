#include "time/clock.h"

Clock::Clock(int hours, int minutes, int seconds)
    : startMillis(0), baseHours(hours), baseMinutes(minutes), baseSeconds(seconds) {}

void Clock::start() {
    startMillis = millis();
}

String Clock::nowString() const {
    unsigned long elapsedSeconds = (millis() - startMillis) / 1000;

    int currentHours = baseHours + (elapsedSeconds / 3600);
    int currentMinutes = baseMinutes + ((elapsedSeconds % 3600) / 60);
    int currentSeconds = baseSeconds + (elapsedSeconds % 60);

    if (currentSeconds >= 60) {
        currentMinutes += currentSeconds / 60;
        currentSeconds %= 60;
    }
    if (currentMinutes >= 60) {
        currentHours += currentMinutes / 60;
        currentMinutes %= 60;
    }
    if (currentHours >= 24) {
        currentHours %= 24;
    }

    char formattedTime[9];
    sprintf(formattedTime, "%02d:%02d:%02d", currentHours, currentMinutes, currentSeconds);
    return String(formattedTime);
}
