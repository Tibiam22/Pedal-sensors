# UKC Round 10 — October 11, 2026

## Current remaining work — one gas prototype

S000019 readback passes all 652 stopped rows, continuous 2026 UTC and corrected
FAT directory calendar 2026-10-11 08:19:52. All 19 recordings are backed up
with matching SHA-256 hashes. USB operation on the spare, IMU/SD/RTC, both
button roles, green LED sequence and a short battery-only recording have passed.
The future-file 1979 date bug is fixed and verified. An hour-long rollover test
has not been performed; the reported hourly reset remains unconfirmed.

- [x] User confirms assembly complete: secure and insulate boards/battery, add strain relief, and resolve the
  lid LED-standoff interference without compressing the pouch battery. Verify
  lid, USB/SD access, buttons, switch, wings and fasteners.
- [x] User confirms mounted fit complete: mount securely and test full pedal/ankle travel with no snagging,
  interference or enclosure movement. Calibrate again in the mounted neutral
  position; verify repeatable angle changes and visible status.
- [ ] Run at least 30 minutes on battery in the final enclosure, make marked
  movements, stop normally, then retrieve and validate duration/UTC/gaps.
  Also verify another short run after power cycling. This checks the final
  assembly and sustained operation; it does not establish all-day endurance.
  User defers this test until the next track visit, seated in the kart before
  the race. Record the actual test duration rather than treating a shorter
  rehearsal as a 30-minute endurance pass.
- [ ] Charge and pack the unit/card/cable; stop before switching OFF. For
  comparison with RaceBox or other logs, record a shared timing reference
  and check exported UTC alignment. Pedal percentage remains uncalibrated.
  User plans to bring chargers to maintain battery charge.

Original Feather USB repair, brake assembly and version-2 PCB are deferred.
Laptop setup and continuation instructions are in [track-handoff.md](track-handoff.md).
Earlier entries below are the chronological investigation, superseded by this
current checkpoint and the retrieved-file results.

## October 11: replacement gas recording readback passes

The spare's gas firmware uses GPIO12 calibration and GPIO14 record, green LED
IN on TX/GPIO43, and RTC on separate SDA1/SCL3. Fresh calibration and one-minute
start/stop are confirmed in serial. S000017.CSV reopens with all 2151 stopped
rows and continuous valid UTC over 61.764 seconds. Mean rate is 34.81 Hz,
maximum gap 83.784 ms; this is an uneven prototype angle log, not 200 Hz.
All 17 card CSVs are backed up with SHA-256 checks. The interrupted S000016
is readable but incomplete: 1670 saved rows versus at least 1691 observed.
See [retrieved-file results](bench/2026-10-11/gas/recording-validation.md).

A prior restart caused SD mount failure and invalid UTC. SD recovered and
explicit RTC setting/readback restored UTC before S000017. The restart cause
and RTC backup retention remain unresolved. Still required: startup/UTC check
after returning the card and power cycle, battery-only recording on the spare,
visual LED sequence confirmation, and secure enclosure/battery/strap clearance.
This update supersedes older pending readback claims below; it is not a full
race-readiness or battery-endurance pass.

Card-return startup check now passes: IMU STREAMING, SD READY and UTC VALID
at 07:37:45Z without another time-setting command. A fresh boot is observed.
Next gate is battery-only calibration/record/stop and readable second recording
on the spare. Main-power removal duration was not independently measured.

User now confirms a one-minute recording/stop on battery with USB unplugged,
and solid after calibration, three flashes during recording and solid after
stop. Live status after USB reconnection is READY / calibration VALID, IMU
STREAMING, SD READY and UTC VALID at 08:06:26Z without setting time. Battery
operation and visual feedback pass for that user-observed short test; its CSV
readback is next. Race-length endurance, enclosure clearance and strap fit
remain pending, and the earlier restart cause is unresolved.

Battery recording readback now passes: S000018 has 2371 readable rows over
67.383 seconds, continuous UTC in 2026, mean 35.17 Hz and maximum gap 80.003 ms.
All 18 originals are backed up and hash-verified. Future FAT directory-date
correction is built and uploaded to use the validated RTC via the ESP32 system
clock. Live RTC and SD clocks agree at 2026-10-11T08:18:11Z; S000019 metadata
readback passes with a 2026 directory date. Existing file
directory dates show 1979 despite correct CSV UTC rows.

## October 10: one gas prototype on replacement Feather

User chose to defer repair of the original board's USB-power fault and use
the working spare for a single gas pedal prototype. Brake assembly and version-2
PCB work are outside the remaining pre-race work. Existing gas files validate
the previous electronics/firmware combination; they do not validate the spare
after rewiring. Follow the [replacement and test plan](bench/2026-10-10/gas-spare-transfer.md)
and [wiring map](wiring-gas.md). USB-only operation, full sensor/SD/UTC startup,
two readable runs across a power cycle, enclosed battery recording, and physical
fit remain pending on the replacement. Treat the result as a standalone prototype
angle log until mounted behavior and any RaceBox alignment are actually checked.
Older readiness entries below are historical and are superseded by this scope
and the October 8–10 bench records.

## Gas unit update — October 8

RTC/UTC and green LED are now implemented in the `gas` build. User confirmed
LED calibration pulse -> ready solid -> recording blink -> stopped solid.
DS3231 time setting/readback and advancing seconds passed on USB; IMU and SD
operated with it on the shared bus. Backup holder is empty, so backup retention
is unverified. Detailed current evidence supersedes older pending-firmware
statements below: [completion checkpoint](finish-pedals-2026-10-07.md).

Retrieved S000008.CSV passes with all 1089 reported rows, GAS_1 identity,
calibration VALID and continuous valid UTC rows. Span 30.939929 s, mean
35.16 Hz, median gap 20.029 ms, maximum gap 67.720 ms, no intervals >100 ms.
Sampling remains uneven. All eight CSVs were backed up and hash-verified in
`docs/bench/2026-10-08/gas/`. No endurance, full power-removal retention,
mechanical/movement or RaceBox-alignment pass is established by this run.

## Latest bench result — October 5

Next retrieved recording: `F:/S000005.CSV` passes structure inspection with
1084 complete rows over a 30.743 s timestamp span. Mean rate is 35.23 Hz,
median gap 20.039 ms and maximum gap 80.044 ms; angle spans -66.68 to +0.43
degrees. Compared with S000004, the maximum observed gap fell from 200.030
to 80.044 ms. This is an encouraging short-run improvement following the
requested faster-transfer test, but the build banner and `[SD] IO`/`[REC] STOP`
lines have not yet been supplied for this run. Firmware frequency, stop row
count and absence of serial errors therefore remain unconfirmed for S000005.
The file does not establish a guaranteed sample rate or endurance.

Tonight's remaining bench work: save this run's banner/timing/stop evidence;
repeat three full cold starts on the tested full-firmware build, with
calibration and a short record/stop each time; back up the recordings and
label the working wiring/build. Identify the actual RTC board/backup supply
and external LED type/pin/resistor before adding them during assembly.
Enclosed battery endurance, movement, time alignment and rehearsal gates
remain scheduled after assembly; do not treat this short USB run as those
passes.

Third retrieved recording: `F:/S000004.CSV` passes structure inspection with
839 complete rows, matching `[REC] STOP rows=839 elapsed_ms=27223`. Its
boot-relative timestamp span is 26.900948 s (32897023–59797971 us), mean
rate 31.15 Hz, median gap 20.078 ms and maximum gap 200.030 ms. Foot angle
ranges -63.74 to +0.26 degrees. The supplied serial capture shows successful
calibration, start and stop back to READY, with no recording error/reset.

The new stop diagnostic confirms SD blocking contributes to a recording gap:
the longest write starts at 41758659 us and takes 57369 us; the longest sync
starts at 41816038 us and takes 72765 us. Their combined 130.144 ms span
lies inside the CSV gap from 41758183 to 41937002 us (178.819 ms).
The session reports 56 writes, 29 syncs and 3202719 us total write/sync time,
including stop operations. This establishes a contribution from synchronous
SD access on the IMU polling thread, not the cause of every gap.

A separate `recording_sd_4mhz` environment now tests 4 MHz file transfers.
The installed Arduino SD driver initializes at 400 kHz independently of the
requested transfer frequency; see its
[versioned driver source](https://raw.githubusercontent.com/espressif/arduino-esp32/2.0.17/libraries/SD/src/sd_diskio.cpp).
`um_feathers3` and `sd_only` retain the known-working 400 kHz setting.
All three builds pass. Pins, IMU report requests, CSV schema, buffer size and
one-second sync interval are unchanged. Faster transfers remain physically
unverified and may not eliminate card busy time or other polling delays.

Next physical comparison: safely eject the card from the PC, insert it with
the sensor powered off, then upload from the project directory:

```powershell
py -m platformio run -e recording_sd_4mhz -t upload --upload-port COM3
py -m platformio device monitor --port COM3 --baud 115200
```

Check the boot banner says file-transfer frequency `4000000 Hz`, the startup
readback passes and SD becomes READY. Hold still, calibrate with the two-second
press, then record about 30 seconds with comparable movement and short-press
stop. Retrieve the new CSV and capture `[SD] IO`, `[REC] STOP` and any errors.
Compare gaps and write/sync durations. If startup or recording fails, return to
`py -m platformio run -e um_feathers3 -t upload --upload-port COM3` and capture
the failing step. Do not alter working wiring during this comparison.

### Earlier recording evidence

Second retrieved recording: `F:/S000003.CSV` is 72554 bytes and passes the
same CSV structure checks with 622 complete rows. Its boot-relative timestamp
span is 20.720973 s (59314042–80035015 us), mean rate 29.97 Hz, median gap
20.079 ms, maximum gap 201.075 ms. Foot angle ranges -52.83 to +0.04 degrees
and ends at +0.04 degrees. `S000002.CSV` remains present at its original size
and passes again with the same 459 rows and timing profile. Two different
successful recordings are therefore verified. The user confirms S000003 was
recorded after a full power-off/restart, so restart/new-file recovery is
verified on that cycle. Repeated cold starts and gap cause remain unverified.

Latest user clarification: the RTC module is already on hand. This supersedes
the preceding message saying it was unavailable. The linked AITRIP
DS3231/AT24C32's actual wiring and backup arrangement remain unverified and
the firmware still does not read it. Invalid calendar/file dates are expected
in this firmware configuration. The measured CSV gaps
and durations use the ESP32 monotonic clock, so RTC absence does not explain
them. Absolute UTC/RaceBox alignment remains a separate gate.

Timing diagnostics added for the next upload: one `[SD] IO` summary at stop
reports write/sync call counts, maximum durations, their start timestamps and
total time in those calls. It uses the same boot-relative microsecond clock as
the CSV, excludes startup/header setup, and includes the final stop write/sync.
There is no additional per-write serial output. Match maximum-operation
intervals against gaps within the CSV span before attributing them; a slow
final sync after the last sample cannot explain an earlier sample gap.
Both affected builds pass. Requested report intervals, 400 kHz SPI frequency,
CSV schema, buffering and one-second sync behavior are unchanged.

Retrieved-file inspection: `F:/S000001.CSV` is 0 bytes, consistent with the
earlier exclusive open succeeding before fdopen failed. It is not a successful
recording. `F:/S000002.CSV` is 53830 bytes with one header and 459 complete data
rows, matching the serial stop count. The documented CSV checker passes:
strictly increasing nonnegative timestamps, finite numeric fields, device
`BENCH_1`, matching session `S000002`, and calibration VALID throughout. The
file ends with a newline. All pedal estimates are blank as documented.

Actual timestamp span is 15.119203 s (25207685–40326888 boot-relative us).
Mean interval rate is 30.29 Hz; median gap 20.177 ms, maximum gap 200.020 ms.
Of 458 intervals, 138 exceed 40 ms and 12 exceed 100 ms. These thresholds
describe the measured gaps, not new acceptance requirements. Largest gap is
between CSV lines 279 and 280, at 34.065890–34.265910 s boot uptime. No gap
cause or sensor-report loss count is established by this arrival-time CSV.
Synchronous SD access at the diagnostic 400 kHz is a candidate to measure;
report scheduling and polling also need consideration. Consistent sampling
is still an open gate despite successful file structure and checked stop.

Foot angle spans -44.71 to +0.70 degrees; first/last values are +0.67/+0.54.
Quaternion norms span 0.999958–1.000043, consistent with normalized reports.
These checks establish usable recorded motion fields, not kart direction or
angle-to-pedal-position calibration. Explorer's 1979 file dates are invalid
for event timing; UTC and RaceBox alignment remain unimplemented.

Latest full-firmware run: upload succeeded, SD mounted and the corrected
exclusive open/write/sync/close/reopen probe passed. Neutral calibration
succeeded, a short press started `/S000002.CSV`, and recording counted 459
rows over 15294 ms. Short-press stop returned RECORDING to READY; SD stayed
READY and calibration stayed VALID. No write/sync/close error or recording
abort appears in the capture. This passes the first short recording's serial
gate, and the actual CSV contents pass the inspection above.

The startup reported `accel=ERROR gyro=ON rotation=ON`, followed by two
sensor-reset notices and successful reconfiguration to all reports ON before
calibration. No further reset/stale error appears during the recorded session.
Startup recovery worked on this boot; repeat cold starts and the endurance
test must check that recovery is repeatable and no resets occur in recording.
The row count divided by button-session duration is about 30 rows/s, not a
measurement of individual CSV intervals or confirmation of 50/200 Hz sampling.
Movement changed provisional foot angle to about -44.5 degrees and returned
to about +0.6 degrees; physical axis/sign still needs mounted pedal validation.

After rebuilding the SD wiring, the user reported five consecutive
`[SD-ONLY] PASS step=none` messages at uptimes 18345–22345 ms with the
unchanged 400 kHz diagnostic. This establishes successful startup mount,
test-file creation, write, close, reopen, exact readback and cleanup. The
heartbeat repeats that startup result; it does not continually exercise SD.

The rebuilt assembly uses these user-confirmed connections:

| Wire colour | Reader pad | Feather pad |
| --- | --- | --- |
| Black | 3V3 | 3V3 |
| Red | GND | GND |
| White | CS | GPIO33 |
| Green | MOSI | MO / GPIO35 |
| Blue | CLK | SCK / GPIO36 |
| Yellow | MISO | MI / GPIO37 |

Earlier inserted-card communication failures cleared after the physical SD
assembly was rebuilt. This supports a fault in the original wiring/joints or
reader path, but the exact defective component was not isolated. Use of the
spare reader has not been explicitly confirmed. Missing-card tests explain
the earliest failures only. Do not change pins or format the now-working card
to investigate those earlier failures.

The first full IMU/button recording, stop and CSV structure gate passed above.
Two unique successful files and one full power-off/restart recovery are verified.
Repeated cold starts and consistent sampling remain pending.
Use `um_feathers3` for those gates. UTC,
external status feedback, battery endurance and enclosed movement tests also
remain pending; this SD-only result does not establish race readiness.

### Full-firmware recording attempt and file-opening correction

The user's next serial capture shows SD READY and IMU STREAMING, successful
neutral calibration at about 30 s (`CALIBRATING -> READY`), and movement
returning near neutral. At about 39 s the short press fails with
`[SD] ERROR: could not create session file`, followed by `READY -> ERROR`.
Subsequent calibration rejection is a consequence of that SD fault. No
recording session started; this is a different failure from the original CMD0
mount problem. The negative movement peak (about -49.9 degrees) does not
establish pedal direction; axis/sign remains provisional.

Code inspection found a compatibility defect in the added checked stream
implementation: it called `open` and then `fdopen`. Disassembly of the actual
compiled `_fdopen_r` confirms a call to `_fcntl_r` with F_GETFL. The installed
ESP-IDF headers identify version 4.4.7; its FAT VFS registration does not
implement fcntl, and unsupported VFS operations return ENOSYS. Sources:
[Newlib fdopen](https://raw.githubusercontent.com/espressif/newlib-esp32/master/newlib/libc/stdio/fdopen.c),
[ESP-IDF 4.4.7 FAT VFS](https://github.com/espressif/esp-idf/blob/v4.4.7/components/fatfs/vfs/vfs_fat.c),
[ESP-IDF 4.4.7 VFS dispatch](https://github.com/espressif/esp-idf/blob/v4.4.7/components/vfs/vfs.c).
The old diagnostic combined open and fdopen failure and omitted errno, so it
did not independently establish which call failed on that particular run.

The correction uses exclusive `open`, checked descriptor `write`, `fsync` and
`close`, retaining the 2048-byte buffer and one-second sync schedule. It does
not retry partially written buffers. Startup now exercises the same exclusive
creation/write/sync/close helpers before reopening for exact readback. Errors
report stage, errno and path or byte count. Full and SD-only builds pass;
the later run above verifies physical start/stop. CSV retrieval and inspection
must still verify the recorded data.

## Evidence and current limits

The following is the chronological investigation record. Earlier pending
SD-retest statements are superseded by the successful result above.

Repository review October 5: Unexpected Maker FeatherS3[D], PlatformIO
`um_feathers3` target (older board variant, so explicit GPIOs), SparkFun BNO08x
Cortex library 1.0.6, Arduino ESP32 core 2.0.17 / SD and SPI 2.0.0.
Current build used espressif32 7.1.3. Keep the working toolchain through race
week; the platform is unpinned, so avoid unreviewed package updates.

| Device | Implemented connection |
| --- | --- |
| BNO086 | I2C SDA8/SCL9, address 0x4B; INT17/RST18 |
| microSD, 3.3 V-only reader | SCK36/MOSI35/MISO37/CS33, 3V3 and GND |
| Normally open button | GPIO14 to GND, internal pull-up |
| RTC / external status LED / LiPo | No RTC or LED firmware; battery operation not validated |

IMU initialization precedes SD initialization; there is no other SPI client
in the firmware. SPI pins are explicitly passed to SPI.begin, not taken from
old board aliases. CS is now set OUTPUT/HIGH before starting SPI. SD.begin
requests 400 kHz; no automatic formatting is enabled. No proven pin conflict
was found in the current code. Wiring must still match the actual boards.

September 20 evidence: repeated SD ERROR, Windows-readable empty 29.1 GiB
FAT32 card, user-reported six-wire continuity and approximately 3.3 V at reader.
Reseating did not help. Metal nuts touched reader pads. On October 5 the user
confirmed those screws have been removed and no tests have been performed
since September 20. Removal resolves that observed contact, but an SD retest
is still required. These checks do not prove SPI signals, card contact,
or voltage stability during access. Hardware contact/short, marginal wiring,
power transient, reader/card failure, or compatibility remain hypotheses.
No SD mount root cause is yet confirmed. The prior 400 kHz image had only build
evidence, not a recorded upload result.

New diagnostics gate READY on mount, card type, unique test file creation,
write, close, reopen, exact content readback, and test-file cleanup. Successful
probes are removed; failed probes may remain as evidence, never overwrite one.
The SD-only build uses the same logger and omits IMU initialization/polling.
Recurring SD-ONLY PASS means startup passed, not continuous card health.
After the first SD-only upload the user observed recurring FAIL, but no startup
messages. RESET stalled the PlatformIO monitor display until a keypress, like
the previously documented USB-monitor behavior. This is not evidence that the
MCU itself froze. SD-only now repeats the latched startup failure step and MCU
uptime every second; no automatic mount retry or GPIO changes are introduced.

The subsequent user SD-only startup capture confirms SD.begin fails at CMD0:
three `sdCommand(): no token received` warnings, `Card Failed! cmd: 0x00`,
`GO_IDLE_STATE failed`, then `f_mount failed: (3) The physical drive cannot work`.
Failure repeats after cleanup and the heartbeat reports `FAIL step=mount`, with
uptime increasing from 10652 to 16652 ms. File creation/readback was never
reached. Inspection of installed sd_diskio.cpp confirms the command response
remained 0xFF (expected idle response 0x01); initialization uses SPI mode 0 at
400 kHz and sends 160 initial clocks with CS high before CMD0 with CS low.
This is a confirmed card-communication failure, not evidence of a FAT32 error.
It also reproduces without IMU initialization. Actual signals at the socket,
power under access, card seating, pull-ups and reader condition remain unverified.
Next physical isolation: full USB power cycle, current supply measurement, then
one backed-up known-good card at a time with unchanged firmware and wiring.

Correction from subsequent user evidence: the microSD card was absent throughout
the earlier SD-only tests, including the CMD0 capture above. No response is
expected with an empty socket; those tests do not establish a reader, wiring,
card-format or inserted-card fault. The user then supplied recurring
`FAIL step=mount` from uptime 45760 through 60760 ms, but no startup warnings.
The failure is latched at boot; this build does not retry when a card is inserted.
A new initialization with the card confirmed seated before RESET/power-on is
required, and the new startup warnings must be captured before diagnosing further.

The next user capture, following instructions to seat the card before RESET,
again showed `no token received`, CMD0/GO_IDLE_STATE failure and mount failure,
then steadily increasing uptime from 10652 through 24652 ms. This establishes
an inserted-card communication failure for that reset test. RESET alone does
not remove reader/card power. Next gate is a true cold start with USB and LiPo
disconnected before seating the card, then USB only. If identical failure
persists, obtain present reader-pad supply voltage and test another known-good
card before resoldering or blaming the reader. No FAT formatting issue or
specific defective component has been established.

Subsequent user tests: full power cycle still failed. The reader-pad DC voltage
was reported as 3.2 V with card 1. A second card also reported recurring
`FAIL step=mount`, uptime 10757 through 24757 ms; its startup framework warnings
were not captured, so its precise failing command is unknown. Two mount failures
make a shared reader/wiring problem more plausible, but neither the second
card's independent health nor power-transient behavior is verified. The earlier
meter beep was not a numeric voltage result; only the later DC reading is used.
Next evidence: actual reader front/back, socket and Feather pad connections,
then power-off continuity by printed labels; avoid blind resoldering or format
changes. A spare reader, if available, provides another controlled substitution.

Recording now uses exclusive VFS file creation and checked write,
fsync and close. The installed Arduino File flush/close discarded return
values, so the previous code could miss a sync error. This is a confirmed
error-detection gap, not an explanation of the original mount failure.
These changes compile but still need physical VFS/FAT recording validation.

Photo review: actual Feather is marked FeatherS3[D]; reader has the documented
six-pad 3V3/CS/MOSI/CLK/MISO/GND row and black connector housings. The user later
confirmed both ends were soldered, so the housings are not detachable plugs. The reader
is hanging from the wiring in the pictured bench arrangement. Most pad/joint
close-ups are out of focus; no specific short, wrong pin or failed joint can be
confirmed visually. Next check is power-off end-to-end continuity from reader
PCB pads to corresponding Feather PCB pads, including the assembled connector,
with gentle wire/connector movement. A loose contact is a hypothesis, not a
finding. Obtain focused reader joint and Feather SPI-pad photos if needed.
Keep helping-hand metal clips clear of pads during any powered test.

The user subsequently reported a continuous continuity beep on each of the six
specified pad-to-pad paths. Clearer reader and Feather photographs show reader
CLK/blue at Feather SCK36, MOSI/gray at MO35, MISO/purple at MI37, and CS/white
at GPIO33, consistent with the firmware. This supports the intended wiring but
does not prove waveform integrity or absence of cross-shorts. No definite
solder bridge is established by these photos. Reader socket-side contacts remain
unseen. Next gate: with all power disconnected, detach the reader's six-wire
connector and remove its card; test adjacent header-pad pairs and 3V3-to-GND
for sustained near-zero resistance, isolated from Feather circuitry. Obtain
socket-side photo and determine whether another identical reader is available
for controlled substitution. Do not rework otherwise continuous joints blindly.

User reported no beeps on the six cross-pad tests with the soldered wiring
intact (reader could not be unplugged). This found no obvious low-resistance
short in those pairs, not a comprehensive proof of signal integrity. User has
a spare reader: prioritize substituting the same 3.3 V-only type while keeping
the Feather pin mapping, same card and sd_only firmware unchanged. Preserve the
old reader and document any wire/joint repair during the swap; a pass would
implicate the old reader or its connections, not uniquely establish a socket defect.

## Optional bus diagnostic if reader substitution does not resolve CMD0

`sd_bus_test` is a separate bench build. Pins and 400 kHz frequency share
sd_pins.h with the logger. It disables recording, SD mount and sensor access.
Remove the microSD card and disconnect LiPo before uploading; use USB only.
`py -m platformio run -e sd_bus_test -t upload --upload-port PORT`.
Do not insert a card while this image runs.

Default voltage mode cycles through four ten-second stages, repeating expected
CS/CLK/MOSI levels every second: all LOW, CS HIGH, CLK HIGH, MOSI HIGH.
Measure each corresponding reader pad against reader GND in DC voltage mode;
HIGH should track its 3V3 rail and LOW be near 0 V. This verifies output routing
and static levels at the reader, not clock waveform integrity.

Optional loopback: with USB off, card absent and the same reader wiring intact,
attach an insulated temporary jumper between reader MOSI and MISO only.
Reconnect USB and send `L` in the monitor. SPI transfers 192 bytes each second
at mode 0 / 400 kHz using 00/FF/55/AA/01/80 patterns; report cumulative tests,
errors and last mismatched bytes. A physical loopback PASS checks ESP32 SPI
data output/input and the MOSI/MISO wire paths through the reader pads. It does
not check card contacts, power under card load, or clock at the actual socket.
FAIL without the required jumper is expected and is not a hardware diagnosis.
Power off before attaching/removing the jumper. Remove it and restore sd_only
before reinserting the card. Restore um_feathers3 for recording.

Espressif documents 10 kOhm pull-ups on SD CMD and DATA lines even in SPI mode:
https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/peripherals/sd_pullup_requirements.html
The actual module's socket side and pull-ups have not been verified. Inspect
those if communication still fails; do not assume firmware weak pull-ups are
adequate or add resistors without identifying the affected card signals.

## First physical SD test — USB only

1. Disconnect USB and LiPo. Remove any conductive mounting hardware touching
   the reader's pads; inspect under and above the PCB. Support it on insulating
   standoffs, with wires secured and card access clear. Do not power it until
   this is resolved.
2. With power off, check continuity by printed pad names against the table,
   and adjacent-pad shorts. Check both ends of connectors, solder bridges,
   insulation and card seating. Never use continuity mode on a powered circuit.
3. Back up the card. Record brand, capacity and filesystem/partition details;
   current card was reported FAT32. Do not erase/reformat it as a first step.
4. Close serial monitors; list the current Feather port:
   `py -m platformio device list`. Substitute that port for PORT below.
   Build/upload SD-only: `py -m platformio run -e sd_only -t upload --upload-port PORT`.
   Monitor: `py -m platformio device monitor --port PORT --baud 115200`.
   Reset if needed; allow the diagnostic eight-second startup pause.
5. Save the full banner, framework warnings, all `[SD]` lines, and five seconds
   of recurring SD-ONLY results. Required success: mount PASS, probe_verify
   PASS, SD READY and SD-ONLY PASS. Capture failures before swapping anything.
6. With USB only, measure reader 3V3-to-GND at idle and during startup/access.
   Report both voltages; a DMM can miss brief dips. If available, scope that
   supply during init and report minimum voltage/transients. Probe carefully
   to avoid shorting adjacent pads. Do not feed this reader 5 V or raw LiPo.
7. Repeat three complete USB power cycles. If failing, change one variable at
   a time: backed-up known-good FAT32 card, then short secure wiring, then
   reader. Record the matrix of card/reader/wiring and failing step.

Interpretation: framework `sdCommand`/card-init failures precede file creation
and point toward SPI/contact/power/card communication. Mount/filesystem errors
after card detection suggest format/partition or filesystem trouble, but do
not alone rule out electrical faults. Probe_create/write/verify errors narrow
the failure to filesystem access or data transfer. SD-only success followed by
full-firmware failure suggests load/power/initialization interaction; it does
not prove an SPI bus conflict. With a logic analyzer, capture GPIO33 CS,
GPIO36 clock, GPIO35 MOSI and GPIO37 MISO through init; verify CS idle high,
transactions and card replies. No pulses, no response and malformed response
are distinct evidence. Do not change GPIOs without tracing actual wiring.

After SD-only passes, restore full firmware:
`py -m platformio run -e um_feathers3 -t upload --upload-port PORT`.
Never take the SD-only build to the race as recording firmware.

## Recording and time audit

Button debounce is 40 ms; a two-second hold captures neutral only with fresh
IMU reports and each gyro axis below 0.15 rad/s. This is neutral calibration,
not proof of complete BNO internal calibration. Neutral is lost at MCU restart
or detected IMU reset. Short release starts/stops only after readiness.
Long holds while recording cannot recalibrate. IMU reset, unavailable reports,
or reports older than the implemented one-second limit abort recording.
SD write/sync/close failures enter ERROR. An initially silent IMU can remain
INITIALIZING; that is never permission to record.

Three report types request 20 ms intervals. Rows follow new rotation reports,
with latest accel/gyro values; they are not simultaneous and may be up to the
freshness limit old. There is no sampling-rate guarantee, queue or drop counter.
Measure CSV rate and gaps under actual motion. Slow SPI or serial output can
delay polling. Do not claim 200 Hz or silently raise the rate this week.
See telemetry-schema.md for columns and units.

UTC is explicitly INVALID at boot: RTC is neither initialized nor read.
User identified the planned RTC on October 5 as AITRIP DS3231 + AT24C32, Amazon
ASIN B0F6T2RTQ6, supplied without a battery, and now confirms it is on hand.
Actual RTC wiring and backup-cell
arrangement are still unconfirmed. It can share the existing I2C bus if the
module is compatible with 3.3 V signaling; no new GPIO assignment is needed.
Check actual board labels/pull-ups and backup-cell circuitry before connecting.
Inspect the actual module before wiring it; continue bench recording
with UTC explicitly invalid in the meantime.
timestamp_us is MCU arrival time since boot, not sensor measurement time or
UTC. Need exact RTC model, wiring, backup supply, and a UTC-setting method before
implementing it. Verify against a known UTC reference, across restart and at
end of a rehearsal; never label local time as UTC.

For provisional offline alignment, retain original CSV, unit identity, RaceBox
raw export, session notes and a recorded common time reference. A video showing
both sensor action and the telemetry time display can provide an anchor only
if its timing can be related to exported RaceBox samples. Record distinct pedal
patterns at the beginning/end of a safe rehearsal and compare with exported
braking/acceleration changes. Those vehicle responses can lag pedal action:
this is estimated alignment, not verified UTC synchronization. Measure drift
and residual error; if no defensible common anchor exists, mark alignment
unavailable. Exact RaceBox format and shared-time evidence are still needed.

Files Snnnnnn.CSV are not overwritten. Restart chooses another unused name,
never resumes/repairs an interrupted file, and requires recalibration. Inspect
old files for truncation. Rows buffer in 2048 bytes; periodic sync is requested
each second, and stop syncs/closes. Roughly the last second plus loop delays may
be lost on abrupt power loss; this is not a guaranteed bound. Card caches,
FAT metadata corruption or power collapse can lose more, including file access.
The displayed row count includes buffered rows. Stop/close success plus PC
inspection is the evidence of a complete file. Do not hot-remove a card.

Current ID is BENCH_1 in both builds. Label cards/units and keep separate folders
to prevent matching session names from different units overwriting each other.
Assign distinct firmware IDs before dual-unit testing. Angle Y/-1 was validated
on a home sim only; kart fit/sign/neutral and position mapping remain pending.
Race Engineer can use raw IMU and provisional angle with these limitations;
UTC correlation, simultaneous samples, true pedal position and exact sampling
are not yet supported as verified measurements.

Serial is the only implemented status indicator. Need LED type, GPIO, active
level and resistor/wiring before adding ready/calibrating/recording/error
patterns. A battery unit without visible fault feedback fails the requested
readiness gate even if its last bench recording passed.

## Assembly and per-unit acceptance sheet

Record unit label, board/card/battery, firmware build, date, operator, filenames,
serial log, voltages and pass/fail for every item. Never transfer one unit's
pass to another unit.

- [ ] Isolate USB and LiPo before soldering/servicing. Verify actual battery
  connector polarity and board charging compatibility. Insulate battery from
  solder joints, metal hardware and PCB edges; no compression, puncture or
  contact with moving pedal hardware. Confirm capacity and retention.
- [ ] Inspect secure joints, no shorts, strain relief at all connectors, and
  nonconductive board mounting. No PCB hangs from wires. Qwiic and separate
  IMU INT/RST wires retained independently. SD contacts/mounting isolated.
- [ ] Close actual lid/covers: no pinched wires, switch obstruction, battery
  pressure, PCB flex or fasteners touching conductors. USB-C and microSD can
  be serviced without pulling wires; lid opens safely with battery isolated.
- [ ] Strap securely on top of foot with full ankle/pedal travel; no snagging,
  circulation pressure, or unintended pedal interference. Verify orientation
  cannot shift under realistic motion. Fit/clearance require physical inspection.
- [ ] Full-firmware cold startup three times: SD probe PASS, fresh IMU streaming,
  calibration initially invalid, no recording from pre-calibration tap.
- [ ] Still-neutral two-second hold gives one VALID, then READY. Visible status
  must match Serial. Deliberate motion during hold rejects calibration.
- [ ] Short press starts a unique file, status shows RECORDING; make repeatable
  press/release movements. Long hold cannot recalibrate mid-recording.
- [ ] Stop reports success and returns READY; retrieve card only with power off.
  Inspect CSV using `py tools/inspect_recording.py PATH_TO_ORIGINAL_CSV`.
  Require valid complete rows, increasing timestamps, changing/repeatable angle,
  rate/gaps reviewed and row/duration consistency with the actual session.
- [ ] Second session preserves first and has a different name. Restart requires
  calibration and preserves both. Retest lid-closed button access.
- [ ] Remove card before power-up: ERROR and visible error; start is blocked.
  For sensor-loss handling, use a safe controlled bench fault fixture; capture
  abort/error and no false RECORDING indication. Restore wiring with power off,
  restart/recalibrate. Avoid manual live unplugging or card removal.
- [ ] With a disposable backed-up test card, bench power-cut during recording:
  restart/calibrate, new file, old-file inspection and measured lost interval.
  Document corruption/loss; this cannot establish a universal power-loss bound.
- [ ] After battery compatibility/isolation checks, run **30 minutes on LiPo**,
  lid closed, with no USB power. Confirm visible recording state throughout;
  make timed movements at start/middle/end, then stop normally. Retrieve and
  inspect full duration/rate/gaps and all movement markers. Record supply/battery
  before/after; a 30-minute pass does not establish all-day runtime.
- [ ] Separate battery-powered movement test: realistic pedal cycles, strap
  movement and gentle enclosure/connector flex, with no resets, SD errors,
  frozen angle or unexplained gaps. No vigorous test that risks foot/pedal safety.
- [ ] Full rehearsal with both labeled units and RaceBox: start, synchronize,
  drive safely, stop, retrieve, inspect and align. Confirm evidence is usable
  by Race Engineer; document timing uncertainty and provisional angle.

## Deadline gates

Tuesday October 6: resolve SD-only test, then full recording on the first unit;
assemble second with verified wiring. Wednesday October 7: finish mechanical
assembly, establish time/status hardware, test each unit independently including
30-minute battery and movement tests. Thursday October 8: full RaceBox rehearsal
and file analysis. Friday October 9: repair failures and repeat affected gates.
Saturday October 10: short final cold-start/record/retrieve check, charge and
pack labeled cards/spares/known-good cable. Sunday October 11: race only units
with recorded passes; recalibrate after mounting and verify status before use.

GO requires reliable SD/readback, complete recordings, secure foot mounting,
verified battery operation, visible failure feedback and a defensible analysis
alignment method. Any unresolved intermittent reset/write loss, unsafe mounting,
missing status, or unusable timing evidence is NO-GO for the requested reliable
race recording workflow. A limited standalone angle experiment should be
explicitly labeled as such, not counted as passing this gate.
