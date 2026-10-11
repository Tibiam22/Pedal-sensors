#pragma once
#include <Arduino.h>

void initializeRtcClock();
void serviceRtcClock(bool recording);
bool rtcClockValid();
uint64_t rtcUtcUs(uint64_t bootUs);
void printRtcClock();
