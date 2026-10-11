# Gas RTC backup and subsequent recordings

The user removed D2 from the HW-084 RTC module. With main power and the cell absent, they reported one empty D2 pad to the holder positive contact reading 0.05 and the other reading over-range (`1`). A CR2032 was then installed.

`gas-rtc-cr2032-set.txt` records SET PASS followed by UTC VALID. After the requested complete main-power removal and reconnection, `gas-rtc-cr2032-cold-start.txt` records UTC VALID at 2026-10-08T07:52:46Z without a set command. The power removal itself was performed by the user; the capture starts after boot. Backup retention passes on that reported procedure.

`gas-post-cold-recordings-status.txt` shows READY, VALID calibration, SD READY, IMU STREAMING and UTC VALID after the subsequent recordings.

Three new recordings were copied from F: without modifying the card and SHA256 matched against their sources. All passed `tools/inspect_recording.py`: complete parseable rows, finite sensor values, GAS_1 device ID, matching session ID, VALID calibration and UTC, strictly increasing boot and UTC timestamps, and constant UTC minus boot timestamp within each file.

| File | Rows | Span (s) | Mean rate (Hz) | Maximum gap (ms) | Foot angle range (degrees) |
|---|---:|---:|---:|---:|---|
| S000009.CSV | 1299 | 38.478 | 33.73 | 67.628 | -0.03 to 0.55 |
| S000010.CSV | 212 | 6.289 | 33.55 | 60.008 | -10.21 to 0.63 |
| S000011.CSV | 3340 | 97.771 | 34.15 | 67.039 | -21.20 to 1.08 |

S000011.CSV is the preferred movement evidence, UTC 2026-10-08T08:06:53.092390Z through 08:08:30.863557Z. The extra short sessions are readable as well. Sampling remains uneven at approximately 34 Hz; this does not establish a guaranteed higher rate, absolute angle calibration, or RaceBox alignment.

SHA256:

- S000009.CSV: 2A1ADDABE2E130D95363CD0EA90F7C4A67CF647CAA5D365870053EB4AA7DE2A8
- S000010.CSV: A18307492DA97D833F81FBDB921FF72FEACA254DABFD7147027209CCFDA7406B
- S000011.CSV: C2EFFFE9705280249B97AE4391958FDCE0835643E32660FF40E87797B6D45161

Remaining completion work: secure and isolate electronics and main battery, strain relief, lid/access/strap checks, battery-powered enclosed physical test, and brake-unit assembly and validation. Main-battery specification, polarity and endurance are not established by these checks.
