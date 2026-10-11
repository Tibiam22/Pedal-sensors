#pragma once

#include <Arduino.h>

// LEARNING NOTE:
// This header is a contract between main.cpp and sd_logger.cpp. Including
// Arduino.h alone would not declare our own logger functions in main.cpp.
// Learn: headers, declarations, structs, const references, and source files.
struct TelemetryRow {
  uint64_t timestampUs = 0;
  uint64_t utcTimestampUs = 0;
  float accelX = 0.0f;
  float accelY = 0.0f;
  float accelZ = 0.0f;
  float gyroX = 0.0f;
  float gyroY = 0.0f;
  float gyroZ = 0.0f;
  float quatW = 1.0f;
  float quatX = 0.0f;
  float quatY = 0.0f;
  float quatZ = 0.0f;
  float footAngleDeg = 0.0f;
};

bool initializeSdLogger();
bool sdLoggerHealthy();
const char *sdStartupFailureStep();
bool sdSessionOpen();
bool startSdSession();
bool appendSdSample(const TelemetryRow &row);
bool serviceSdLogger(unsigned long nowMs);
bool stopSdSession();
const char *sdSessionId();
const char *sdSessionPath();
uint32_t sdSessionRows();
