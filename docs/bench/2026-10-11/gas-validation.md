# Gas spare validation — October 11, 2026

User reported SD checked after instructions to power down, check the card and
reader connector seating, and reconnect USB. COM5 enumerated as verified spare
44:1B:F6:DC:AD:F0 (VID303A/PID1001).

The 15-second `gas-sd-checked.txt` capture confirms SD READY throughout,
IMU STREAMING with finite values and advancing report counts, and TIME? UTC
VALID at 2026-10-11T06:09:45Z. No clock-setting command was sent. Uptime was
about 31–46 seconds. No reset or peripheral error appeared in this capture.
READY in the SD implementation follows the startup write/sync/close/reopen/
exact-readback probe; startup messages themselves preceded this capture.

Overall state is CALIBRATING with calibration INVALID, meaning neutral
calibration is required, not an observed SD or RTC startup error. Next hold
the GPIO14 calibration button for at least two seconds with the unit stationary,
then release and verify calibration VALID / READY and external solid green.
The GPIO12 record button, recording/readback, second run after power cycle,
battery endurance and final mechanical checks still require validation.

User reported a calibration attempt with green LED solid throughout. The active
`gas-calibration-button-check.txt` capture instead logs Record pressed and
Short press ignored; state=CALIBRATING. No GPIO14 calibration event or neutral
capture appears at this point. The pressed physical button therefore registered
as record (GPIO12); next use the other button. Firmware still reports calibration
INVALID. Solid light in this state is not verified calibration feedback and
requires a subsequent external LED signal/wiring check if it persists.

The first monitor ended with a Windows serial ClearCommError before the next
calibration event could be captured. COM5 then enumerated with the same spare
identity. The fresh 15-second `gas-calibration-recheck.txt` confirms calibration
VALID, device READY, IMU STREAMING, SD READY and a near-zero neutral angle.
It also captures GPIO12 record presses and successful start/stop of
`/S000015.CSV`: 244 rows, 7187 ms, followed by RECORDING -> READY. TIME? returns
UTC VALID at 2026-10-11T06:14:38Z. No clock-setting command was sent. Calibration
state and record-button start/stop now pass; the GPIO14 event itself fell outside
the uninterrupted capture. Saved CSV readback/validation and LED recording
pattern remain pending. Do not equate successful row writes with file inspection.

User confirmed the external green LED stayed solid during the captured recording.
Visual recording feedback therefore fails despite serial-confirmed recording.
The gas build defines PEDAL_STATUS_LED_PIN=43 and calls serviceStatusLed each
loop; RECORDING schedules three 100 ms high pulses per two-second period, READY
is steady high. No firmware change has been made for this symptom. Next trace
the module's printed IN terminal to Feather TX/GPIO43, VCC to main 3V3 and GND
to GND, with USB and LiPo disconnected. A wrong/missing signal connection or
bridge remains a candidate, not a proven cause. Do not infer success from the
solid READY light or mistake another module's power indicator for this LED.

User identified LED IN connected to Feather RX instead of TX. This establishes
a signal-pin mismatch with the gas firmware's GPIO43 output. Next move only IN
to TX/GPIO43 with USB/main LiPo disconnected; retain VCC on 3V3 and GND on GND.
Then power up, recalibrate and verify brief calibration-needed pulse, solid READY,
three-flash recording pattern and solid after stop. Rewiring and visual pass have
not yet been reported.

After the IN pin correction, user reported flashing. Verified COM5 capture
`gas-led-tx-rewired.txt` shows CALIBRATING / calibration INVALID, SD READY and
IMU STREAMING at uptime about 61–76 seconds. TIME? is UTC VALID at
2026-10-11T06:27:13Z; no clock-setting command was sent. This is the normal
post-restart neutral-calibration-needed state, whose programmed indication is
one brief pulse every two seconds. Calibration is intentionally lost at reboot.
Next hold GPIO14-to-GND stationary for three seconds and release, then verify
solid READY and the recording three-flash pattern. The user's word "flashes"
does not independently establish the cadence or complete feedback pass.

User subsequently reported faster flashing. `gas-led-faster-status.txt` on
verified spare COM5 reports overall ERROR, IMU ERROR and calibration INVALID
throughout at uptime about 206–220 seconds; SD stays READY and TIME? remains
UTC VALID at 2026-10-11T06:30:53Z. This matches the programmed 4 Hz error
indicator rather than the calibration-needed pulse. No new calibration pass
is established. Initialization/reset messages were not captured, so the cause
of this IMU failure is unknown. Next power off/disconnect USB and main LiPo,
check both ends of the IMU Qwiic cable (Feather I2C1), and check INT17/RST18
connections without disturbing RTC GPIO1/3. Leave the RTC cell installed, then
power on and capture status before attempting calibration again.

User reported reconnected. Serial enumeration now lists only COM1; the spare's
COM5 is absent. A read-only Windows present-device query likewise finds no
USB VID303A device. The first sandboxed PnP query was denied; the approved
read-only retry succeeded. No live IMU/SD/RTC status can be claimed from this
attempt. Next confirm computer USB connection and power-switch ON, then normal
RST (not BOOT) if still absent; do not treat lack of enumeration as proof that
the replacement board has failed.

User clarified the switch was OFF during the absent-port check. With switch ON,
COM5 returns with the verified spare identity. `gas-imu-reconnected-switch-on.txt`
confirms IMU STREAMING, advancing finite reports, SD READY and UTC VALID at
2026-10-11T06:35:08Z without setting UTC. Uptime about 41–56 seconds; device is
CALIBRATING / calibration INVALID after restart. The earlier IMU ERROR cleared
after the physical reconnection/power cycle; its underlying cause is not proven.
Next leave USB connected, calibrate GPIO14 stationary, record approximately
one minute of gentle unit movement using GPIO12, then stop and report LED pattern.

User reported test stopped but LED never became solid. Active capture
`gas-led-recording-validation.txt` instead shows calibration INVALID throughout,
SD READY and IMU STREAMING. Multiple GPIO12 presses are explicitly ignored in
CALIBRATING, so this attempted one-minute test created no recording in the
captured interval. Two GPIO14 calibration-press events are detected, but no
calibration attempt (VALID or REJECTED) is logged. From the input code, a
continuous debounced two-second press is required before attemptCalibration;
the missing attempt suggests the input did not remain pressed long enough,
not a proven LED failure. Next hold only the identified calibration button
continuously for five seconds while stationary and check READY before trying
record again. If it still fails, inspect contact continuity/actuation rather
than repeating recording attempts.

User reported continued blinking after the requested five-second hold. The
bounded monitor completed normally; its final captured event was another Record
pressed, with no calibration VALID/REJECTED. A fresh COM5 capture
`gas-calibration-still-blinking.txt` confirms CALIBRATING / INVALID, SD READY
and IMU STREAMING. Next distinguish the enclosure actuator from the underlying
button and measure GPIO14 relative to GND in DC volts: approximately 3.3 V
released, near 0 V continuously while pressed. This is a powered voltage test,
not an energized resistance/continuity test. No firmware change or new recording
pass is claimed. Button contact/actuation versus wrong physical button remain
unresolved.

User measured GPIO14-to-GND approximately 3.3 V released and near 0 V continuously
held. This supports functioning button electrical contact at the measured pad;
it does not yet establish firmware hold timing or successful neutral capture.
Fresh `gas-calibration-after-voltage-check.txt` still reports CALIBRATING / INVALID,
IMU STREAMING, SD READY and UTC VALID at 2026-10-11T06:46:23Z.

Added optional PEDAL_BUTTON_DIAGNOSTICS=1 to the gas build: raw GPIO14/12 levels,
debounced calibration state, held_ms and attempted flag at one-second heartbeat
while not recording, plus release duration and threshold-reached messages. The
two-second calibration threshold and readiness checks are unchanged. Gas build
passes (11.87 s), uploaded on COM5 to verified 44:1B:F6:DC:AD:F0 with flash
hashes verified. `gas-button-input-diagnostic.txt` proves the diagnostic executes,
with both inputs HIGH/released initially. This post-upload boot instead reports
IMU ERROR / overall ERROR while SD stays READY. Recurring IMU initialization
failure after restart remains unresolved; do not claim a calibration firmware
fix. Next switch OFF for three seconds then ON to power-cycle MCU/IMU, preserving
RTC cell, and verify startup before another hold test.

After user-reported restart, `gas-button-diagnostic-restarted.txt` confirms
IMU STREAMING, SD READY and UTC VALID at 2026-10-11T06:52:46Z. Both raw button
inputs are HIGH/released; calibration remains INVALID awaiting the next hold.
The previous diagnostic serial monitor ended with ClearCommError during the
physical power cycle, and a fresh connection was opened after enumerating the
verified spare again.

Serial-monitor audit found pySerial's active default DTR/RTS settings. Since the
ESP32-S3 USB Serial/JTAG controller can reset on those control-line transitions,
earlier monitor open/close operations are a possible contributor to unexpected
restarts and lost calibration; the causal link has not been established. Updated
`tools/capture_serial.py` to set DTR and RTS inactive before opening and added
`--quiet` to save full evidence without terminal echo. Driver glitches remain
possible, so verify actual uptime rather than assuming no reset.

Hardware verification with `gas-monitor-control-lines-first.txt` and
`gas-monitor-control-lines-second.txt`: MCU uptime advances 67383–81415 ms,
then 97450–111479 ms across separate captures; heartbeat advances 57–71 then
87–101. No intervening restart appears. IMU remains STREAMING, SD READY and
UTC VALID (06:54:08Z then 06:54:39Z). Both button inputs are released. Next
capture a continuous GPIO14 hold in a single connection before attempting record.

References for monitor control-line behavior:
- https://pyserial.readthedocs.io/en/latest/pyserial_api.html
- https://documentation.espressif.com/esp32-s3_technical_reference_manual_en.pdf

## Button-role mismatch confirmed; user-selected swap

`gas-button-hold-control-lines-fixed.txt` captures two sustained holds: GPIO12
is LOW while GPIO14 stays HIGH, over roughly six and eight seconds. Both are
recognized as Record pressed under the previous cal14/record12 configuration;
release is ignored because calibration is INVALID. IMU remains STREAMING and
SD READY, with no intervening reboot during the holds. This supersedes the earlier
short-contact hypothesis for these attempts: the held physical button reached
the recording input, not the calibration input.

Reviewed calibration debounce and hold timing: the timer starts only on a stable
press transition, the two-second threshold uses unsigned elapsed subtraction,
and the LED follows CALIBRATING while neutral is invalid. No timer/LED defect was
found explaining these holds. Reinstalling the same mapping or erasing flash
would not change which input triggers calibration.

User explicitly selected GPIO12 calibration and GPIO14 record. Added the gas
calibration-pin build flag (other environments default to GPIO14), changed the
gas record pin to GPIO14, and made boot/diagnostic labels follow the configured
pins. Wiring diagram and table now match. Build/upload and hardware validation
are pending; no calibration or LED pass is claimed for the new mapping yet.

Gas build passed in 11.80 seconds. Upload to COM5 verified spare MAC
44:1B:F6:DC:AD:F0 and all written flash hashes, completing in 8.92 seconds.
`gas-button-roles-swapped-startup.txt` confirms running cal12/record14 labels,
both inputs released, IMU STREAMING, SD READY and UTC VALID at
2026-10-11T07:07:06Z. Neutral remains INVALID awaiting the physical hold.
No full flash erase was needed. Next hold the same physical button (GPIO12)
stationary for three seconds, release and confirm solid READY; use the other
button (GPIO14) to record/stop after that passes.

User reported the test successful. The active capture
`gas-swapped-buttons-validation.txt` confirms Calibration pressed, the threshold
reached at held_ms=2000, CAL VALID and CALIBRATING -> READY. Release duration
is 2680 ms with attempted=yes. Subsequent status remains READY / calibration
VALID, with IMU STREAMING and SD READY. The button-role correction is validated
for calibration; no record start/stop has appeared yet in this capture. Next
press/release the other button (GPIO14), move the unit gently for one minute,
then press/release it again to stop; verify three-flash recording feedback and
return to solid READY before retrieving the saved CSV.

## Recording interrupted; new boot has SD and UTC errors

User reported it worked but something now seems wrong. The validation capture
shows READY -> RECORDING and START /S000016.CSV, with rows advancing to 1691
at uptime 380084 ms. Calibration remained VALID and IMU STREAMING throughout
the captured recording. No STOP appears before the serial capture exits with
ClearCommError. COM5 then re-enumerates with the same verified spare MAC.

Fresh `gas-after-recording-interruption.txt` starts at uptime 71371 ms (later
than the first capture in wall time but much lower uptime), proving an intervening
MCU restart. It reports overall ERROR, IMU STREAMING, calibration INVALID,
SD ERROR / startup_failure_step: mount, and TIME? returns UTC INVALID. The
reason for the restart, whether the user powered off, and the specific RTC
failure reason are not captured. Do not assume firmware reset, filesystem
corruption, battery failure or a wiring fault is proven. The recorded file
has not yet been read back and no clean close is confirmed.

Current follow-up: ask what LED/button/power behavior changed, power off before
reseating the SD and inspecting reader/RTC power connections, then capture a
fresh boot. Preserve the card and files; do not format. GPIO12 calibration
and GPIO14 record mapping remain confirmed by live diagnostics.

User requested a recovery check. `gas-recovery-check.txt` on verified COM5
confirms SD READY and IMU STREAMING, but overall ERROR with UTC INVALID.
`gas-rtc-recovery-set.txt` then sends UTC epoch 1791703183 from the host,
reports SET PASS (RTC write/readback succeeded), detects the next second edge
at 2026-10-11T07:19:44Z, and transitions ERROR -> CALIBRATING. SD remains READY
and IMU STREAMING. This restores the time prerequisite without reflashing.
The precise reason UTC became invalid at the prior boot was not captured;
backup retention after power removal is still unverified on the spare. Neutral
must be captured again. S000016.CSV readback/clean-close status remains pending.

User reported recorded. `gas-after-rtc-recovery-validation.txt` confirms fresh
calibration VALID, READY -> RECORDING, START /S000017.CSV, then STOP with
2151 rows and elapsed_ms=61871 (61.871 seconds), returning RECORDING -> READY.
No recorded abort/error is present in this interval; subsequent IMU is STREAMING,
SD READY and calibration remains VALID. UTC queried valid earlier in this same
boot. Saved CSV content/UTC rows have not yet been inspected. Asked user to
confirm solid -> three-flash -> solid visual feedback. Next power off after
this confirmed stop, move the SD to the computer reader and back up/inspect
S000017.CSV plus the interrupted S000016.CSV without formatting the card.

Card connected to the computer at F:\. Backed up all 17 session CSVs into
`gas/`, preserving originals and verifying matching source/destination SHA-256
hashes in `gas/backup-manifest.json`. S000017.CSV readback passes with all
2151 stopped rows, finite values, calibration VALID, GAS_1 and continuous valid
UTC from 07:23:51.184415Z to 07:24:52.948595Z. Sample span 61.764180 seconds,
mean 34.81 Hz, max gap 83.784 ms, foot angle -79.77..3.67 degrees.

S000016.CSV is recovered as 1670 structurally valid UTC rows over 48.940640
seconds, 34.10 Hz mean and 121.795 ms maximum gap. It is 21 rows short of
the last observed live count (1691), with no confirmed clean close; label it
incomplete. S000015.CSV also passes with 244 rows matching its prior STOP.
See `gas/recording-validation.md`. Latest one-minute recording readback gate
passes. RTC backup retention, battery-only test/endurance and final mechanical
fit remain outstanding. Next safely eject the card, return it to the powered-off
unit, then connect USB/switch ON and query RTC before any further time setting.

After user reported ready, `gas-card-return-rtc-retention.txt` confirms verified
spare COM5, IMU STREAMING, SD READY and UTC VALID at 2026-10-11T07:37:45Z.
Only TIME? was sent; no UTC setting/reset command. MCU uptime about 84–99
seconds establishes a fresh boot relative to the preceding recording. UTC thus
remains valid after the reported card-removal/return cycle. The extent of main
power disconnection and backup-cell-only interval is user-mediated, so do not
claim a separately measured long backup-retention test or resolved restart cause.
Calibration is INVALID after boot, as designed. Next perform a one-minute
battery-only start/calibrate/record/stop on the spare, then reconnect USB while
leaving the battery attached to inspect state and retrieve the new recording.

User confirms completing a one-minute recording with USB unplugged, stopping
it and reconnecting USB with the battery still attached. User also confirms
solid after calibration, repeating three quick recording flashes and solid
after stop. This passes the user-observed battery-only operation and visual
feedback checks on the spare; it does not establish race-length endurance.

`gas-after-battery-test.txt` on verified spare COM5 confirms READY, calibration
VALID, IMU STREAMING, SD READY and UTC VALID at 2026-10-11T08:06:26Z without
setting time. Uptime advances about 483–497 seconds during this capture.
No start/stop message or session filename is available in this post-test
capture; the battery run's saved row count and contents require card readback.
Next switch OFF/disconnect USB and main battery, move the SD to the computer,
back up only new files without overwriting existing backups, and validate the
new battery recording and UTC. Final mechanical fit and endurance remain open.

## Battery readback and future SD file-date correction

Card connected at F:\. New S000018.CSV (332080 bytes) copied without touching
prior backups or the card contents. SHA-256 matches source:
13F181ECC48F8186BBD787C57BAF5D9BF832C59CDE0DDB72003697A2FCFE9A13.
Manifest now contains 18 verified copies. Battery run passes structure/UTC
inspection: 2371 rows over 67.383299 seconds, mean 35.17 Hz, max gap 80.003 ms,
angle -53.34..24.25 degrees, UTC 08:03:38.367237Z–08:04:45.750536Z October 11,
2026. User-confirmed battery operation and LED sequence plus saved-file gate pass.
Race-length endurance and mechanical fit still remain open.

User reports 1979 year and hourly resets and asks for correct future timestamps.
Card directory listing confirms every file, including S000018, has a December
31, 1979 modification date. CSV UTC above remains valid 2026, so directory
metadata and row timestamps are distinct. Clarification about where the hourly
reset appears is pending; no one-hour capture establishes it. Boot-relative
timestamp_us intentionally resets at reboot and is not UTC.

Code review finds no ESP32 system-clock setting before this change. The installed
SD example sets system time before writing; matching ESP-IDF 4.4.7 get_fattime
reads time(NULL)/localtime_r. Added TZ=UTC0 initialization and checked
settimeofday from each validated RTC second-edge anchor in src/rtc_clock.cpp.
The system clock then runs continuously across hours; CSV timing still uses
esp_timer and its unchanged RTC UTC anchor. TIME? now also prints the system
clock epoch/timezone for verification. A system-clock setting failure invalidates
UTC rather than silently creating a recording with uninitialized dates.

Both gas and legacy um_feathers3 builds pass (5.50 s and 12.83 s respectively).
git diff --check passes. The fix was subsequently uploaded to verified spare
COM5 (MAC 44:1B:F6:DC:AD:F0), with all upload hashes verified in 8.956 seconds.
gas-file-clock-startup.txt confirms IMU STREAMING, SD READY and UTC VALID at
2026-10-11T08:18:11Z, epoch_us=1791706691417072. The new SD file clock reports
epoch_s=1791706691, timezone=UTC, matching the RTC within the printed precision.
No UTC setting command was sent. A short recording and its directory metadata
readback remain pending. Existing CSV bytes and historical metadata are preserved. FAT dates
are timezone-less and two-second precision; CSV UTC is the analysis source.

Primary implementation references:
- https://raw.githubusercontent.com/espressif/esp-idf/v4.4.7/components/fatfs/diskio/diskio.c
- https://docs.espressif.com/projects/esp-idf/en/v4.4.7/esp32s3/api-reference/system/system_time.html

## File-clock firmware recording test

gas-file-clock-recording.txt confirms GPIO12 neutral calibration VALID,
recording START /S000019.CSV and clean STOP with 652 rows, elapsed_ms=18927.
The unit returns to READY with calibration VALID, IMU STREAMING and SD READY.
User reports the LED is solid after the test. Card readback of S000019 and its
directory date was subsequently retrieved and verified as detailed below.
The serial monitor was stopped after capturing the result.

Card readback: S000019 is 91066 bytes, SHA-256
766C900DCA5BC83C612FCED29EB7073E924B258F9227BE2DC1337347C33778DC,
matching its project backup. All 19 originals are now backed up and verified.
Inspector passes all 652 stopped rows: 18.824185-second span, mean 34.58 Hz,
max gap 76.041 ms, UTC 2026-10-11T08:19:34.825244Z–08:19:53.649429Z.
Directory calendar is now 2026-10-11 08:19:52, matching UTC at FAT resolution.
Future-file metadata fix passes hardware readback. No one-hour rollover test
is claimed. Remaining gas work is mechanical clearance/retention, mounted
movement, longer battery recording/readback and preparation/alignment to the
other race data. Original-board repair and brake assembly remain deferred.
