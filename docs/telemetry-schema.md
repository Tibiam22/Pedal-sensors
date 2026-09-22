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
