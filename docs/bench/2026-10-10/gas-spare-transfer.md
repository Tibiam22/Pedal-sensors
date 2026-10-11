# One gas prototype: replacement Feather and October 11 test

October 10 user decision: stop spending pre-race time repairing the original
Feather and use the working same-model spare for GAS_1. Complete one usable
prototype. Original-board repair, brake assembly and version-2 PCB design are
deferred. No replacement-board recording or assembly pass is claimed yet.

Latest scope decision: user chose to restore RTC for cross-source timing.
Prepare gas with RTC on separate Wire1 GPIO1/SDA and GPIO3/SCL at 100 kHz,
preserving the working IMU Wire GPIO8/9 connection. The physical I2C2 Qwiic
socket stays unused. White RTC SDA goes to pad 1, green SCL to pad 3,
black VCC to main 3V3, red GND to GND. The isolated-bus update built and
uploaded successfully to verified spare COM5 (44:1B:F6:DC:AD:F0), with
flash hashes verified. User reported wiring complete; RTC communication,
UTC-setting/readback and next-second anchoring passed. After the user reconnected
the IMU to I2C1, the latest capture confirms IMU STREAMING and UTC VALID after
restart without another clock-setting command. After the October 11 card and
reader check, SD reports READY alongside IMU STREAMING and UTC VALID; the
device waits for neutral calibration. Button operation, readable recordings
and a controlled coin-cell retention test remain pending.

Subsequent user report: RTC connected. The read-only NTP stripchart on
time.windows.com sampled host offset +0.0787575, +0.0780887 and +0.0793060 s
at local October 10 23:44:07–11. This measures host-reference offset for those
three exchanges, not an end-to-end RaceBox synchronization error.
`gas-rtc-separate-bus-utc-set.txt` captured the verified spare COM5 after wiring.
The UTC command epoch 1791697495 passed calendar/register readback; the RTC
advanced to the next second and anchored UTC VALID at
2026-10-11T05:44:56Z. No subsequent clock invalidation appeared in the remaining
capture. RTC communication/time-setting now passes on GPIO1/3. However,
IMU ERROR and SD ERROR (startup mount) persisted throughout this boot, so
combined operation, calibration and recording are not passed. Next perform
one full MCU/peripheral power removal, preserving the installed CR2032, with
the card seated and IMU Qwiic connector checked. Then capture startup and
RTC retention without resetting the clock first.

Read-only Windows clock status reports leap indicator 0, stratum 5,
source time.windows.com and last successful sync October 10 at 21:49:06
local time. Root delay 0.0367625 s and root dispersion 2.3199093 s were
reported; this is not a measured pedal-to-RaceBox offset or a guarantee of
subsecond host-clock accuracy. Check reference-clock offset before claiming
cross-source timing precision. The first sandboxed w32tm query was denied;
the approved read-only query succeeded without changing the host clock.

The spare previously powered and enumerated on USB alone as COM6, with factory
CircuitPython. Confirm the current port before uploading; COM6 is historical.
Original serial identity was 44:1B:F6:DC:AC:74; spare was 44B16FCDDA0F.
Use the existing full `gas` build (GAS_1, DS3231 UTC, GPIO43 green LED, 4 MHz
SD transfers). The user subsequently requested separate calibration and record
buttons. The prepared gas update uses calibration GPIO14-to-GND (two-second
hold) and record GPIO12-to-GND (press/release starts or stops). Its build and
upload passed on the verified spare COM5; hardware behavior is still pending.

## Restore and check

- [x] Connect only the bare spare to the known-working USB cable, with no LiPo.
  Confirm USB operation and main 3V3 approximately 3.3 V if power is in doubt.
  Identify the replacement port and upload the full gas firmware. Missing
  IMU/SD/RTC errors are expected until those peripherals are restored.
- [ ] Disconnect USB and LiPo before soldering. Restore devices using
  [the current wiring map](../../wiring-gas.md), tracing by terminal labels.
  Use insulated 3V3 and GND distribution joints rather than a large crowded
  solder mass on the Feather. Calibration uses GPIO14-to-GND; the new record
  button uses GPIO12-to-GND after the two-button firmware update. Restore I2C1
  Qwiic, INT17/RST18, SD36/35/37/33, RTC SDA1/SCL3 and LED IN43.
- [ ] USB startup: capture SD startup write/reopen probe, IMU streaming and
  UTC valid. Restore/check the RTC cell; set UTC from the host if necessary.
  Keep the verified removed RTC charging diode removed for CR2032 use.
- [ ] Calibrate while still; verify calibration pulse to solid ready.
  Record approximately one minute with repeatable movements, verify three-flash
  recording feedback, stop to solid ready, then retrieve and inspect the CSV.
- [ ] Repeat after complete MCU power removal. Recalibrate, record and stop;
  verify a new readable file, preservation of the first, and valid continuous
  UTC. Save both CSVs and replacement-specific serial evidence in this folder.
- [ ] Use only the individually polarity-verified LiPo connector: positive
  to BAT, negative to GND. Confirm battery-only startup and recording.
- [ ] Secure boards, insulate the battery, retain connectors and add strain
  relief. Resolve the lid-standoff/battery interference without compressing
  the pouch. Keep green feedback visible and button, SD and USB accessible.
- [ ] Record 30 minutes on battery with lid in its actual fitted position,
  making movement markers at start/middle/end while other race preparation
  proceeds. Stop normally; inspect duration, timestamps, finite motion data,
  gaps and marker response. A pass applies to this duration only.
- [ ] Check straps, full ankle/pedal travel, repeatable angle response and
  retention with the intended placement. Recalibrate after mounting. Label
  board/card GAS_1 and pack a known-working cable and card reader.

Use `tools/inspect_recording.py` for readable-file validation. Prior runs were
approximately 35 Hz with uneven gaps, and the angle axis/sign remains provisional
for kart placement. A standalone prototype test does not establish true pedal
percentage or precise RaceBox alignment. Save a common timing/movement reference
if correlating with RaceBox data, and report alignment uncertainty.

Restore the two requested momentary buttons and validate them separately.
A new power-switch installation
is optional if it delays the above checks; stop the file before disconnecting
main power. Timebox any new SD/IMU issue by checking its wiring and capturing
the actual error, rather than restarting the original board's repair.

## Replacement upload progress

User connected the bare spare. Enumeration identified COM6, VID:PID
303A:80D7, serial 44B16FCDDA0F, matching the saved spare identity.
`py -m platformio run -e gas` passed. Initial upload with
`py -m platformio run -e gas -t upload --upload-port COM6` reached esptool
connection but failed with pySerial write timeout before chip identification
or any reported flash write. Firmware installation is not confirmed. Next
request manual ROM download entry: hold BOOT, press/release RST, release BOOT,
keeping USB connected; enumerate again and retry on the verified device port.
The first enumeration succeeded, but PlatformIO's exit telemetry had a cache
permission error; the upload itself was run with escalated permissions.

After the user's manual BOOT/RST sequence, the spare enumerated COM5,
VID:PID 303A:1001, serial/MAC 44:1B:F6:DC:AD:F0. Esptool identified ESP32-S3
revision v0.2 and USB-Serial/JTAG. Gas upload to COM5 succeeded with verified
hashes for bootloader, partition table, boot app and main firmware. This
installs the full GAS_1 build, replacing the spare's factory firmware.
The subsequent 15-second COM5 capture with TIME? completed but received no
bytes (`gas-spare-bare-runtime.txt` is empty). Application startup/runtime is
therefore not yet verified; request one normal RST press with BOOT released
before another capture. Do not count upload success as peripheral or recording
validation. No external wiring has been reported restored yet.

After the user's normal RST press, the 15-second COM5 capture
`gas-spare-bare-after-reset.txt` received recurring application heartbeat and
state diagnostics. Uptime advanced from approximately 135677 to 149677 ms;
TIME? responded UTC INVALID. IMU ERROR, SD ERROR at mount, and calibration
INVALID are expected with the external devices detached. This confirms the
uploaded application runs and USB serial works on USB alone after reset.
It does not validate connected peripherals, rail voltages, battery operation
or recording on the replacement. Next restore wiring with all power absent,
starting with I2C1 Qwiic to IMU, INT-to-17 and RST-to-18.

User reported IMU connections restored. The 15-second COM5 capture
`gas-spare-imu-runtime.txt` shows IMU STREAMING throughout, advancing accel,
gyro and quaternion report counts (763/542/415 to 1688/1193/908 in the captured
telemetry), and finite stationary data. No IMU error/reset is shown in this
capture. This passes a short IMU communications check on the spare, not movement
or endurance validation. Overall state remains ERROR because SD is still absent
(mount failure); TIME? returns UTC INVALID while RTC is absent, and calibration
is INVALID as expected before the button is restored/used. Next restore the
3.3 V SD reader: supply to main 3V3, GND, CLK36, MOSI35, MISO37 and CS33, with
all power absent; insert the card before reconnecting USB.

User reported SD reader/card connected. The 15-second COM5 capture
`gas-spare-sd-runtime.txt` reports SD READY throughout and IMU STREAMING with
advancing reports. In this uploaded logger, READY follows the successful
exclusive create/write/sync/close/reopen/exact-readback probe and cleanup;
the startup banner itself was not captured. This passes the SD startup check
for this boot, not recording/file retrieval or endurance. Overall ERROR remains
with TIME? returning UTC INVALID while RTC is still disconnected; calibration
is still INVALID. Next restore RTC terminal mapping: black VCC to main 3V3,
red GND to GND, white SDA to GPIO8/SDA, green SCL to GPIO9/SCL, with all power
absent including the backup cell during soldering. Reinstall the CR2032 after
wiring, keeping the removed charging diode absent, then set/check UTC.

After user reported RTC connected, the 20-second COM5 capture
`gas-spare-rtc-utc-set.txt` received repeated Wire requestFrom errors 263,
roughly two seconds apart, without normal heartbeat/state or a UTC-setting
confirmation. The host sent UTC/TIME? commands; receipt/application and RTC
time are not verified. This introduces an I2C communications blocker after
adding the RTC to the previously working shared bus. Do not mark RTC/UTC or
continued IMU/SD operation passed. The module itself is not proven faulty;
inspect the new SDA/SCL and supply/ground connections with power absent
before further startup tests.

User confirmed RTC SDA/SCL also join the corresponding IMU SDA/SCL on the
GPIO8/9 bus with common 3V3/GND. This is valid parallel I2C topology in principle;
physical endpoint/joint correctness remains unverified. User measured RTC
VCC-to-GND 3.3 V, then SDA-to-GND 2.3 V and SCL-to-GND 2.7 V on DC voltage.
A handheld meter can average active traffic; these measurements do not prove
a short, valid logic waveforms or successful communication. The subsequent
15-second `gas-spare-rtc-recheck.txt` still contains repeated I2C read timeout
263 errors, now at uptime around 377–391 seconds, without normal runtime or
TIME? acknowledgement. No UTC or combined-system pass is established. Next
try one clean USB-only power cycle/normal RST; if that still fails, isolate
the added RTC bus branch with power absent instead of extending troubleshooting.

User completed the clean USB restart/normal RST. The next 15-second capture,
`gas-spare-rtc-after-restart.txt`, still shows repeated I2C read timeout 263
at uptime roughly 44–58 seconds, with no normal heartbeat or TIME? reply.
The restart did not clear the blocker. Next isolate the RTC's SDA/SCL branch
with USB/LiPo/coin-cell power absent, keeping IMU Qwiic and GPIO17/18 intact,
then retest the IMU/SD. The current full gas firmware requires valid RTC UTC
for recording. A separate prototype configuration without RTC is an option
only after the user chooses that scope; it must retain explicit invalid UTC
and boot-relative time and must not be called UTC-synchronized. User preference
has been requested; no RTC-disabled firmware has been built or uploaded yet.

User reported RTC signal isolation. The 15-second COM5 capture
`gas-spare-rtc-isolated.txt` still shows repeated Wire read timeout 263 from
uptime around 14–26 seconds and no normal heartbeat/IMU/SD status. RTC module
signal disconnection did not restore the previous working state. Simply
disabling UTC software would not address this observed IMU/bus startup blocker.
Added bus wires and their IMU/Feather attachment joints remain candidates;
do not label the RTC module alone faulty. Next remove the newly added RTC
SDA/SCL branches at their IMU/shared-bus attachment points as well, with all
power absent, returning IMU data wiring to the original Qwiic-only path plus
INT17/RST18 and inspecting the new solder joints for bridges.

User reported IMU wiring restored after removing the added RTC bus branches.
The 15-second COM5 capture `gas-spare-imu-restored.txt` confirms IMU STREAMING
with advancing sensor counts, SD READY throughout, and a TIME? reply of UTC
INVALID. No Wire timeout or reboot was observed during this capture. This
restores the previous IMU/SD operating state and associates the failure with
the added RTC wiring/connection changes; it does not establish a failed RTC
module. Calibration remains INVALID, and the current full gas firmware still
requires valid UTC before recording. Keep the RTC signal branch isolated
pending the user's UTC-versus-elapsed-time prototype choice. External LED and
GPIO14-to-GND button restoration, recording/readback, battery endurance and
final mechanical checks remain unverified on the spare.

User reported both buttons, power switch and external LED wired. The updated
gas build (PEDAL_RECORD_BUTTON_PIN=12) uploaded successfully on COM5 to spare
MAC 44:1B:F6:DC:AD:F0, with all flash hashes verified. Both gas and the legacy
um_feathers3 build compiled successfully; the latter retains the combined
GPIO14 control. In `gas-two-button-startup.txt`, the application runs and the
SD startup mount plus exclusive write/sync/close/reopen/exact-readback probe
pass. This startup reports BNO086 initialization failed and DS3231 absent;
TIME? returns UTC INVALID. No record/calibration button event was captured,
and LED visibility or switch shutdown has not been confirmed. The IMU failure
is new relative to the successful pre-upload restored-wiring capture; its cause
is not established. Next use the installed power switch for one complete
OFF/ON cycle, checking the external LED extinguishes, then capture startup
again before claiming a complete peripheral pass. Recording remains blocked.

After the user reported the power-switch OFF/ON cycle, COM5 still identifies
the spare and `gas-two-button-power-cycle.txt` confirms IMU STREAMING with
advancing reports and finite motion values, SD READY throughout, and uptime
about 27–41 seconds. The IMU startup failure cleared on this power cycle.
TIME? still returns UTC INVALID, so the current RTC-enabled gas build remains
in ERROR and cannot calibrate/record normally. No button event was observed.
Switch operation was user-reported; LED extinction and OFF-state rail voltages
have not been separately reported/measured. The next scope decision is valid
RTC/UTC restoration versus an explicitly elapsed-time-only prototype build;
that fallback has not yet been authorized, built or uploaded.

User reported IMU connected after identifying the omitted Qwiic plug. Verified
COM5 identity remains spare MAC 44:1B:F6:DC:AD:F0. The 15-second capture
`gas-imu-reconnected-rtc-retention.txt` confirms IMU STREAMING throughout, finite
motion values and advancing report counts, at MCU uptime about 25–40 seconds.
TIME? returns UTC VALID at 2026-10-11T05:49:35Z without SET_UTC in this capture.
UTC stayed valid across the observed MCU restart; the duration and extent of
power removal were not independently confirmed, so this is not a controlled
CR2032 backup-retention pass. SD ERROR with startup_failure_step mount persists,
and overall state remains ERROR with calibration INVALID. Next check that the
card is in the unit reader and fully seated, and the reader connector is seated,
with USB and main LiPo disconnected. Leave the RTC cell installed for this
check, then reconnect USB with the power switch ON and capture the next boot.

## Original-board evidence retained for later repair

Bare original USB-only: user reported 5V about 0.1 V, main 3V3 0 V.
Original previously ran from the corrected battery, including USB data.
MO/SCK and separate main-rail 200-ohm checks settle at "1". Corrected USB-A
outer-contact resistance settles at "1" on both boards; earlier near-zero
measurements involved apparent shell contact and do not establish an input
short. Failed component remains unknown. No diode bypass or factory-component
removal was performed. See [USB investigation](gas-usb-firmware-review.md).
