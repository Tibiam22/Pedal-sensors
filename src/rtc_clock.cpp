#include "rtc_clock.h"
#include <esp_timer.h>
#ifdef PEDAL_RTC_ENABLED
#include <Wire.h>
#include <RTClib.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>

namespace {
constexpr uint8_t kAddress = 0x68;
#ifdef PEDAL_RTC_SEPARATE_BUS
constexpr int kRtcSdaPin = PEDAL_RTC_SDA_PIN;
constexpr int kRtcSclPin = PEDAL_RTC_SCL_PIN;
TwoWire &rtcBus = Wire1;
bool rtcBusReady = false;
#else
TwoWire &rtcBus = Wire;
bool rtcBusReady = true;  // The IMU initializes the shared bus first.
#endif
bool valid = false;
bool awaitingEdge = false;
uint32_t previousSecond = 0;
uint64_t edgeWaitStart = 0;
uint64_t lastCheck = 0;
uint64_t anchorBoot = 0;
uint64_t anchorUtc = 0;
char command[40];
size_t commandLength = 0;
bool commandOverflow = false;

bool readRegisters(uint8_t reg, uint8_t *data, size_t count) {
  if (!rtcBusReady) return false;
  rtcBus.beginTransmission(kAddress);
  rtcBus.write(reg);
  if (rtcBus.endTransmission(false) != 0) return false;
  if (rtcBus.requestFrom(kAddress, static_cast<uint8_t>(count)) != count) return false;
  for (size_t i = 0; i < count; ++i) data[i] = rtcBus.read();
  return true;
}

bool writeRegisters(uint8_t reg, const uint8_t *data, size_t count) {
  if (!rtcBusReady) return false;
  rtcBus.beginTransmission(kAddress);
  rtcBus.write(reg);
  rtcBus.write(data, count);
  return rtcBus.endTransmission() == 0;
}

int fromBcd(uint8_t value) {
  if ((value & 15) > 9 || (value >> 4) > 9) return -1;
  return (value >> 4) * 10 + (value & 15);
}
uint8_t toBcd(uint8_t value) { return (value / 10) * 16 + value % 10; }

bool readSecond(uint32_t &second) {
  uint8_t registers[7], status, control;
  if (!readRegisters(0x0F, &status, 1) || (status & 0x80) ||
      !readRegisters(0x0E, &control, 1) || (control & 0x80) ||
      !readRegisters(0, registers, 7)) return false;
  int sec = fromBcd(registers[0]);
  int minute = fromBcd(registers[1]);
  int hour;
  if (registers[2] & 0x40) {
    hour = fromBcd(registers[2] & 0x1F);
    if (hour < 1 || hour > 12) return false;
    hour = hour % 12 + ((registers[2] & 0x20) ? 12 : 0);
  } else {
    hour = fromBcd(registers[2]);
  }
  int day = fromBcd(registers[4]);
  int month = fromBcd(registers[5] & 0x1F);
  int year = fromBcd(registers[6]);
  if (sec < 0 || sec > 59 || minute < 0 || minute > 59 ||
      hour < 0 || hour > 23 || day < 1 || day > 31 || month < 1 || month > 12 ||
      year < 24 || year > 99 || (registers[5] & 0x80)) return false;
  DateTime date(2000 + year, month, day, hour, minute, sec);
  if (!date.isValid()) return false;
  second = date.unixtime();
  return true;
}

void invalidate(const char *reason) {
  valid = false;
  awaitingEdge = false;
  Serial.printf("[TIME] UTC INVALID: %s\n", reason);
}

bool beginAnchor() {
  uint32_t second;
  if (!readSecond(second)) {
    invalidate("RTC read, oscillator-stop flag or calendar validation failed; set UTC");
    return false;
  }
  valid = false;
  awaitingEdge = true;
  previousSecond = second;
  edgeWaitStart = esp_timer_get_time();
  lastCheck = 0;
  return true;
}

void setUtc(uint32_t epoch) {
  DateTime date(epoch);
  if (date.year() < 2024 || date.year() > 2099 || !date.isValid()) {
    Serial.println("[TIME] SET REJECTED: epoch outside 2024..2099");
    return;
  }
  valid = false;
  awaitingEdge = false;
  uint8_t data[] = {toBcd(date.second()), toBcd(date.minute()), toBcd(date.hour()),
                    static_cast<uint8_t>(date.dayOfTheWeek() + 1), toBcd(date.day()),
                    toBcd(date.month()), toBcd(date.year() - 2000)};
  uint8_t control, status;
  if (!readRegisters(0x0E, &control, 1) || !readRegisters(0x0F, &status, 1)) {
    invalidate("RTC not reachable"); return;
  }
  control &= ~0x80; // Enable oscillator on backup supply.
  status &= ~0x80; // Clear oscillator-stop flag only on explicit time setting.
  if (!writeRegisters(0, data, sizeof(data)) ||
      !writeRegisters(0x0E, &control, 1) || !writeRegisters(0x0F, &status, 1)) {
    invalidate("RTC time write failed"); return;
  }
  uint32_t readback;
  if (!readSecond(readback) || readback < epoch || readback > epoch + 1) {
    invalidate("RTC time readback mismatch"); return;
  }
  Serial.printf("[TIME] SET PASS epoch_s=%lu; waiting for RTC second edge\n", static_cast<unsigned long>(epoch));
  beginAnchor();
}

void handleCommand(bool recording) {
  command[commandLength] = 0;
  if (commandOverflow) {
    Serial.println("[TIME] COMMAND REJECTED: too long");
  } else if (strcmp(command, "TIME?") == 0) {
    printRtcClock();
  } else if (strncmp(command, "UTC ", 4) == 0) {
    if (recording) {
      Serial.println("[TIME] SET REJECTED: stop recording first");
    } else {
      char *end;
      unsigned long value = strtoul(command + 4, &end, 10);
      if (end == command + 4 || *end || command[4] < '0' || command[4] > '9')
        Serial.println("[TIME] SET REJECTED: use UTC <Unix seconds>");
      else setUtc(value);
    }
  }
  commandLength = 0;
  commandOverflow = false;
}
} // namespace

void initializeRtcClock() {
  // FAT file dates come from the ESP32 system clock via localtime(), not from
  // the CSV's monotonic/UTC anchor. Store their timezone-less calendar in UTC.
  setenv("TZ", "UTC0", 1);
  tzset();
#ifdef PEDAL_RTC_SEPARATE_BUS
  Serial.printf("[RTC] DS3231 on separate I2C controller: SDA GPIO%d / SCL GPIO%d, address 0x68\n",
                kRtcSdaPin, kRtcSclPin);
  rtcBusReady = rtcBus.begin(kRtcSdaPin, kRtcSclPin, 100000);
  if (!rtcBusReady) {
    invalidate("RTC I2C controller initialization failed"); return;
  }
#else
  Serial.println("[RTC] DS3231 on shared SDA GPIO8 / SCL GPIO9, address 0x68");
#endif
  uint8_t status;
  if (!readRegisters(0x0F, &status, 1)) {
    invalidate("DS3231 not detected at 0x68; check wiring"); return;
  }
  Serial.printf("[RTC] DETECTED status=0x%02X oscillator_stop=%s\n", status, status & 0x80 ? "YES" : "NO");
  beginAnchor();
}

void serviceRtcClock(bool recording) {
  // Bound serial work so unexpected input cannot starve sensor polling.
  for (unsigned i = 0; i < 40 && Serial.available(); ++i) {
    char c = Serial.read();
    if (c == '\n') handleCommand(recording);
    else if (c != '\r') {
      if (commandLength < sizeof(command) - 1) command[commandLength++] = c;
      else commandOverflow = true;
    }
  }
  uint64_t now = esp_timer_get_time();
  if (!valid && !awaitingEdge) return;
  if (now - lastCheck < (awaitingEdge ? 20000ULL : 1000000ULL)) return;
  lastCheck = now;
  uint32_t second;
  if (!readSecond(second)) { invalidate("RTC communication or clock validity lost"); return; }
  if (awaitingEdge) {
    if (second != previousSecond) {
      if (second != previousSecond + 1) { invalidate("RTC second jumped"); return; }
      anchorBoot = esp_timer_get_time();
      anchorUtc = static_cast<uint64_t>(second) * 1000000ULL;
      // Initialize once per validated RTC anchor, including after an explicit
      // UTC command. The system clock then advances across hours/days; CSV
      // timing continues to use esp_timer and is unaffected by settimeofday.
      timeval fileClock = {};
      const uint64_t fileUtc = anchorUtc + esp_timer_get_time() - anchorBoot;
      fileClock.tv_sec = static_cast<time_t>(fileUtc / 1000000ULL);
      fileClock.tv_usec = static_cast<suseconds_t>(fileUtc % 1000000ULL);
      if (settimeofday(&fileClock, nullptr) != 0) {
        invalidate("could not set system clock for SD file dates"); return;
      }
      awaitingEdge = false;
      valid = true;
      printRtcClock();
    } else if (now - edgeWaitStart > 2000000ULL) {
      invalidate("RTC seconds not advancing");
    }
  } else {
    int64_t difference = static_cast<int64_t>(second) - static_cast<int64_t>(rtcUtcUs(now) / 1000000ULL);
    if (difference < -2 || difference > 2) invalidate("RTC disagrees with monotonic UTC anchor");
  }
}
bool rtcClockValid() { return valid; }
uint64_t rtcUtcUs(uint64_t bootUs) {
  if (!valid || bootUs < anchorBoot) return 0;
  return anchorUtc + bootUs - anchorBoot;
}
void printRtcClock() {
  if (!valid) { Serial.println("[TIME] UTC INVALID; use UTC <Unix seconds> while stopped"); return; }
  uint64_t utc = rtcUtcUs(esp_timer_get_time());
  DateTime date(static_cast<uint32_t>(utc / 1000000ULL));
  Serial.printf("[TIME] UTC VALID %04u-%02u-%02uT%02u:%02u:%02uZ epoch_us=%llu\n",
                date.year(), date.month(), date.day(), date.hour(), date.minute(), date.second(),
                static_cast<unsigned long long>(utc));
  const time_t fileEpoch = time(nullptr);
  Serial.printf("[TIME] SD file clock: epoch_s=%llu timezone=UTC\n",
                static_cast<unsigned long long>(fileEpoch));
}
#else
void initializeRtcClock() {}
void serviceRtcClock(bool) {}
bool rtcClockValid() { return true; }
uint64_t rtcUtcUs(uint64_t) { return 0; }
void printRtcClock() {}
#endif
