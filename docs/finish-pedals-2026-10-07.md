# Pedals completion checkpoint — October 7, 2026

Recovered from the chat transcript; historical test results below have not
been repeated on the hardware today.

## Established before this session

- Replacing the SD reader and wires restored initialization and exact readback.
  The original assembly was implicated; the individual failed part is unknown.
- Full firmware calibrated, recorded, stopped and returned to READY.
- S000002 and S000003 passed CSV inspection; the user confirmed S000003
  followed a full power cycle and the preceding file remained intact.
- S000005 passed with 1084 rows, a 30.743-second span, mean 35.23 Hz and
  maximum gap 80.044 ms. The 4 MHz build banner and stop evidence were not saved
  in the transcript, so its installed transfer frequency remains unconfirmed.
- DS3231/AT24C32 hardware is on hand. RTC reading and visible LED feedback
  are absent from the current source. CSV timestamps are boot-relative only.

## Completion order

1. Pick up enclosure today. Inspect lid, wings, fasteners, USB and SD access.
2. With power disconnected, dry-fit electronics; isolate mounting pads and
   battery, secure boards and wires, add strain relief, and check lid clearance.
   Preserve the working SD wiring. Leave the enclosure serviceable for testing.
3. Confirm actual RTC wiring/backup supply, LED type/pin/resistor, battery
   capacity/polarity and brake/throttle unit identities before hardware-specific
   firmware integration.
4. Integrate and validate UTC and visible ready/recording/error feedback.
5. For each unit: cold boot/readback, still neutral calibration, record timed
   movements, normal stop, retrieve and inspect file; repeat after power cycle.
   Preserve originals and serial startup, timing, stop and error evidence.
6. Check continuous valid UTC rows, unique filenames, retained prior files,
   sampling gaps, straps and visible feedback. Then close the enclosure.
7. Run a 30-minute enclosed battery recording and a movement test for each unit.
8. Finish remaining assembly Thursday October 8 before the physical rehearsal;
   validate RaceBox alignment and record any remaining blockers.

## Evidence still needed

Enclosure pickup/assembly status; connected unit; RTC wiring and backup cell;
LED details; battery details; UTC validation; repeated cold-start evidence;
enclosed battery/movement tests; RaceBox rehearsal. No readiness pass may be
inferred from a successful build alone.

Detailed earlier evidence: [race readiness](race-readiness-2026-10-11.md).

## Current gas unit — October 7

Enclosure picked up; one unit partially assembled. Feather connected on COM3.
RTC and external LED not wired. Live serial read initially showed SD ERROR;
after the reader was returned, it showed SD READY and IMU STREAMING. User
reports completing and stopping the requested short baseline run. Its CSV
and stop row count have not yet been retrieved, so file integrity is pending.

The first unit is gas, using the green DIYables 10mm module. The `gas` build
sets CSV device_id to GAS_1 and uses GPIO43 (the exposed TX pad) for LED IN.
Native USB serial does not use that pad. Wire with USB and LiPo disconnected:
module VCC to Feather 3V3, GND to GND, IN to TX/GPIO43. Follow printed pin
labels; the module contains its own current-limiting resistor.

Patterns: calibration needed = 150 ms pulse every 2 s; ready = solid;
recording = 500 ms on/off; error = 125 ms on/off; startup = off.
These patterns and the gas build require physical validation. RTC support is
still absent; this is an intermediate LED integration build, not a race pass.

## RTC integration — October 8

The preceding intermediate-build status is superseded: user confirmed the
green LED pulse/solid/recording-blink/solid sequence. User reports RTC wired
to the shared I2C bus; its backup holder is empty (cell described as "CS 2032",
likely CR2032). Backup circuitry/cell compatibility and retention are pending.

Gas firmware now includes checked DS3231 register access, explicit UTC setting,
second-edge anchoring, UTC recording gate and UTC CSV columns. Both gas and
legacy firmware builds pass. Gas uploaded successfully on COM3. The live test
passed explicit UTC write/readback and observed advancing seconds:
`[TIME] SET PASS epoch_s=1791441651` followed by
`[TIME] UTC VALID 2026-10-08T06:40:52Z`. SD stayed READY and IMU STREAMING.
Source evidence: `gas-rtc-startup-2026-10-08.txt`.

The UTC-aware CSV inspector passes four regression cases (legacy, valid UTC,
invalid UTC status and changed UTC offset). Physical UTC recording capture:
`gas-utc-workflow-2026-10-08.txt`; file retrieval/inspection, stopped row count,
cold startup, battery endurance and enclosure movement remain pending.

Live UTC-build recording now passed calibration/start/normal-stop on gas:
`S000008.CSV`, `rows=1089 elapsed_ms=31010`, then RECORDING -> READY.
Timing: 93 writes, 32 syncs, maximum write 8661 us, maximum sync 14534 us,
694127 us summed write/sync time. No recording/UTC error in this capture.
This is serial evidence only; retrieved-file integrity and continuous UTC rows
still require inspection of S000008.CSV. SD/IMU/RTC and LED are operating
together on USB; battery and mechanical acceptance are still open.

Retrieved-file verification on October 8: S000008.CSV is 151705 bytes with a
final newline and 1089 complete data rows, matching the serial stop count.
Device GAS_1, session S000008 and calibration VALID throughout; numeric fields
finite and quaternion norms 0.999954..1.000043. Boot timestamps and UTC are
strictly increasing, every utc_status is VALID, and UTC-minus-boot is constant.
UTC span 2026-10-08T06:43:52.462189Z to 06:44:23.402118Z (30.939929 s).
Mean rate 35.16 Hz, median gap 20.029 ms, maximum gap 67.720 ms; 288 of 1088
intervals exceed 40 ms and none exceed 100 ms. These are measured diagnostics,
not a guaranteed rate or acceptance threshold. Sampling remains uneven.

All eight card CSVs (including the historical empty failed S000001) were copied
unchanged to `bench/2026-10-08/gas/` and SHA256-verified against the card.
No source-card files were modified. The readable UTC file passes; absolute
clock accuracy/RaceBox alignment, RTC backup retention, repeated cold starts,
mechanical fastening, enclosed battery endurance and movement remain open.

Cold-reconnection check on October 8: with the RTC holder still empty, live
serial reports SD READY and IMU STREAMING, but UTC INVALID and device ERROR.
Recording is blocked as designed. The power-on banner was not captured; do
not infer the precise RTC startup failure cause from this later state query.
Evidence: `gas-cold-start-2026-10-08.txt`. Backup retention is not passed.
Coin-cell listing identifies Voniko CR2032 3 V; actual RTC module charging
circuitry has not yet been inspected. Keep the cell out pending that check.

### October 10 resume and added controls

Latest scope decision: user chose the working spare Feather for GAS_1 and
one pedal prototype for the October 11 race test. Defer original-board repair,
second-unit assembly and version-2 PCB work. Transfer and replacement-board
validation remain pending. Follow the
[replacement test plan](bench/2026-10-10/gas-spare-transfer.md) and
[current wiring map](wiring-gas.md). The original-repair priority below is
historical and superseded by this decision.

Before removing the original Feather's external wiring, use the current
[gas wiring diagram and preserved photos](wiring-gas.md). This reference
matches the `gas` firmware and marks unconfirmed physical endpoints and
wire colors. External wiring has now been removed; the bare-board USB-only
test still reads approximately 0.1 V at 5V and 0 V at main 3V3. Unpowered
200-ohm checks on both rails remain overrange ("1"); no persistent
low-resistance short is established. The comparison cable is USB-A to USB-C.

The later bench reports supersede the empty-holder note above: RTC D2 was removed, CR2032 installed and backup retention passed on the user-reported power-removal procedure. Readable gas files through S000013 are backed up; S000012 contains the approximately 65-second battery-only run. Recording LED feedback is now three quick flashes followed by a pause, physically confirmed.

Current priority is repairing the original Feather's USB input-power fault. Battery-powered firmware/USB communication works; removal of the battery with USB connected immediately stops the board and removes COM3. USB-only rail measurements were 5V 0.11 V, 3V3 0 V. The user verified the cable/source powers another device, and the same-model spare enumerates COM6. Focused source review found no firmware control explaining that loss of input power. No failed component has yet been identified. User explicitly chose repair of the original rather than wiring transfer to the spare. See bench/2026-10-10/gas-usb-firmware-review.md.

After repair, user requests integration of the enclosure power and record controls. Verify the actual switch type and contacts before wiring. The existing momentary GPIO14-to-GND input already supports a two-second hold for neutral calibration and short presses for record/stop. For a latching power switch, EN-to-GND is a candidate based on the manufacturer schematic (closed disables the main regulator); this is not wired or tested yet. A momentary power button needs a different design. Stop and close the recording before switching power off. Validate both controls, battery clearance/strain relief and the extended enclosed recording before readiness.
