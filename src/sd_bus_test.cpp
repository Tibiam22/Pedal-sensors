// Bench diagnostic only: remove the card and disconnect LiPo before use.
#ifdef PEDAL_SD_BUS_TEST
#include <Arduino.h>
#include <SPI.h>
#include "sd_pins.h"

namespace {
bool loopbackMode = false;
unsigned long modeStartedMs = 0;
unsigned long lastPrintMs = 0;
uint32_t tests = 0;
uint32_t failures = 0;
uint8_t lastExpected = 0;
uint8_t lastActual = 0;
int lastStage = -1;

void startVoltageMode() {
  if (loopbackMode) SPI.end();
  loopbackMode = false;
  for (int pin : {kSdCsPin, kSdSckPin, kSdMosiPin}) {
    digitalWrite(pin, LOW);
    pinMode(pin, OUTPUT);
  }
  pinMode(kSdMisoPin, INPUT);
  modeStartedMs = millis();
  lastStage = -1;
  Serial.println("[BUS] VOLTAGE mode: card must be removed; no jumper required.");
}

void startLoopbackMode() {
  digitalWrite(kSdCsPin, HIGH);
  pinMode(kSdCsPin, OUTPUT);
  SPI.begin(kSdSckPin, kSdMisoPin, kSdMosiPin, kSdCsPin);
  loopbackMode = true;
  tests = failures = 0;
  Serial.println("[BUS] LOOPBACK mode: card removed; temporary MOSI-to-MISO jumper at reader required.");
}
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(8000);
  Serial.println("[BUS] BENCH ONLY: no card, no LiPo. IMU/RTC/SD mount/recording disabled.");
  Serial.println("[BUS] Default: static voltage checks. Send L for SPI loopback, V to return.");
  startVoltageMode();
}

void loop() {
  while (Serial.available()) {
    const char command = Serial.read();
    if ((command == 'L' || command == 'l') && !loopbackMode) startLoopbackMode();
    if (command == 'V' || command == 'v') startVoltageMode();
  }
  const unsigned long now = millis();
  if (!loopbackMode) {
    // Hold each level for ten seconds so a DMM can check the physical reader pad.
    const int stage = ((now - modeStartedMs) / 10000UL) % 4;
    if (stage != lastStage) {
      digitalWrite(kSdCsPin, stage == 1 ? HIGH : LOW);
      digitalWrite(kSdSckPin, stage == 2 ? HIGH : LOW);
      digitalWrite(kSdMosiPin, stage == 3 ? HIGH : LOW);
      lastStage = stage;
    }
    if (now - lastPrintMs >= 1000UL) {
      lastPrintMs = now;
      Serial.printf("[BUS-V] uptime_ms=%lu CS=%s CLK=%s MOSI=%s (HIGH near 3V3; LOW near 0V)\n",
                    static_cast<unsigned long>(now), stage == 1 ? "HIGH" : "LOW",
                    stage == 2 ? "HIGH" : "LOW", stage == 3 ? "HIGH" : "LOW");
    }
  } else if (now - lastPrintMs >= 1000UL) {
    lastPrintMs = now;
    // Both constant and alternating patterns rule out stuck-high/low false passes.
    const uint8_t patterns[] = {0x00, 0xFF, 0x55, 0xAA, 0x01, 0x80};
    uint32_t burstFailures = 0;
    SPI.beginTransaction(SPISettings(kSdSpiFrequencyHz, MSBFIRST, SPI_MODE0));
    for (unsigned int repeat = 0; repeat < 32; ++repeat) {
      for (uint8_t expected : patterns) {
        const uint8_t actual = SPI.transfer(expected);
        ++tests;
        if (actual != expected) {
          ++failures;
          ++burstFailures;
          lastExpected = expected;
          lastActual = actual;
        }
      }
    }
    SPI.endTransaction();
    Serial.printf("[BUS-L] %s tests=%lu errors=%lu last_expected=0x%02X last_received=0x%02X\n",
                  burstFailures == 0 ? "BURST_PASS" : "BURST_FAIL",
                  static_cast<unsigned long>(tests), static_cast<unsigned long>(failures),
                  lastExpected, lastActual);
  }
  delay(1);
}
#endif
