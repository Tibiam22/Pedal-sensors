#pragma once

#include <stdint.h>

// Verified project wiring for FeatherS3[D], shared by logger and bus test.
constexpr int kSdSckPin = 36;
constexpr int kSdMisoPin = 37;
constexpr int kSdMosiPin = 35;
constexpr int kSdCsPin = 33;
// Keep the known-working slow diagnostic as the default. The separate
// recording_sd_4mhz environment tests faster transfers on the same wiring.
#ifndef PEDAL_SD_SPI_HZ
#define PEDAL_SD_SPI_HZ 400000
#endif
constexpr uint32_t kSdSpiFrequencyHz = PEDAL_SD_SPI_HZ;
