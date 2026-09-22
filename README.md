# Race Pedal Sensor V1

This project is being built in checkpoints. Checkpoint 1's physical test and
teach-back test have both passed:

- Confirm the ESP32-S3 board can build, upload, boot, and print to Serial.
- Checkpoint 2's IMU initialization physical test has passed. The C++
  teach-back is deferred at the user's request during the race deadline.

## Current status

The firmware runs on one Unexpected Maker FeatherS3[D] with one SparkFun
BNO086 Qwiic breakout. Checkpoints 1–5 passed their functional home-bench
tests: USB serial, IMU streaming, relative shoe angle, and deliberate button
calibration. Checkpoint 6's READY/RECORDING transitions, continuous IMU
streaming, stop, and reject-recalibration-while-recording tests passed; its
pre-calibration short-press check was not captured before the user chose to
proceed. Checkpoint 7 microSD firmware builds, but hardware/CSV validation is
**pending**. Keep the LiPo, RTC, and external LED disconnected.

Checkpoint 4 selected local Y with a negative sign. After upload, three
stationary sim-shoe presses reported positive peaks of 25.7°, 21.8°, and
22.6°, returning within about 2° of neutral after release. The earlier
loose-box run was not used for this choice. The output remains marked
`PROVISIONAL` because the selected axis/sign has not been validated on the
kart. With the mounted button and a new calibration, three more home-sim pedal
presses peaked at 14.4°, 15.5°, and 15.6°, returning within about 0.7° of
zero. This is not a kart or race-readiness result.

Every checkpoint has a physical evidence gate. C++ teach-back checks are
temporarily deferred at the user's request during the race deadline build.
See `docs/checkpoint-tests.md` for the current test and pass criteria.
The Checkpoint 2 USB/upload troubleshooting record is
`docs/checkpoint-2-usb-upload-incident.md`.

## Required tools

1. Install PlatformIO Core.
2. Connect the Unexpected Maker FeatherS3[D] (Adafruit product 6399) by USB.
3. Open a terminal in this folder.
4. Run `py -m platformio run` to build.
5. Run `py -m platformio run -t upload` to flash.
6. Run `py -m platformio device monitor` to view serial output.

If `pio` is available on your PATH, you may use `pio` in place of
`py -m platformio`.

## Build

```bash
py -m platformio run
```

## Upload

The board shipped with CircuitPython. The first upload needed DOWNLOAD mode.
For later uploads, try the normal upload first. If the board does not enter
download mode automatically, use the Feather's buttons:

1. Hold the board's **BOOT** button.
2. Press and release **RESET** while still holding **BOOT**.
3. Release **BOOT**.
4. Find the new Windows COM port:

```bash
py -m platformio device list
```

5. Replace `COM7` below with that port and upload:

```bash
py -m platformio run -t upload --upload-port COM7
```

If the upload succeeds but the program does not start, press and release
**RESET** once.

## Serial monitor

Check the device list again because the COM port can change after flashing. Then
replace `COM7` with the port that now belongs to the FeatherS3:

```bash
py -m platformio device monitor --port COM7 --baud 115200
```

## Checkpoint 7 microSD wiring and test (pending)

The photographed blue card reader is marked `3V3, CS, MOSI, CLK, MISO, GND`.
It is not the larger 5 V-regulated module mentioned in some generic guides.
With **USB and LiPo disconnected**, connect its labeled pads to the exact
[FeatherS3[D] pinout](https://github.com/UnexpectedMaker/esp32s3/blob/main/series_d/pinout_cards/feathers3d_pinout.jpg):

| Reader pad | FeatherS3[D] pad |
| --- | --- |
| `3V3` | `3V3` |
| `GND` | `GND` |
| `CS` | `33` (GPIO33) |
| `MOSI` | `MO` (GPIO35) |
| `CLK` | `SCK` (GPIO36) |
| `MISO` | `MI` (GPIO37) |

Do not use `5V` or `VBAT` on this reader. Follow printed labels, not the
left-to-right appearance of a rotated board. Check each connection and each
adjacent pair for unintended shorts before applying USB. Insert the card
before boot; never remove it while recording. The firmware requests three
20 ms IMU reports and records a row on each fresh rotation report; this is
**not yet a measured 200 Hz logger**.

After a good card mount, hold the button for two seconds at neutral. A short
tap creates a unique `S000001.CSV`-style file and starts logging; another
short tap flushes and closes it. The next recording gets another unused name.
Read the CSV on Windows only after stopping and disconnecting power. See
`docs/checkpoint-tests.md` and `docs/telemetry-schema.md`.

## Serial output

The firmware initializes the BNO086, prints a one-second heartbeat, and prints
motion values and angle candidates every half-second. Windows may miss the
startup banner while reconnecting USB; the recurring output is the important
physical test. Expected pattern:

```text
[BOOT] Race Pedal Sensor V1
[BOOT] Checkpoint 7: microSD CSV logging test
[BOOT] Serial ready.
[IMU] Initializing SparkFun BNO086 at address 0x4B...
[IMU] READY: BNO086 initialized.
[IMU] Reports: accel=ON gyro=ON rotation=ON
[SD] READY: card size MB=...
[IMU] t_ms=... accel_mps2=... gyro_rad_s=... quat_wxyz=... counts=...
[CAL] State: INVALID
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[CAL] VALID: neutral captured. Release the button, then press the pedal.
[STATE] CALIBRATING -> READY | neutral captured
[STATE] READY -> RECORDING | short press
[REC] START file=/S000001.CSV
[REC] STOP file=/S000001.CSV rows=... elapsed_ms=...
[STATE] RECORDING -> READY | short press
[ANGLE] candidate_xyz_deg=...,...,... foot_angle_deg=... axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: ... ms | heartbeat count: ... | imu: STREAMING
```

The report counts should rise. On the sim shoe, a pedal press made
`foot_angle_deg` rise from near zero to roughly 20–26 degrees, then return
near zero on release. This passes Checkpoint 4's stationary sim-rig functional
test, not the later wearable retention or kart-readiness tests.

## Safety note

For current checkpoints, use USB power only. Do not connect a LiPo battery until the
exact connector polarity and board power path have been verified separately.
