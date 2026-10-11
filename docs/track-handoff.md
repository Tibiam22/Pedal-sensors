# Gas prototype: personal laptop and track handoff

## Current checkpoint

This is the entire current project checkout: firmware, PlatformIO configuration,
wiring photos/notes, serial evidence, CSV backups, validation tools and learning
documents. GitHub repository: https://github.com/Tibiam22/Pedal-sensors (private).
Temporary PDF extraction files, build products and Python caches are excluded.
Historical transcript attachment links may reference the original PC; the
current wiring photos and CSV evidence under `docs/bench/` are included.

One gas unit uses the working spare FeatherS3[D]. The original board's USB
power fault and brake assembly are deferred. Latest verified firmware is `gas`,
with GPIO12 calibration, GPIO14 record, LED TX/GPIO43 and separate RTC SDA1/SCL3.
See [wiring-gas.md](wiring-gas.md) before changing any connection.

User confirms enclosure assembly and mounted fit are complete. Full firmware,
buttons/LED, SD readback, a one-minute battery-only run and future-file FAT date
correction pass. All 19 recordings are backed up with verified SHA-256 in
`bench/2026-10-11/gas/backup-manifest.json`. S000019 contains all 652 stopped
rows and continuous UTC; its FAT date is October 11, 2026. Older directory
dates remain 1979. Use CSV `utc_timestamp_us` for data alignment.

Longer battery operation and repeatability in the final mounted assembly remain
pending. User plans to test seated in the kart before the next race and bring
chargers. Sampling is about 35 Hz with uneven intervals; `foot_angle` measures
shoe orientation and is not calibrated throttle percentage. A prior unexplained
restart lost part of S000016; it is preserved and marked incomplete. An hourly
UTC rollover problem has not been reproduced or validated by a one-hour test.

## Set up the personal laptop before leaving

Install Git and Python 3, sign into GitHub as an account with access to the
private repository, then run the following in PowerShell. Git may open the
GitHub sign-in flow; use that rather than embedding a password/token in a URL.

```powershell
git clone https://github.com/Tibiam22/Pedal-sensors.git
cd Pedal-sensors
py -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r requirements.txt
.\.venv\Scripts\python.exe -X utf8 -m platformio run -e gas
.\.venv\Scripts\python.exe -m unittest discover -s tools -p "test_*.py"
.\.venv\Scripts\python.exe tools/inspect_recording.py docs/bench/2026-10-11/gas/S000019.CSV
```

The first build downloads the platform, compiler, framework and libraries.
Complete this while internet is available so subsequent builds can use the
laptop's cache. The platform is pinned to the tested `espressif32@7.1.3`;
libraries are pinned in `platformio.ini`. This does not copy caches from the
original desktop. On macOS/Linux, use `python3` to create the environment and
`.venv/bin/python` for subsequent commands.

Open this cloned folder as a project in Codex or your editor. Start a new chat
with: "Continue the gas pedal prototype. Read docs/track-handoff.md and
docs/wiring-gas.md first. Assembly and mounted fit are done. Help validate the
track battery recording and preserve the known-working gas firmware."

## USB diagnostics and optional upload

The unit already has the tested firmware; uploading is only necessary after a
code change. Determine its port on this laptop, which may differ from COM5:

```powershell
.\.venv\Scripts\python.exe -m serial.tools.list_ports -v
```

Replace COM5 with the actual Feather port below. With the SD installed and
power switch ON, inspect live status without deliberately toggling reset lines:

```powershell
.\.venv\Scripts\python.exe -X utf8 tools/capture_serial.py --port COM5 --seconds 20 --query-time --output docs/bench/track/startup.txt
```

Expect IMU STREAMING, SD READY and UTC VALID, plus a matching SD file clock.
`TIME?` only reads time. If UTC is invalid, stop recording and check RTC wiring
before setting it from a laptop with a verified current clock:

```powershell
.\.venv\Scripts\python.exe -X utf8 tools/capture_serial.py --port COM5 --seconds 20 --set-utc --query-time --output docs/bench/track/utc-set.txt
```

Do not set the clock during recording. If changing firmware, close serial
monitors first and use the gas environment explicitly:

```powershell
.\.venv\Scripts\python.exe -X utf8 -m platformio run -e gas -t upload --upload-port COM5
```

Upload resets the MCU and clears neutral calibration. If the IMU fails after
upload, close the monitor and fully switch OFF for at least three seconds,
then ON and inspect fresh status. Recalibrate after each startup and mounting.

## Track rehearsal and retrieval

1. Charge the unit; have the charger, known-good USB data cable, SD reader,
   laptop and straps available. Keep spare batteries identified by verified
   connector polarity.
2. Seated in the kart, check enclosure/straps and free full pedal travel again.
   Hold GPIO12 calibration for at least two seconds while still in neutral.
   Solid green means READY.
3. With USB unplugged, press/release GPIO14 to record. Three quick flashes
   repeat during recording. Make identifiable press/release movements at the
   beginning, middle and end. Target at least 30 minutes; note actual duration.
4. Press/release GPIO14 to stop and wait for solid green before switching OFF.
   Perform another short run after a power cycle and fresh calibration.
5. Switch OFF and disconnect USB/main LiPo before retrieving the card. Keep
   the RTC coin cell installed. Copy originals to a new dated directory,
   preserving filenames, and compare source/copy SHA-256 with `Get-FileHash`.
   Never overwrite an earlier same-named backup from another unit/card.
6. Inspect each copied CSV with `tools/inspect_recording.py`. Confirm usable
   duration, complete rows, increasing UTC, movement response and no reset or
   unexplained loss. Save blockers and the actual test outcome. A short run
   passes only that duration; bringing a charger does not establish endurance.
7. If combining with RaceBox, retain both original logs, note device/session
   identities and a shared timing reference, then compare exported UTC. Absolute
   alignment accuracy has not yet been measured.

## Continue work between computers

Before starting on a computer, use `git pull --ff-only`. After work, review
`git status` and the diff, add the intended source/docs/evidence files, commit
and push. Preserve original recordings. Avoid editing/pushing divergent copies
on both computers at once; keep each computer's work committed and pushed before
switching. Do not force-push over another computer's changes.
