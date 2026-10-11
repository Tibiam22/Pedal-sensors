# Gas USB input power investigation

After SD mount errors and intermittent IMU failures, the user reported battery startup works but USB no longer powers the unit. Initial 0 V measurements were taken without USB connected and are excluded. Corrected user-reported USB-only measurements: 5V header to GND 0.11 V; 3V3 to GND 0 V. Serial port enumeration found COM1 only, no Feather COM3.

No USB connector or circuit fault has been confirmed. The earlier reversed battery connection is relevant history but does not establish the cause. Cable/source verification on another device and the outcome of flipped USB-C insertion have not been reported.

Manufacturer schematic inspected: https://github.com/UnexpectedMaker/esp32s3/blob/main/series_d/schematics/schematic-feathers3d-p1.pdf (sheet identifies FeatherS3D, Rev P4). USB connector VBUS is USB_P, followed by D5 to USB (5V header); D4 feeds VBUS for the regulator path. Charger LP4055A is attached to USB and VBAT. Therefore a low 5V header reading alone does not distinguish absent connector input, interrupted D5 path, or rail loading. Exact component placement and board revision must be verified on the physical board before component probing.

Next: all main power disconnected, visual inspection of USB socket/tongue, solder joints and adjacent power components; 200-ohm settled resistance from 5V to GND and 3V3 to GND. Do not probe the fine USB pins live or bypass protection components. Final enclosure/battery endurance and full readiness remain blocked pending hardware reliability checks.

## User stopped for the night

User reported the USB socket has no visible damage and does not move. New close-ups show crowded hand-soldered wiring; no definite bridge or failed USB component is established. User reported resistance briefly around 19 then returning to over-range (`1`); this is consistent with capacitance and does not establish a persistent low-resistance short. It is not clear whether that description applies to both rails independently.

In the unpowered 200-ohm check between Feather 3V3 and the SD reader supply pad, user reported the reading jumps to `1`. If probes remain firmly on the pads, this supports an intermittent SD supply connection. Repair has not yet been reported. Locate whether the interruption is at the Feather end, reader end or removable connector; resolder or replace the affected connection, then require steady near-zero resistance under gentle movement of wire insulation. Avoid adjacent-pad bridges and add strain relief.

Resume with USB and main battery disconnected. First fix and verify the SD supply connection. Then check SD startup and IMU reliability once USB power is restored. Verification that the same USB cable/source powers another device is still outstanding; do not attribute the USB issue to a specific component or the prior reversed battery connection without evidence. Main-battery operation was previously demonstrated after repinning, but the USB fault remains unresolved.

Lid LED standoffs interfere with battery clearance. User plans to relocate the LED in a future reprint and currently places the visible LED at the side. Do not close the lid with standoffs pressing on the battery. Extended enclosed 30-minute battery run and brake-unit assembly remain outstanding.
