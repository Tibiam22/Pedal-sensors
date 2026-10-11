# Gas recordings retrieved October 11, 2026

Copied S000001.CSV through S000019.CSV from the computer reader at F:\ into
this directory without modifying the card. All 19 copies match their source
SHA-256 hashes, recorded in `backup-manifest.json`. S000001.CSV is the known
historical zero-byte failed recording.

Validated with `tools/inspect_recording.py` against the copied originals.
The checked files have complete schema rows, finite motion fields, GAS_1 identity,
matching session IDs, calibration VALID, strictly increasing boot and UTC
timestamps, and constant UTC-to-boot offset within each file.

| File | Saved rows | Timestamp span | Mean rate | Maximum gap | Result |
| --- | ---: | ---: | ---: | ---: | --- |
| S000015.CSV | 244 | 7.000006 s | 34.71 Hz | 61.751 ms | Structure/UTC pass; matches prior stop row count |
| S000016.CSV | 1670 | 48.940640 s | 34.10 Hz | 121.795 ms | Readable partial recording; no clean stop captured |
| S000017.CSV | 2151 | 61.764180 s | 34.81 Hz | 83.784 ms | Structure/UTC pass; matches all 2151 stopped rows |
| S000018.CSV | 2371 | 67.383299 s | 35.17 Hz | 80.003 ms | Structure/UTC pass; user-confirmed battery-only run |
| S000019.CSV | 652 | 18.824185 s | 34.58 Hz | 76.041 ms | Structure/UTC pass; all stopped rows; corrected FAT date |

S000017 UTC span: 2026-10-11T07:23:51.184415Z through
2026-10-11T07:24:52.948595Z. Serial STOP elapsed time is 61.871 seconds;
the CSV span measures first-to-last saved sample. Foot angle ranges from
-79.77 to +3.67 degrees. This is a provisional shoe orientation measure,
not calibrated throttle opening. Sampling is uneven and is not 200 Hz.

S000016 UTC span: 2026-10-11T07:09:20.719917Z through
2026-10-11T07:10:09.660557Z. Serial had reached at least 1691 rows before
the connection dropped; the saved file is 21 rows short of that last observed
count. Its saved rows pass structure/UTC validation, but the session remains
incomplete. Preserve it unchanged rather than treating it as a fully stopped run.

S000015 UTC span: 2026-10-11T06:14:35.588428Z through
2026-10-11T06:14:42.588434Z. Foot angle is nearly stationary (-0.15..-0.13
degrees), consistent with the earlier short bench recording.

RTC time was explicitly reset before S000017 after the prior restart left UTC
invalid. Within-file UTC continuity passes; backup retention through power loss,
absolute accuracy and alignment to RaceBox remain separate checks. Battery-only
operation/endurance on the spare and mechanical clearance still need validation.

S000018 is the subsequently retrieved battery-only test, copied and hash-verified
in the same manifest. UTC span 2026-10-11T08:03:38.367237Z through
2026-10-11T08:04:45.750536Z, foot angle -53.34..24.25 degrees. User confirms
recording with USB unplugged, stopping and the full solid/three-flash/solid LED
sequence. Post-test live state was READY with calibration VALID, IMU STREAMING,
SD READY and UTC VALID. This passes a short battery recording and saved-file
readback on the spare; race-length endurance remains untested.

The card's directory dates on retrieval show December 31, 1979 for all 18
files, including this recording. The CSV UTC fields above are valid 2026
timestamps; the 1979 metadata does not describe their capture dates. The
firmware previously never set the ESP32 system clock used by FAT file dates.
Future-file date correction in `src/rtc_clock.cpp` is built and flashed. Live
RTC and SD clocks agree at 2026-10-11T08:18:11Z; new-file metadata readback
passed with S000019 as detailed below. Existing
original file metadata and contents are preserved.

S000019 reopens with all 652 rows reported by serial STOP (elapsed_ms=18927).
UTC span is 2026-10-11T08:19:34.825244Z through 08:19:53.649429Z, with a
constant UTC-to-boot offset and strictly increasing UTC. Angle spans
-57.83..0.37 degrees. The card's directory calendar now reads
2026-10-11 08:19:52, consistent with the UTC stop time at FAT's two-second
resolution. This is a timezone-less UTC calendar; Denver local time at stop
was 02:19:53 MDT. The 1979 future-file metadata bug is fixed and verified.
Older recordings retain their historical directory dates.

S000019 is 91066 bytes; source and backup SHA-256 match:
766C900DCA5BC83C612FCED29EB7073E924B258F9227BE2DC1337347C33778DC.
This 19-second run does not establish an hour-long rollover or endurance pass.
