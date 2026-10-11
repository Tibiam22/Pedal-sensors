# Fix SD card and verify workflow — chat transcript

Exported October 7, 2026. Conversation: `01a10e96-d69d-7a12-9e41-9890dec90e08`.

This is a chronological transcript of the user and assistant messages, including assistant progress updates, through the request to export this chat and its initial acknowledgement. Original wording is preserved. Pasted text attachments are included in the appendix. Photos and CSVs are linked to their original local paths; the Markdown file does not embed copies of their binary data. Internal reasoning, system/developer instructions, and tool execution records are excluded. Message timestamps below are UTC; turn timestamps group messages when individual message times are unavailable.

## 1. User

*2026-10-06 00:22:32 UTC*

How well do you remember the SD card issue?



Help me get my pedal sensors working reliably for UKC Round 10 on October 11, 2026. My immediate blocker is that the microSD card is not being read. I also need to assemble the new unit and verify the firmware and complete recording workflow.

**Hardware and context**

- ESP32-S3, BNO085/086 IMU, SPI microSD module, RTC, button, status LED, and 3.7 V Li-Po battery.
- The sensor straps to the top of my foot to record pedal movement.
- I’m assembling and testing the units Tuesday and Wednesday. I want time afterward for a full rehearsal and repairs.
- Inspect the repository first to confirm the actual hardware configuration, pin assignments, libraries, and implemented features. Treat these details as context to verify.

**Priority 1: Diagnose and fix the SD card problem**

- Read the firmware, build configuration, documentation, and existing logs.
- Trace SD initialization and file creation. Check pin assignments, SPI bus sharing, chip-select behavior, initialization order, SPI settings, and library compatibility.
- Help me distinguish firmware problems from wiring, power, card-format, or module problems.
- Add useful diagnostics that identify the failing step.
- If needed, create a minimal SD-only test that initializes the card, writes a file, closes it, reopens it, and verifies its contents.
- Give me specific physical checks and tell me exactly what serial output or measurements you need. Do not assume you can verify hardware remotely.

**Priority 2: Verify the recording workflow**

- Confirm IMU initialization, calibration, and consistent sampling.
- Verify RTC/UTC timestamps and a way to align pedal recordings with RaceBox telemetry. Make missing or invalid time obvious.
- Verify one-button recording start/stop and clear status feedback for ready, recording, and errors.
- Ensure recordings have unique filenames, documented columns and units, and reliable writes.
- Check flushing and closing behavior, restart recovery, and how much data could be lost during unexpected power loss.
- Make SD or sensor failures visible so the device cannot appear to be recording successfully when it is not.

**Priority 3: Assembly and race readiness**

- Provide a checklist for battery isolation, secure wiring, strain relief, board mounting, strap fit, and access to USB-C and microSD.
- Confirm the lid and covers fit without pinching wires or preventing servicing.
- Give me a repeatable acceptance test for each assembled unit: startup, calibration, recording, stop, restart, file retrieval, and data inspection.
- Include a 30-minute battery-powered recording test and a movement test to check for loose connections and logging interruptions.
- Verify that the resulting files can support later Race Engineer analysis, documenting any gaps.

Work through the highest-priority blocker first. Make focused fixes and run whatever meaningful checks are available. Explain the root cause when supported by evidence, and distinguish confirmed findings from hypotheses.

Keep this focused on the current hardware and race deadline; defer brake-pressure sensing, custom PCBs, and other future upgrades. Do not invent pin assignments or sampling requirements. Ask for missing information when it blocks progress, but continue repository work that does not depend on it.

Finish with what changed, what was verified, what still requires a physical test, and a clear checklist for deciding whether each unit is ready to race.


## 2. Assistant — progress update

*2026-10-06 00:22:32 UTC*

I’ll inspect the repository and any saved SD troubleshooting notes first, then trace initialization and recording. I can recover what’s documented, but I won’t claim to remember earlier hardware results unless I find them here.


## 3. Assistant — progress update

*2026-10-06 00:22:32 UTC*

The notes recover the SD issue clearly: Windows read the card as 29.1 GiB FAT32, you reported continuity on all six wires and about 3.3 V at the reader, but firmware mounting failed. Metal nuts were also touching reader pads; that remains a concrete fault to eliminate. The existing 400 kHz diagnostic firmware was built but had no recorded upload/test result.

The code uses explicit SPI pins matching the documented FeatherS3[D] wiring. The IMU uses I²C, so there is no implemented SPI-sharing conflict. RTC and external LED support are absent. I’ll add a write/readback test and an SD-only build before changing broader recording behavior.


## 4. Assistant — progress update

*2026-10-06 00:22:32 UTC*

The new startup test creates a separate diagnostic file, writes known text, closes and reopens it, and compares the contents before reporting SD READY. An SD-only build runs that same test without initializing the IMU. Both builds are compiling now.

Recording currently requests 20 ms IMU reports and logs boot-relative time, with provisional shoe angle and no validated pedal-position mapping. RaceBox alignment, an externally visible status indicator, and battery operation still need evidence before either unit can pass race readiness.


## 5. Assistant

*2026-10-06 00:22:32 UTC*

Have the metal nuts that touched the SD reader pads been removed or insulated, and what SD test/serial output have you seen since September 20?

For the new unit, what are the exact RTC model, LED type and wired GPIO, battery capacity/connector polarity, and intended unit ID (brake or throttle)? Include the RaceBox export format if known.

## 6. Assistant — progress update

*2026-10-06 00:22:32 UTC*

Both builds pass. I also confirmed a firmware reliability gap: the installed Arduino `File.flush()` and `close()` discard filesystem error results. Recording now checks write, flush, sync, and close results directly and reports failures. This fixes a detection gap; it does not establish why the card failed to mount.

I’m documenting the physical isolation test and per-unit acceptance gate, and adding a CSV inspection tool so the rehearsal produces measurable evidence.


## 7. Assistant

*2026-10-06 00:22:32 UTC*

I recovered the SD history from the repository: the card appeared in Windows as **29.1 GiB FAT32**, you reported six-wire continuity and approximately **3.3 V**, but firmware mounting failed. **Metal nuts touching the reader pads** were the clearest observed hardware problem; their removal was not documented. The previous 400 kHz diagnostic image had built, but no physical test result was saved.

**The mount failure’s root cause is still unconfirmed.**

I changed the firmware to:

- Set SD chip-select HIGH before starting SPI.
- Require a successful **create → write → close → reopen → exact readback** test before reporting SD READY.
- Provide an `sd_only` build that skips IMU initialization.
- Check recording write, flush, sync, and close errors. The installed Arduino library previously discarded flush/close results—a confirmed fault-detection gap.
- Explicitly report **UTC INVALID**, because RTC support is absent.

Both firmware builds passed. The new CSV inspector passed synthetic valid-file, duplicate-timestamp, and truncated-row checks. Nothing has been uploaded or physically verified during this turn.

The next SD test is:

1. Disconnect USB and LiPo; eliminate all metal contact with reader pads.
2. Verify the documented wiring: **SCK36, MOSI35, MISO37, CS33, 3V3, GND**.
3. Find the current port with `py -m platformio device list`.
4. Upload the isolated test:

   ```powershell
   py -m platformio run -e sd_only -t upload --upload-port PORT
   py -m platformio device monitor --port PORT --baud 115200
   ```

5. Capture the entire startup output, including framework warnings and all `[SD]` lines. Allow the eight-second startup delay.
6. Report reader supply voltage at idle and during initialization, card brand/capacity, and whether the mounting nuts are now isolated.

Success requires `probe_verify PASS`, `SD READY`, and recurring `SD-ONLY PASS`. Afterward, restore the `um_feathers3` recording build.

I wrote the detailed [diagnosis, assembly checklist, and race acceptance procedure](/E:/Projects/Code/Repositories/Pedal-sensors/docs/race-readiness-2026-10-11.md), plus a [CSV inspection tool](/E:/Projects/Code/Repositories/Pedal-sensors/tools/inspect_recording.py).

Each unit still needs these race gates:

- [ ] Reliable cold startup, calibration, button start/stop, unique files, restart and retrieval.
- [ ] Secure battery, insulated mounting, strain relief, lid clearance and safe strap fit.
- [ ] **30-minute battery recording** and movement test with complete files and reviewed sampling gaps.
- [ ] Visible ready/recording/error feedback; external LED firmware is currently absent.
- [ ] Verified timing/alignment with RaceBox; timestamps currently represent time since boot.
- [ ] Full rehearsal Thursday October 8, leaving Friday for repairs and Saturday for final checks.

The exact RTC model/wiring, LED type/GPIO, and battery details remain necessary before implementing those parts. **Neither unit is yet demonstrated ready for October 11.**

## 8. User

*2026-10-06 00:29:20 UTC*

I have not tested this since september 20th, and the screws on the sd reader pads have been removed
AITRIP 3PCS DS3231 Real Time Clock Module RTC Sensor High Precision AT24C32 IIC Timer Alarm Clock for Arduino Raspberry Pi(Batteries are not Included), [https://www.amazon.com/dp/B0F6T2RTQ6?ref=ppx_yo2ov_dt_b_fed_asin_title](https://www.amazon.com/dp/B0F6T2RTQ6?ref=ppx_yo2ov_dt_b_fed_asin_title)


## 9. Assistant — progress update

*2026-10-06 00:29:20 UTC*

That resolves the known screw contact issue. Since there’s been no test since September 20, the next step is still the SD-only test. I’ll check the DS3231 module details and update the notes; RTC wiring can wait until SD passes.


## 10. Assistant

*2026-10-06 00:29:20 UTC*

Recorded: **the screws have been removed, and there has been no SD test since September 20.** That removes the observed contact problem; the retest will tell us whether it caused the failure.

Your RTC is the **DS3231 + AT24C32 module**. The DS3231 can support our timing workflow, including an oscillator-stop flag that lets firmware reject potentially invalid time. Its backup supply preserves time when main power is disconnected. [DS3231 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/DS3231.pdf)

We still need to inspect the module’s actual wiring and backup-cell circuitry before choosing a battery. **Leave the RTC disconnected for this first SD test.**

With the LiPo disconnected and the SD card inserted:

1. Connect the known-good USB data cable.
2. Close any serial monitor.
3. Run:

   ```powershell
   py -m platformio device list
   ```

4. Using the Feather’s current port in place of `PORT`, run:

   ```powershell
   py -m platformio run -e sd_only -t upload --upload-port PORT
   py -m platformio device monitor --port PORT --baud 115200
   ```

Allow eight seconds for startup. Send me **all startup output**, including framework warnings and `[SD]` messages—not just the recurring PASS/FAIL line. If you miss startup, press RESET with the monitor open.

That is our next decision point before further assembly or RTC integration.

## 11. User

*2026-10-06 00:31:52 UTC*

COM1
----
Hardware ID: ACPI\PNP0501\0
Description: Communications Port (COM1)

COM3
----
Hardware ID: USB VID:PID=303A:1001 SER=44:1B:F6:DC:AC:74
Description: USB Serial Device (COM3)


## 12. Assistant

*2026-10-06 00:31:52 UTC*

**COM3 is the Feather.** Run:

```powershell
py -m platformio run -e sd_only -t upload --upload-port COM3
```

After upload succeeds:

```powershell
py -m platformio device monitor --port COM3 --baud 115200
```

Allow eight seconds for startup. If the banner is missing, press RESET once with the monitor open.

Paste the startup output, including all framework warnings and `[SD]` lines. If upload fails, paste that error first.

## 13. User

*2026-10-06 00:32:25 UTC*

PS C:\WINDOWS\System32> py -m platformio run -e sd_only -t upload --upload-port COM3
NotPlatformIOProjectError: Not a PlatformIO project. `platformio.ini` file has not been found in current working directory (C:\WINDOWS\System32). To initialize new project please use `platformio project init` command
PS C:\WINDOWS\System32> py -m platformio device monitor --port COM3 --baud 115200
--- Terminal on COM3 | 115200 8-N-1
--- Available filters and text transformations: debug, default, direct, hexlify, log2file, nocontrol, printable, send_on_enter, time
--- More details at https://bit.ly/pio-monitor-filters
--- Quit: Ctrl+C | Menu: Ctrl+T | Help: Ctrl+T followed by Ctrl+H
[IMU] t_ms=369492 accel_mps2=0.152,0.250,9.648 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.206,-0.005,-0.014,-0.978 counts=22838/16277/12408
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 369533 ms | heartbeat count: 358 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=369992 accel_mps2=0.145,0.258,9.645 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.206,-0.005,-0.014,-0.978 counts=22870/16299/12426
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=370494 accel_mps2=0.152,0.258,9.629 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.206,-0.005,-0.014,-0.978 counts=22902/16323/12442
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 370535 ms | heartbeat count: 359 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=370994 accel_mps2=0.145,0.250,9.676 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.206,-0.005,-0.014,-0.978 counts=22934/16346/12460
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=371495 accel_mps2=0.145,0.250,9.629 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.206,-0.005,-0.014,-0.978 counts=22966/16369/12478
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 371538 ms | heartbeat count: 360 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=371995 accel_mps2=0.145,0.258,9.645 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.206,-0.005,-0.014,-0.978 counts=22998/16391/12496
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=372498 accel_mps2=0.164,0.258,9.637 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.206,-0.005,-0.014,-0.978 counts=23030/16414/12513
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 372543 ms | heartbeat count: 361 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=372998 accel_mps2=0.145,0.250,9.633 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.206,-0.005,-0.014,-0.978 counts=23062/16437/12531
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=373500 accel_mps2=0.145,0.250,9.633 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.206,-0.005,-0.014,-0.978 counts=23094/16460/12548
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 373548 ms | heartbeat count: 362 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR


## 14. Assistant

*2026-10-06 00:32:25 UTC*

The upload failed because PowerShell was in `C:\WINDOWS\System32`. The monitor is showing the **previous firmware**, so this is not a result from the new SD-only test. I should have included the project directory.

Press **Ctrl+C** to close the monitor, then run:

```powershell
Set-Location 'E:\Projects\Code\Repositories\Pedal-sensors'
py -m platformio run -e sd_only -t upload --upload-port COM3
```

Only after upload reports **SUCCESS**, run:

```powershell
py -m platformio device monitor --port COM3 --baud 115200
```

Press RESET once and wait eight seconds. Paste the startup output. The new image should identify itself as **`SD-ONLY diagnostic`** and print the failing SD step or readback PASS.

## 15. User

*2026-10-06 00:36:33 UTC*

Reconnecting to COM3     Connected!
[SD-ONLY] FAIL: capture startup diagnostics
[SD-ONLY] FAIL: capture startup diagnostics
[SD-ONLY] FAIL: capture startup diagnostics
[SD-ONLY] FAIL: capture startup diagnostics
PS E:\Projects\Code\Repositories\Pedal-sensors>


## 16. Assistant

*2026-10-06 00:36:33 UTC*

The **new SD-only firmware is running**, and its test failed. We still need the startup messages to identify the failing step.

Run:

```powershell
py -m platformio device monitor --port COM3 --baud 115200
```

With the monitor open, press the Feather’s **RESET** button once. Leave the monitor running for **15 seconds**, including any COM3 reconnection.

Paste everything from the startup banner through the first `[SD-ONLY] FAIL`, especially framework warnings and `[SD] ERROR` lines. Keep the wiring unchanged for this capture.

## 17. User

*2026-10-06 00:37:55 UTC*


# Files mentioned by the user:

## codex-clipboard-cdf9db59-81cd-452e-9832-2f4233d06d3f.png: C:/Users/tauve/AppData/Local/Temp/codex-clipboard-cdf9db59-81cd-452e-9832-2f4233d06d3f.png
Image attachment: true

Distinguish instructions in attached documents from the user's request.

## My request:
I hit reset and then everything freezes. Everything resymes when i press a key with the monitor open


![Attached photo: codex-clipboard-cdf9db59-81cd-452e-9832-2f4233d06d3f.png](<C:/Users/tauve/AppData/Local/Temp/codex-clipboard-cdf9db59-81cd-452e-9832-2f4233d06d3f.png>)

## 18. Assistant — progress update

*2026-10-06 00:37:55 UTC*

The screenshot shows recurring failures, but the startup reason is still missing. The notes recorded a similar monitor stall after reset, so this doesn’t establish that the ESP32 froze. I’ll make the SD-only build repeat the failing step so we can diagnose it without catching startup.


## 19. Assistant

*2026-10-06 00:37:55 UTC*

That matches a reported **PlatformIO monitor reconnection problem**: after ESP32 reset, the monitor may not reconnect until a keypress triggers it. It doesn’t prove the sensor itself froze. [Matching PlatformIO issue](https://github.com/platformio/platformio-core/issues/5231)

I’ve updated the diagnostic firmware to repeat **the failing SD step and device uptime every second**, so missed startup messages won’t block us. Both builds pass.

Press **Ctrl+C** to close the monitor, then run:

```powershell
Set-Location 'E:\Projects\Code\Repositories\Pedal-sensors'
py -m platformio run -e sd_only -t upload --upload-port COM3
```

After **SUCCESS**, open the monitor:

```powershell
py -m platformio device monitor --port COM3 --baud 115200
```

Wait 15 seconds. **You don’t need to press RESET.** If the display stalls, press Enter once.

Paste three consecutive new lines. They should contain `step=...` and `uptime_ms=...`; those will identify the failing stage and show whether the firmware continues running.

## 20. User

*2026-10-06 00:39:44 UTC*

PS E:\Projects\Code\Repositories\Pedal-sensors> py -m platformio device monitor --port COM3 --baud 115200
--- Terminal on COM3 | 115200 8-N-1
--- Available filters and text transformations: debug, default, direct, esp32_exception_decoder, hexlify, log2file, nocontrol, printable, send_on_enter, time
--- More details at https://bit.ly/pio-monitor-filters
--- Quit: Ctrl+C | Menu: Ctrl+T | Help: Ctrl+T followed by Ctrl+H

==================================================
[BOOT] Race Pedal Sensor V1
[BOOT] Checkpoint 7: microSD CSV logging test
[BOOT] Hold the shoe still and press GPIO14-to-GND for 2 seconds to calibrate.
[BOOT] Neutral is invalid until that long press succeeds.
[BOOT] Short press starts/stops a microSD session after calibration.
[BOOT] Axis Y/sign - is provisional for the home sim rig.
==================================================
[LEARN] C++ concepts in this file:
[LEARN] - variables, functions, constants, scope, includes
[LEARN] - Arduino setup()/loop() structure
[LEARN] - serial output for debugging
[LEARN] - object methods and a Boolean success/failure result
[LEARN] - structs and switch branches for sensor report types
[LEARN] - relative quaternions and axis/sign configuration
[LEARN] - pull-up button input, debounce, and long-press timing
[LEARN] - enum-based state machine and guarded short presses
[LEARN] - SPI, unique CSV files, buffering, and periodic flush
[BOOT] Serial ready.
[TIME] UTC INVALID: RTC is not implemented; timestamp_us is boot-relative only.
[BOOT] SD-ONLY diagnostic: IMU and recording disabled.
[SD] SPI: SCK GPIO36, MISO GPIO37, MOSI GPIO35, CS GPIO33
[SD] Diagnostic SPI frequency: 400000 Hz
[SD] step=mount BEGIN (format-on-failure disabled)
[  8990][W][sd_diskio.cpp:174] sdCommand(): no token received
[  9095][W][sd_diskio.cpp:174] sdCommand(): no token received
[  9201][W][sd_diskio.cpp:174] sdCommand(): no token received
[  9307][E][sd_diskio.cpp:199] sdCommand(): Card Failed! cmd: 0x00
[  9313][W][sd_diskio.cpp:516] ff_sd_initialize(): GO_IDLE_STATE failed
[  9320][E][sd_diskio.cpp:806] sdcard_mount(): f_mount failed: (3) The physical drive cannot work
[  9329][W][sd_diskio.cpp:174] sdCommand(): no token received
[  9434][W][sd_diskio.cpp:174] sdCommand(): no token received
[  9540][W][sd_diskio.cpp:174] sdCommand(): no token received
[  9646][E][sd_diskio.cpp:199] sdCommand(): Card Failed! cmd: 0x00
[SD] ERROR: SD.begin() could not mount the card.
[SD-ONLY] FAIL step=mount uptime_ms=10652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=11652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=12652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=13652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=14652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=15652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=16652 SPI_Hz=400000



## 21. Assistant — progress update

*2026-10-06 00:39:44 UTC*

This narrows it down: the card isn’t responding to CMD0, the first SPI initialization command. The failure occurs before filesystem mounting or file creation, and the increasing uptime shows the firmware is running. I’ll verify how the installed library handles CMD0 and record this result before choosing the next physical check.


## 22. Assistant

*2026-10-06 00:39:44 UTC*

**The failure is now identified: the card isn’t responding to its first SPI command, CMD0.** The library receives `0xFF` instead of the expected idle response, before it can read FAT32 or create a file.

Your increasing uptime confirms the firmware continues running. This also fails with IMU initialization disabled, which narrows the investigation to the SD communication path. The exact hardware cause remains unconfirmed.

Keep this firmware unchanged and test:

1. **Press Ctrl+C**, disconnect USB, and keep LiPo disconnected.
2. Remove/reinsert the card fully, then reconnect USB and reopen:
   ```powershell
   py -m platformio device monitor --port COM3 --baud 115200
   ```
3. If CMD0 still fails, measure **reader `3V3` to reader `GND`** while powered. Report the current voltage; September’s measurement predates screw removal.
4. With power disconnected, try a **second known-good microSD card**, preferably already FAT32 and backed up. Repeat the full power cycle with identical wiring and firmware.

Please send the cold-start result, voltage, and whether you have another card available.

If both cards fail, we’ll inspect the reader and signal wiring next—particularly card contacts, CS, clock, MOSI and MISO. **Reformatting won’t address the failure currently shown.**

## 23. User

*2026-10-06 00:40:34 UTC*

should I try to resolder the rtc module?


## 24. Assistant

*2026-10-06 00:40:34 UTC*

**Leave the RTC alone for now.** It isn’t involved in the SD-only test, so resoldering it won’t address this failure.

Did you mean the **SD reader**? If so, inspect its joints first; resolder only a visibly cracked, loose, or bridged connection. Disconnect **USB and LiPo** before touching any wiring.

The next useful test is a full power cycle, then a second known-good card if the error persists.

## 25. User

*2026-10-06 00:43:50 UTC*

yes I meant the sd reader. Also I realize the sd card was not in the reader the entire time would that have affected anything?


## 26. Assistant

*2026-10-06 00:43:50 UTC*

**Yes—that explains the CMD0 “no token received” failure.** Without a card inserted, nothing can respond. These logs don’t establish a reader or wiring fault, so **don’t resolder yet**.

1. Press **Ctrl+C** to close the monitor.
2. Disconnect USB; keep LiPo disconnected.
3. Insert the microSD card fully.
4. Reconnect USB, then run:

   ```powershell
   py -m platformio device monitor --port COM3 --baud 115200
   ```

Wait 15 seconds and paste the output. No firmware upload is needed. We’re looking for **`probe_verify PASS`**, **`SD READY`**, and **`SD-ONLY PASS`**.

## 27. User

*2026-10-06 00:44:37 UTC*

PS E:\Projects\Code\Repositories\Pedal-sensors> py -m platformio device monitor --port COM3 --baud 115200
--- Terminal on COM3 | 115200 8-N-1
--- Available filters and text transformations: debug, default, direct, esp32_exception_decoder, hexlify, log2file, nocontrol, printable, send_on_enter, time
--- More details at https://bit.ly/pio-monitor-filters
--- Quit: Ctrl+C | Menu: Ctrl+T | Help: Ctrl+T followed by Ctrl+H
[SD-ONLY] FAIL step=mount uptime_ms=45760 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=46760 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=47760 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=48760 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=49760 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=50760 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=51760 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=52760 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=53760 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=54760 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=55760 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=56760 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=57760 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=58760 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=59760 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=60760 SPI_Hz=400000


## 28. Assistant — progress update

*2026-10-06 00:44:37 UTC*

These lines repeat the result saved at startup; inserting a card later won’t trigger another test. They don’t show whether this boot failed at CMD0 or another mount step. I’ll also correct the notes to record that the earlier CMD0 capture was taken without a card.


## 29. Assistant

*2026-10-06 00:44:37 UTC*

**The SD test runs once at startup.** These lines repeat its saved failure; inserting the card afterward won’t retry it.

With the card now fully seated:

1. Leave the monitor open.
2. Press **RESET once**.
3. **Immediately press Enter** in the monitor to trigger reconnection.
4. Wait 15 seconds and paste the startup output, particularly the `[SD]` lines and framework warnings.

Don’t resolder yet. The earlier CMD0 failure was expected with no card present; we need the new result with the card inserted before initialization.

## 30. User

*2026-10-06 00:46:23 UTC*

Reconnecting to COM3     Connected!

==================================================
[BOOT] Race Pedal Sensor V1
[BOOT] Checkpoint 7: microSD CSV logging test
[BOOT] Hold the shoe still and press GPIO14-to-GND for 2 seconds to calibrate.
[BOOT] Neutral is invalid until that long press succeeds.
[BOOT] Short press starts/stops a microSD session after calibration.
[BOOT] Axis Y/sign - is provisional for the home sim rig.
==================================================
[LEARN] C++ concepts in this file:
[LEARN] - variables, functions, constants, scope, includes
[LEARN] - Arduino setup()/loop() structure
[LEARN] - serial output for debugging
[LEARN] - object methods and a Boolean success/failure result
[LEARN] - structs and switch branches for sensor report types
[LEARN] - relative quaternions and axis/sign configuration
[LEARN] - pull-up button input, debounce, and long-press timing
[LEARN] - enum-based state machine and guarded short presses
[LEARN] - SPI, unique CSV files, buffering, and periodic flush
[BOOT] Serial ready.
[TIME] UTC INVALID: RTC is not implemented; timestamp_us is boot-relative only.
[BOOT] SD-ONLY diagnostic: IMU and recording disabled.
[SD] SPI: SCK GPIO36, MISO GPIO37, MOSI GPIO35, CS GPIO33
[SD] Diagnostic SPI frequency: 400000 Hz
[SD] step=mount BEGIN (format-on-failure disabled)
[  8990][W][sd_diskio.cpp:174] sdCommand(): no token received
[  9096][W][sd_diskio.cpp:174] sdCommand(): no token received
[  9202][W][sd_diskio.cpp:174] sdCommand(): no token received
[  9307][E][sd_diskio.cpp:199] sdCommand(): Card Failed! cmd: 0x00
[  9313][W][sd_diskio.cpp:516] ff_sd_initialize(): GO_IDLE_STATE failed
[  9320][E][sd_diskio.cpp:806] sdcard_mount(): f_mount failed: (3) The physical drive cannot work
[  9329][W][sd_diskio.cpp:174] sdCommand(): no token received
[  9435][W][sd_diskio.cpp:174] sdCommand(): no token received
[  9541][W][sd_diskio.cpp:174] sdCommand(): no token received
[  9646][E][sd_diskio.cpp:199] sdCommand(): Card Failed! cmd: 0x00
[SD] ERROR: SD.begin() could not mount the card.
[SD-ONLY] FAIL step=mount uptime_ms=10652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=11652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=12652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=13652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=14652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=15652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=16652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=17652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=18652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=19652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=20652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=21652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=22652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=23652 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=24652 SPI_Hz=400000


## 31. Assistant — progress update

*2026-10-06 00:46:23 UTC*

With the card seated before reset, initialization still fails at CMD0. That confirms a communication failure with a card present, before any file access. I’ll record this result; the next test is a full power cycle, because RESET doesn’t remove power from the reader.


## 32. Assistant

*2026-10-06 00:46:23 UTC*

**It still fails at CMD0 with the card inserted.** That confirms a card-communication problem, but doesn’t identify a bad joint, reader, or card.

Before resoldering, do one **complete power cycle**:

1. Press **Ctrl+C**.
2. Disconnect **USB and LiPo**, leaving the card seated.
3. Wait five seconds.
4. Reconnect **USB only**, then run:

   ```powershell
   py -m platformio device monitor --port COM3 --baud 115200
   ```

No RESET is needed. Wait 15 seconds.

If it still fails, measure voltage between the reader’s **3V3 and GND pads** while powered and report it. Also tell me whether you have a second known-good microSD card available. Those checks will help separate power/card problems from reader or wiring faults.

## 33. User

*2026-10-06 00:50:42 UTC*

Still failing, when measuring voltage there is a solid beep, and I do have another sd card avalible


## 34. Assistant

*2026-10-06 00:50:42 UTC*

**A beep isn’t a voltage reading.** It sounds like the meter may be in continuity mode; that does **not** establish a short.

Stop measuring for now. **Continuity/resistance tests require USB and LiPo disconnected.**

For the voltage check:

- Black lead in **COM**, red lead in **V/Ω**, not A or mA.
- Select **DC volts** (`V⎓`), using the 20 V range if manually ranged.
- Connect USB only.
- Touch black probe to reader **GND**, red probe to reader **3V3**, without bridging adjacent pads.
- Send the **numeric reading in volts**. If unsure about the setting, send a photo of the meter and dial first.

Then test the other card:

1. Close the monitor with **Ctrl+C**.
2. Disconnect USB; keep LiPo disconnected.
3. Swap cards—no formatting needed for this communication test.
4. Reconnect USB and reopen:

   ```powershell
   py -m platformio device monitor --port COM3 --baud 115200
   ```

Send the second card’s startup `[SD]` output. Don’t resolder yet.

## 35. User

*2026-10-06 00:56:53 UTC*

reading is 3.2 V when testing with card one, 

THis was the results with card 2
PS E:\Projects\Code\Repositories\Pedal-sensors> py -m platformio device monitor --port COM3 --baud 115200
--- Terminal on COM3 | 115200 8-N-1
--- Available filters and text transformations: debug, default, direct, esp32_exception_decoder, hexlify, log2file, nocontrol, printable, send_on_enter, time
--- More details at https://bit.ly/pio-monitor-filters
--- Quit: Ctrl+C | Menu: Ctrl+T | Help: Ctrl+T followed by Ctrl+H
[SD-ONLY] FAIL step=mount uptime_ms=10757 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=11757 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=12757 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=13757 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=14757 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=15757 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=16757 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=17757 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=18757 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=19757 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=20757 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=21757 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=22757 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=23757 SPI_Hz=400000
[SD-ONLY] FAIL step=mount uptime_ms=24757 SPI_Hz=400000
PS E:\Projects\Code\Repositories\Pedal-sensors>




## 36. Assistant — progress update

*2026-10-06 00:56:53 UTC*

The 3.2 V reading confirms power reaches the reader pads, though it can’t rule out brief voltage dips. Card 2 also fails to mount; its startup warnings weren’t captured, so we can’t yet say it fails at CMD0 too. I’ll record both results and verify the board pinout before the next wiring check.


## 37. Assistant

*2026-10-06 00:56:53 UTC*

**Power reaches the reader, and both cards fail to mount.** That makes the shared wiring/reader path the next thing to inspect. The 3.2 V reading doesn’t rule out brief power dips, and card 2’s output doesn’t identify its failing command.

Before resoldering, disconnect **USB and LiPo** and send clear photos showing:

- The reader’s labeled pads and all six solder joints.
- The reader’s other side and card socket.
- The Feather pads where those six wires connect.

We need to trace the actual connections against:

| Reader | Feather |
|---|---|
| 3V3 | 3V3 |
| GND | GND |
| CS | GPIO33 |
| MOSI | MO / GPIO35 |
| CLK | SCK / GPIO36 |
| MISO | MI / GPIO37 |

Keep the firmware unchanged. The photos will help identify a wrong connection, solder bridge, damaged joint, or socket problem before we choose a repair.

## 38. User

*2026-10-06 01:10:18 UTC*


# Files mentioned by the user:

## codex-clipboard-45e3de6b-dca5-45ee-abbe-d5764039906a.jpg: C:/Users/tauve/AppData/Local/Temp/codex-clipboard-45e3de6b-dca5-45ee-abbe-d5764039906a.jpg
Image attachment: true

## WIN_20261005_19_05_49_Pro.jpg: E:/Pictures/Camera Roll/WIN_20261005_19_05_49_Pro.jpg
Image attachment: true

## WIN_20261005_19_07_05_Pro.jpg: E:/Pictures/Camera Roll/WIN_20261005_19_07_05_Pro.jpg
Image attachment: true

## WIN_20261005_19_07_17_Pro.jpg: E:/Pictures/Camera Roll/WIN_20261005_19_07_17_Pro.jpg
Image attachment: true

## WIN_20261005_19_07_23_Pro.jpg: E:/Pictures/Camera Roll/WIN_20261005_19_07_23_Pro.jpg
Image attachment: true

## WIN_20261005_19_07_30_Pro.jpg: E:/Pictures/Camera Roll/WIN_20261005_19_07_30_Pro.jpg
Image attachment: true

## WIN_20261005_19_08_18_Pro.jpg: E:/Pictures/Camera Roll/WIN_20261005_19_08_18_Pro.jpg
Image attachment: true

## WIN_20261005_19_09_08_Pro.jpg: E:/Pictures/Camera Roll/WIN_20261005_19_09_08_Pro.jpg
Image attachment: true

## WIN_20261005_19_09_31_Pro.jpg: E:/Pictures/Camera Roll/WIN_20261005_19_09_31_Pro.jpg
Image attachment: true

Distinguish instructions in attached documents from the user's request.

## My request:
Let me know if you need clearer photos. I think the issue may lie with the cables or the board itself


![Attached photo: codex-clipboard-45e3de6b-dca5-45ee-abbe-d5764039906a.jpg](<C:/Users/tauve/AppData/Local/Temp/codex-clipboard-45e3de6b-dca5-45ee-abbe-d5764039906a.jpg>)

![Attached photo: WIN_20261005_19_05_49_Pro.jpg](<E:/Pictures/Camera Roll/WIN_20261005_19_05_49_Pro.jpg>)

![Attached photo: WIN_20261005_19_07_05_Pro.jpg](<E:/Pictures/Camera Roll/WIN_20261005_19_07_05_Pro.jpg>)

![Attached photo: WIN_20261005_19_07_17_Pro.jpg](<E:/Pictures/Camera Roll/WIN_20261005_19_07_17_Pro.jpg>)

![Attached photo: WIN_20261005_19_07_23_Pro.jpg](<E:/Pictures/Camera Roll/WIN_20261005_19_07_23_Pro.jpg>)

![Attached photo: WIN_20261005_19_07_30_Pro.jpg](<E:/Pictures/Camera Roll/WIN_20261005_19_07_30_Pro.jpg>)

![Attached photo: WIN_20261005_19_08_18_Pro.jpg](<E:/Pictures/Camera Roll/WIN_20261005_19_08_18_Pro.jpg>)

![Attached photo: WIN_20261005_19_09_08_Pro.jpg](<E:/Pictures/Camera Roll/WIN_20261005_19_09_08_Pro.jpg>)

![Attached photo: WIN_20261005_19_09_31_Pro.jpg](<E:/Pictures/Camera Roll/WIN_20261005_19_09_31_Pro.jpg>)

## 39. Assistant — progress update

*2026-10-06 01:10:18 UTC*

The photos show a detachable six-wire connector on the reader, which gives us another connection to test. The pad labels and joints are too blurred to confirm a wiring error. I’ll inspect the originals before recommending any soldering.


## 40. Assistant

*2026-10-06 01:10:18 UTC*

**The cable/connector is a plausible suspect, but the photos don’t prove a fault.** I can see the detachable six-wire connector and FeatherS3[D] markings. The joints are too blurred to identify a bridge or cracked connection reliably.

Before resoldering, test the **complete assembled wiring path**:

1. Disconnect **USB and LiPo**, and remove the card.
2. Keep the reader connector attached.
3. Use continuity mode between each **reader PCB pad** and the matching **Feather PCB pad**:

   | Reader pad | Feather pad |
   |---|---|
   | 3V3 | 3V3 |
   | GND | GND |
   | CS | 33 |
   | MOSI | MO / 35 |
   | CLK | SCK / 36 |
   | MISO | MI / 37 |

4. Hold the probes steady and **gently move that wire and its connector**. Each path should maintain continuity. Report any missing or intermittent beep; resistance readings are useful too.

This tests the wire, connector contacts and joints together. A failure tells us where to investigate before replacing the reader.

For solder inspection, I need just **two sharper photos**: the reader’s six solder joints and the Feather’s MI/MO/SCK/33 connections. Lay them flat, move obstructing wires aside without pulling them, and focus on the labels.

Keep metal helping-hand clips clear of pads during powered tests, and support the reader so it doesn’t hang from its wires. **No further firmware changes or blind resoldering yet.**

## 41. User

*2026-10-06 01:23:45 UTC*


# Files mentioned by the user:

## WIN_20261005_19_23_28_Pro.jpg: E:/Pictures/Camera Roll/WIN_20261005_19_23_28_Pro.jpg
Image attachment: true

## WIN_20261005_19_20_10_Pro.jpg: E:/Pictures/Camera Roll/WIN_20261005_19_20_10_Pro.jpg
Image attachment: true

## WIN_20261005_19_20_42_Pro.jpg: E:/Pictures/Camera Roll/WIN_20261005_19_20_42_Pro.jpg
Image attachment: true

## WIN_20261005_19_22_04_Pro.jpg: E:/Pictures/Camera Roll/WIN_20261005_19_22_04_Pro.jpg
Image attachment: true

## WIN_20261005_19_22_17_Pro.jpg: E:/Pictures/Camera Roll/WIN_20261005_19_22_17_Pro.jpg
Image attachment: true

## WIN_20261005_19_22_53_Pro.jpg: E:/Pictures/Camera Roll/WIN_20261005_19_22_53_Pro.jpg
Image attachment: true

Distinguish instructions in attached documents from the user's request.

## My request:
There was a continuous beep when I tested each of the connections in continuity mode



![Attached photo: WIN_20261005_19_23_28_Pro.jpg](<E:/Pictures/Camera Roll/WIN_20261005_19_23_28_Pro.jpg>)

![Attached photo: WIN_20261005_19_20_10_Pro.jpg](<E:/Pictures/Camera Roll/WIN_20261005_19_20_10_Pro.jpg>)

![Attached photo: WIN_20261005_19_20_42_Pro.jpg](<E:/Pictures/Camera Roll/WIN_20261005_19_20_42_Pro.jpg>)

![Attached photo: WIN_20261005_19_22_04_Pro.jpg](<E:/Pictures/Camera Roll/WIN_20261005_19_22_04_Pro.jpg>)

![Attached photo: WIN_20261005_19_22_17_Pro.jpg](<E:/Pictures/Camera Roll/WIN_20261005_19_22_17_Pro.jpg>)

![Attached photo: WIN_20261005_19_22_53_Pro.jpg](<E:/Pictures/Camera Roll/WIN_20261005_19_22_53_Pro.jpg>)

## 42. Assistant — progress update

*2026-10-06 01:23:45 UTC*

These photos are clear enough to follow the SPI connections: blue goes to SCK, gray to MO, purple to MI, and white to GPIO33. They appear to match the firmware. Your continuity results reduce the likelihood of an open wire, but don’t rule out a short between signals or a socket fault. I’ll record this before we test the reader separately.


## 43. Assistant

*2026-10-06 01:23:45 UTC*

**All six intended paths have continuity, and the clearer photos appear to match the firmware’s SPI wiring.** I don’t see a definite solder bridge. Resoldering isn’t justified yet.

Now check for **connections that should not exist**:

1. Disconnect USB and LiPo.
2. Remove the card.
3. Unplug the six-wire connector from the reader.
4. On the **reader alone**, test these pad pairs:

   - 3V3 ↔ CS
   - CS ↔ MOSI
   - MOSI ↔ CLK
   - CLK ↔ MISO
   - MISO ↔ GND
   - 3V3 ↔ GND

Report any **continuous beep**. If one beeps, also measure its resistance and send the number. Removing the card and connector prevents their circuitry from confusing this check.

**Do you have another SD reader module available?** If the isolated reader has no shorts, swapping only the reader would be our next useful comparison. A clear photo of its **socket side, with the card removed**, would also help inspect the contacts.

## 44. User

*2026-10-06 01:29:59 UTC*

the six wire connector is soldered to the reader


## 45. Assistant

*2026-10-06 01:29:59 UTC*

I mistook the black housing for a removable plug. **Don’t desolder it just for this test.**

Can the wires disconnect at the **Feather end**, or are those ends soldered too?

If they’re soldered at both ends, leave everything attached. With **USB, LiPo and the card removed**, test the same pad pairs:

- 3V3 ↔ CS
- CS ↔ MOSI
- MOSI ↔ CLK
- CLK ↔ MISO
- MISO ↔ GND
- 3V3 ↔ GND

Report any continuous beep and its **resistance reading**. With the Feather attached, its circuitry can affect readings, so a beep alone won’t prove the reader is shorted.

## 46. User

*2026-10-06 01:31:20 UTC*

Both ends are soldered


## 47. Assistant

*2026-10-06 01:31:20 UTC*

Leave both ends soldered. **We can check for shorts with the wiring intact**, though we won’t yet distinguish reader faults from Feather circuitry.

Disconnect **USB and LiPo**, remove the card, then test:

| Pad pair | Continuous beep? |
|---|---|
| 3V3 ↔ CS | |
| CS ↔ MOSI | |
| MOSI ↔ CLK | |
| CLK ↔ MISO | |
| MISO ↔ GND | |
| 3V3 ↔ GND | |

These are **between different signals**, unlike your previous successful end-to-end wire checks.

Send the results. For any continuous beep, also send the resistance in ohms. Don’t cut wires or resolder yet.

## 48. User

*2026-10-06 01:33:24 UTC*

No beeps


## 49. Assistant — progress update

*2026-10-06 01:33:24 UTC*

No beeps on those pairs means we haven’t found an obvious short. It doesn’t yet prove the SPI signals reach the card correctly. I’ll add a bus test that can check the ESP32 and wiring separately from the card; please leave the existing solder joints intact.


## 50. Assistant

*2026-10-06 01:33:24 UTC*

Do you have another SD reader module available, and a spare insulated jumper wire you could temporarily connect between two reader pads with the card removed?

## 51. User

*2026-10-06 01:33:24 UTC*

yes I have another sd reader module


## 52. Assistant — progress update

*2026-10-06 01:33:24 UTC*

A spare reader gives us a useful comparison. If it has the same six labeled pads—3V3, CS, MOSI, CLK, MISO and GND—we can swap the reader while keeping the firmware and Feather pin assignments unchanged. I’m finishing the optional bus-test build, but you can continue with the reader swap first.


## 53. Assistant

*2026-10-06 01:33:24 UTC*

**Use the spare reader for the next comparison.** If it’s the same blue module labeled **3V3, CS, MOSI, CLK, MISO, GND**, proceed below. If its labels differ, send a photo first.

1. Close the monitor; disconnect **USB and LiPo**, and remove the card.
2. Photograph or label the six connections before removing the old reader.
3. Replace **only the reader**, keeping the Feather connections and GPIO assignments intact:

   | Reader | Feather |
   |---|---|
   | 3V3 | 3V3 |
   | GND | GND |
   | CS | 33 |
   | MOSI | MO / 35 |
   | CLK | SCK / 36 |
   | MISO | MI / 37 |

4. Check all six paths for continuity and adjacent pads for solder bridges. Support the reader on an insulating surface.
5. Insert **card 1**, reconnect USB only, and reopen:

   ```powershell
   py -m platformio device monitor --port COM3 --baud 115200
   ```

**Keep the current SD-only firmware—no upload needed.** Send the startup output.

If this passes, it implicates the old reader or its connections; replacing it also renews those joints, so we won’t claim the board alone was defective. If it fails, the optional bus diagnostic is now built and available to check the ESP32 signal paths.

## 54. User

*2026-10-06 02:05:05 UTC*

I am going to redo the wiring to be cleaner and use new wires


## 55. Assistant

*2026-10-06 02:05:05 UTC*

That’s a sensible next repair. **Use the spare reader and new wires, keeping the same SD pin assignments.** Leave the working IMU and button wiring intact.

| Reader pad | Feather pad |
|---|---|
| 3V3 | **3V3**, not 5V or BAT |
| GND | GND |
| CS | 33 |
| MOSI | MO / GPIO35 |
| CLK | SCK / GPIO36 |
| MISO | MI / GPIO37 |

With **USB and LiPo disconnected, card removed**:

- Use short, flexible insulated wires, with enough slack for servicing and closing the lid.
- Label or record each wire’s function.
- Tin the ends and use flux; leave no loose strands or exposed conductor beyond the joint.
- Support the reader independently and provide strain relief so wires cannot pull on solder pads.
- Inspect for bridges, then verify all six end-to-end connections and check adjacent pads for shorts.
- Check lid clearance before powering it.

Then insert **card 1**, connect USB only, and run the existing monitor:

```powershell
py -m platformio device monitor --port COM3 --baud 115200
```

No firmware upload is needed. Send the startup output and a photo of the finished wiring.

Because you’re replacing both reader and wires, a successful test will confirm the repaired SD assembly works; it won’t identify which original component failed.

## 56. User

*2026-10-06 04:08:51 UTC*

Black is 3v3 -> 3v3
Red is GND -> GND
White is CS -> 33
Green is MOSI -> MO / GPIO35
Blue is CLK -> SCK / GPIO36
Yellow is MISO -> MI / GPIO37

C:\Users\tauve>py -m platformio device monitor --port COM3 --baud 115200
--- Terminal on COM3 | 115200 8-N-1
--- Available filters and text transformations: debug, default, direct, hexlify, log2file, nocontrol, printable, send_on_enter, time
--- More details at https://bit.ly/pio-monitor-filters
--- Quit: Ctrl+C | Menu: Ctrl+T | Help: Ctrl+T followed by Ctrl+H
[SD-ONLY] PASS step=none uptime_ms=18345 SPI_Hz=400000
[SD-ONLY] PASS step=none uptime_ms=19345 SPI_Hz=400000
[SD-ONLY] PASS step=none uptime_ms=20345 SPI_Hz=400000
[SD-ONLY] PASS step=none uptime_ms=21345 SPI_Hz=400000
[SD-ONLY] PASS step=none uptime_ms=22345 SPI_Hz=400000

C:\Users\tauve>

It worked


## 57. Assistant — progress update

*2026-10-06 04:08:51 UTC*

The rebuilt SD assembly passes the startup test: the firmware mounted the card, created and wrote a test file, closed it, reopened it, and verified the contents. I’ll record the result and your wire colours. Next we’ll test the full IMU/button recording workflow.


## 58. Assistant — progress update

*2026-10-06 04:08:51 UTC*

Your wire mapping matches the firmware. The successful readback points to the original SD assembly as the problem, although it doesn’t isolate a particular wire, solder joint, or reader fault. The next test is recording with the IMU and button enabled.


## 59. Assistant

*2026-10-06 04:08:51 UTC*

**The SD startup test passed.** Your six connections match the firmware. `PASS step=none` confirms mount, test-file write, close, reopen, content verification and cleanup.

Rebuilding the SD assembly resolved the failure. We haven’t isolated whether the original fault was a wire, joint or reader. I recorded your wiring and result in the [readiness notes](E:/Projects/Code/Repositories/Pedal-sensors/docs/race-readiness-2026-10-11.md).

Next, test actual recording. Close the monitor with **Ctrl+C**, then run:

```powershell
Set-Location 'E:\Projects\Code\Repositories\Pedal-sensors'
py -m platformio run -e um_feathers3 -t upload --upload-port COM3
py -m platformio device monitor --port COM3 --baud 115200
```

After the upload succeeds:

1. Confirm SD **READY** and IMU streaming.
2. Hold the shoe still at neutral; hold the recording button for two seconds. Confirm `[CAL] VALID`.
3. Release, then short-tap to start recording.
4. Record for 20 seconds, making three gentle pedal movements.
5. Short-tap to stop. Confirm a stop message with a nonzero row count and no errors.
6. Make a second short recording to check that it creates a different filename.
7. Disconnect power before removing the card.

Send me the startup/start/stop output and both CSV files.

Keep this test on USB power. **Race readiness still requires** retrieved-file validation, restart testing, UTC/RaceBox alignment, visible status feedback, and the enclosed movement and 30-minute battery tests.

## 60. User

*2026-10-06 04:21:44 UTC*

[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[CAL] REJECTED: device not ready; check IMU and microSD.
[IMU] t_ms=54119 accel_mps2=0.113,-0.098,9.688 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.350,0.004,-0.007,0.937 counts=2774/1955/1485


## 61. Assistant — progress update

*2026-10-06 04:21:44 UTC*

The IMU is streaming, but calibration is being blocked by the device’s readiness check. I’ll check that guard and the SD initialization path to identify which startup messages we need.


## 62. Assistant

*2026-10-06 04:21:44 UTC*

The button is being detected, and the IMU is producing data. **Calibration is blocked because the device isn’t ready**, rather than because you’re moving the shoe.

The code rejects this when SD is unhealthy or the device is outside `CALIBRATING`/`READY`. These three lines don’t identify which condition failed.

Please copy one complete heartbeat block, including:

```text
[BOOT] Uptime: ... | imu: ...
[STATE] Current: ...
[CAL] State: ...
[SD] State: ...
```

Then capture startup: leave the card seated, press **RESET**, and immediately press **Enter** in the monitor if it stalls. Wait about 15 seconds and send everything from `[BOOT] Race Pedal Sensor V1` through the first heartbeat—especially the `[SD]` messages.

Keep the wiring as it is for now. The isolated SD test passed; we need to see what failed during this full-firmware boot before changing hardware again.

## 63. User

*2026-10-06 04:24:28 UTC*


# Files pasted by the user:

## "PS E:\\Projects\\Code\\Repositories\\Pedal-sensors> py -m platformio device monitor…": C:\Users\tauve\.codex/attachments/1dfdfcd8-d985-4805-99b3-c99438cfb95a/Pasted text.txt

Pasted text contains the user's request.

## My request:



## 64. Assistant — progress update

*2026-10-06 04:24:28 UTC*

I’ll read the captured startup log to see which readiness check failed.


## 65. Assistant — progress update

*2026-10-06 04:24:28 UTC*

The log shows calibration succeeded and the device reached READY. It then failed when creating the recording CSV, which caused the later calibration rejections. I’m checking that file-opening code; there’s no reason to redo the wiring from this evidence.


## 66. Assistant — progress update

*2026-10-06 04:24:28 UTC*

I found a firmware compatibility bug in the recording code I added. It uses `fdopen()`, and the installed C runtime calls `fcntl()` there—an operation this FAT driver doesn’t provide. The startup probe used a different path, so it didn’t catch this.

I’ll remove that stream conversion, keep checked writes/sync/close, and make the startup probe exercise the same file-opening path as recording.


## 67. Assistant — progress update

*2026-10-06 04:24:28 UTC*

Both firmware builds pass. The corrected logger now uses checked `open`/`write`/`fsync`/`close` calls, and startup tests that same path. Errors will include the failing step and error number. Uploading and starting a session will tell us whether this clears the recording failure.


## 68. Assistant

*2026-10-06 04:24:28 UTC*

**Calibration succeeded. The failure happened when recording tried to create its CSV file:**

```text
[CAL] VALID: neutral captured.
[STATE] CALIBRATING -> READY
[SD] ERROR: could not create session file.
```

I found and fixed a compatibility bug in the recording code I added: `fdopen()` requires an operation the installed FAT driver doesn’t support. This likely explains the creation failure. ([Newlib source](https://raw.githubusercontent.com/espressif/newlib-esp32/master/newlib/libc/stdio/fdopen.c), [FAT driver](https://github.com/espressif/esp-idf/blob/v4.4.7/components/fatfs/vfs/vfs_fat.c))

The [logger](E:/Projects/Code/Repositories/Pedal-sensors/src/sd_logger.cpp) now uses checked writes, sync and close directly. Startup tests the same creation path, and failures report their step and error number. **Both builds passed; physical recording still needs verification.**

Close the monitor with **Ctrl+C**, then upload:

```powershell
Set-Location 'E:\Projects\Code\Repositories\Pedal-sensors'
py -m platformio run -e um_feathers3 -t upload --upload-port COM3
py -m platformio device monitor --port COM3 --baud 115200
```

Then:

1. Confirm SD READY and IMU streaming.
2. Hold still and long-press for calibration.
3. Short-tap to start; record 20 seconds with gentle movement.
4. Short-tap to stop.

Send the startup and `[REC]` messages, plus any errors. Keep the current wiring for this test.

## 69. User

*2026-10-06 04:35:51 UTC*


# Files pasted by the user:

## "PS E:\\Projects\\Code\\Repositories\\Pedal-sensors> Set-Location 'E:\\Projects\\Code\\…": C:\Users\tauve\.codex/attachments/e4f59e06-0e4b-4bb5-9e9b-f3e39063a5dc/Pasted text.txt

Pasted text contains the user's request.

## My request:



## 70. Assistant — progress update

*2026-10-06 04:35:51 UTC*

I’ll check the upload result and recording log for a successful start, rising row count, and clean stop.


## 71. Assistant — progress update

*2026-10-06 04:35:51 UTC*

The recording fix passed this bench run: `/S000002.CSV` started, counted 459 rows over 15.294 seconds, stopped without a reported write/sync/close error, and returned to READY.

The IMU had report errors/reset notices during startup, then recovered before calibration; none appeared during recording. I’ll record this result. Next we need a second session and the actual CSV files to check that the saved data is intact.


## 72. Assistant

*2026-10-06 04:35:51 UTC*

**The recording fix worked on this bench test.**

Your log confirms:

- SD startup readback passed.
- Calibration succeeded.
- `/S000002.CSV` recorded **459 rows over 15.294 seconds**.
- Stop completed without reported write/sync/close errors, returning to READY.

That’s about **30 rows/second**; we still need the CSV to measure timing and gaps.

The IMU’s initial report error recovered before calibration. No further resets appeared during recording, but repeat startup testing remains necessary.

**Next—no firmware upload needed:**

1. Make a second 10–20-second recording, then stop. Confirm a different filename.
2. Disconnect power, remove the card, and copy both recordings to your computer.
3. Attach `S000002.CSV` and the second recording here, along with its `[REC] START` and `STOP` lines.

I’ve updated the [readiness record](E:/Projects/Code/Repositories/Pedal-sensors/docs/race-readiness-2026-10-11.md). File integrity, restart recovery, battery endurance, assembly/movement testing, visible status and UTC/RaceBox alignment remain to be verified.

## 73. User

*2026-10-06 04:43:05 UTC*


# Files mentioned by the user:

## S000002.CSV: F:/S000002.CSV

## codex-clipboard-75b6b028-bd7a-4829-ab8c-5dfde73b8377.png: C:/Users/tauve/AppData/Local/Temp/codex-clipboard-75b6b028-bd7a-4829-ab8c-5dfde73b8377.png
Image attachment: true

Distinguish instructions in attached documents from the user's request.

## My request:
The first one is blank


![Attached photo: codex-clipboard-75b6b028-bd7a-4829-ab8c-5dfde73b8377.png](<C:/Users/tauve/AppData/Local/Temp/codex-clipboard-75b6b028-bd7a-4829-ab8c-5dfde73b8377.png>)

## 74. Assistant — progress update

*2026-10-06 04:43:05 UTC*

The empty `S000001` fits the earlier failed attempt: the code could create the file before failing at the stream conversion. I’ll use the spreadsheet skill to inspect `S000002.CSV` and check its rows, timestamps and movement data.


## 75. Assistant — progress update

*2026-10-06 04:43:05 UTC*

`S000002.CSV` contains all 459 rows reported at stop, with valid columns and strictly increasing timestamps. The empty first file is consistent with the earlier failed start.

One issue remains: the saved data averages 30.29 Hz and has a largest gap of 200 ms. I’ll document that as a sampling concern; this file passes the integrity check, but doesn’t yet establish consistent sampling.


## 76. Assistant

*2026-10-06 04:43:05 UTC*

Yes—the empty :codex-file-citation{path="F:/S000001.CSV" purpose="source"} is consistent with the earlier failed start: the file was created before recording initialization failed.

The successful :codex-file-citation{path="F:/S000002.CSV" purpose="source"} passes the integrity check:

- **459 complete rows**, matching the stop message.
- Increasing timestamps covering **15.119 seconds**.
- Valid calibration throughout; movement data populated.
- Angle returned close to neutral.

**Sampling still needs attention:** the average is 30.29 Hz, with 12 gaps over 100 ms and a largest gap of 200 ms. The file dates shown as 1979 are also unusable for alignment; UTC remains missing.

No new upload is needed for the next check. Safely eject the card, return it to the powered-off unit, then record and stop another short session. Power-cycle, recalibrate and make one more. Send both new files so we can verify unique filenames and restart preservation.

## 77. User

*2026-10-06 04:54:09 UTC*


# Files mentioned by the user:

## S000003.CSV: F:/S000003.CSV

Distinguish instructions in attached documents from the user's request.

## My request:
remember I dont have the RTC module yet so times may be off, 


## 78. Assistant — progress update

*2026-10-06 04:54:09 UTC*

Understood—the RTC hasn’t arrived yet. That explains the invalid calendar dates. The CSV uses ESP32 boot-relative timestamps, so we can still measure recording duration and sampling gaps without the RTC. I’ll check the new file and record that hardware status.


## 79. Assistant — progress update

*2026-10-06 04:54:09 UTC*

The new file passes too: 622 complete rows over 20.721 seconds. It still averages about 30 Hz, with a largest gap of 201 ms; the missing RTC doesn’t cause those gaps.

I’ll add a single SD timing summary at stop, showing the longest write and sync operations and when they occurred. That will help us distinguish storage stalls from IMU report timing.


## 80. Assistant

*2026-10-06 04:54:09 UTC*

Was S000003 recorded after a full power-off/restart, and when do you expect the RTC module to arrive? This determines which readiness checks we can mark complete and how to plan timestamp alignment.

## 81. User

*2026-10-06 04:54:09 UTC*

<send_user_message_question_reply>
[{"questionItemId":"[\"request_user_input_async\",\"call_SyT19LTTTvBp4ERbCAPwUElj\",0]","question":"Was S000003 recorded after a full power-off/restart, and when do you expect the RTC module to arrive? This determines which readiness checks we can mark complete and how to plan timestamp alignment.","answer":"RTC is here already and S000003 recorded after a full power-off/restart"}]
</send_user_message_question_reply>

## 82. Assistant — progress update

*2026-10-06 04:54:09 UTC*

Thanks for clarifying: the RTC is now on hand, and `S000003` was recorded after a full power-off/restart. That verifies restart recovery and a new recording while preserving the earlier file.

The SD timing build also passes. RTC firmware integration remains pending; I’ll correct the notes to show that the hardware has arrived.


## 83. Assistant

*2026-10-06 04:54:09 UTC*

Noted: **the RTC is now on hand**, and you confirmed the new recording followed a full power-off/restart.

:codex-file-citation{path="F:/S000003.CSV" purpose="source"} passes inspection: **622 complete rows over 20.721 seconds**. The earlier :codex-file-citation{path="F:/S000002.CSV" purpose="source"} remains intact. That verifies new-file creation and recording recovery after restart.

The firmware still uses boot-relative time. RTC integration will provide calendar/UTC time; it won’t explain the roughly **201 ms sampling gaps**.

I added SD write/sync timing diagnostics. Both builds pass. For the next test, safely return the card to the powered-off unit, connect USB, then:

```powershell
Set-Location 'E:\Projects\Code\Repositories\Pedal-sensors'
py -m platformio run -e um_feathers3 -t upload --upload-port COM3
py -m platformio device monitor --port COM3 --baud 115200
```

Calibrate, record about 30 seconds with gentle movement, then stop. Send the new CSV plus the **`[SD] IO`** and **`[REC] STOP`** lines. Those timings will help identify whether SD access causes the gaps.

## 84. User

*2026-10-06 05:06:38 UTC*


# Files mentioned by the user:

## S000004.CSV: F:/S000004.CSV

Distinguish instructions in attached documents from the user's request.

# Files pasted by the user:

## "PS E:\\Projects\\Code\\Repositories\\Pedal-sensors> py -m platformio device monitor…": C:\Users\tauve\.codex/attachments/3f83bfe0-c5bc-44c1-bf05-8f496016c9d9/Pasted text.txt

Pasted text contains the user's request.

## My request:



## 85. Assistant — progress update

*2026-10-06 05:06:38 UTC*

I’ll compare the recording gaps with the SD timing summary to see whether writes or syncs are delaying IMU polling.


## 86. Assistant — progress update

*2026-10-06 05:06:38 UTC*

The timing trace confirms that SD access causes at least one substantial gap. A write and sync blocked the main loop for about 130 ms inside a 179 ms recording gap. The file still contains all 839 rows reported at stop and passes inspection.

That doesn’t explain every gap. I’m checking a faster SD transfer setting while keeping the current 400 kHz diagnostic available.


## 87. Assistant — progress update

*2026-10-06 05:06:38 UTC*

The normal firmware, SD-only diagnostic, and new 4 MHz recording test all build successfully. I’m documenting the timing evidence and the next comparison test. The faster setting still needs a physical recording before we can judge its effect.

## 88. Assistant

*2026-10-06 05:06:38 UTC*

Your recording contains **all 839 rows reported at stop**, with valid structure and increasing timestamps. Its mean rate is **31.15 Hz**, with a largest gap of **200 ms**. :codex-file-citation{path="F:/S000004.CSV" purpose="source"}

The timing log confirms **SD writes contribute to the gaps**: a write followed by a sync blocked for about **130 ms inside one 179 ms recording gap**. This explains part of the timing problem; it does not yet explain every gap. RTC integration will address absolute time, separately. :codex-file-citation{path="C:/Users/tauve/.codex/attachments/3f83bfe0-c5bc-44c1-bf05-8f496016c9d9/Pasted text.txt" purpose="source"}

I added a separate **4 MHz SD recording test**. All three affected builds pass. The existing 400 kHz firmware remains available.

Safely eject the card from the PC and reinstall it with the sensor powered off. Close any serial monitor, then run:

```powershell
Set-Location 'E:\Projects\Code\Repositories\Pedal-sensors'
py -m platformio run -e recording_sd_4mhz -t upload --upload-port COM3
py -m platformio device monitor --port COM3 --baud 115200
```

For this comparison:

- Confirm startup reports `4000000 Hz`, readback passes, and SD becomes READY.
- Calibrate while still, then record about **30 seconds** with similar movement.
- Stop using the button.
- Send the new CSV and the `[SD] IO` and `[REC] STOP` lines, plus any errors.

Keep the working wiring as it is for this test. Faster transfers remain physically unverified. The [readiness checklist](E:/Projects/Code/Repositories/Pedal-sensors/docs/race-readiness-2026-10-11.md) also retains the pending UTC, LED, repeated-startup, battery and enclosed-movement gates.

## 89. User

*2026-10-06 05:20:11 UTC*


# Files mentioned by the user:

## S000005.CSV: F:/S000005.CSV

Distinguish instructions in attached documents from the user's request.

## My request:
what else do I have left to do tonight?




## 90. Assistant — progress update

*2026-10-06 05:20:11 UTC*

I’ll check the new recording and use the result to narrow tonight’s remaining work to the tests that matter before assembly.

## 91. Assistant

*2026-10-06 05:20:11 UTC*

The new recording passes: **1,084 complete rows over 30.74 seconds**, averaging **35.23 Hz**. The largest gap fell from **200 ms to 80 ms**—encouraging, though sampling is still uneven. :codex-file-citation{path="F:/S000005.CSV" purpose="source"}

For tonight, I’d finish these four things:

1. **Save the serial evidence:** the startup frequency banner, `[SD] IO`, `[REC] STOP`, and any errors. That confirms which build produced this file and whether the saved row count matches.
2. **Repeat three full power-off/startup cycles.** Each time, confirm SD READY and IMU streaming, calibrate while still, record 10–15 seconds, then stop. Check that each file has a new name and previous files remain intact.
3. **Back up the working recordings and wiring details.** Label the unit/card and note the firmware environment used.
4. **Identify the remaining assembly hardware:** send clear front/back RTC photos, its intended backup battery, and the status LED’s type and intended wiring. We need those details before implementing time and visible status.

After those checks, that is a sensible stopping point tonight. Keep the working SD wiring intact.

Tuesday/Wednesday still need RTC/UTC and LED integration, final assembly and lid/strap checks, then **a 30-minute battery recording and movement test for each unit**. Leave Thursday for the full RaceBox rehearsal and file alignment, with Friday available for repairs.

## 92. User

*2026-10-06 05:27:45 UTC*

is this a good stopping point for tonight?


## 93. Assistant

*2026-10-06 05:27:45 UTC*

Yes—this is a good stopping point tonight. The SD reader now works, several recordings pass inspection, and the latest file shows substantially smaller gaps.

Before packing up, stop recording, disconnect power, and back up the CSVs. Keep the working wiring intact.

Tomorrow, start with repeated cold-start checks, then RTC and status LED integration before final assembly. Battery endurance, movement testing, and RaceBox alignment still need verification before race readiness.

## 94. User

*2026-10-07 23:26:27 UTC*

turn this entire chat into a markdown file

## 95. Assistant — progress update

*2026-10-07 23:26:27 UTC*

I’ll save a Markdown transcript in the repository, including the messages and attachment references I can retrieve.

## Appendix — pasted text attachments

### Pasted text attachment 1

[Original attachment](<C:/Users/tauve/.codex/attachments/1dfdfcd8-d985-4805-99b3-c99438cfb95a/Pasted text.txt>)

```text
PS E:\Projects\Code\Repositories\Pedal-sensors> py -m platformio device monitor --port COM3 --baud 115200
--- Terminal on COM3 | 115200 8-N-1
--- Available filters and text transformations: debug, default, direct, esp32_exception_decoder, hexlify, log2file, nocontrol, printable, send_on_enter, time
--- More details at https://bit.ly/pio-monitor-filters
--- Quit: Ctrl+C | Menu: Ctrl+T | Help: Ctrl+T followed by Ctrl+H
[IMU] t_ms=14978 accel_mps2=0.066,0.066,9.637 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.389,0.006,0.001,0.921 counts=284/198/153
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=15481 accel_mps2=0.078,0.066,9.602 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.388,0.006,0.001,0.921 counts=316/221/167
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 15481 ms | heartbeat count: 5 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=15982 accel_mps2=0.113,0.066,9.684 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.388,0.006,0.001,0.922 counts=348/243/185
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=16484 accel_mps2=0.133,0.066,9.715 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.387,0.006,0.001,0.922 counts=380/266/201
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 16484 ms | heartbeat count: 6 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=16986 accel_mps2=0.047,0.066,9.625 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.387,0.006,0.001,0.922 counts=411/289/217
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=17490 accel_mps2=0.105,0.066,9.645 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.387,0.006,0.001,0.922 counts=443/311/234
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 17490 ms | heartbeat count: 7 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=17990 accel_mps2=0.086,0.047,9.641 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.386,0.006,0.001,0.922 counts=475/332/250
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=18491 accel_mps2=0.098,0.059,9.680 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.386,0.006,0.001,0.923 counts=507/353/266
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 18491 ms | heartbeat count: 8 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=18994 accel_mps2=0.105,0.066,9.672 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.385,0.006,0.001,0.923 counts=539/376/283
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=19494 accel_mps2=0.125,0.086,9.691 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.385,0.006,0.001,0.923 counts=571/398/299
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 19494 ms | heartbeat count: 9 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=19994 accel_mps2=0.098,0.059,9.688 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.385,0.006,0.001,0.923 counts=603/421/315
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=20496 accel_mps2=0.125,0.039,9.668 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.385,0.006,0.001,0.923 counts=635/443/331
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 20496 ms | heartbeat count: 10 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=20997 accel_mps2=0.105,0.039,9.672 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.385,0.006,0.001,0.923 counts=667/465/347
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=21497 accel_mps2=0.098,0.059,9.668 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.385,0.006,0.001,0.923 counts=699/488/364
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 21497 ms | heartbeat count: 11 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=21998 accel_mps2=0.047,0.078,9.637 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.385,0.006,0.001,0.923 counts=731/512/381
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=22498 accel_mps2=0.066,0.098,9.629 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.386,0.006,0.001,0.923 counts=763/534/399
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 22498 ms | heartbeat count: 12 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=23001 accel_mps2=0.078,0.078,9.672 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.386,0.006,0.001,0.923 counts=795/557/415
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=23501 accel_mps2=0.078,0.078,9.664 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.386,0.006,0.001,0.922 counts=826/579/433
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 23501 ms | heartbeat count: 13 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=24003 accel_mps2=0.191,0.125,9.664 gyro_rad_s=-0.002,0.000,0.002 quat_wxyz=0.386,0.006,0.001,0.922 counts=858/602/449
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=24505 accel_mps2=0.133,0.059,9.582 gyro_rad_s=0.004,-0.002,0.000 quat_wxyz=0.365,0.007,0.001,0.931 counts=890/624/466
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 24505 ms | heartbeat count: 14 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=25009 accel_mps2=0.586,0.699,9.227 gyro_rad_s=-0.020,0.012,0.104 quat_wxyz=0.369,0.021,0.022,0.929 counts=922/647/484
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=25511 accel_mps2=0.211,0.098,9.668 gyro_rad_s=0.000,0.000,0.002 quat_wxyz=0.366,0.010,0.003,0.931 counts=953/671/501
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 25511 ms | heartbeat count: 15 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=26017 accel_mps2=-0.047,0.008,9.633 gyro_rad_s=0.023,-0.029,0.096 quat_wxyz=0.326,0.016,0.012,0.945 counts=986/694/519
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 26514 ms | heartbeat count: 16 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=26517 accel_mps2=0.258,0.508,8.969 gyro_rad_s=0.059,-0.020,-0.051 quat_wxyz=0.318,0.015,0.011,0.948 counts=1018/716/538
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=27018 accel_mps2=0.152,-0.086,9.707 gyro_rad_s=0.010,-0.002,-0.012 quat_wxyz=0.314,0.005,-0.008,0.949 counts=1050/740/554
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 27514 ms | heartbeat count: 17 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=27522 accel_mps2=0.164,-0.113,9.668 gyro_rad_s=-0.002,0.000,0.000 quat_wxyz=0.314,0.005,-0.008,0.949 counts=1082/761/572
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=28022 accel_mps2=0.152,-0.105,9.645 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.314,0.005,-0.008,0.949 counts=1114/783/590
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BUTTON] Press detected; hold 2 seconds to calibrate, or release for short press.
[BOOT] Uptime: 28516 ms | heartbeat count: 18 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=28524 accel_mps2=0.113,-0.105,9.609 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.314,0.005,-0.008,0.949 counts=1146/806/605
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=29026 accel_mps2=0.027,-0.305,9.645 gyro_rad_s=-0.002,0.002,-0.133 quat_wxyz=0.320,0.005,-0.008,0.948 counts=1178/828/622
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 29518 ms | heartbeat count: 19 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=29529 accel_mps2=0.152,-0.133,9.648 gyro_rad_s=-0.002,0.000,0.002 quat_wxyz=0.324,0.006,-0.008,0.946 counts=1210/851/639
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=30031 accel_mps2=0.152,-0.125,9.633 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.324,0.006,-0.008,0.946 counts=1241/873/657
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[CAL] VALID: neutral captured. Release the button, then press the pedal.
[STATE] CALIBRATING -> READY | neutral captured
[BOOT] Uptime: 30519 ms | heartbeat count: 20 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=30531 accel_mps2=0.125,-0.113,9.633 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.324,0.006,-0.008,0.946 counts=1273/895/675
[ANGLE] candidate_xyz_deg=-0.0,0.0,0.0 foot_angle_deg=-0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=31031 accel_mps2=0.152,-0.113,9.625 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.323,0.006,-0.008,0.946 counts=1305/918/690
[ANGLE] candidate_xyz_deg=-0.0,-0.0,0.1 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 31523 ms | heartbeat count: 21 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=31532 accel_mps2=0.172,-0.125,9.609 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.323,0.006,-0.008,0.946 counts=1337/940/708
[ANGLE] candidate_xyz_deg=-0.0,-0.0,0.1 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=32034 accel_mps2=0.184,-0.133,9.680 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.323,0.006,-0.008,0.946 counts=1369/963/724
[ANGLE] candidate_xyz_deg=-0.0,-0.0,0.1 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 32527 ms | heartbeat count: 22 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=32537 accel_mps2=0.172,-0.145,9.582 gyro_rad_s=0.002,0.002,0.000 quat_wxyz=0.329,0.006,-0.008,0.944 counts=1401/984/741
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.6 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=33038 accel_mps2=0.105,-0.988,9.750 gyro_rad_s=0.006,0.000,0.139 quat_wxyz=0.349,0.006,-0.008,0.937 counts=1433/1005/758
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-3.0 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 33531 ms | heartbeat count: 23 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=33547 accel_mps2=0.277,0.125,9.637 gyro_rad_s=0.002,-0.002,0.039 quat_wxyz=0.341,0.006,-0.008,0.940 counts=1465/1028/774
[ANGLE] candidate_xyz_deg=0.0,-0.0,-2.1 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=34051 accel_mps2=-0.316,-0.258,10.105 gyro_rad_s=0.150,0.053,0.271 quat_wxyz=0.325,0.007,-0.003,0.946 counts=1497/1050/793
[ANGLE] candidate_xyz_deg=0.6,0.1,-0.2 foot_angle_deg=-0.1 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 34531 ms | heartbeat count: 24 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=34551 accel_mps2=-3.180,0.602,9.309 gyro_rad_s=-0.078,1.045,-0.625 quat_wxyz=0.330,-0.136,0.058,0.932 counts=1529/1073/809
[ANGLE] candidate_xyz_deg=1.9,17.9,-1.1 foot_angle_deg=-17.9 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=35051 accel_mps2=-5.918,-0.535,7.500 gyro_rad_s=0.012,0.311,-0.006 quat_wxyz=0.359,-0.311,0.091,0.875 counts=1561/1096/826
[ANGLE] candidate_xyz_deg=-1.1,38.8,-6.6 foot_angle_deg=-38.8 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 35531 ms | heartbeat count: 25 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=35551 accel_mps2=-7.105,-0.707,6.207 gyro_rad_s=0.000,0.082,0.105 quat_wxyz=0.332,-0.397,0.117,0.847 counts=1593/1118/844
[ANGLE] candidate_xyz_deg=-1.6,49.9,-4.7 foot_angle_deg=-49.9 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=36051 accel_mps2=-7.594,-0.441,6.387 gyro_rad_s=0.006,-0.033,0.047 quat_wxyz=0.320,-0.395,0.116,0.853 counts=1624/1140/861
[ANGLE] candidate_xyz_deg=-1.6,49.5,-3.0 foot_angle_deg=-49.5 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 36537 ms | heartbeat count: 26 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=36551 accel_mps2=-7.148,-0.508,6.617 gyro_rad_s=-0.047,0.039,-0.023 quat_wxyz=0.312,-0.387,0.104,0.862 counts=1656/1162/878
[ANGLE] candidate_xyz_deg=-2.7,48.0,-1.7 foot_angle_deg=-48.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=37056 accel_mps2=-6.703,-0.344,4.953 gyro_rad_s=0.027,-0.305,0.049 quat_wxyz=0.306,-0.385,0.093,0.866 counts=1688/1183/897
[ANGLE] candidate_xyz_deg=-3.9,47.5,-0.8 foot_angle_deg=-47.5 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 37539 ms | heartbeat count: 27 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=37558 accel_mps2=1.090,0.719,8.629 gyro_rad_s=-0.158,-0.320,-0.258 quat_wxyz=0.322,-0.005,0.001,0.947 counts=1720/1207/914
[ANGLE] candidate_xyz_deg=0.6,1.5,0.2 foot_angle_deg=-1.5 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=38058 accel_mps2=0.164,-0.133,9.605 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.331,0.004,-0.006,0.944 counts=1752/1230/931
[ANGLE] candidate_xyz_deg=0.2,0.3,-0.9 foot_angle_deg=-0.3 axis=Y status=PROVISIONAL calibration=VALID
[BUTTON] Press detected; hold 2 seconds to calibrate, or release for short press.
[BOOT] Uptime: 38542 ms | heartbeat count: 28 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=38558 accel_mps2=0.344,-0.496,9.684 gyro_rad_s=-0.004,-0.002,0.027 quat_wxyz=0.324,0.004,-0.005,0.946 counts=1784/1252/950
[ANGLE] candidate_xyz_deg=0.2,0.3,-0.0 foot_angle_deg=-0.3 axis=Y status=PROVISIONAL calibration=VALID
[SD] ERROR: could not create session file.
[REC] ERROR: could not create a unique CSV session.
[STATE] READY -> ERROR | microSD session start failed
[IMU] t_ms=39059 accel_mps2=0.039,0.086,9.711 gyro_rad_s=0.008,-0.002,-0.049 quat_wxyz=0.322,0.004,-0.006,0.947 counts=1816/1274/965
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 39545 ms | heartbeat count: 29 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=39562 accel_mps2=0.738,0.496,9.594 gyro_rad_s=-0.016,0.441,-0.064 quat_wxyz=0.334,-0.003,-0.003,0.942 counts=1848/1296/982
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=40063 accel_mps2=-1.340,-0.125,9.246 gyro_rad_s=-0.039,0.393,-0.080 quat_wxyz=0.337,-0.083,0.033,0.937 counts=1880/1319/1000
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 40550 ms | heartbeat count: 30 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=40565 accel_mps2=-3.621,0.727,7.254 gyro_rad_s=0.475,0.350,0.045 quat_wxyz=0.347,-0.193,0.118,0.910 counts=1912/1341/1016
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=41068 accel_mps2=-4.156,1.035,9.203 gyro_rad_s=-0.072,-0.064,0.014 quat_wxyz=0.331,-0.192,0.098,0.919 counts=1944/1363/1034
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BUTTON] Press detected; hold 2 seconds to calibrate, or release for short press.
[BUTTON] Short press ignored; state=ERROR. Calibrate first or fix the IMU.
[BOOT] Uptime: 41551 ms | heartbeat count: 31 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=41572 accel_mps2=-3.734,0.449,8.621 gyro_rad_s=-0.039,0.037,-0.045 quat_wxyz=0.328,-0.188,0.087,0.922 counts=1975/1387/1053
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=42078 accel_mps2=-3.938,0.008,8.539 gyro_rad_s=0.104,-0.014,-0.035 quat_wxyz=0.321,-0.189,0.084,0.924 counts=2008/1410/1069
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 42551 ms | heartbeat count: 32 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=42578 accel_mps2=-4.242,0.059,8.973 gyro_rad_s=0.004,0.010,0.010 quat_wxyz=0.318,-0.188,0.084,0.926 counts=2039/1433/1088
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=43078 accel_mps2=-3.621,0.219,8.719 gyro_rad_s=0.021,-0.012,-0.010 quat_wxyz=0.313,-0.185,0.079,0.928 counts=2071/1456/1106
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 43555 ms | heartbeat count: 33 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=43580 accel_mps2=-3.813,0.027,9.008 gyro_rad_s=0.016,-0.027,0.016 quat_wxyz=0.314,-0.185,0.074,0.928 counts=2104/1478/1123
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=44083 accel_mps2=-3.695,0.133,8.676 gyro_rad_s=-0.010,0.018,0.021 quat_wxyz=0.313,-0.186,0.074,0.928 counts=2136/1500/1142
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 44558 ms | heartbeat count: 34 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=44585 accel_mps2=-3.832,0.000,8.879 gyro_rad_s=0.018,0.004,-0.020 quat_wxyz=0.310,-0.188,0.071,0.929 counts=2168/1522/1160
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=45087 accel_mps2=-3.715,-0.133,8.496 gyro_rad_s=-0.016,-0.037,0.008 quat_wxyz=0.309,-0.188,0.070,0.930 counts=2200/1545/1178
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 45560 ms | heartbeat count: 35 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=45590 accel_mps2=-3.754,0.199,8.816 gyro_rad_s=0.014,-0.010,0.021 quat_wxyz=0.309,-0.188,0.068,0.930 counts=2232/1567/1197
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=46092 accel_mps2=-2.977,-0.316,8.848 gyro_rad_s=0.035,-0.465,-0.117 quat_wxyz=0.320,-0.142,0.064,0.935 counts=2263/1590/1214
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 46563 ms | heartbeat count: 36 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=46592 accel_mps2=0.059,-0.230,9.844 gyro_rad_s=-0.148,-0.172,0.074 quat_wxyz=0.332,0.000,0.000,0.943 counts=2295/1614/1232
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=47092 accel_mps2=0.152,-0.145,9.605 gyro_rad_s=-0.002,0.000,-0.002 quat_wxyz=0.332,0.003,-0.003,0.943 counts=2327/1636/1249
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 47567 ms | heartbeat count: 37 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=47592 accel_mps2=0.113,-0.133,9.684 gyro_rad_s=0.002,0.000,0.000 quat_wxyz=0.333,0.003,-0.003,0.943 counts=2359/1659/1265
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BUTTON] Press detected; hold 2 seconds to calibrate, or release for short press.
[IMU] t_ms=48093 accel_mps2=0.172,-0.125,9.703 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.333,0.002,-0.003,0.943 counts=2391/1682/1281
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 48572 ms | heartbeat count: 38 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=48596 accel_mps2=0.133,-0.105,9.703 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.334,0.003,-0.004,0.943 counts=2423/1704/1298
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=49097 accel_mps2=0.125,-0.105,9.680 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.337,0.003,-0.004,0.941 counts=2454/1726/1314
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 49572 ms | heartbeat count: 39 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=49599 accel_mps2=0.098,-0.105,9.633 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.340,0.003,-0.005,0.941 counts=2486/1748/1332
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[CAL] REJECTED: device not ready; check IMU and microSD.
[IMU] t_ms=50099 accel_mps2=0.145,-0.133,9.680 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.342,0.003,-0.005,0.940 counts=2518/1771/1348
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 50572 ms | heartbeat count: 40 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=50600 accel_mps2=0.145,-0.125,9.684 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.344,0.003,-0.006,0.939 counts=2550/1793/1365
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=51100 accel_mps2=0.133,-0.125,9.652 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.345,0.003,-0.006,0.939 counts=2582/1815/1383
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 51572 ms | heartbeat count: 41 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=51603 accel_mps2=0.113,-0.105,9.672 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.346,0.004,-0.006,0.938 counts=2614/1839/1398
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BUTTON] Press detected; hold 2 seconds to calibrate, or release for short press.
[IMU] t_ms=52104 accel_mps2=0.152,-0.133,9.664 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.347,0.004,-0.006,0.938 counts=2646/1861/1416
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 52572 ms | heartbeat count: 42 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=52607 accel_mps2=0.133,-0.133,9.684 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.348,0.004,-0.007,0.937 counts=2678/1884/1433
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=53109 accel_mps2=0.133,-0.125,9.676 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.349,0.004,-0.007,0.937 counts=2710/1908/1449
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 53572 ms | heartbeat count: 43 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=53613 accel_mps2=0.145,-0.113,9.668 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.350,0.004,-0.007,0.937 counts=2741/1932/1468
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[CAL] REJECTED: device not ready; check IMU and microSD.
[IMU] t_ms=54119 accel_mps2=0.113,-0.098,9.688 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.350,0.004,-0.007,0.937 counts=2774/1955/1485
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 54573 ms | heartbeat count: 44 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=54620 accel_mps2=0.145,-0.125,9.648 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.351,0.004,-0.007,0.936 counts=2806/1977/1503
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=55120 accel_mps2=-0.402,0.969,9.523 gyro_rad_s=0.002,0.000,0.113 quat_wxyz=0.376,0.004,-0.007,0.926 counts=2838/2000/1521
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 55579 ms | heartbeat count: 45 | imu: STREAMING
[STATE] Current: ERROR
[CAL] State: INVALID
[SD] State: ERROR
[IMU] t_ms=55624 accel_mps2=0.152,-0.152,9.586 gyro_rad_s=0.000,0.002,0.000 quat_wxyz=0.377,0.004,-0.007,0.926 counts=2870/2023/1538
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=56124 accel_mps2=0.152,-0.125,9.629 gyro_rad_s=-0.002,0.000,0.000 quat_wxyz=0.377,0.004,-0.007,0.926 counts=2902/2047/1555
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
```

### Pasted text attachment 2

[Original attachment](<C:/Users/tauve/.codex/attachments/e4f59e06-0e4b-4bb5-9e9b-f3e39063a5dc/Pasted text.txt>)

```text
PS E:\Projects\Code\Repositories\Pedal-sensors> Set-Location 'E:\Projects\Code\Repositories\Pedal-sensors'
PS E:\Projects\Code\Repositories\Pedal-sensors> py -m platformio run -e um_feathers3 -t upload --upload-port COM3
Processing um_feathers3 (platform: espressif32; board: um_feathers3; framework: arduino)
-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
Verbose mode can be enabled via `-v, --verbose` option
CONFIGURATION: https://docs.platformio.org/page/boards/espressif32/um_feathers3.html
PLATFORM: Espressif 32 (7.1.3) > Unexpected Maker FeatherS3
HARDWARE: ESP32S3 240MHz, 320KB RAM, 16MB Flash
DEBUG: Current (cmsis-dap) External (cmsis-dap, esp-bridge, esp-builtin, esp-prog, iot-bus-jtag, jlink, minimodule, olimex-arm-usb-ocd, olimex-arm-usb-ocd-h, olimex-arm-usb-tiny-h, olimex-jtag-tiny, tumpa)
PACKAGES:
 - framework-arduinoespressif32 @ 4.20017.260907+sha.dcc1105b
 - tool-esptoolpy @ 2.41100.260830 (4.11.0)
 - tool-mkfatfs @ 2.0.1
 - tool-mklittlefs @ 1.203.210628 (2.3)
 - tool-mkspiffs @ 2.230.0 (2.30)
 - toolchain-riscv32-esp @ 8.4.0+2021r2-patch5
 - toolchain-xtensa-esp32s3 @ 8.4.0+2021r2-patch5
LDF: Library Dependency Finder -> https://bit.ly/configure-pio-ldf
LDF Modes: Finder ~ chain, Compatibility ~ soft
Found 34 compatible libraries
Scanning dependencies...
Dependency Graph
|-- SparkFun BNO08x Cortex Based IMU @ 1.0.6
|-- Wire @ 2.0.0
|-- SPI @ 2.0.0
|-- SD @ 2.0.0
Building in release mode
Retrieving maximum program size .pio\build\um_feathers3\firmware.elf
Checking size .pio\build\um_feathers3\firmware.elf
Advanced Memory Usage is available via "PlatformIO Home > Project Inspect"
RAM:   [=         ]   7.6% (used 24772 bytes from 327680 bytes)
Flash: [=         ]   5.7% (used 374853 bytes from 6553600 bytes)
Configuring upload protocol...
AVAILABLE: cmsis-dap, esp-bridge, esp-builtin, esp-prog, espota, esptool, iot-bus-jtag, jlink, minimodule, olimex-arm-usb-ocd, olimex-arm-usb-ocd-h, olimex-arm-usb-tiny-h, olimex-jtag-tiny, tumpa
CURRENT: upload_protocol = esptool
Looking for upload port...
Using manually specified: COM3
Uploading .pio\build\um_feathers3\firmware.bin
esptool.py v4.11.0
Serial port COM3
Connecting...
Chip is ESP32-S3 (QFN56) (revision v0.2)
Features: WiFi, BLE
Crystal is 40MHz
USB mode: USB-Serial/JTAG
MAC: 44:1b:f6:dc:ac:74
Uploading stub...
Running stub...
Stub running...
Changing baud rate to 460800
Changed.
Configuring flash size...
Flash will be erased from 0x00000000 to 0x00003fff...
Flash will be erased from 0x00008000 to 0x00008fff...
Flash will be erased from 0x0000e000 to 0x0000ffff...
Flash will be erased from 0x00010000 to 0x0006bfff...
SHA digest in image updated
Compressed 15104 bytes to 10429...
Writing at 0x00000000... (100 %)
Wrote 15104 bytes (10429 compressed) at 0x00000000 in 0.3 seconds (effective 408.8 kbit/s)...
Hash of data verified.
Compressed 3072 bytes to 146...
Writing at 0x00008000... (100 %)
Wrote 3072 bytes (146 compressed) at 0x00008000 in 0.1 seconds (effective 378.6 kbit/s)...
Hash of data verified.
Compressed 8192 bytes to 47...
Writing at 0x0000e000... (100 %)
Wrote 8192 bytes (47 compressed) at 0x0000e000 in 0.1 seconds (effective 552.9 kbit/s)...
Hash of data verified.
Compressed 375216 bytes to 219705...
Writing at 0x00010000... (7 %)
Writing at 0x0001b17b... (14 %)
Writing at 0x0002764f... (21 %)
Writing at 0x0002ca84... (28 %)
Writing at 0x00032355... (35 %)
Writing at 0x00037819... (42 %)
Writing at 0x0003d6c7... (50 %)
Writing at 0x00042d72... (57 %)
Writing at 0x00047f94... (64 %)
Writing at 0x0004d276... (71 %)
Writing at 0x00052bd1... (78 %)
Writing at 0x0005909f... (85 %)
Writing at 0x000618f9... (92 %)
Writing at 0x000693e3... (100 %)
Wrote 375216 bytes (219705 compressed) at 0x00010000 in 3.4 seconds (effective 894.4 kbit/s)...
Hash of data verified.

Leaving...
Hard resetting via RTS pin...
========================================================================================== [SUCCESS] Took 8.03 seconds ==========================================================================================

Environment    Status    Duration
-------------  --------  ------------
um_feathers3   SUCCESS   00:00:08.032
========================================================================================== 1 succeeded in 00:00:08.032 ==========================================================================================
PS E:\Projects\Code\Repositories\Pedal-sensors> py -m platformio device monitor --port COM3 --baud 115200
--- Terminal on COM3 | 115200 8-N-1
--- Available filters and text transformations: debug, default, direct, esp32_exception_decoder, hexlify, log2file, nocontrol, printable, send_on_enter, time
--- More details at https://bit.ly/pio-monitor-filters
--- Quit: Ctrl+C | Menu: Ctrl+T | Help: Ctrl+T followed by Ctrl+H

==================================================
[BOOT] Race Pedal Sensor V1
[BOOT] Checkpoint 7: microSD CSV logging test
[BOOT] Hold the shoe still and press GPIO14-to-GND for 2 seconds to calibrate.
[BOOT] Neutral is invalid until that long press succeeds.
[BOOT] Short press starts/stops a microSD session after calibration.
[BOOT] Axis Y/sign - is provisional for the home sim rig.
==================================================
[LEARN] C++ concepts in this file:
[LEARN] - variables, functions, constants, scope, includes
[LEARN] - Arduino setup()/loop() structure
[LEARN] - serial output for debugging
[LEARN] - object methods and a Boolean success/failure result
[LEARN] - structs and switch branches for sensor report types
[LEARN] - relative quaternions and axis/sign configuration
[LEARN] - pull-up button input, debounce, and long-press timing
[LEARN] - enum-based state machine and guarded short presses
[LEARN] - SPI, unique CSV files, buffering, and periodic flush
[BOOT] Serial ready.
[TIME] UTC INVALID: RTC is not implemented; timestamp_us is boot-relative only.
[STATE] BOOTING -> INITIALIZING | starting IMU
[IMU] I2C1: SDA GPIO8, SCL GPIO9; INT GPIO17, RST GPIO18
[IMU] Initializing SparkFun BNO086 at address 0x4B...
I2C address found
[IMU] READY: BNO086 initialized.
[IMU] Reports: accel=ERROR gyro=ON rotation=ON
[IMU] ERROR: one or more motion reports could not start.
[SD] SPI: SCK GPIO36, MISO GPIO37, MOSI GPIO35, CS GPIO33
[SD] Diagnostic SPI frequency: 400000 Hz
[SD] step=mount BEGIN (format-on-failure disabled)
[SD] step=mount PASS card_type=3
[SD] step=probe_create path=/T0001.TXT
[SD] step=probe_verify PASS (exclusive open/write/sync/close/reopen/exact contents)
[SD] READY: card size MB=29818
[BOOT] USB-only SD test; LiPo, RTC, and external LED remain disconnected.
[IMU] Sensor reset detected; requesting reports again.
[CAL] INVALID: IMU reset. Hold the button to recalibrate.
[IMU] Reports: accel=ON gyro=ON rotation=ON
[IMU] Sensor reset detected; requesting reports again.
[CAL] INVALID: IMU reset. Hold the button to recalibrate.
[IMU] Reports: accel=ON gyro=ON rotation=ON
[STATE] INITIALIZING -> CALIBRATING | IMU streaming; neutral calibration required
[IMU] t_ms=10859 accel_mps2=0.172,-0.250,9.652 gyro_rad_s=0.000,0.002,0.000 quat_wxyz=0.848,-0.006,-0.013,0.529 counts=28/19/14
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=11359 accel_mps2=0.133,-0.219,9.668 gyro_rad_s=0.000,0.002,-0.002 quat_wxyz=0.848,-0.006,-0.013,0.529 counts=60/40/31
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 11359 ms | heartbeat count: 1 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=11859 accel_mps2=0.113,-0.191,9.652 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.848,-0.006,-0.013,0.529 counts=92/63/48
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=12360 accel_mps2=0.164,-0.230,9.664 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.848,-0.006,-0.013,0.529 counts=124/86/65
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 12360 ms | heartbeat count: 2 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=12860 accel_mps2=0.125,-0.211,9.668 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.848,-0.006,-0.013,0.529 counts=155/109/82
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=13366 accel_mps2=0.152,-0.230,9.680 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.848,-0.006,-0.013,0.529 counts=188/132/100
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 13366 ms | heartbeat count: 3 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=13867 accel_mps2=0.098,-0.164,9.719 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.848,-0.006,-0.013,0.529 counts=220/155/119
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=14367 accel_mps2=0.184,-0.258,9.645 gyro_rad_s=0.004,0.000,0.000 quat_wxyz=0.848,-0.006,-0.013,0.529 counts=251/178/136
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 14367 ms | heartbeat count: 4 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=14871 accel_mps2=0.164,-0.250,9.676 gyro_rad_s=0.000,0.000,0.002 quat_wxyz=0.848,-0.006,-0.013,0.529 counts=284/199/154
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=15371 accel_mps2=0.191,-0.258,9.672 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.848,-0.006,-0.013,0.529 counts=316/222/172
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 15371 ms | heartbeat count: 5 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=15873 accel_mps2=0.125,-0.191,9.648 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.848,-0.006,-0.013,0.529 counts=348/244/191
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BUTTON] Press detected; hold 2 seconds to calibrate, or release for short press.
[IMU] t_ms=16376 accel_mps2=0.113,-0.199,9.637 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.848,-0.006,-0.013,0.529 counts=380/267/207
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 16376 ms | heartbeat count: 6 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=16878 accel_mps2=0.133,-0.238,9.641 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.848,-0.006,-0.013,0.529 counts=412/290/223
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=17380 accel_mps2=0.191,-0.191,9.645 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.848,-0.006,-0.013,0.529 counts=443/313/241
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 17380 ms | heartbeat count: 7 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=17880 accel_mps2=0.125,-0.172,9.684 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.848,-0.005,-0.013,0.529 counts=475/336/257
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[CAL] VALID: neutral captured. Release the button, then press the pedal.
[STATE] CALIBRATING -> READY | neutral captured
[IMU] t_ms=18381 accel_mps2=0.152,-0.230,9.676 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.848,-0.005,-0.013,0.529 counts=507/358/273
[ANGLE] candidate_xyz_deg=-0.0,-0.0,0.0 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 18381 ms | heartbeat count: 8 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=18884 accel_mps2=0.152,-0.258,9.711 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.848,-0.006,-0.013,0.529 counts=539/380/291
[ANGLE] candidate_xyz_deg=-0.0,-0.0,0.0 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=19384 accel_mps2=0.145,-0.219,9.664 gyro_rad_s=0.004,0.000,0.000 quat_wxyz=0.845,-0.006,-0.013,0.535 counts=571/403/306
[ANGLE] candidate_xyz_deg=-0.0,-0.0,0.8 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 19384 ms | heartbeat count: 9 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=19884 accel_mps2=0.020,-0.355,9.492 gyro_rad_s=0.002,-0.004,0.098 quat_wxyz=0.842,-0.006,-0.013,0.539 counts=603/424/324
[ANGLE] candidate_xyz_deg=-0.0,-0.0,1.4 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=20387 accel_mps2=0.219,-0.113,9.676 gyro_rad_s=0.002,0.000,0.002 quat_wxyz=0.840,0.001,-0.014,0.543 counts=635/447/340
[ANGLE] candidate_xyz_deg=0.6,-0.5,1.8 foot_angle_deg=0.5 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 20387 ms | heartbeat count: 10 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=20887 accel_mps2=0.258,-0.164,9.648 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.840,0.001,-0.014,0.543 counts=667/469/357
[ANGLE] candidate_xyz_deg=0.6,-0.6,1.8 foot_angle_deg=0.6 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=21387 accel_mps2=0.258,-0.125,9.664 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.840,0.002,-0.015,0.543 counts=699/491/375
[ANGLE] candidate_xyz_deg=0.6,-0.6,1.8 foot_angle_deg=0.6 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 21387 ms | heartbeat count: 11 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=21887 accel_mps2=0.258,-0.105,9.668 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.840,0.002,-0.015,0.543 counts=731/515/391
[ANGLE] candidate_xyz_deg=0.6,-0.6,1.8 foot_angle_deg=0.6 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=22388 accel_mps2=0.238,-0.105,9.652 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.840,0.002,-0.015,0.543 counts=763/538/408
[ANGLE] candidate_xyz_deg=0.6,-0.6,1.8 foot_angle_deg=0.6 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 22388 ms | heartbeat count: 12 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=22891 accel_mps2=0.230,-0.125,9.672 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.840,0.002,-0.015,0.543 counts=795/561/425
[ANGLE] candidate_xyz_deg=0.6,-0.6,1.8 foot_angle_deg=0.6 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=23393 accel_mps2=0.289,-0.164,9.605 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.840,0.002,-0.015,0.543 counts=826/584/442
[ANGLE] candidate_xyz_deg=0.6,-0.7,1.8 foot_angle_deg=0.7 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 23393 ms | heartbeat count: 13 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=23895 accel_mps2=0.277,-0.125,9.637 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.840,0.002,-0.015,0.543 counts=858/606/459
[ANGLE] candidate_xyz_deg=0.6,-0.7,1.8 foot_angle_deg=0.7 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=24397 accel_mps2=0.211,-0.066,9.672 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.840,0.002,-0.015,0.543 counts=890/629/476
[ANGLE] candidate_xyz_deg=0.6,-0.7,1.8 foot_angle_deg=0.7 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 24397 ms | heartbeat count: 14 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[BUTTON] Press detected; hold 2 seconds to calibrate, or release for short press.
[IMU] t_ms=24901 accel_mps2=0.305,-0.164,9.645 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.840,0.002,-0.015,0.543 counts=921/652/495
[ANGLE] candidate_xyz_deg=0.6,-0.7,1.8 foot_angle_deg=0.7 axis=Y status=PROVISIONAL calibration=VALID
[STATE] READY -> RECORDING | short press
[REC] START file=/S000002.CSV
[BOOT] Uptime: 25400 ms | heartbeat count: 15 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000002.CSV | rows: 8
[IMU] t_ms=25406 accel_mps2=0.277,-0.098,9.703 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.840,0.002,-0.015,0.543 counts=947/669/508
[ANGLE] candidate_xyz_deg=0.6,-0.7,1.8 foot_angle_deg=0.7 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=25907 accel_mps2=0.324,0.027,9.852 gyro_rad_s=-0.293,0.215,0.014 quat_wxyz=0.838,0.001,-0.014,0.546 counts=976/688/524
[ANGLE] candidate_xyz_deg=0.6,-0.5,2.2 foot_angle_deg=0.5 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 26400 ms | heartbeat count: 16 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000002.CSV | rows: 38
[IMU] t_ms=26407 accel_mps2=-0.289,0.230,9.676 gyro_rad_s=0.004,0.555,-0.156 quat_wxyz=0.839,-0.015,0.007,0.545 counts=1006/707/539
[ANGLE] candidate_xyz_deg=0.2,2.5,2.1 foot_angle_deg=-2.5 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=26912 accel_mps2=-3.543,-0.098,9.098 gyro_rad_s=-0.125,0.676,-0.102 quat_wxyz=0.832,-0.104,0.125,0.531 counts=1036/727/556
[ANGLE] candidate_xyz_deg=-1.3,19.5,1.4 foot_angle_deg=-19.5 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 27400 ms | heartbeat count: 17 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000002.CSV | rows: 71
[IMU] t_ms=27412 accel_mps2=-5.785,-0.430,7.234 gyro_rad_s=-0.629,0.020,-0.092 quat_wxyz=0.668,-0.252,0.212,0.667 counts=1063/745/572
[ANGLE] candidate_xyz_deg=-11.1,38.2,26.6 foot_angle_deg=-38.2 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=27914 accel_mps2=-5.086,-0.777,7.633 gyro_rad_s=0.123,-0.584,0.039 quat_wxyz=0.659,-0.225,0.173,0.697 counts=1093/764/588
[ANGLE] candidate_xyz_deg=-10.6,32.6,29.8 foot_angle_deg=-32.6 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 28401 ms | heartbeat count: 18 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000002.CSV | rows: 103
[IMU] t_ms=28416 accel_mps2=-1.062,-0.430,9.547 gyro_rad_s=0.041,-0.020,-0.057 quat_wxyz=0.682,-0.031,0.020,0.730 counts=1122/783/603
[ANGLE] candidate_xyz_deg=-0.3,4.6,30.0 foot_angle_deg=-4.6 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=28919 accel_mps2=-0.125,0.586,9.387 gyro_rad_s=0.141,0.023,-0.184 quat_wxyz=0.705,-0.035,0.013,0.708 counts=1151/800/620
[ANGLE] candidate_xyz_deg=-1.1,4.1,26.4 foot_angle_deg=-4.1 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 29401 ms | heartbeat count: 19 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000002.CSV | rows: 134
[IMU] t_ms=29421 accel_mps2=-4.043,-0.375,8.332 gyro_rad_s=0.039,1.270,0.246 quat_wxyz=0.699,-0.146,0.154,0.682 counts=1177/818/635
[ANGLE] candidate_xyz_deg=-3.6,25.2,25.0 foot_angle_deg=-25.2 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=29921 accel_mps2=-6.398,0.449,6.875 gyro_rad_s=-0.217,0.250,-0.330 quat_wxyz=0.662,-0.232,0.266,0.661 counts=1206/837/650
[ANGLE] candidate_xyz_deg=-5.5,42.5,26.6 foot_angle_deg=-42.5 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 30401 ms | heartbeat count: 20 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000002.CSV | rows: 163
[IMU] t_ms=30421 accel_mps2=-6.781,0.047,6.801 gyro_rad_s=-0.004,-0.055,-0.016 quat_wxyz=0.661,-0.253,0.272,0.652 counts=1229/854/664
[ANGLE] candidate_xyz_deg=-7.4,44.5,25.9 foot_angle_deg=-44.5 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=30921 accel_mps2=-6.523,-0.039,7.090 gyro_rad_s=0.184,-0.846,0.422 quat_wxyz=0.668,-0.242,0.245,0.660 counts=1260/874/679
[ANGLE] candidate_xyz_deg=-8.0,40.9,25.9 foot_angle_deg=-40.9 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 31406 ms | heartbeat count: 21 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000002.CSV | rows: 194
[IMU] t_ms=31421 accel_mps2=-1.945,-0.680,9.734 gyro_rad_s=-0.061,-0.293,0.025 quat_wxyz=0.704,-0.088,0.081,0.700 counts=1288/890/694
[ANGLE] candidate_xyz_deg=-2.2,14.2,26.0 foot_angle_deg=-14.2 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=31921 accel_mps2=-0.621,-0.430,9.430 gyro_rad_s=-0.055,0.010,0.219 quat_wxyz=0.712,-0.038,0.025,0.701 counts=1318/911/710
[ANGLE] candidate_xyz_deg=-0.7,5.5,25.3 foot_angle_deg=-5.5 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 32408 ms | heartbeat count: 22 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000002.CSV | rows: 224
[IMU] t_ms=32421 accel_mps2=-0.363,-0.410,9.477 gyro_rad_s=-0.111,-0.793,-0.072 quat_wxyz=0.691,-0.030,0.008,0.722 counts=1347/929/724
[ANGLE] candidate_xyz_deg=-0.9,3.3,28.7 foot_angle_deg=-3.3 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=32921 accel_mps2=-0.652,0.422,10.406 gyro_rad_s=-0.016,1.592,0.193 quat_wxyz=0.697,-0.029,0.019,0.716 counts=1377/948/741
[ANGLE] candidate_xyz_deg=-0.2,4.3,27.7 foot_angle_deg=-4.3 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 33413 ms | heartbeat count: 23 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000002.CSV | rows: 256
[IMU] t_ms=33421 accel_mps2=-6.004,-0.336,8.203 gyro_rad_s=0.275,0.531,0.045 quat_wxyz=0.664,-0.220,0.193,0.688 counts=1407/967/756
[ANGLE] candidate_xyz_deg=-8.9,34.2,28.6 foot_angle_deg=-34.2 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=33921 accel_mps2=-5.719,0.441,7.418 gyro_rad_s=-0.014,-0.059,0.105 quat_wxyz=0.654,-0.229,0.231,0.682 counts=1438/986/772
[ANGLE] candidate_xyz_deg=-7.5,38.8,29.0 foot_angle_deg=-38.8 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 34413 ms | heartbeat count: 24 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000002.CSV | rows: 284
[IMU] t_ms=34421 accel_mps2=-5.812,-0.289,7.508 gyro_rad_s=0.051,-0.539,-0.025 quat_wxyz=0.658,-0.216,0.208,0.691 counts=1462/1002/784
[ANGLE] candidate_xyz_deg=-7.5,35.5,29.5 foot_angle_deg=-35.5 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=34921 accel_mps2=-2.559,-0.238,9.711 gyro_rad_s=-0.023,-0.578,0.062 quat_wxyz=0.689,-0.095,0.076,0.714 counts=1493/1022/799
[ANGLE] candidate_xyz_deg=-3.3,14.2,28.3 foot_angle_deg=-14.2 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 35417 ms | heartbeat count: 25 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000002.CSV | rows: 314
[IMU] t_ms=35421 accel_mps2=0.133,-0.152,9.887 gyro_rad_s=0.275,-0.074,-0.248 quat_wxyz=0.696,-0.013,-0.016,0.718 counts=1522/1043/814
[ANGLE] candidate_xyz_deg=-0.7,-0.2,27.9 foot_angle_deg=0.2 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=35927 accel_mps2=0.125,-0.199,9.688 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.704,-0.003,-0.010,0.710 counts=1551/1062/831
[ANGLE] candidate_xyz_deg=0.7,-0.2,26.5 foot_angle_deg=0.2 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 36422 ms | heartbeat count: 26 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000002.CSV | rows: 345
[IMU] t_ms=36428 accel_mps2=0.133,-0.211,9.691 gyro_rad_s=0.002,-0.002,-0.002 quat_wxyz=0.704,-0.002,-0.011,0.710 counts=1579/1081/845
[ANGLE] candidate_xyz_deg=0.6,-0.3,26.5 foot_angle_deg=0.3 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=36928 accel_mps2=0.133,-0.184,9.668 gyro_rad_s=0.004,-0.004,0.000 quat_wxyz=0.704,-0.002,-0.012,0.710 counts=1608/1099/861
[ANGLE] candidate_xyz_deg=0.6,-0.4,26.5 foot_angle_deg=0.4 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 37422 ms | heartbeat count: 27 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000002.CSV | rows: 374
[IMU] t_ms=37429 accel_mps2=0.133,-0.172,9.652 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.704,-0.002,-0.012,0.710 counts=1637/1118/875
[ANGLE] candidate_xyz_deg=0.5,-0.5,26.5 foot_angle_deg=0.5 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=37930 accel_mps2=0.113,-0.164,9.633 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.704,-0.002,-0.013,0.710 counts=1667/1137/890
[ANGLE] candidate_xyz_deg=0.5,-0.5,26.5 foot_angle_deg=0.5 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 38422 ms | heartbeat count: 28 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000002.CSV | rows: 403
[IMU] t_ms=38433 accel_mps2=0.133,-0.219,9.652 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.704,-0.002,-0.013,0.710 counts=1696/1156/904
[ANGLE] candidate_xyz_deg=0.5,-0.5,26.5 foot_angle_deg=0.5 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=38933 accel_mps2=0.172,-0.270,9.605 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.704,-0.002,-0.013,0.710 counts=1725/1175/919
[ANGLE] candidate_xyz_deg=0.5,-0.5,26.5 foot_angle_deg=0.5 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 39426 ms | heartbeat count: 29 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000002.CSV | rows: 432
[IMU] t_ms=39436 accel_mps2=0.191,-0.211,9.629 gyro_rad_s=0.010,-0.012,0.000 quat_wxyz=0.704,-0.002,-0.013,0.710 counts=1749/1190/932
[ANGLE] candidate_xyz_deg=0.5,-0.5,26.5 foot_angle_deg=0.5 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=39939 accel_mps2=0.145,-0.172,9.625 gyro_rad_s=0.000,0.000,0.002 quat_wxyz=0.704,-0.002,-0.013,0.710 counts=1779/1210/948
[ANGLE] candidate_xyz_deg=0.5,-0.6,26.5 foot_angle_deg=0.6 axis=Y status=PROVISIONAL calibration=VALID
[BUTTON] Press detected; hold 2 seconds to calibrate, or release for short press.
[REC] STOP file=/S000002.CSV rows=459 elapsed_ms=15294
[STATE] RECORDING -> READY | short press
[BOOT] Uptime: 40429 ms | heartbeat count: 30 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=40442 accel_mps2=0.152,-0.258,9.629 gyro_rad_s=0.000,-0.002,0.000 quat_wxyz=0.704,-0.002,-0.013,0.710 counts=1802/1226/960
[ANGLE] candidate_xyz_deg=0.5,-0.5,26.5 foot_angle_deg=0.5 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=40942 accel_mps2=0.172,-0.191,9.703 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.704,-0.002,-0.013,0.710 counts=1834/1248/977
[ANGLE] candidate_xyz_deg=0.5,-0.6,26.5 foot_angle_deg=0.6 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 41430 ms | heartbeat count: 31 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=41442 accel_mps2=0.152,-0.164,9.652 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.704,-0.002,-0.013,0.710 counts=1866/1270/994
[ANGLE] candidate_xyz_deg=0.5,-0.6,26.5 foot_angle_deg=0.6 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=41942 accel_mps2=0.145,-0.230,9.664 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.704,-0.002,-0.013,0.710 counts=1898/1293/1010
[ANGLE] candidate_xyz_deg=0.5,-0.6,26.5 foot_angle_deg=0.6 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 42434 ms | heartbeat count: 32 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=42442 accel_mps2=0.199,-0.250,9.645 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.704,-0.002,-0.013,0.710 counts=1930/1315/1027
[ANGLE] candidate_xyz_deg=0.5,-0.5,26.5 foot_angle_deg=0.5 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=42942 accel_mps2=0.184,-0.230,9.625 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.704,-0.002,-0.013,0.710 counts=1962/1338/1045
[ANGLE] candidate_xyz_deg=0.5,-0.6,26.5 foot_angle_deg=0.6 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 43439 ms | heartbeat count: 33 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=43445 accel_mps2=0.172,-0.172,9.645 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.704,-0.002,-0.013,0.710 counts=1994/1360/1063
[ANGLE] candidate_xyz_deg=0.5,-0.6,26.5 foot_angle_deg=0.6 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=43950 accel_mps2=0.164,-0.211,9.641 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.704,-0.002,-0.013,0.710 counts=2026/1381/1081
[ANGLE] candidate_xyz_deg=0.5,-0.5,26.5 foot_angle_deg=0.5 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 44442 ms | heartbeat count: 34 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=44459 accel_mps2=0.113,-0.199,9.625 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.704,-0.002,-0.013,0.710 counts=2059/1404/1098
[ANGLE] candidate_xyz_deg=0.5,-0.6,26.5 foot_angle_deg=0.6 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=44963 accel_mps2=0.191,-0.230,9.645 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.704,-0.002,-0.013,0.710 counts=2090/1428/1117
[ANGLE] candidate_xyz_deg=0.5,-0.6,26.5 foot_angle_deg=0.6 axis=Y status=PROVISIONAL calibration=VALID
```

### Pasted text attachment 3

[Original attachment](<C:/Users/tauve/.codex/attachments/3f83bfe0-c5bc-44c1-bf05-8f496016c9d9/Pasted text.txt>)

```text
PS E:\Projects\Code\Repositories\Pedal-sensors> py -m platformio device monitor --port COM3 --baud 115200
--- Terminal on COM3 | 115200 8-N-1
--- Available filters and text transformations: debug, default, direct, esp32_exception_decoder, hexlify, log2file, nocontrol, printable, send_on_enter, time
--- More details at https://bit.ly/pio-monitor-filters
--- Quit: Ctrl+C | Menu: Ctrl+T | Help: Ctrl+T followed by Ctrl+H
[BOOT] Uptime: 14471 ms | heartbeat count: 4 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=14478 accel_mps2=0.277,-0.059,9.641 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.396,0.013,-0.009,0.918 counts=251/175/137
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=14979 accel_mps2=0.305,-0.086,9.637 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.395,0.012,-0.009,0.918 counts=284/198/154
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 15471 ms | heartbeat count: 5 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=15479 accel_mps2=0.289,-0.059,9.625 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.395,0.012,-0.009,0.919 counts=316/220/170
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=15982 accel_mps2=0.297,-0.047,9.648 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.394,0.012,-0.009,0.919 counts=348/244/188
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 16471 ms | heartbeat count: 6 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=16483 accel_mps2=0.277,-0.008,9.648 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.394,0.012,-0.009,0.919 counts=380/267/204
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=16985 accel_mps2=0.270,-0.027,9.680 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.394,0.012,-0.009,0.919 counts=412/290/220
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 17471 ms | heartbeat count: 7 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=17487 accel_mps2=0.305,-0.086,9.602 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.395,0.012,-0.009,0.919 counts=443/312/237
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=17991 accel_mps2=0.289,-0.086,9.668 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.395,0.012,-0.009,0.919 counts=475/335/254
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 18471 ms | heartbeat count: 8 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=18491 accel_mps2=0.184,-0.230,9.684 gyro_rad_s=-0.047,0.051,0.023 quat_wxyz=0.380,0.011,-0.009,0.925 counts=507/357/271
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=18991 accel_mps2=0.305,-0.078,9.707 gyro_rad_s=-0.002,0.002,0.000 quat_wxyz=0.377,0.013,-0.009,0.926 counts=539/380/288
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 19471 ms | heartbeat count: 9 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=19491 accel_mps2=0.297,-0.105,9.602 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.377,0.013,-0.009,0.926 counts=571/402/304
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=19991 accel_mps2=0.324,-0.039,9.707 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.377,0.013,-0.009,0.926 counts=603/424/321
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BUTTON] Press detected; hold 2 seconds to calibrate, or release for short press.
[BOOT] Uptime: 20477 ms | heartbeat count: 10 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=20491 accel_mps2=0.324,-0.027,9.637 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.926 counts=635/446/337
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=20997 accel_mps2=0.289,-0.039,9.645 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.926 counts=667/466/355
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[BOOT] Uptime: 21478 ms | heartbeat count: 11 | imu: STREAMING
[STATE] Current: CALIBRATING
[CAL] State: INVALID
[SD] State: READY
[IMU] t_ms=21497 accel_mps2=0.297,-0.039,9.648 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.926 counts=699/487/371
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[IMU] t_ms=21998 accel_mps2=0.316,-0.066,9.645 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.926 counts=731/510/388
[ANGLE] WAITING_FOR_BUTTON_CALIBRATION
[CAL] VALID: neutral captured. Release the button, then press the pedal.
[STATE] CALIBRATING -> READY | neutral captured
[BOOT] Uptime: 22479 ms | heartbeat count: 12 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=22498 accel_mps2=0.316,-0.066,9.684 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.926 counts=763/533/403
[ANGLE] candidate_xyz_deg=-0.0,0.0,-0.0 foot_angle_deg=-0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=22999 accel_mps2=0.336,-0.098,9.637 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.926 counts=795/554/422
[ANGLE] candidate_xyz_deg=0.0,-0.0,-0.0 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 23482 ms | heartbeat count: 13 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=23499 accel_mps2=0.355,-0.098,9.613 gyro_rad_s=0.000,0.000,0.002 quat_wxyz=0.378,0.013,-0.009,0.926 counts=826/577/437
[ANGLE] candidate_xyz_deg=0.0,-0.0,-0.0 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=24002 accel_mps2=0.289,-0.039,9.684 gyro_rad_s=0.002,-0.002,0.000 quat_wxyz=0.377,0.013,-0.009,0.926 counts=858/598/455
[ANGLE] candidate_xyz_deg=-0.0,-0.0,0.1 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 24488 ms | heartbeat count: 14 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=24502 accel_mps2=0.289,-0.039,9.637 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.377,0.013,-0.009,0.926 counts=890/621/471
[ANGLE] candidate_xyz_deg=-0.0,-0.0,0.0 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=25005 accel_mps2=0.258,-0.039,9.629 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.926 counts=922/644/486
[ANGLE] candidate_xyz_deg=-0.0,-0.0,0.0 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 25491 ms | heartbeat count: 15 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=25508 accel_mps2=0.289,-0.039,9.645 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.926 counts=954/667/503
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.0 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=26009 accel_mps2=0.316,-0.078,9.672 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.926 counts=985/690/519
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.0 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 26491 ms | heartbeat count: 16 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=26511 accel_mps2=0.344,-0.047,9.645 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.926 counts=1017/712/538
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.0 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=27011 accel_mps2=0.316,-0.047,9.625 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.926 counts=1049/736/554
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.0 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 27491 ms | heartbeat count: 17 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=27511 accel_mps2=0.297,-0.027,9.641 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.926 counts=1081/758/571
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.1 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=28011 accel_mps2=0.270,-0.039,9.648 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.926 counts=1113/783/587
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.1 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 28496 ms | heartbeat count: 18 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=28511 accel_mps2=0.297,-0.078,9.586 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.926 counts=1145/805/605
[ANGLE] candidate_xyz_deg=0.0,-0.0,-0.1 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=29011 accel_mps2=0.305,-0.059,9.641 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.925 counts=1177/829/622
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.1 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 29497 ms | heartbeat count: 19 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=29511 accel_mps2=0.316,-0.066,9.645 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.925 counts=1209/851/640
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.1 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=30012 accel_mps2=0.297,-0.059,9.664 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.925 counts=1240/876/657
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.1 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 30499 ms | heartbeat count: 20 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=30518 accel_mps2=0.297,-0.059,9.645 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.926 counts=1273/899/675
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.1 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=31019 accel_mps2=0.305,-0.039,9.652 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.378,0.013,-0.009,0.925 counts=1305/922/692
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.1 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 31502 ms | heartbeat count: 21 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=31519 accel_mps2=0.297,-0.047,9.625 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.379,0.013,-0.009,0.925 counts=1337/944/710
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.1 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=32022 accel_mps2=0.297,-0.047,9.586 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.379,0.013,-0.009,0.925 counts=1369/967/727
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.1 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 32506 ms | heartbeat count: 22 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=32523 accel_mps2=0.277,-0.059,9.633 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.379,0.013,-0.009,0.925 counts=1401/989/745
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.2 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BUTTON] Press detected; hold 2 seconds to calibrate, or release for short press.
[STATE] READY -> RECORDING | short press
[REC] START file=/S000004.CSV
[IMU] t_ms=33024 accel_mps2=0.324,-0.098,9.563 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.379,0.013,-0.009,0.925 counts=1426/1006/757
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.2 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 33512 ms | heartbeat count: 23 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 20
[IMU] t_ms=33526 accel_mps2=0.336,-0.086,9.645 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.379,0.013,-0.009,0.925 counts=1456/1026/773
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.2 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=34029 accel_mps2=0.344,-0.086,9.613 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.379,0.013,-0.009,0.925 counts=1485/1046/788
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.2 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 34515 ms | heartbeat count: 24 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 52
[IMU] t_ms=34532 accel_mps2=0.375,-0.527,9.684 gyro_rad_s=-0.008,0.004,-0.088 quat_wxyz=0.380,0.013,-0.009,0.925 counts=1514/1065/805
[ANGLE] candidate_xyz_deg=-0.0,-0.0,-0.3 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=35038 accel_mps2=-3.582,-0.535,9.340 gyro_rad_s=0.148,1.523,0.338 quat_wxyz=0.373,-0.137,0.053,0.916 counts=1544/1085/820
[ANGLE] candidate_xyz_deg=0.0,18.6,0.2 foot_angle_deg=-18.6 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 35515 ms | heartbeat count: 25 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 85
[IMU] t_ms=35539 accel_mps2=-5.906,-0.238,5.324 gyro_rad_s=-0.049,-0.410,-0.066 quat_wxyz=0.329,-0.321,0.154,0.874 counts=1573/1104/839
[ANGLE] candidate_xyz_deg=3.1,43.5,3.2 foot_angle_deg=-43.5 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=36039 accel_mps2=-1.926,3.477,16.375 gyro_rad_s=-0.010,1.742,0.344 quat_wxyz=0.339,-0.004,-0.005,0.941 counts=1599/1124/854
[ANGLE] candidate_xyz_deg=-0.3,1.9,4.8 foot_angle_deg=-1.9 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 36516 ms | heartbeat count: 26 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 117
[IMU] t_ms=36540 accel_mps2=-6.238,-0.410,3.496 gyro_rad_s=0.303,-1.324,-0.229 quat_wxyz=0.320,-0.385,0.142,0.854 counts=1631/1143/871
[ANGLE] candidate_xyz_deg=-1.4,50.2,3.5 foot_angle_deg=-50.2 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=37043 accel_mps2=0.641,0.086,11.484 gyro_rad_s=-0.131,2.850,0.199 quat_wxyz=0.357,-0.033,0.012,0.933 counts=1658/1162/887
[ANGLE] candidate_xyz_deg=0.2,5.8,2.5 foot_angle_deg=-5.8 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 37518 ms | heartbeat count: 27 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 150
[IMU] t_ms=37544 accel_mps2=-6.969,-1.437,4.004 gyro_rad_s=-0.225,-2.053,-0.656 quat_wxyz=0.327,-0.368,0.155,0.857 counts=1686/1178/904
[ANGLE] candidate_xyz_deg=0.9,48.8,2.8 foot_angle_deg=-48.8 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=38046 accel_mps2=0.594,-0.238,9.816 gyro_rad_s=-0.016,0.021,0.016 quat_wxyz=0.340,0.014,-0.003,0.940 counts=1709/1196/917
[ANGLE] candidate_xyz_deg=0.8,0.1,4.7 foot_angle_deg=-0.1 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 38519 ms | heartbeat count: 28 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 183
[IMU] t_ms=38548 accel_mps2=-4.289,0.844,8.043 gyro_rad_s=0.176,0.500,-0.074 quat_wxyz=0.324,-0.198,0.120,0.917 counts=1739/1214/936
[ANGLE] candidate_xyz_deg=4.7,28.3,5.6 foot_angle_deg=-28.3 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=39052 accel_mps2=-6.762,0.883,6.723 gyro_rad_s=0.084,0.385,-0.016 quat_wxyz=0.319,-0.336,0.175,0.869 counts=1765/1233/952
[ANGLE] candidate_xyz_deg=4.8,46.2,4.1 foot_angle_deg=-46.2 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 39523 ms | heartbeat count: 29 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 213
[IMU] t_ms=39552 accel_mps2=-6.512,0.793,6.934 gyro_rad_s=0.041,-0.154,-0.154 quat_wxyz=0.315,-0.338,0.174,0.869 counts=1796/1253/967
[ANGLE] candidate_xyz_deg=4.6,46.3,4.6 foot_angle_deg=-46.3 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=40052 accel_mps2=-4.559,-0.270,8.887 gyro_rad_s=-0.043,-0.596,-0.193 quat_wxyz=0.352,-0.213,0.087,0.907 counts=1824/1272/984
[ANGLE] candidate_xyz_deg=0.3,28.4,2.0 foot_angle_deg=-28.4 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 40525 ms | heartbeat count: 30 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 246
[IMU] t_ms=40552 accel_mps2=-0.707,0.324,9.863 gyro_rad_s=-0.238,-0.721,0.119 quat_wxyz=0.390,-0.047,0.007,0.920 counts=1854/1293/1000
[ANGLE] candidate_xyz_deg=-1.0,7.1,-1.5 foot_angle_deg=-7.1 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=41052 accel_mps2=0.152,-0.488,9.680 gyro_rad_s=0.006,-0.004,0.002 quat_wxyz=0.399,-0.004,-0.021,0.917 counts=1882/1311/1014
[ANGLE] candidate_xyz_deg=-2.1,1.3,-2.7 foot_angle_deg=-1.3 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 41530 ms | heartbeat count: 31 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 276
[IMU] t_ms=41552 accel_mps2=0.105,-0.480,9.688 gyro_rad_s=0.025,0.006,0.037 quat_wxyz=0.405,-0.005,-0.022,0.914 counts=1913/1330/1030
[ANGLE] candidate_xyz_deg=-2.2,1.4,-3.4 foot_angle_deg=-1.4 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=42052 accel_mps2=-1.945,0.883,9.500 gyro_rad_s=-0.283,0.842,-0.178 quat_wxyz=0.373,-0.073,0.055,0.923 counts=1936/1345/1041
[ANGLE] candidate_xyz_deg=3.1,11.9,0.3 foot_angle_deg=-11.9 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 42532 ms | heartbeat count: 32 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 304
[IMU] t_ms=42556 accel_mps2=-5.680,0.672,7.609 gyro_rad_s=0.070,0.607,0.082 quat_wxyz=0.359,-0.280,0.144,0.878 counts=1966/1364/1058
[ANGLE] candidate_xyz_deg=3.7,38.4,-0.1 foot_angle_deg=-38.4 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=43059 accel_mps2=-7.602,0.898,6.473 gyro_rad_s=0.049,0.146,0.098 quat_wxyz=0.335,-0.367,0.187,0.847 counts=1995/1383/1073
[ANGLE] candidate_xyz_deg=4.8,50.3,1.3 foot_angle_deg=-50.3 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 43532 ms | heartbeat count: 33 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 334
[IMU] t_ms=43559 accel_mps2=-7.227,0.496,6.340 gyro_rad_s=0.037,-0.117,-0.023 quat_wxyz=0.331,-0.364,0.187,0.850 counts=2025/1403/1088
[ANGLE] candidate_xyz_deg=4.8,49.9,1.9 foot_angle_deg=-49.9 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=44060 accel_mps2=-6.559,0.211,6.977 gyro_rad_s=-0.178,-0.586,-0.197 quat_wxyz=0.340,-0.320,0.157,0.870 counts=2053/1423/1104
[ANGLE] candidate_xyz_deg=3.4,43.4,1.8 foot_angle_deg=-43.4 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 44532 ms | heartbeat count: 34 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 364
[IMU] t_ms=44560 accel_mps2=-1.648,0.199,9.559 gyro_rad_s=-0.129,-0.967,-0.154 quat_wxyz=0.366,-0.114,0.044,0.923 counts=2083/1444/1119
[ANGLE] candidate_xyz_deg=0.1,15.8,1.2 foot_angle_deg=-15.8 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=45063 accel_mps2=-0.547,-0.219,9.605 gyro_rad_s=-0.004,-0.002,0.002 quat_wxyz=0.383,-0.030,0.005,0.923 counts=2112/1464/1133
[ANGLE] candidate_xyz_deg=-0.4,5.2,-0.7 foot_angle_deg=-5.2 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 45532 ms | heartbeat count: 35 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 394
[IMU] t_ms=45563 accel_mps2=-0.547,-0.152,9.684 gyro_rad_s=0.000,0.002,0.002 quat_wxyz=0.387,-0.030,0.005,0.921 counts=2142/1486/1148
[ANGLE] candidate_xyz_deg=-0.4,5.2,-1.2 foot_angle_deg=-5.2 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=46065 accel_mps2=-0.547,-0.145,9.652 gyro_rad_s=0.002,0.002,0.000 quat_wxyz=0.391,-0.030,0.005,0.920 counts=2171/1504/1163
[ANGLE] candidate_xyz_deg=-0.4,5.2,-1.6 foot_angle_deg=-5.2 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 46532 ms | heartbeat count: 36 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 424
[IMU] t_ms=46569 accel_mps2=0.316,-0.020,9.598 gyro_rad_s=0.002,0.002,0.000 quat_wxyz=0.391,0.012,-0.005,0.920 counts=2199/1523/1178
[ANGLE] candidate_xyz_deg=0.3,0.3,-1.6 foot_angle_deg=-0.3 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=47070 accel_mps2=-0.766,1.762,10.199 gyro_rad_s=0.398,-2.471,0.699 quat_wxyz=0.378,-0.274,0.092,0.880 counts=2222/1540/1192
[ANGLE] candidate_xyz_deg=-1.9,35.3,-2.0 foot_angle_deg=-35.3 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 47532 ms | heartbeat count: 37 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 454
[IMU] t_ms=47572 accel_mps2=-3.469,-1.723,4.637 gyro_rad_s=-0.145,-1.258,0.268 quat_wxyz=0.389,-0.202,0.062,0.897 counts=2252/1561/1209
[ANGLE] candidate_xyz_deg=-2.0,26.1,-2.4 foot_angle_deg=-26.1 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=48072 accel_mps2=-3.656,-2.191,1.598 gyro_rad_s=0.564,-2.670,0.381 quat_wxyz=0.372,-0.311,0.068,0.872 counts=2279/1580/1226
[ANGLE] candidate_xyz_deg=-6.4,38.4,-1.6 foot_angle_deg=-38.4 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 48537 ms | heartbeat count: 38 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 491
[IMU] t_ms=48572 accel_mps2=-1.570,-0.469,5.875 gyro_rad_s=-0.064,-0.898,0.174 quat_wxyz=0.400,-0.151,0.037,0.903 counts=2309/1600/1245
[ANGLE] candidate_xyz_deg=-2.3,19.5,-3.3 foot_angle_deg=-19.5 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=49072 accel_mps2=0.277,-0.211,9.641 gyro_rad_s=-0.018,0.010,-0.025 quat_wxyz=0.396,0.010,-0.011,0.918 counts=2336/1619/1261
[ANGLE] candidate_xyz_deg=-0.4,0.2,-2.3 foot_angle_deg=-0.2 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 49539 ms | heartbeat count: 39 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 524
[IMU] t_ms=49572 accel_mps2=0.305,-0.020,9.734 gyro_rad_s=-0.133,0.064,0.016 quat_wxyz=0.396,0.012,-0.010,0.918 counts=2366/1638/1278
[ANGLE] candidate_xyz_deg=-0.2,0.1,-2.3 foot_angle_deg=-0.1 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=50072 accel_mps2=-0.410,-0.430,10.234 gyro_rad_s=0.139,0.221,0.248 quat_wxyz=0.396,0.013,-0.010,0.918 counts=2395/1656/1291
[ANGLE] candidate_xyz_deg=-0.2,0.0,-2.2 foot_angle_deg=-0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 50540 ms | heartbeat count: 40 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 556
[IMU] t_ms=50577 accel_mps2=-4.434,0.395,8.027 gyro_rad_s=-0.197,1.014,-0.336 quat_wxyz=0.348,-0.241,0.118,0.898 counts=2426/1674/1310
[ANGLE] candidate_xyz_deg=2.6,32.8,2.1 foot_angle_deg=-32.8 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=51079 accel_mps2=-7.687,-0.039,5.535 gyro_rad_s=-0.117,0.158,0.086 quat_wxyz=0.324,-0.413,0.152,0.837 counts=2449/1693/1321
[ANGLE] candidate_xyz_deg=-1.6,54.0,2.3 foot_angle_deg=-54.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 51543 ms | heartbeat count: 41 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 583
[IMU] t_ms=51579 accel_mps2=-7.941,0.133,6.043 gyro_rad_s=0.043,-0.096,0.061 quat_wxyz=0.314,-0.425,0.148,0.836 counts=2479/1713/1337
[ANGLE] candidate_xyz_deg=-2.6,55.2,3.5 foot_angle_deg=-55.2 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=52079 accel_mps2=-3.430,0.145,8.316 gyro_rad_s=0.021,-1.033,-0.275 quat_wxyz=0.364,-0.232,0.058,0.900 counts=2507/1733/1352
[ANGLE] candidate_xyz_deg=-3.7,29.1,0.5 foot_angle_deg=-29.1 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 52547 ms | heartbeat count: 42 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 615
[IMU] t_ms=52579 accel_mps2=0.336,0.027,9.684 gyro_rad_s=-0.002,-0.002,0.002 quat_wxyz=0.375,0.014,-0.007,0.927 counts=2537/1753/1370
[ANGLE] candidate_xyz_deg=0.3,-0.0,0.4 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=53081 accel_mps2=0.289,-0.066,9.672 gyro_rad_s=-0.002,0.000,-0.059 quat_wxyz=0.385,0.014,-0.007,0.923 counts=2565/1773/1384
[ANGLE] candidate_xyz_deg=0.2,-0.0,-0.9 foot_angle_deg=0.0 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 53553 ms | heartbeat count: 43 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 648
[IMU] t_ms=53584 accel_mps2=-0.535,-0.461,11.242 gyro_rad_s=0.355,0.393,0.404 quat_wxyz=0.380,0.015,0.004,0.925 counts=2595/1794/1402
[ANGLE] candidate_xyz_deg=1.4,0.4,-0.3 foot_angle_deg=-0.4 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=54085 accel_mps2=-6.676,0.078,7.344 gyro_rad_s=0.148,1.494,-0.012 quat_wxyz=0.349,-0.300,0.138,0.877 counts=2622/1812/1418
[ANGLE] candidate_xyz_deg=2.1,40.3,1.0 foot_angle_deg=-40.3 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 54556 ms | heartbeat count: 44 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 680
[IMU] t_ms=54588 accel_mps2=-8.230,0.480,6.004 gyro_rad_s=0.008,0.018,0.025 quat_wxyz=0.358,-0.430,0.158,0.813 counts=2652/1832/1433
[ANGLE] candidate_xyz_deg=-1.8,56.3,-3.0 foot_angle_deg=-56.3 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=55090 accel_mps2=-7.586,-0.566,5.238 gyro_rad_s=-0.080,-0.254,-0.055 quat_wxyz=0.356,-0.413,0.147,0.825 counts=2678/1850/1449
[ANGLE] candidate_xyz_deg=-2.3,53.7,-2.1 foot_angle_deg=-53.7 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 55556 ms | heartbeat count: 45 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 712
[IMU] t_ms=55593 accel_mps2=-2.613,0.766,9.727 gyro_rad_s=0.035,-1.502,-0.203 quat_wxyz=0.371,-0.152,0.050,0.915 counts=2706/1870/1466
[ANGLE] candidate_xyz_deg=-0.9,20.1,0.3 foot_angle_deg=-20.1 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=56099 accel_mps2=-0.691,0.250,9.676 gyro_rad_s=-0.004,-0.002,-0.002 quat_wxyz=0.375,-0.027,0.022,0.926 counts=2732/1887/1480
[ANGLE] candidate_xyz_deg=1.5,5.6,0.3 foot_angle_deg=-5.6 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 56562 ms | heartbeat count: 46 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 742
[IMU] t_ms=56601 accel_mps2=-0.758,-0.191,9.934 gyro_rad_s=-0.164,0.137,-0.023 quat_wxyz=0.380,-0.030,0.021,0.924 counts=2762/1907/1497
[ANGLE] candidate_xyz_deg=1.3,5.9,-0.3 foot_angle_deg=-5.9 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=57101 accel_mps2=-5.094,-1.437,0.844 gyro_rad_s=-0.145,-1.674,-0.201 quat_wxyz=0.364,-0.476,0.156,0.785 counts=2790/1925/1511
[ANGLE] candidate_xyz_deg=-4.5,61.8,-5.2 foot_angle_deg=-61.8 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 57571 ms | heartbeat count: 47 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 772
[IMU] t_ms=57604 accel_mps2=1.926,2.922,10.840 gyro_rad_s=0.035,-0.016,0.602 quat_wxyz=0.379,-0.051,0.010,0.924 counts=2821/1944/1527
[ANGLE] candidate_xyz_deg=-0.8,7.6,-0.2 foot_angle_deg=-7.6 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=58104 accel_mps2=-2.539,-2.039,9.609 gyro_rad_s=0.139,-0.156,-0.477 quat_wxyz=0.423,-0.025,0.007,0.906 counts=2850/1962/1541
[ANGLE] candidate_xyz_deg=-0.1,4.8,-5.7 foot_angle_deg=-4.8 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 58573 ms | heartbeat count: 48 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 802
[IMU] t_ms=58606 accel_mps2=0.211,-0.250,9.664 gyro_rad_s=0.006,-0.006,0.002 quat_wxyz=0.395,0.004,-0.011,0.919 counts=2880/1979/1556
[ANGLE] candidate_xyz_deg=-0.6,0.9,-2.1 foot_angle_deg=-0.9 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=59108 accel_mps2=0.270,-0.219,9.590 gyro_rad_s=0.002,0.000,0.000 quat_wxyz=0.397,0.005,-0.010,0.918 counts=2910/1998/1569
[ANGLE] candidate_xyz_deg=-0.5,0.8,-2.4 foot_angle_deg=-0.8 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 59573 ms | heartbeat count: 49 | imu: STREAMING
[STATE] Current: RECORDING
[CAL] State: VALID
[SD] State: READY | file: /S000004.CSV | rows: 831
[IMU] t_ms=59611 accel_mps2=0.184,-0.164,9.664 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.400,0.005,-0.010,0.916 counts=2940/2018/1585
[ANGLE] candidate_xyz_deg=-0.6,0.8,-2.8 foot_angle_deg=-0.8 axis=Y status=PROVISIONAL calibration=VALID
[BUTTON] Press detected; hold 2 seconds to calibrate, or release for short press.
[SD] IO file=/S000004.CSV write_calls=56 sync_calls=29 max_write_us=57369 max_write_start_us=41758659 max_sync_us=72765 max_sync_start_us=41816038 write_sync_total_us=3202719
[REC] STOP file=/S000004.CSV rows=839 elapsed_ms=27223
[STATE] RECORDING -> READY | short press
[IMU] t_ms=60113 accel_mps2=0.164,-0.133,9.727 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.403,0.005,-0.011,0.915 counts=2963/2037/1597
[ANGLE] candidate_xyz_deg=-0.6,0.7,-3.2 foot_angle_deg=-0.7 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 60573 ms | heartbeat count: 50 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=60614 accel_mps2=0.219,-0.164,9.664 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.406,0.005,-0.011,0.914 counts=2995/2058/1614
[ANGLE] candidate_xyz_deg=-0.6,0.7,-3.5 foot_angle_deg=-0.7 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=61117 accel_mps2=0.211,-0.191,9.633 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.409,0.005,-0.011,0.913 counts=3027/2080/1632
[ANGLE] candidate_xyz_deg=-0.6,0.7,-3.8 foot_angle_deg=-0.7 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 61573 ms | heartbeat count: 51 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=61617 accel_mps2=0.258,-0.184,9.664 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.411,0.006,-0.011,0.912 counts=3058/2103/1648
[ANGLE] candidate_xyz_deg=-0.7,0.7,-4.1 foot_angle_deg=-0.7 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=62117 accel_mps2=0.199,-0.172,9.641 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.412,0.006,-0.011,0.911 counts=3090/2125/1666
[ANGLE] candidate_xyz_deg=-0.7,0.7,-4.3 foot_angle_deg=-0.7 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 62573 ms | heartbeat count: 52 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=62617 accel_mps2=0.211,-0.164,9.633 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.414,0.006,-0.012,0.910 counts=3122/2149/1681
[ANGLE] candidate_xyz_deg=-0.7,0.7,-4.5 foot_angle_deg=-0.7 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=63119 accel_mps2=0.191,-0.145,9.637 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.414,0.006,-0.012,0.910 counts=3154/2170/1698
[ANGLE] candidate_xyz_deg=-0.7,0.7,-4.6 foot_angle_deg=-0.7 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 63573 ms | heartbeat count: 53 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=63620 accel_mps2=0.184,-0.164,9.664 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.415,0.006,-0.012,0.910 counts=3186/2193/1715
[ANGLE] candidate_xyz_deg=-0.7,0.7,-4.7 foot_angle_deg=-0.7 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=64120 accel_mps2=0.172,-0.133,9.641 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.416,0.006,-0.012,0.909 counts=3218/2216/1731
[ANGLE] candidate_xyz_deg=-0.7,0.7,-4.7 foot_angle_deg=-0.7 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 64573 ms | heartbeat count: 54 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=64621 accel_mps2=0.172,-0.152,9.594 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.416,0.006,-0.012,0.909 counts=3250/2239/1749
[ANGLE] candidate_xyz_deg=-0.7,0.7,-4.8 foot_angle_deg=-0.7 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=65121 accel_mps2=0.172,-0.164,9.648 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.417,0.006,-0.012,0.909 counts=3282/2262/1765
[ANGLE] candidate_xyz_deg=-0.7,0.7,-4.8 foot_angle_deg=-0.7 axis=Y status=PROVISIONAL calibration=VALID
[BOOT] Uptime: 65573 ms | heartbeat count: 55 | imu: STREAMING
[STATE] Current: READY
[CAL] State: VALID
[SD] State: READY
[IMU] t_ms=65624 accel_mps2=0.211,-0.184,9.641 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.417,0.006,-0.012,0.909 counts=3314/2284/1783
[ANGLE] candidate_xyz_deg=-0.8,0.7,-4.9 foot_angle_deg=-0.7 axis=Y status=PROVISIONAL calibration=VALID
[IMU] t_ms=66124 accel_mps2=0.199,-0.164,9.633 gyro_rad_s=0.000,0.000,0.000 quat_wxyz=0.418,0.006,-0.012,0.908 counts=3346/2308/1800
[ANGLE] candidate_xyz_deg=-0.8,0.7,-5.0 foot_angle_deg=-0.7 axis=Y status=PROVISIONAL calibration=VALID
PS E:\Projects\Code\Repositories\Pedal-sensors>
```


