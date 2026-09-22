# Checkpoint 2 incident: intermittent USB serial and upload failures

Date: September 19, 2026  
Scope: one FeatherS3[D] connected to one SparkFun BNO086 during the
initialization-only bench test. The LiPo, microSD, external button, and external
LED were disconnected.

## Outcome

Checkpoint 2 firmware eventually uploaded to the FeatherS3[D]. Esptool wrote
the image and verified its hashes. With Qwiic and the separate INT/RST wires
connected, the running firmware reported `imu: READY` with increasing heartbeat
counts. It did so after the upload, after two intentional Feather resets, and
after a full USB power cycle. These observations pass the **initialization**
test. They do not prove live motion measurements, continuous IMU health, or
track-ready wiring; those are later checkpoints.

## What happened

1. The Checkpoint 2 code compiled, but multiple upload attempts stopped before
   flashing. At times `device list` showed only the computer's `COM1`; at other
   times it also showed the Feather as USB Serial Device `COM3`, hardware ID
   `USB VID:PID=303A:1001` and serial `44:1B:F6:DC:AC:74`.
2. When COM3 was listed, both upload and later serial-monitor attempts could
   still fail to configure/open it with `PermissionError(13, 'A device attached
   to the system is not functioning.', None, 31)`. A listed COM port was not
   proof of a usable connection. The separate `FileNotFoundError(2)` upload
   attempt meant the named port was absent when the uploader opened it.
3. PlatformIO's 1200-baud touch and port-wait settings were tested. Enabling
   `wait_for_upload_port` produced `Waiting for the new upload port...` but did
   not fix the failure. Disabling the 1200-baud touch also did not fix it with
   the original cable. Therefore neither setting is established as the cause.
4. Entering manual BOOT/RESET download mode did not yield a usable COM port in
   that attempt. A normal Feather reset later brought COM3 back, but upload
   still failed. Repeated flashing attempts were stopped while the port was
   unusable.
5. With Qwiic unplugged and the original USB cable, the Feather's power and
   charge LEDs were on while Windows showed no Feather COM port. Those LEDs
   established power, not working USB data. Windows' connected-device check
   found no present Espressif VID at that moment.
6. A replacement USB cable restored COM3 with Qwiic unplugged. The serial
   monitor opened and displayed the old Checkpoint 1 heartbeat. This proved
   the board and host could again exchange serial data.
7. Qwiic was reconnected (the procedure called for USB power to be off). One
   immediate port listing showed only COM1, but a subsequent upload to COM3
   succeeded with the new cable. The user confirmed Qwiic remained connected
   for the runtime test.
8. The new firmware printed `imu: READY` heartbeats. Two monitor disconnects
   during later resets were caused by the user's two deliberate Feather RESET
   presses; the monitor reconnected and fresh low-uptime heartbeats again read
   `imu: READY`. A full USB unplug/replug then produced COM3 and fresh
   `imu: READY` heartbeats without pressing RESET.

## Best-supported explanation and limits

An intermittent USB data connection in the original cable/connection path is
the leading explanation: errors persisted with the old cable under multiple
upload settings, whereas the replacement allowed the monitor and upload to
work. This is an inference, not an electrically confirmed cable defect. The
USB port/contact may also have been reseated or changed during the swap. A
single missing COM3 listing immediately after reconnection is not enough to
blame the sensor; the sensor-connected upload and repeated starts later worked.

The current `platformio.ini` still skips the optional 1200-baud touch and does
not wait for a new upload port. This combination succeeded with the replacement
cable, but the incident does **not** prove those settings were necessary. Keep
the working setup through the race deadline; investigate configuration only
if the issue recurs.

## Troubleshooting pattern to practice later

- Separate the layers: **build** creates an image; **upload success** verifies
  transfer to flash; **serial heartbeat** verifies execution; `imu: READY`
  verifies that initialization returned success at startup; live sensor data
  still needs its own test.
- Identify the device using its USB hardware ID and description, not a memorized
  COM number. `COM1` was the computer's `ACPI\PNP0501` port; COM3 was the
  Feather while it was present.
- Distinguish **enumerated** from **openable**. A port in `device list` may still
  fail when a monitor or uploader tries to open it. Close monitors with Ctrl+C
  before uploading; if opening still fails, investigate the USB path.
- Interpret errors by stage. `FileNotFoundError(2)` here meant COM3 was gone;
  `PermissionError(13)` with Windows error 31 meant Windows could not configure
  the device. Neither message alone proves the IMU is faulty. Memorize the
  diagnostic method, not these exact numbers.
- Power LEDs do not prove USB data. Test a known-good data cable and a direct
  host port. Change one variable at a time and record what changed.
- Expect the USB COM port to disconnect and re-enumerate during resets. Check
  whether a reset was intentional; use uptime returning to a low value as
  evidence of a new boot. A startup banner may be missed while Windows
  reconnects.
- Keep USB-port faults separate from I2C faults. Only diagnose the BNO086 after
  the Feather's serial connection is stable. Once initialization works, test
  actual acceleration, gyro, and orientation data in Checkpoint 3.

## Safe repeat procedure

With the LiPo disconnected and both boards supported on a nonconductive
surface: connect the known-good USB data cable; list devices; close any serial
monitor; upload to the Feather's current COM port; then open the monitor and
check both firmware and IMU status. If COM3 is absent or cannot be opened, stop
upload attempts and isolate USB cable/port before changing firmware or sensor
wiring. Disconnect USB power before altering Qwiic or soldered connections.
