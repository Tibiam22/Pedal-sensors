# Gas battery and three-flash validation

The EEMB LP803048 3.7 V 1200 mAh battery had opposite connector polarity to this Feather. Initial user measurements were BAT to GND -3.75 V and 3V3 to GND -0.28 V, with no external LED. Battery was disconnected. USB boot subsequently worked. Socket-to-BAT resistance identified the RST-side socket contact as positive. User swapped the plug terminals and confirmed locked contacts, red toward RST, black toward USB and approximately +3.75 V in the mating orientation. Battery-only startup then produced calibration pulses and a complete calibration/record/stop LED sequence. This demonstrates battery operation, not absence of all damage from the earlier reversed connection.

Recording feedback was changed to three 100 ms flashes with 100 ms gaps, followed by a 1.5 s pause, repeating every 2 s. Gas build and COM3 upload passed, with flash hashes verified. User confirmed solid ready followed by the three-flash pattern.

Two recordings were copied from F: without card modification and matched by SHA256. Both passed tools/inspect_recording.py: finite values, matching GAS_1/session IDs, VALID calibration and UTC, strictly increasing boot/UTC rows and constant UTC-minus-boot offset.

| File | Test attribution from session | Rows | Duration | Mean rate | Max gap | Angle range |
|---|---|---:|---:|---:|---:|---|
| S000012.CSV | User-reported battery-only run before upload | 2269 | 65.312 s | 34.73 Hz | 82.799 ms | -81.87 to 0.01 degrees |
| S000013.CSV | Three-flash run after upload | 491 | 13.854 s | 35.37 Hz | 61.014 ms | -46.72 to 1.93 degrees |

UTC spans: S000012 2026-10-09T01:15:30.946424Z to 01:16:36.258267Z; S000013 2026-10-09T01:24:40.595686Z to 01:24:54.449428Z. These are Oct 8 local America/Denver.

SHA256 S000012: F8560B46ED4935FB40DE80E194D914CE7206412F9284799A79DAAD62CF89FB7E

SHA256 S000013: E604514955063F45B7EEA55BE8D79ED0F435245FCCBBDC72FE3598752FE73368

Unresolved reliability concern: after upload, startup showed report-enable failure and IMU resets, then recovered to streaming. A later capture (gas-triple-flash-state-check.txt) showed IMU ERROR, calibration INVALID, SD READY. User reported recovery without intervention, then successful calibration and recording. S000013 is readable but does not explain that interruption. Check physical IMU wiring and strain relief, and complete an extended enclosed battery run before final readiness. Sampling is approximately 35 Hz and uneven; angle axis remains provisional. Main-battery endurance, enclosure clearance, straps, brake assembly and RaceBox alignment remain unverified.
