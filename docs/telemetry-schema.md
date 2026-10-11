# Checkpoint 7 CSV schema

One stopped session is one root-level file named `S000001.CSV`, then the next
unused `Snnnnnn.CSV`. The firmware checks for an existing file before opening
the next name, so ordinary new sessions do not overwrite old files. The
header appears once per file.

| Column | Meaning |
| --- | --- |
| `timestamp_us` | Monotonic microseconds since this Feather boot, captured when the latest rotation report reached the firmware; **not UTC**. |
| `device_id` | `BENCH_1` for the current single-device build; brake/throttle IDs come later. |
| `session_id` | Filename stem, e.g. `S000001`. |
| `accel_x`, `accel_y`, `accel_z` | Latest accelerometer readings, m/s². |
| `gyro_x`, `gyro_y`, `gyro_z` | Latest calibrated gyro readings, rad/s. |
| `quat_w`, `quat_x`, `quat_y`, `quat_z` | Latest rotation-vector quaternion, unitless. |
| `foot_angle` | Calibrated, provisional local-Y shoe angle in degrees; positive on this home-sim pedal press. |
| `pedal_position_estimate` | Empty until a kart-specific angle-to-position mapping is validated. |
| `calibration_status` | `VALID` for a row admitted during recording. |

The accelerometer, gyro, and rotation reports arrive independently. Each row
is triggered by a new rotation report and carries the latest fresh accel and
gyro values; they are **not** guaranteed to be simultaneous samples. Current
report requests are 20 ms, and actual CSV rate must be measured from a card
file. The 200 Hz target is not yet validated.

Rows enter a 2048-byte RAM buffer. The logger writes full buffers and flushes
the file about once per second; stopping a session writes the remainder,
flushes, and closes it. A power cut, loose wire, or card removal during
recording can still lose recent data or corrupt a file. Do not remove the card
until the `REC STOP` message appears and USB power is disconnected.

Recording writes now check VFS write/fsync/close results, since the
installed Arduino File flush/close methods discard error results. Direct
descriptors avoid the installed FAT VFS's unsupported fdopen/fcntl path.
Startup SD READY requires the same exclusive open/write/sync/close path,
followed by a reopen/content-verification probe. Errors identify step and errno.
This improves fault detection, not guaranteed power-loss durability. The
one-second sync interval plus loop delay describes expected recent loss, not a
hard bound; filesystem corruption can lose more. Row counts include RAM rows.
The legacy bench builds do not implement RTC/UTC or external LED feedback. See the race-readiness
checklist for physical testing and RaceBox alignment limits. Inspect originals
with `py tools/inspect_recording.py FILE.CSV` (session ID must match filename).

At stop, `[SD] IO` reports recording write/sync call counts, maximum operation
durations and start times in boot-relative microseconds, and summed time in
those calls. Startup/header operations are excluded; final stop operations
are included. Use the start/duration interval to compare with CSV gaps before
attributing delays. RTC presence affects UTC alignment, not these durations.

## Gas RTC build

The `gas` environment identifies rows as `GAS_1` and adds
`utc_timestamp_us` (Unix UTC microseconds) and `utc_status` (`VALID`).
`timestamp_us` remains boot-relative. UTC is anchored once to an observed
DS3231 second transition and interpolated with the ESP32 monotonic timer;
it is not a microsecond-accurate RTC measurement. Edge polling requests 20 ms
intervals during anchoring, with additional loop/I2C delay. Host setting and
clock drift add uncertainty; RaceBox alignment must still be measured.
The UTC-minus-boot offset is constant within a recording.

The October 10 gas RTC update uses a separate I2C controller (Wire1) on
GPIO1/SDA and GPIO3/SCL at 100 kHz, while the IMU stays on Wire GPIO8/9.
This configuration requires its corresponding firmware upload and rewiring;
earlier recordings used the shared GPIO8/9 bus. Firmware checks I2C read
results, oscillator-stop status, oscillator enable, calendar validity, advancing
seconds and agreement with the monotonic anchor. Invalid UTC blocks recording
and gives the error LED pattern. Clock loss during recording closes the session
and invalidates calibration. Time is never set from compiler/local dates.

Serial commands at 115200 baud, terminated by newline:
`TIME?` prints the UTC state; `UTC <Unix seconds>` explicitly sets time while
stopped, verifies readback and starts edge anchoring. Setting during recording
is rejected. `tools/capture_serial.py --set-utc --seconds 22 --output FILE`
sets from the host UTC clock after startup, near a host second boundary.
Backup retention requires an appropriate, verified RTC backup supply; a
successful USB test does not establish retention across removal of all power.

Green LED on TX/GPIO43: calibration pulse every 2 s, solid ready, three quick
100 ms recording flashes separated by 100 ms followed by a 1.5 s pause,
4 Hz error. GPIO43 is reserved for this LED; do not use hardware UART TX there.
The October 11 file-date fix sets the ESP32 system clock from each validated
DS3231 UTC anchor and selects `TZ=UTC0`. FAT directory dates are generated
from that system clock rather than the CSV timer. This applies to future
recordings after the updated firmware is flashed; it does not rewrite older
file metadata. FAT stores no timezone and has two-second time resolution,
so `utc_timestamp_us` remains the timing source for analysis. A fresh
hardware recording/readback of S000019 confirms the corrected directory date
2026-10-11 08:19:52 and continuous CSV UTC through 08:19:53.649429Z.
