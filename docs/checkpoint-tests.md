# Checkpoint Tests

Every checkpoint has two gates before we move to the next:

1. **Physical/software evidence:** The specific new behavior is observed on the
   actual board or in a real data file. A successful compile alone is not enough.
2. **Teach-back:** The user explains the important new C++ and embedded concepts
   in their own words. Answers may be open-book. If an answer reveals a gap,
   explain that part and recheck only the missed concept.

Normally, do not add the next checkpoint's hardware or firmware until both
gates pass. For the race-deadline build, the user explicitly deferred C++
teach-backs; physical evidence gates still apply.
Keep each test short and tied to the code and observations from that checkpoint.
Record the observed evidence, outstanding issue, and pass decision in this file
or the README after each checkpoint.

## Checkpoint 1 — ESP32-S3 boot and USB serial

Physical/software evidence: **PASS.** The project built for `um_feathers3`,
uploaded successfully to the Unexpected Maker FeatherS3[D], and the user saw
uptime and heartbeat count increase once per second in the COM3 serial monitor.
No external sensor was connected or tested.

Teach-back: **PASS.** The user explained the build/upload/monitor workflow,
CircuitPython replacement, method calls and arguments, `setup()`/`loop()`,
`void` as a declared return type, and the difference between UART, USB, and a
Windows COM port. They identified COM3 using its USB hardware ID and description
and correctly distinguished heartbeat evidence from IMU evidence. After a
targeted recheck, they explained that `delay(1000)` runs only once in `setup()`
and that the `millis()` elapsed-time condition prints at 4000 ms, but not
3500 ms, when the prior heartbeat was at 3000 ms and the interval is 1000 ms.
Checkpoint 1 is complete; no Checkpoint 2 hardware has been connected or tested.

### Checkpoint 1 mini-test

1. What does each do: `py -m platformio run`, `run -t upload`, and
   `device monitor`? Which one showed that the running board prints heartbeats?
2. What was CircuitPython, and why did the `CIRCUITPY` drive disappear after
   flashing this firmware?
3. In `Serial.println("hello")`, what is a call, what is the argument, and how
   does that text reach the serial monitor through `COM3`?
4. What are `setup()`, `loop()`, `void`, and `#include <Arduino.h>` doing in
   `src/main.cpp`? Does including `Arduino.h` automatically share our own
   functions across all project files?
5. Why does the heartbeat print about once per second? Which code controls
   that interval? How is that different from the one-time `delay(1000)` in
   `setup()`? What would a 500 ms interval do?
6. What is the difference between a UART interface, the USB-C connector, and a
   Windows COM port? Which listed COM port was the FeatherS3, and why?
7. What does `--baud 115200` configure? Does it set heartbeat frequency or the
   physical USB speed? Could a long or noisy cable matter for a traditional
   wired UART connection?
8. If the monitor cannot open the port, what first checks would you make? Must
   you memorize that exact Windows error? What does seeing the heartbeat prove
   and not prove about an IMU sensor?

Pass when these ideas are explained accurately in plain language. Exact C++
syntax, hexadecimal IDs, and error numbers do not need to be memorized.

## Checkpoint 2 — BNO086 initialization (physical gate passed)

Goal: connect **one** verified BNO086 breakout to **one** FeatherS3[D],
initialize it, and see an unambiguous sensor-success message over USB Serial.
Do not interpret a successful build or the existing heartbeat as IMU evidence.

Hardware identification: the user's photographs show the **SparkFun VR IMU
Breakout BNO086 (Qwiic), SEN-22857**, not the Adafruit BNO085 named in the
handoff. Adafruit product 4210 is a double-ended STEMMA QT/Qwiic cable. The
SparkFun breakout's protocol selection jumpers are open by default (I2C), and
its default I2C address is **0x4B**, not the Adafruit breakout's 0x4A.

Connection decision: a double-ended 4-pin Qwiic/STEMMA QT cable fits
the SparkFun breakout and the FeatherS3[D]. Use the FeatherS3[D] connector
labelled I2C1 for an initial I2C bench test because that port stays powered by
the main regulator. The user has connected the Qwiic cable, does **not** have
small test hooks, and does have a soldering iron, solder, and 28 AWG wire.
SparkFun's hookup guide says the Qwiic cable
alone is not sufficiently reliable for this sensor: connect the breakout's
separate INT and RST pads too. On the FeatherS3[D] pinout, physical A0 is
GPIO17 and physical A1 is GPIO18; this project's older `um_feathers3`
variant aliases do **not** match those A labels, so firmware uses GPIO numbers.
I2C timing is also described by SparkFun as finicky;
do not declare track readiness from one successful initialization. SPI requires
soldering both PS0 and PS1 mode jumpers and more point-to-point wires, so it is
not enabled by plugging in a Qwiic cable.

Current build status (September 19): the user soldered sensor INT to Feather
GPIO17 and sensor RST to Feather GPIO18; both wires passed gentle pull tests.
The Feather's visible hole labels are `17` and `18`. PlatformIO has now reported
a successful Checkpoint 2 firmware upload, including verified flash hashes.
The user then observed new-firmware serial heartbeats at about 502–506 seconds
uptime with `imu: READY` and increasing counts (500–504). This proves the
firmware runs and that `imu.begin()` reported success at startup; it does not
yet prove ongoing communication or motion data.
The user confirmed Qwiic was connected. With the serial monitor running, the
user deliberately pressed Feather RESET twice. The monitor temporarily lost
and reconnected to COM3 both times; fresh low-uptime heartbeats again reported
`imu: READY`. These were intentional resets, not observed spontaneous crashes.
A full USB power-cycle with Qwiic connected then restored COM3 and produced
fresh `imu: READY` heartbeats with uptime about 23–31 seconds and increasing
counts (21–29). The requested test used USB unplug/replug rather than RESET.
The startup banner
was missed while Windows re-enumerated USB; low uptime plus a fresh
`imu: READY` heartbeat is equivalent init evidence for this test.

At the user's request, C++ teach-back checks are deferred during the race
deadline build. Preserve the questions for later review; do not let a quiz delay
the physical tests. The requested incident report is
`docs/checkpoint-2-usb-upload-incident.md`. It records the COM3 failures,
old-versus-new USB cable test, evidence limits, and troubleshooting topics to
practice later. It treats the old USB cable/connection path as the leading
explanation, not a conclusively proven defect.

The current `src/main.cpp` expects INT and RST to be physically wired. Do not
upload it to the cable-only setup and interpret any result as a valid IMU test.
If no secure wiring is available, a separate explicitly provisional Qwiic-only
diagnostic build can be made using SparkFun's optional `-1` pin settings; a
successful result would not satisfy the reliability gate.

Teaching progress: the user accurately explained that the Qwiic cable carries
3.3 V, ground, SDA data, and SCL clock. They also correctly explained that
`0x4B` is the BNO086's default I2C address and that changing Windows `COM3`
would not change it. The remaining Checkpoint 2 teach-back is deferred.

Manufacturer references:

- FeatherS3[D]: https://esp32s3.com/feathers3d.html
- FeatherS3[D] pinout card: https://github.com/UnexpectedMaker/esp32s3/blob/main/series_d/pinout_cards/feathers3d_pinout.jpg
- FeatherS3[D] datasheet/pinout: https://www.mouser.com/catalog/specsheets/Unexpected%20Marker_6-20-2025_datasheet_feathers3d.pdf
- SparkFun BNO086 product: https://www.sparkfun.com/sparkfun-vr-imu-breakout-bno086-qwiic.html
- SparkFun BNO086 hardware overview: https://docs.sparkfun.com/SparkFun_VR_IMU_Breakout_BNO086_QWIIC/hardware_overview/
- SparkFun BNO086 hookup: https://docs.sparkfun.com/SparkFun_VR_IMU_Breakout_BNO086_QWIIC/hardware_hookup/
- Product 4210 cable: https://www.adafruit.com/product/4210

Physical/software evidence gate: **PASS.** The tested wiring was one Qwiic
cable to I2C1, sensor INT to the FeatherS3[D] hole marked `17` (GPIO17), and
sensor RST to the hole marked `18` (GPIO18). Upload hashes verified, and
`imu: READY` heartbeats appeared after initial boot, two intentional resets,
and one full USB power-cycle. Because the heartbeat reports a Boolean set only
when `imu.begin()` succeeds, this is enough to pass the initialization-only
checkpoint even though the startup banner was missed. Live sensor readings and
movement response remain untested.

Teach-back gate: **DEFERRED at the user's request for the race deadline.**
Later, explain what the selected interface carries, why a
connector is not itself a protocol, what initialization success/failure means,
and why compiling cannot prove that the sensor is present. Discuss the new C++
concepts in the actual initialization code during the post-race learning review.

## Checkpoint 3 — IMU motion telemetry (physical gate passed)

The current `src/main.cpp` enables accelerometer, calibrated gyro, and rotation
vector reports at a 20 ms diagnostic interval. It polls sensor events without
adding a blocking delay in `loop()` and prints the latest values every 500 ms.
Those settings are for a readable bench test, not a verified 200 Hz logger.
PlatformIO build: **PASS**. The user uploaded and monitored the new firmware on
COM3 with the connected BNO086. Physical/software evidence: **PASS**. In the
stationary snippet, `imu: STREAMING` continued while accel/gyro/quaternion
counts all rose, gyro was near zero, and the quaternion was stable. During a
gentle sensor movement, acceleration changed from roughly `5.6,4.9,-6.5` to
`-1.2,1.9,-10.2` m/s², gyro changed from near zero to nonzero rad/s, and
quaternion components changed substantially. This satisfies the Checkpoint 3
test that physical motion changes actual sensor reports. It does not establish
foot-angle accuracy, calibration, long-term reliability, or 200 Hz capture.

Physical/software test, with the new USB data cable, Qwiic and INT/RST still
connected, and the LiPo disconnected:

1. Upload the Checkpoint 3 image and open the Feather's current COM port at
   115200. Confirm the new `[BOOT] Checkpoint 3` banner if visible, or the
   recurring Checkpoint 3 telemetry lines if Windows missed startup output.
2. Confirm all three report subscriptions say `ON` if the startup lines are
   visible. More importantly, observe `[BOOT] ... imu: STREAMING` and repeated
   `[IMU] t_ms=... accel_mps2=... gyro_rad_s=... quat_wxyz=... counts=...` lines.
   All three counts must increase; no stream may remain `WAITING/STALE`.
3. Support both boards on an insulating surface. Gently tilt the IMU without
   tugging the thin INT/RST wires or Qwiic cable. Check that the acceleration
   and quaternion values respond and the gyro values change during motion.
   Let it rest and check the readings settle. Do not wear it yet.
4. Copy a stationary snippet and a moving snippet into the test record. Those
   observations were supplied in the September 19 monitor output. Do not pass
   merely because the firmware compiles or reports initialize.

Teach-back questions for later: what does each vector measure; why are gyro
units radians per second; how are quaternion components ordered; why can
different report types have different arrival times; and why does a report
count/age check detect failures that a one-time `imuReady` flag cannot?

## Checkpoint 4 — relative foot angle (stationary sim-rig functional test PASS)

The enclosure is intended for the **top of the shoe**. The September 19 sim-rig
run had the sensor loose in an open box. The user pressed the pedal twice, but
the sensor then fell out. Its streaming data still supports Checkpoint 3; it
cannot identify a repeatable foot-angle axis or serve as a calibration run.
In that log, the gyro rose to roughly 17 rad/s while the board moved loose.
Sim-rig angle/position ranges must not be assumed to match tomorrow's kart.

Checkpoint 4 firmware waited two seconds after startup, captured a
**temporary** neutral quaternion, then prints `candidate_xyz_deg=X,Y,Z` and
provisional `foot_angle_deg` every 500 ms. A secured sim-shoe test on September
19 showed three presses where Y moved from near 0 to approximately -22.9,
-21.3, and -20.9 degrees, returning near 0 after release; X stayed near zero.
The selected axis/sign in `src/main.cpp` are Y/-1. After a successful build
and upload, the stationary sim-shoe retest produced positive peaks of 25.7,
21.8, and 22.6 degrees, returning within about 2 degrees of neutral on each
release, while `imu: STREAMING` remained. **Functional physical gate PASS for
the stationary sim rig.** This is not kart angle calibration or final wearable
retention evidence. A BNO086 reset invalidates the temporary neutral and
caused it to be recaptured after a fresh two-second hold. Checkpoint 5 now
replaces this boot reference with deliberate button calibration. That older
firmware did not detect whether the foot was actually still during the two
seconds; the user had to provide that condition for a meaningful test.

Physical/software gate:

1. Keep the LiPo, microSD module, external button and LED disconnected. With
   USB unplugged, secure the IMU rigidly in the insulating enclosure and keep
   the Feather contained for the stationary home-rig test. Protect exposed
   solder joints, avoid pinched wires, and strain-relieve the Qwiic/INT/RST
   wiring. Final Feather mounting and wearable retention remain Checkpoint 11
   gates; do not treat this bench setup as safe for kart driving.
2. Close any serial monitor with `Ctrl+C`. Confirm the Feather's current COM
   port using `py -m platformio device list`; upload with
   `py -m platformio run -t upload --upload-port COM3` only if it is still COM3.
   Reopen with `py -m platformio device monitor --port COM3 --baud 115200`.
3. To avoid the observed PlatformIO monitor reconnect stall, close the monitor
   with `Ctrl+C` first. With the enclosure firmly on the top of the shoe and
   foot at neutral, press Feather RESET once and hold still at least five
   seconds, then reopen the monitor. Confirm recurring `[ANGLE] ...
   axis=Y status=PROVISIONAL` lines. Opening the monitor after reset may miss
   the startup banner; that is not a firmware failure.
4. Slowly press and release the sim pedal three times without the enclosure
   shifting. Record an angle line at rest, near full press, and after release
   for each cycle. `foot_angle_deg` should become positive on press and return
   close to zero on release. `imu: STREAMING` must remain.
5. If the dominant axis, sign, or mechanical retention is unclear, **do not
   pass** this checkpoint. Supply a photo of the IMU's printed axis markings
   inside the secured enclosure and the rest/press/release serial snippets.

The candidate axes are twist components of a relative 3D rotation, not three
independent pedal angles. Foot angle is an orientation estimate, not pedal
pressure or a validated pedal-position estimate. C++ teach-back remains
deferred at the user's race-deadline request.

## Checkpoint 5 — button calibration (home-sim functional gate PASS)

The firmware now reads a momentary switch between FeatherS3[D] GPIO14
(physical hole marked `14`) and GND using `INPUT_PULLUP`. The selection is
verified against Unexpected Maker's exact FeatherS3[D] pinout card:
https://github.com/UnexpectedMaker/esp32s3/blob/main/series_d/pinout_cards/feathers3d_pinout.jpg
GPIO17/18 remain dedicated to the IMU INT/RST wires. The microSD module, RTC,
external LED and LiPo are still disconnected. The user has a four-leg,
normally-open tactile switch; the original close-up does not reliably
identify which terminals form each permanently connected pair.

The Checkpoint 5 firmware applied 40 ms debounce, ignored a short press, and attempted
calibration once per stable 2-second hold. It accepts a fresh normalized
orientation only when all IMU reports are fresh and each gyro axis is below
0.15 rad/s; otherwise it prints `REJECTED` and leaves the previous neutral
unchanged. Neutral starts invalid at every Feather boot and becomes invalid
again if the BNO086 resets. It is not stored in nonvolatile memory. The
selected Y/-1 axis is still provisional for the sim rig, not kart-validated.

Partial physical evidence from the September 20 USB-only monitor: IMU report
counts rose continuously with `imu: STREAMING`; calibration remained
`INVALID` and angle output said `WAITING_FOR_BUTTON_CALIBRATION` before any
long hold. A short button press produced `Press detected` followed by
`Short press ignored; neutral unchanged`, and the state remained invalid. A
second press also ended before the two-second threshold. This verifies the
initial-invalid and short-press paths.

A later September 20 monitor capture verifies the long-press path: after
`[BUTTON] Press detected`, exactly one `[CAL] VALID: neutral captured` appeared
about two seconds later, and the next heartbeats reported `State: VALID` while
the IMU remained `STREAMING`. The initial calibrated foot angle was 0.0° and
subsequent stationary readings stayed within about 0.6° of zero as report
counts kept rising. The user then reset the Feather, reopened the monitor,
and observed fresh uptime/report counts, `imu: STREAMING`, `[CAL] State:
INVALID`, and `WAITING_FOR_BUTTON_CALIBRATION`. Reset invalidation therefore
passes.

First mounted-shoe attempt: the supplied monitor excerpt showed continuous
`imu: STREAMING`, rising report counts, and changing motion values while the
shoe/pedal moved, but **no** `[BUTTON] Press detected` or `[CAL] REJECTED`
line. Calibration stayed invalid throughout. The firmware therefore did not
observe a debounced external-button press in this excerpt; the cause is not
yet established. Recheck switch actuation and the GPIO14-to-GND circuit with
the lid in its mounted/closed position before repeating the angle test. The
user replaced/remounted the switch and reported correct continuity and
successful closed-lid calibration.

The subsequent mounted home-sim log captured one `[CAL] VALID`, continuous
`imu: STREAMING`, and three positive pedal peaks of approximately 14.4°, 15.5°,
and 15.6°. Release readings returned within about 0.7° of zero. This passes
Checkpoint 5's stationary home-sim functional gate. It does not prove kart
axis/sign, vibration retention, battery safety, data logging, or race readiness.

Checkpoint 5 physical/software test recipe (completed on its firmware):

1. Disconnect USB and LiPo. With the switch separate from the Feather, use a
   multimeter's continuity mode to identify one terminal on each of the two
   switched sides. The **chosen pair** must show open/no beep released and
   continuity/beep only while pressed. If it beeps while released, those two
   legs are the internally connected pair; choose a different leg. Do not
   infer the exact pair from the product photo.
2. Solder one chosen switch terminal to GPIO14 and the other to a GND hole,
   with the switch accessible but unable to snag the foot, straps or pedal.
   Insulate exposed conductors and provide wire strain relief. Do not connect
   to `3V3`. Inspect for adjacent-pad bridges before applying USB power.
3. Close any monitor with Ctrl+C. Confirm the current Feather COM port using
   `py -m platformio device list`, then upload the Checkpoint 5 image using
   that port. Reopen the monitor at 115200. If reset causes the previously
   observed Windows monitor display stall, close the monitor, reset the
   Feather, then reopen; do not interpret missed startup lines as failure.
4. Before touching the button, confirm `[CAL] State: INVALID` and
   `[ANGLE] WAITING_FOR_BUTTON_CALIBRATION`. A short tap must print
   `[BUTTON] Short press ignored` and calibration must remain invalid.
5. Hold the shoe still at the intended neutral and hold the button at least
   two seconds. Confirm exactly one `[CAL] VALID` message per hold. Release,
   then make three slow home sim-pedal press/release cycles. Check that angle
   becomes positive and returns near zero without IMU stream loss.
6. Reset the Feather with the monitor closed; reopen it and confirm the
   calibration is invalid again until another long press. Any failed wiring,
   bounce-induced multiple calibrations, stale reports, or angle failure means
   **do not pass** Checkpoint 5. Save the relevant serial lines as evidence.

C++ teach-back remains deferred at the user's race-deadline request.

## Checkpoint 6 — device state machine (build PASS, physical gate PENDING)

The firmware now names six modes: `BOOTING`, `INITIALIZING`, `CALIBRATING`
(waiting for or capturing neutral), `READY`, `RECORDING`, and `ERROR`. A
calibrated, streaming IMU is required to enter `READY`. A short press from
`READY` enters `RECORDING`; the next short press returns to `READY`. This is
**only a dry run**: no microSD file is written. A long press during the dry run
is rejected so neutral cannot change mid-session. Stale/lost IMU data aborts
the dry run, invalidates neutral, and enters `ERROR`; if the stream recovers,
the device requires another calibration. The external LED is still
disconnected, so Serial is the only state indicator for this checkpoint.

Physical test with USB only, LiPo and microSD disconnected:

1. Stop any existing monitor with Ctrl+C. Upload Checkpoint 6 to the Feather
   using its current COM port, then reopen the monitor at 115200.
2. Confirm `INITIALIZING -> CALIBRATING` and `[CAL] State: INVALID` once the IMU
   streams. If Windows misses startup lines, recurring `[STATE] Current:
   CALIBRATING` is sufficient. A short tap before calibration must be ignored,
   not start a dry run.
3. Hold the shoe still and hold the button at least two seconds. Confirm one
   `[CAL] VALID` and `CALIBRATING -> READY` transition.
4. Tap once. Confirm `READY -> RECORDING` and `[REC] DRY_RUN START: no SD file
   is being written.` The recurring state line should say `RECORDING`.
5. Make a few gentle home-sim pedal movements. Angle and IMU streaming must
   continue. Tap again; confirm `[REC] DRY_RUN STOP` and `RECORDING -> READY`.
6. Hold the button long while recording in a separate dry run. Confirm
   `[CAL] REJECTED: stop the dry run before recalibrating.` and no extra
   calibration. Stop with a short tap.

Stop here for user-supplied serial evidence before Checkpoint 7 microSD work.

The September 20 user capture subsequently confirmed `CALIBRATING -> READY`,
`READY -> RECORDING`, rising IMU counts and changing angle during a 12.051 s
dry run, then `RECORDING -> READY`. A second capture confirmed two long holds
while recording were rejected without invalidating calibration, and a short
tap stopped that dry run after 14.414 s. The pre-calibration short tap was not
captured on this firmware; the user explicitly chose to move to microSD.

## Checkpoint 7 — microSD CSV logging (first serial session/CSV structure PASS, timing/restart PENDING)

The photographed reader is a small blue 3.3 V-only SPI module, marked `3V3`,
`CS`, `MOSI`, `CLK`, `MISO`, `GND`; its visible back has no regulator. The exact
FeatherS3[D] pinout card marks SCK/GPIO36, MO/GPIO35, and MI/GPIO37. GPIO33
is selected as free CS. Connect reader `3V3 -> Feather 3V3`, `GND -> GND`,
`CS -> 33`, `MOSI -> MO`, `CLK -> SCK`, and `MISO -> MI`. Do not connect its
3V3 pad to 5V or VBAT. The LiPo, RTC and external LED remain disconnected.

Checkpoint 7 starts in `ERROR` if SD mounting fails, and will not permit
recording. Each successful short-press start searches for an unused
`Snnnnnn.CSV`, writes its header once, and buffers new-rotation rows. The
logger writes full buffers, flushes about once a second, and flushes/closes
on stop. A failed write aborts the session. A lost IMU stream aborts the
session and invalidates calibration. `pedal_position_estimate` is deliberately
blank until kart-specific calibration. See `docs/telemetry-schema.md`.

USB-only physical gate:

1. Disconnect USB and LiPo. Insert the microSD card into the reader. Wire by
   printed names, inspect each joint and wire jacket, and confirm no
   unintended solder bridge or sustained short between 3V3 and GND. Give the
   reader mechanical support; do not let it hang by its six wires.
2. Close the serial monitor with Ctrl+C. From the project folder, build/upload
   using the current Feather COM port. Reopen the monitor at 115200.
3. Confirm `[SD] READY: card size MB=...` and recurring `[SD] State: READY`.
   If `[SD] ERROR` appears, stop. Check the six wires, seated card and FAT32
   formatting; do not format a card without first backing up its contents.
4. Calibrate at still neutral with a two-second hold. Short-tap to record for
   about 10 seconds while gently moving the home-sim pedal. Short-tap to stop.
   Confirm `REC START file=/Snnnnnn.CSV`, then `REC STOP` with `rows > 0`.
5. Disconnect USB before removing the card. On Windows, verify one header,
   populated raw fields, strictly increasing `timestamp_us`, and changing
   `foot_angle`. A second short session must create a different filename and
   preserve the first. Do not claim 200 Hz without measuring CSV timestamps.

Stop for user-supplied serial and CSV evidence. A compiled image alone does
not pass Checkpoint 7 or establish kart/race readiness.

### Checkpoint 7 bench incident in progress (2026-09-20)

The first uploaded C7 image reported recurring `[SD] State: ERROR`; the IMU
initially errored on one boot but later streamed normally, and the button was
detected. The card opened in Windows as an empty 29.1 GiB FAT32 volume. The
user reported continuity from each of the six reader pads to its intended
Feather pad, no sustained beep between adjacent reader pads or between 3V3
and GND, and approximately 3.3 V at the reader with USB power. Reseating the
card and six-wire connector did not clear the SD error. Metal mounting nuts
were observed touching the reader pads; they must be physically removed or
replaced with suitable insulated hardware before further powered testing or
motion use. Their final mechanical state is not independently verified.

A diagnostic image now builds with a 400 kHz requested SPI speed, framework
warning logs enabled, separate SD mount/card-type messages, and an 8-second
startup pause to allow native-USB monitor reconnection. This diagnostic image
has **not yet been uploaded or physically tested**. Keep C7 physical gate
pending until SD READY, CSV write/readback, and motion validation are shown.

### October 5 SD recovery — isolated physical test PASS

The user rebuilt the SD wiring and reported five consecutive
`[SD-ONLY] PASS step=none` messages at uptimes 18345–22345 ms, SPI 400000 Hz.
The diagnostic reached successful mount, unique probe-file creation, write,
close, reopen, exact contents verification and cleanup. These messages repeat
the latched startup result, not a continuous read/write endurance test.

Reported wiring: black 3V3 to 3V3, red GND to GND, white CS to GPIO33,
green MOSI to MO/GPIO35, blue CLK to SCK/GPIO36, yellow MISO to MI/GPIO37.
The hardware rebuild resolved the observed failure; individual wire, joint,
socket or module responsibility remains unconfirmed.

Checkpoint 7 remains pending until the normal `um_feathers3` recording build
passes calibration/start/movement/stop, creates two distinct intact files,
survives restart without overwriting them, and the retrieved CSV is inspected.
See `docs/race-readiness-2026-10-11.md` for the remaining per-unit race gates.

### October 5 full recording attempt — session creation FAIL

The next supplied log establishes simultaneous SD READY and IMU STREAMING,
successful long-press calibration and READY state. The first recording short
press then fails CSV creation and enters ERROR, invalidating calibration.
No recording start or successful stop is captured. Later rejected calibration
is caused by that latched SD error.

The logger's open-to-fdopen stream conversion has a verified incompatibility
with installed Newlib/ESP-IDF 4.4.7 FAT VFS (F_GETFL requires unsupported
fcntl). Replaced it with checked descriptor write/fsync/close; startup also
tests the recording creation path. Both affected firmware builds pass.
Physical recording and retrieved CSV evidence remain required.

### October 5 corrected firmware — first recording serial gate PASS

The supplied upload log confirms SUCCESS. Startup mount and the corrected
exclusive open/write/sync/close/reopen/exact readback probe pass. Initial IMU
accelerometer report setup fails, but two startup reset/reconfiguration events
recover all three reports before successful neutral calibration.

One short press starts `/S000002.CSV`; subsequent heartbeats show rising rows,
IMU STREAMING, calibration VALID and SD READY. A short press stops it with
`rows=459 elapsed_ms=15294`, returning RECORDING to READY without reported
write, sync, close, stale-stream or reset failure during the session. The
button-session average is about 30 rows/s; actual sample intervals/gaps still
require CSV inspection. No claim of 50 or 200 Hz is established.

The first session's serial gate passes. Remaining C7 gates: retrieve and
inspect the CSV, record a second distinct session preserving the first,
restart/recalibrate/record without overwriting prior files, and repeat cold
starts to verify IMU setup recovery. Battery endurance, enclosed movement,
visible status and UTC/RaceBox alignment are separate race-readiness gates.

### October 5 retrieved CSV — first file structure PASS, timing gate OPEN

On-card `S000001.CSV` is 0 bytes, consistent with the earlier failed stream
conversion leaving an empty file. Successful recording `S000002.CSV` is
53830 bytes, one header and 459 complete rows, exactly matching REC STOP.
The CSV checker passes field structure, finite numeric values, increasing
timestamps, correct device/session IDs and VALID calibration. Final newline
is present; pedal-position estimates remain blank by design.

Timestamp span is 15.119203 s, mean 30.29 Hz, median gap 20.177 ms, maximum
gap 200.020 ms. Twelve gaps exceed 100 ms. Do not mark sampling consistent or
claim 50/200 Hz; measure logger stalls/report timing before that gate passes.
Angle range is -44.71 to +0.70 degrees, ending at +0.54 degrees. Quaternion
norms are approximately one. Multiple successful files, restart preservation
and the longer movement/battery tests remain pending.

### Next retrieved file — second distinct recording PASS

`S000003.CSV` passes the checker with 622 complete rows, 72554 bytes,
20.720973 s timestamp span, 29.97 Hz mean rate and 201.075 ms maximum gap.
It returns to +0.04 degrees after movement. The earlier `S000002.CSV` is
still present and passes with its original size, row count and timing profile.
Two distinct successful files are verified. The user confirms S000003 followed
a full power-off/restart, establishing recovery and new-file creation on that
cycle. Repeated cold starts and consistent sampling remain open. Latest user
clarification places the RTC on hand; wiring and firmware integration still
require verification. Monotonic duration and interval checks do not depend on
the RTC, whereas absolute UTC does.

Added recording-only write/sync timings, reported once in `[SD] IO` at stop.
The next physical test should supply that summary, REC STOP and its CSV to
compare SD operation intervals with sampling gaps. Both firmware builds pass.
