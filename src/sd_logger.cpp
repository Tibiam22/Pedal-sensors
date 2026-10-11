#include "sd_logger.h"
#include "sd_pins.h"

#include <SD.h>
#include <SPI.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <esp_timer.h>

namespace {
// FeatherS3[D] vendor pinout: SCK=GPIO36, MO=GPIO35, MI=GPIO37. GPIO33 is a
// free header pin chosen for this card's CS; it is not a fixed SPI signal.
// Transfer speed is selected by the build; the SD driver itself initializes
// the card at 400 kHz before using the requested file-transfer speed.
constexpr unsigned long kFlushIntervalMs = 1000UL;
constexpr size_t kBufferCapacity = 2048;
constexpr char kMountPoint[] = "/sd";
#ifndef PEDAL_DEVICE_ID
#define PEDAL_DEVICE_ID "BENCH_1"
#endif
constexpr char kDeviceId[] = PEDAL_DEVICE_ID;
constexpr char kCsvHeader[] =
    "timestamp_us,device_id,session_id,accel_x,accel_y,accel_z,"
    "gyro_x,gyro_y,gyro_z,quat_w,quat_x,quat_y,quat_z,foot_angle,"
    "pedal_position_estimate,calibration_status"
#ifdef PEDAL_RTC_ENABLED
    ",utc_timestamp_us,utc_status"
#endif
    "\n";

// Arduino File::flush/close discard fflush/fsync/fclose results in the installed
// core. Use checked VFS descriptors instead. Newlib fdopen calls F_GETFL,
// which the installed ESP-IDF 4.4.7 FAT VFS does not implement.
int sessionFd = -1;
bool mounted = false;
bool writeFailed = false;
bool sessionOpen = false;
const char *startupFailureStep = "not_started";
char sessionId[9] = "";
char sessionPath[16] = "";
char buffer[kBufferCapacity];
size_t bufferedBytes = 0;
uint32_t rowCount = 0;
unsigned long lastFlushMs = 0;

struct IoTiming {
  uint32_t calls = 0;
  uint64_t totalUs = 0;
  uint64_t maxUs = 0;
  uint64_t maxStartedUs = 0;
};
IoTiming writeTiming;
IoTiming syncTiming;

void recordIoTiming(IoTiming &timing, int64_t startedUs) {
  // Only measure an open recording, excluding startup and CSV header setup.
  // Report once at stop so extra Serial traffic does not affect sampling.
  if (!sessionOpen) return;
  const uint64_t elapsedUs = esp_timer_get_time() - startedUs;
  ++timing.calls;
  timing.totalUs += elapsedUs;
  if (elapsedUs > timing.maxUs) {
    timing.maxUs = elapsedUs;
    timing.maxStartedUs = startedUs;
  }
}

int openExclusiveFile(const char *path, const char *step) {
  char mountedPath[32];
  snprintf(mountedPath, sizeof(mountedPath), "%s%s", kMountPoint, path);
  errno = 0;
  const int fd = open(mountedPath, O_WRONLY | O_CREAT | O_EXCL, 0666);
  if (fd < 0) {
    const int error = errno;
    Serial.printf("[SD] ERROR step=%s path=%s errno=%d (%s)\n",
                  step, mountedPath, error, strerror(error));
  }
  return fd;
}

bool writeExact(int fd, const void *data, size_t length, const char *step) {
  errno = 0;
  const int64_t startedUs = esp_timer_get_time();
  ssize_t written;
  do {
    written = write(fd, data, length);
  } while (written < 0 && errno == EINTR);
  const int error = written < 0 ? errno : 0;
  recordIoTiming(writeTiming, startedUs);
  if (written < 0 || static_cast<size_t>(written) != length) {
    Serial.printf("[SD] ERROR step=%s bytes=%d expected=%u errno=%d (%s)\n",
                  step, static_cast<int>(written), static_cast<unsigned>(length),
                  error, error ? strerror(error) : "short write");
    // Never retry a partially written buffer: that would duplicate CSV bytes.
    return false;
  }
  return true;
}

bool syncFile(int fd, const char *step) {
  const int64_t startedUs = esp_timer_get_time();
  const int result = fsync(fd);
  const int error = errno;
  recordIoTiming(syncTiming, startedUs);
  if (result != 0) {
    Serial.printf("[SD] ERROR step=%s errno=%d (%s)\n", step, error, strerror(error));
    return false;
  }
  return true;
}

bool closeFile(int &fd, const char *step) {
  const int result = close(fd);
  const int error = errno;
  fd = -1;
  if (result != 0) {
    Serial.printf("[SD] ERROR step=%s errno=%d (%s)\n", step, error, strerror(error));
    return false;
  }
  return true;
}

bool syncSession() {
  if (sessionFd < 0 || !syncFile(sessionFd, "session_sync")) {
    writeFailed = true;
    return false;
  }
  return true;
}

bool writeBufferedRows() {
  if (bufferedBytes == 0) {
    return true;
  }
  if (!sessionOpen || sessionFd < 0 ||
      !writeExact(sessionFd, buffer, bufferedBytes, "buffer_write")) {
    writeFailed = true;
    Serial.println("[SD] ERROR step=buffer_write: short write or invalid file; session aborted");
    return false;
  }
  bufferedBytes = 0;
  return true;
}
}  // namespace

bool initializeSdLogger() {
  writeFailed = false;
  startupFailureStep = "mount";
  Serial.println("[SD] SPI: SCK GPIO36, MISO GPIO37, MOSI GPIO35, CS GPIO33");
  Serial.printf("[SD] File-transfer SPI frequency: %lu Hz (card initialization: 400000 Hz)\n",
                static_cast<unsigned long>(kSdSpiFrequencyHz));
  pinMode(kSdCsPin, OUTPUT);
  digitalWrite(kSdCsPin, HIGH);
  SPI.begin(kSdSckPin, kSdMisoPin, kSdMosiPin, kSdCsPin);
  Serial.println("[SD] step=mount BEGIN (format-on-failure disabled)");
  mounted = SD.begin(kSdCsPin, SPI, kSdSpiFrequencyHz, kMountPoint);
  if (!mounted) {
    Serial.println("[SD] ERROR: SD.begin() could not mount the card.");
    return false;
  }
  if (SD.cardType() == CARD_NONE) {
    startupFailureStep = "card_type_none";
    mounted = false;
    Serial.println("[SD] ERROR: mount succeeded but card type is NONE.");
    return false;
  }

  Serial.print("[SD] step=mount PASS card_type=");
  Serial.println(SD.cardType());
  // A mounted volume alone does not prove file creation or data integrity.
  // Never overwrite an existing file, including an interrupted prior probe.
  char probePath[16];
  bool probeNameFound = false;
  for (unsigned int n = 1; n <= 9999; ++n) {
    snprintf(probePath, sizeof(probePath), "/T%04u.TXT", n);
    if (!SD.exists(probePath)) { probeNameFound = true; break; }
  }
  const char payload[] = "Pedal SD write/readback test\n";
  File probe;
  int probeFd = -1;
  const char *failedStep = nullptr;
  if (!probeNameFound) failedStep = "probe_filename";
  if (!failedStep) {
    Serial.print("[SD] step=probe_create path="); Serial.println(probePath);
    probeFd = openExclusiveFile(probePath, "probe_create");
    if (probeFd < 0) failedStep = "probe_create";
  }
  if (!failedStep && !writeExact(probeFd, payload, sizeof(payload) - 1, "probe_write"))
    failedStep = "probe_write";
  if (!failedStep && !syncFile(probeFd, "probe_sync")) failedStep = "probe_sync";
  if (probeFd >= 0 && !closeFile(probeFd, "probe_close") && !failedStep)
    failedStep = "probe_close";
  if (!failedStep) {
    probe = SD.open(probePath, FILE_READ);
    if (!probe) failedStep = "probe_reopen";
  }
  if (!failedStep) {
    char actual[sizeof(payload)] = {};
    if (probe.size() != sizeof(payload) - 1 ||
        probe.read(reinterpret_cast<uint8_t *>(actual), sizeof(payload) - 1) != sizeof(payload) - 1 ||
        memcmp(actual, payload, sizeof(payload) - 1) != 0)
      failedStep = "probe_verify";
  }
  if (probe) probe.close();
  if (failedStep) {
    startupFailureStep = failedStep;
    Serial.print("[SD] ERROR step="); Serial.println(failedStep);
    writeFailed = true;
    return false;
  }
  Serial.println("[SD] step=probe_verify PASS (exclusive open/write/sync/close/reopen/exact contents)");
  if (!SD.remove(probePath)) {
    startupFailureStep = "probe_cleanup";
    Serial.println("[SD] ERROR step=probe_cleanup");
    writeFailed = true;
    return false;
  }
  Serial.print("[SD] READY: card size MB=");
  Serial.println(static_cast<unsigned long>(SD.cardSize() / (1024ULL * 1024ULL)));
  startupFailureStep = "none";
  return true;
}

bool sdLoggerHealthy() { return mounted && !writeFailed; }
const char *sdStartupFailureStep() { return startupFailureStep; }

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

  sessionFd = openExclusiveFile(sessionPath, "session_create");
  if (sessionFd < 0) {
    writeFailed = true;
    return false;
  }

  const size_t headerLength = strlen(kCsvHeader);
  if (!writeExact(sessionFd, kCsvHeader, headerLength, "header_write")) {
    closeFile(sessionFd, "header_error_close");
    writeFailed = true;
    return false;
  }
  if (!syncSession()) {
    Serial.println("[SD] ERROR step=header_flush");
    closeFile(sessionFd, "header_error_close");
    writeFailed = true;
    return false;
  }
  bufferedBytes = 0;
  rowCount = 0;
  lastFlushMs = millis();
  writeTiming = {};
  syncTiming = {};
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
      "%llu,%s,%s,%.3f,%.3f,%.3f,%.4f,%.4f,%.4f,%.6f,%.6f,%.6f,%.6f,%.2f,,VALID"
#ifdef PEDAL_RTC_ENABLED
      ",%llu,VALID"
#endif
      "\n",
      static_cast<unsigned long long>(row.timestampUs), kDeviceId, sessionId,
      row.accelX, row.accelY, row.accelZ, row.gyroX, row.gyroY, row.gyroZ,
      row.quatW, row.quatX, row.quatY, row.quatZ, row.footAngleDeg
#ifdef PEDAL_RTC_ENABLED
      , static_cast<unsigned long long>(row.utcTimestampUs)
#endif
      );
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
  if (!syncSession()) return false;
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
  const bool synced = syncSession();
  if (!closeFile(sessionFd, "session_close")) {
    writeFailed = true;
  }
  sessionOpen = false;
  Serial.printf("[SD] IO file=%s write_calls=%lu sync_calls=%lu "
                "max_write_us=%llu max_write_start_us=%llu "
                "max_sync_us=%llu max_sync_start_us=%llu write_sync_total_us=%llu\n",
                sessionPath, static_cast<unsigned long>(writeTiming.calls),
                static_cast<unsigned long>(syncTiming.calls),
                static_cast<unsigned long long>(writeTiming.maxUs),
                static_cast<unsigned long long>(writeTiming.maxStartedUs),
                static_cast<unsigned long long>(syncTiming.maxUs),
                static_cast<unsigned long long>(syncTiming.maxStartedUs),
                static_cast<unsigned long long>(writeTiming.totalUs + syncTiming.totalUs));
  return wroteAllRows && synced && sdLoggerHealthy();
}

const char *sdSessionId() { return sessionId; }
const char *sdSessionPath() { return sessionPath; }
uint32_t sdSessionRows() { return rowCount; }
