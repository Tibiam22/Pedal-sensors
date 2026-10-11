# Gas pedal wiring — October 11, 2026

Current button assignments, selected by the user on October 11: **GPIO12
calibration, GPIO14 record**, both momentary contacts to GND. No button-wire
swap is required. The diagnostic capture showed that the physical button being
held drives GPIO12 LOW while GPIO14 remains HIGH. Earlier entries below describe
the previous firmware assignment; the connection diagram and table reflect the
new mapping. Gas build (11.80 s) and upload (8.92 s) passed on verified spare
COM5, with flash hashes verified. `gas-button-roles-swapped-startup.txt` confirms
the running cal12/record14 mapping, IMU STREAMING, SD READY and UTC VALID.
`gas-swapped-buttons-validation.txt` then confirms GPIO12 calibration: threshold
reached at 2000 ms, neutral VALID and READY, released after 2680 ms. User reported
the test successful. GPIO14 recording and complete visual feedback remain to
be validated under this new mapping.

Latest status after the subsequent recording interruption: /S000016.CSV reached
1691 rows with calibration VALID and IMU STREAMING, then the USB capture lost
connection without a captured STOP. A fresh capture confirms a restarted MCU,
SD mount ERROR and UTC INVALID while the IMU streams. Startup recovery and file
readback are pending; this is a new fault after the button calibration passed.

Follow-up recovery check: SD is READY and IMU STREAMING. Explicit UTC setting
and RTC readback/advancing-second anchoring pass at 2026-10-11T07:19:44Z; the
unit returns to CALIBRATING awaiting GPIO12 neutral capture. Cause of the prior
UTC loss and backup retention remain unresolved. Saved CSV readback is pending.

After RTC recovery, fresh calibration and both button roles passed in serial:
/S000017.CSV recorded 2151 rows over 61.871 seconds, STOP completed and state
returned to READY. Visual sequence confirmation and CSV readback remain pending.

CSV readback now passes for S000017: all 2151 stopped rows, continuous UTC,
61.764-second sample span, mean 34.81 Hz and maximum gap 83.784 ms. All 17
card files are backed up with SHA-256 verification under bench/2026-10-11/gas.
Interrupted S000016 is readable but incomplete (1670 saved versus at least 1691
observed rows). RTC retention, battery operation and physical fit remain pending.

After card return and restart, the October 11 capture confirms IMU STREAMING,
SD READY and UTC VALID at 07:37:45Z without setting time. Neutral must be captured
again after boot. Battery-only operation on the spare and mechanical fit remain
pending; this observed retention does not resolve the earlier restart cause.

User subsequently confirms one-minute battery-only record/stop and the full
solid -> three-flash -> solid LED sequence. Post-test serial confirms READY,
calibration VALID, IMU STREAMING, SD READY and UTC VALID at 08:06:26Z without
setting time. Battery-run CSV readback, race-length endurance and mechanical
fit remain pending. Both button roles and LED feedback are now validated.

Battery-run readback now passes for S000018: 2371 rows, 67.383-second span,
continuous 2026 UTC, mean 35.17 Hz and maximum gap 80.003 ms. Eighteen files
are backed up with matching hashes. A future-file directory-date fix is built
and flashed; RTC now also initializes the ESP32 system clock in UTC
to address the card's 1979 metadata. Live RTC and SD clocks agree at
2026-10-11T08:18:11Z. S000019 hardware readback now passes: all 652 stopped
rows, continuous UTC and corrected directory calendar 2026-10-11 08:19:52.
Nineteen files are backed up with verified hashes. Mechanical clearance,
mounted movement and longer battery endurance remain to be completed.

Unit: GAS_1, replacement Unexpected Maker FeatherS3[D], SparkFun BNO086,
3.3 V SPI microSD reader, HW-084 DS3231 RTC, external green LED module,
separate momentary calibration and record buttons and single-cell LiPo. The underside
photo identifies the original board as **D-P2**. On October 10 the user
chose to use the working spare for one gas prototype before the October 11
race. Peripheral transfer is underway; recording and final assembly are not
yet validated.

This is the restoration diagram matched to the prepared `gas` firmware.
The October 10 two-button update was uploaded successfully to the spare
MAC 44:1B:F6:DC:AD:F0 on COM5. User reported buttons, power switch and LED
wired. Record-button start/stop and calibration VALID are now confirmed in
serial; switch shutdown and visual-feedback checks remain pending.
The subsequent RTC update moves RTC signals to GPIO1/3 on a separate I2C
controller. Its gas build and upload passed on verified spare COM5
(44:1B:F6:DC:AD:F0), with flash hashes verified. User reported RTC connected;
UTC set/readback and advancing-second anchoring passed on the separate bus.
After reconnecting the IMU to I2C1, the latest capture confirms IMU STREAMING
and UTC VALID after restart without another clock-setting command. A controlled
coin-cell backup-retention test remains pending. After the October 11 card and
reader check, SD reports READY alongside IMU STREAMING and UTC VALID. The
device subsequently reached calibration VALID and recorded/stopped
/S000015.CSV (244 rows, 7187 ms). Saved-file readback remains pending. User
reported the external LED stayed solid during recording, so recording feedback
currently fails. User traced IN to RX rather than TX; move IN to TX/GPIO43 with
USB/main LiPo disconnected and retest before claiming a visual-feedback pass.
After the LED correction, one October 11 capture reports IMU ERROR and the
user reports fast error flashing. After reconnection/power cycle and switching
ON, the latest capture restores IMU STREAMING, SD READY and UTC VALID.
Neutral calibration is required again. The cause of the preceding IMU startup
failure is not established; complete visual feedback still needs retesting.
The subsequent button-diagnostic firmware upload passed but its first observed
boot again reports IMU ERROR. A full switch OFF/ON recovery check is pending.
GPIO14 measured about 3.3 V released and near 0 V held per user. Diagnostic
messages now expose raw input states and detected hold duration.
After the subsequent OFF/ON cycle, startup recovery passes: IMU STREAMING,
SD READY and UTC VALID. The serial capture tool now sets DTR/RTS inactive before
opening; two captures confirm advancing uptime across monitor reconnection.
Neutral calibration remains pending in this boot.
It is not a claim that every photographed wire has been traced to its far
end. Wire-color and current-connection uncertainties are recorded below.
The original board's USB input-power fault remains unresolved and repair is
deferred. This diagram is now the restoration map for the working spare.
Verify that replacement on USB alone, then disconnect all power before wiring.

## Connection diagram

Lines represent electrical connections, not physical placement. RTC wire
colors are labeled from the user's terminal identification.
The 3V3 and GND junctions are a proposed tidy distribution arrangement for
reassembly, replacing the crowded Feather power joint.

```mermaid
flowchart LR
    subgraph F["Replacement FeatherS3[D] — GAS_1"]
        P["3V3"]
        G["GND"]
        Q["I2C1 Qwiic socket<br/>3V3 / GND / SDA8 / SCL9"]
        RSDA["GPIO1 — RTC SDA, separate bus"]
        RSCL["GPIO3 — RTC SCL, separate bus"]
        INT["GPIO17"]
        RST["GPIO18"]
        SCK["SCK / GPIO36"]
        MO["MO / GPIO35"]
        MI["MI / GPIO37"]
        CS["GPIO33"]
        TX["TX / GPIO43"]
        BTN["GPIO12 — internal pull-up"]
        REC["GPIO14 — internal pull-up"]
        EN["EN — main regulator enable"]
        BAT["Battery JST socket<br/>verify + and − before plugging in"]
    end
    P --- PJ["Insulated 3V3 distribution junction"]
    G --- GJ["Insulated GND distribution junction"]
    Q --- IMU["BNO086 Qwiic socket"]
    INT --- IMUI["BNO086 INT"]
    RST --- IMUR["BNO086 RST"]
    RSDA ---|White| RTCSDA["RTC SDA"]
    RSCL ---|Green| RTCSCL["RTC SCL"]
    PJ ---|Black| RTCV["RTC VCC"]
    GJ ---|Red| RTCG["RTC GND"]
    PJ --- SDV["microSD 3V3"]
    GJ --- SDG["microSD GND"]
    SCK --- SDCLK["microSD CLK"]
    MO --- SDMO["microSD MOSI"]
    MI --- SDMI["microSD MISO"]
    CS --- SDCS["microSD CS"]
    PJ --- LEDV["Green LED module VCC"]
    GJ --- LEDG["Green LED module GND"]
    TX --- LEDI["Green LED module IN"]
    BTN --- SW["Momentary calibration button<br/>hold 2 seconds while stationary"]
    SW --- GJ
    REC --- RSW["Momentary record button<br/>press/release starts or stops"]
    RSW --- GJ
    EN --- PWR["Latching power slide switch<br/>contact pair must be verified<br/>open = ON / closed = OFF"]
    PWR --- GJ
    BAT --- LIPO["1-cell 3.7 V nominal LiPo<br/>corrected connector polarity"]
```

## Pin and wire record

Use printed pad labels and end-to-end continuity, not color alone.
All GPIO numbers below are explicit in the current firmware. The I2C1
socket carries the same GPIO8/9 bus as the labeled SDA/SCL header pads.
Keep that IMU wiring intact. The new gas RTC configuration uses Wire1 on
free exposed GPIO1/3 instead, at 100 kHz. The physical I2C2 Qwiic socket
(GPIO15/16, separate 3V3.2 supply) remains unused; it is not where these
RTC wires connect. Do not join the RTC signals to IMU SDA/SCL or GPIO8/9.

| Device connection | Feather connection | Wire / evidence before removal |
| --- | --- | --- |
| BNO086 Qwiic socket | I2C1 Qwiic socket: 3V3, GND, SDA8, SCL9 | Four-wire plug visible in I2C1; user confirmed cable goes to IMU |
| BNO086 INT | 17 / GPIO17 | Yellow visible at 17; user confirmed INT-to-17 |
| BNO086 RST | 18 / GPIO18 | Green visible at 18; user confirmed RST-to-18 |
| RTC SDA | 1 / GPIO1 | White; user reported rewiring, RTC communication passed |
| RTC SCL | 3 / GPIO3 | Green; user reported rewiring, RTC communication passed |
| RTC VCC | Main 3V3 supply | Black, user confirmed RTC terminal color; shared supply branch previously identified |
| RTC GND | GND | Red, user confirmed RTC terminal color |
| microSD 3V3 | Main 3V3 supply | Black in the October 5 wire record; recheck this replacement-reader cable before restoration |
| microSD GND | GND | Red in the October 5 wire record; recheck this replacement-reader cable before restoration |
| microSD CS | 33 / GPIO33 | White in the October 5 wire record; GPIO33 is on the other header edge from the SPI trio |
| microSD CLK | SCK / GPIO36 | Blue at SCK in the new photos and October 5 wire record |
| microSD MOSI | MO / GPIO35 | Green at MO in the new photos and October 5 wire record |
| microSD MISO | MI / GPIO37 | Yellow at MI in the new photos and October 5 wire record |
| External green LED IN | TX / GPIO43 | October 11 user traced spare IN to RX by mistake; correction to TX and visual retest pending |
| External green LED VCC | Main 3V3 supply | User confirmed VCC-to-3V3; wire color not recorded |
| External green LED GND | GND | User confirmed GND-to-GND; wire color not recorded |
| Calibration button contact A | 12 / GPIO12 | Both long holds in gas-button-hold-control-lines-fixed.txt drive GPIO12 LOW; user selected this as calibration |
| Calibration button contact B | GND | Momentary contact to GND; new firmware role requires bench validation |
| Record button contact A | 14 / GPIO14 | Previously calibration; user selected this as record, new role requires bench validation |
| Record button contact B | GND | May share calibration GND junction; no external 3V3 connection |
| Power slide switch verified contact A | EN | Wired and OFF/ON cycle reported by user; OFF-state rails/LED extinction not independently confirmed |
| Power slide switch verified contact B | GND | Pair must stay closed in one slide position and open in the other; leave other terminals unused |
| LiPo positive | JST positive contact / BAT net | Red after connector repinning; previously checked approximately +3.75 V |
| LiPo negative | JST negative contact / GND | Black after connector repinning; verify each battery's own connector |

Both buttons use INPUT_PULLUP and connect their signal to GND when pressed,
with no external 3V3 wire. Calibration uses GPIO12-to-GND and a two-second
hold while stationary. Record uses GPIO14-to-GND and toggles recording on
a debounced press/release, after calibration and the normal readiness checks.
Calibration alone cannot start or stop a file in the prepared gas build.
Calibration is rejected while recording; press record to stop first. A record
button held at startup must be released before its next press can act. An
overlapping calibration/record gesture cannot start a recording, but stopping
an existing recording remains available. These behaviors await bench testing.

Only use button contacts that are open when released and near zero ohms when
pressed. On a four-legged tactile button, some legs are permanently connected;
identify a contact pair with the unpowered meter instead of relying on physical
orientation. The photograph does not establish the two buttons' terminal pairs.
Other firmware environments retain the older GPIO14 short-press/long-press
behavior unless PEDAL_RECORD_BUTTON_PIN is enabled.

The LED is the existing three-pin module with its onboard resistor, not a
bare LED. Its IN pin is driven high to light. The `gas` build uses GPIO43;
it does not use the onboard RGB LED as the recording indicator. Feedback:
calibration needed = brief pulse every two seconds; ready = solid;
recording = three quick flashes every two seconds; error = continuous 4 Hz.

RTC backup: CR2032 installed, positive face up; charging-path D2 was removed
and backup retention previously passed. Do not restore the removed diode for
the non-rechargeable cell. Leave RTC 32K/SQW outputs unused. The microSD
reader is 3.3 V only: do not connect it to 5V or BAT.

For RTC restoration, disconnect USB and the main LiPo and remove the backup
cell before soldering. RTC VCC is black to main 3V3 and RTC GND is red to GND;
these colors are nonstandard and must follow the user's verified terminal
labels. Connect white SDA only to pad 1 and green SCL only to pad 3 using
short insulated wires, keeping the IMU bus free of the removed RTC branches.
Reinstall the CR2032 positive face up after wiring, then set/check UTC and
backup retention. The module's charging D2 must remain absent.

The Feather main **3V3** supply and the separately labeled **3V3.2** output
are different regulator outputs. This diagram specifies main 3V3 for the
external RTC, reader and LED. Do not substitute 3V3.2 during this fault check.

## Power slide control — proposed, not yet tested

The October 10 lid photo shows the slide control's exposed terminals, but
does not establish the contact mapping. With USB, LiPo and any RTC backup
power absent, use the meter's 200-ohm range to identify a pair that reads
near zero in one slide position and overrange ("1") in the other, without
holding the slider. On a conventional three-terminal pole this is the
middle and one outer terminal; verify instead of relying on appearance.
For a multi-pole switch, use only one verified pole and leave all other
terminals unconnected and insulated from nearby wiring.

Connect this verified pair between Feather EN and GND. EN is the header
pad between BAT and 5V. Closed contacts pull EN low and turn the main 3V3
regulator off; open contacts allow it to turn on. There is no polarity
between the two selected switch terminals, and no firmware change is needed.
Do not connect this switch to 3V3, BAT, 5V, RST or a button GPIO. The calibration
button is GPIO12-to-GND and record is GPIO14-to-GND. This is regulator shutdown rather than battery
disconnection: USB charging/input indicators can remain active and the RTC
backup cell remains independent. Stop recording and close the file before
switching off. Wiring and actual ON/OFF rail behavior remain unverified.

## Record before removing wires

User confirmed button black-to-GND, LED VCC-to-3V3/GND-to-GND, and IMU
Qwiic/INT-to-17/RST-to-18. RTC terminal colors are VCC black, GND red,
SDA white and SCL green. The LED
IN connection is specified by firmware and suggested by the white TX wire
in the photo, but its far end has not been traced in this update. These are
documentation gaps, not instructions to change additional wiring blindly.

Before desoldering, disconnect USB and the main LiPo and remove the RTC
CR2032 so the external module is also unpowered. Coin-cell removal was not
required for the earlier powered USB rail voltage measurements. Removal with
RTC VCC also absent stops timekeeping; reinstall the cell and set/check UTC
after reassembly before recording. See the manufacturer's
[DS3231 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/DS3231.pdf)
for battery-backed timekeeping. Cell removal has been recommended, not yet
confirmed completed.

With all power disconnected, label both ends of every wire
with **device, signal and Feather pad**. Label wires that are already loose
as disconnected. Preserve the Qwiic connector's identity as I2C1. For crowded
power joints, identify each branch separately instead of calling every black
wire ground: the reader's historical supply wire is black and ground is red.

Unplug removable cables before desoldering. Lift each soldered wire only while
the solder is molten and insulate loose ends separately. Bare-board testing
means no LiPo, Qwiic cable or external soldered wires remain attached.
Connect only USB, using the cable/source that powers the spare. On DC 20 V,
measure GND-to-5V and GND-to-3V3. The external LED is disconnected and sensor
initialization errors in this configuration are expected; use rail voltages
and onboard power indication for this test.

October 10 result after removal: photos show the original Feather bare,
Qwiic sockets and LiPo socket empty. User reported USB-only 5V-to-GND
approximately 0.1 V and 3V3-to-GND 0 V; no onboard power indication.
The external wiring is removed and USB power remains faulty. Settled unpowered
200-ohm checks on 5V and main 3V3 remain overrange. After correcting USB-A probe
contact with the shell, cable-connected input resistance also settles at "1"
on both original and working spare. No persistent low-resistance input short
or particular failed component is established. Restore the peripheral wiring
to the working spare; leave the faulty original separate for later repair.
See [replacement and prototype test plan](bench/2026-10-10/gas-spare-transfer.md).

## Preserved photos and source references

Original, unedited photos supplied October 10 before planned wire removal:

![Feather underside and soldered wire colors](bench/2026-10-10/gas-wiring-before-removal-underside.jpg)

![Feather top and occupied I2C1 connector](bench/2026-10-10/gas-wiring-before-removal-top.jpg)

Firmware sources: `src/main.cpp` (IMU, configurable button GPIOs, pull-up), `src/sd_pins.h`
(SPI/CS), `platformio.ini` (`gas`: LED43, calibration12/record14, RTC SDA1/SCL3 and GAS_1), and
`src/rtc_clock.cpp` (separate I2C RTC in the gas build).

Historical wire-color record: October 5 SD recovery in
`docs/checkpoint-tests.md`. Latest power investigation:
[USB firmware review](bench/2026-10-10/gas-usb-firmware-review.md).

Manufacturer references:
[FeatherS3D pinout](https://github.com/UnexpectedMaker/esp32s3/blob/main/series_d/pinout_cards/feathers3d_pinout.jpg)
and [power schematic](https://github.com/UnexpectedMaker/esp32s3/blob/main/series_d/schematics/schematic-feathers3d-p1.pdf).
The downloaded schematic title block says Rev P4; the physical photo says
D-P2. Do not infer component locations from the schematic alone.
