#include "sd_logger.h"

#include <SD.h>
#include <SPI.h>
#include <stdio.h>
#include <string.h>

namespace {
// FeatherS3[D] vendor pinout: SCK=GPIO36, MO=GPIO35, MI=GPIO37. GPIO33 is a
// free header pin chosen for this card's CS; it is not a fixed SPI signal.
constexpr int kSdSckPin = 36;
constexpr int kSdMisoPin = 37;
constexpr int kSdMosiPin = 35;
constexpr int kSdCsPin = 33;
// Keep the entire bench-test mount and file access at the card's low-speed
// initialization rate while diagnosing the wired SPI reader.
constexpr uint32_t kSdSpiFrequencyHz = 400000;
constexpr unsigned long kFlushIntervalMs = 1000UL;
constexpr size_t kBufferCapacity = 2048;
constexpr char kDeviceId[] = "BENCH_1";
constexpr char kCsvHeader[] =
    "timestamp_us,device_id,session_id,accel_x,accel_y,accel_z,"
    "gyro_x,gyro_y,gyro_z,quat_w,quat_x,quat_y,quat_z,foot_angle,"
    "pedal_position_estimate,calibration_status\n";

File sessionFile;
bool mounted = false;
bool writeFailed = false;
bool sessionOpen = false;
char sessionId[9] = "";
char sessionPath[16] = "";
char buffer[kBufferCapacity];
size_t bufferedBytes = 0;
uint32_t rowCount = 0;
unsigned long lastFlushMs = 0;

bool writeBufferedRows() {
  if (bufferedBytes == 0) {
    return true;
  }
  if (!sessionOpen || !sessionFile ||
      sessionFile.write(reinterpret_cast<const uint8_t *>(buffer),
                        bufferedBytes) != bufferedBytes) {
    writeFailed = true;
    return false;
  }
  bufferedBytes = 0;
  return true;
}
}  // namespace

bool initializeSdLogger() {
  Serial.println("[SD] SPI: SCK GPIO36, MISO GPIO37, MOSI GPIO35, CS GPIO33");
  Serial.println("[SD] Diagnostic SPI frequency: 400000 Hz");
  SPI.begin(kSdSckPin, kSdMisoPin, kSdMosiPin, kSdCsPin);
  mounted = SD.begin(kSdCsPin, SPI, kSdSpiFrequencyHz);
  if (!mounted) {
    Serial.println("[SD] ERROR: SD.begin() could not mount the card.");
    return false;
  }
  if (SD.cardType() == CARD_NONE) {
    mounted = false;
    Serial.println("[SD] ERROR: mount succeeded but card type is NONE.");
    return false;
  }

  Serial.print("[SD] READY: card size MB=");
  Serial.println(static_cast<unsigned long>(SD.cardSize() / (1024ULL * 1024ULL)));
  return true;
}

bool sdLoggerHealthy() { return mounted && !writeFailed; }

bool sdSessionOpen() { return sessionOpen; }

bool startSdSession() {
  if (!sdLoggerHealthy() || sessionOpen) {
    return false;
  }

  // Search for an unused 8.3 filename. Existing sessions are never opened
  // with FILE_WRITE, whose "w" mode would truncate them.
  bool found = false;
  for (uint32_t number = 1; number <= 999999; ++number) {
    snprintf(sessionId, sizeof(sessionId), "S%06lu",
             static_cast<unsigned long>(number));
    snprintf(sessionPath, sizeof(sessionPath), "/%s.CSV", sessionId);
    if (!SD.exists(sessionPath)) {
      found = true;
      break;
    }
  }
  if (!found) {
    Serial.println("[SD] ERROR: no unused session filename remains.");
    writeFailed = true;
    return false;
  }

  sessionFile = SD.open(sessionPath, FILE_WRITE);
  if (!sessionFile) {
    Serial.println("[SD] ERROR: could not create session file.");
    writeFailed = true;
    return false;
  }

  const size_t headerLength = strlen(kCsvHeader);
  if (sessionFile.write(reinterpret_cast<const uint8_t *>(kCsvHeader),
                        headerLength) != headerLength) {
    Serial.println("[SD] ERROR: could not write CSV header.");
    sessionFile.close();
    writeFailed = true;
    return false;
  }
  sessionFile.flush();
  bufferedBytes = 0;
  rowCount = 0;
  lastFlushMs = millis();
  sessionOpen = true;
  return true;
}

bool appendSdSample(const TelemetryRow &row) {
  if (!sessionOpen || !sdLoggerHealthy()) {
    return false;
  }

  // pedal_position_estimate stays empty: the kart's angle-to-position mapping
  // has not been measured. Raw IMU values and calibrated foot angle remain.
  char line[256];
  const int length = snprintf(
      line, sizeof(line),
      "%llu,%s,%s,%.3f,%.3f,%.3f,%.4f,%.4f,%.4f,%.6f,%.6f,%.6f,%.6f,%.2f,,VALID\n",
      static_cast<unsigned long long>(row.timestampUs), kDeviceId, sessionId,
      row.accelX, row.accelY, row.accelZ, row.gyroX, row.gyroY, row.gyroZ,
      row.quatW, row.quatX, row.quatY, row.quatZ, row.footAngleDeg);
  if (length <= 0 || static_cast<size_t>(length) >= sizeof(line)) {
    writeFailed = true;
    return false;
  }
  if (bufferedBytes + static_cast<size_t>(length) > kBufferCapacity &&
      !writeBufferedRows()) {
    return false;
  }
  memcpy(buffer + bufferedBytes, line, static_cast<size_t>(length));
  bufferedBytes += static_cast<size_t>(length);
  ++rowCount;
  return true;
}

bool serviceSdLogger(unsigned long nowMs) {
  if (!sessionOpen || !sdLoggerHealthy()) {
    return false;
  }
  if (nowMs - lastFlushMs < kFlushIntervalMs) {
    return true;
  }
  if (!writeBufferedRows()) {
    return false;
  }
  sessionFile.flush();
  lastFlushMs = nowMs;
  return true;
}

bool stopSdSession() {
  if (!sessionOpen) {
    return false;
  }
  // A short write may have placed only part of the buffer on the card. Do not
  // retry the whole buffer and risk duplicating those bytes in the CSV.
  const bool wroteAllRows = !writeFailed && writeBufferedRows();
  sessionFile.flush();
  sessionFile.close();
  sessionOpen = false;
  return wroteAllRows && sdLoggerHealthy();
}

const char *sdSessionId() { return sessionId; }
const char *sdSessionPath() { return sessionPath; }
uint32_t sdSessionRows() { return rowCount; }
