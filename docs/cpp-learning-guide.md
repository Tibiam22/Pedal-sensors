# C++ Learning Guide

This guide connects C++ ideas to the firmware that currently exists. Read the
linked source while using this guide; the goal is to understand working project
code, not to memorize the whole language before the hardware test.

## Checkpoint 1: boot and heartbeat

Current source: `src/main.cpp`

### `#include`

```cpp
#include <Arduino.h>
```

An include makes declarations from a header available in the current source
file. `Arduino.h` declares framework features such as `Serial`, `millis()`, and
`delay()`. It does not automatically share functions that we write in other
project files; those functions will need their own headers later.

### Functions and `void`

```cpp
void printStartupBanner() {
  // ...
}
```

A function groups behavior under a name. The type before its name says what it
returns. `void` means this function performs work but returns no value.

The Arduino framework supplies a hidden `main()` function. It calls our
`setup()` once and then calls our `loop()` repeatedly. That is why this source
file does not define `main()` itself.

### Variables, types, and constants

```cpp
constexpr unsigned long kHeartbeatIntervalMs = 1000UL;
unsigned long lastHeartbeatMs = 0;
uint32_t heartbeatCount = 0;
```

- A variable is named storage whose value can change.
- A type specifies what kind of value is stored.
- `constexpr` makes the heartbeat interval a compile-time constant.
- `uint32_t` is an unsigned integer type with exactly 32 bits.

The variables are inside an anonymous namespace, limiting their names to this
source file. They persist for the lifetime of the running program.

### Objects and methods

```cpp
Serial.begin(115200);
Serial.println("[BOOT] Serial ready.");
```

`Serial` is an object supplied by Arduino. `begin()` and `println()` are methods:
functions associated with that object. The dot selects a method on the object.

Writing `Serial.println("[BOOT] Serial ready.");` is a **method call**: it asks
the `Serial` object to run its `println` method now. The text in parentheses is
an **argument** supplied to that call. A function call such as `millis()` does
the same kind of invocation without an object before the dot.

Here, `Serial` is connected to the FeatherS3's USB serial interface. An
**interface** is the defined way two components communicate. The firmware writes
bytes through this interface, Windows exposes it as a COM port, and a serial
monitor opens that port to display the bytes as text. The USB-C connector is
physical hardware; the COM port is Windows' software name for the channel.

`Serial.begin(115200)` and the monitor's `--baud 115200` use a conventional
serial speed setting. On a traditional UART, 115200 baud controls the physical
bit rate and the two ends must match. On this board's USB Serial/JTAG interface,
USB carries the data and the baud number does not set USB's physical speed. We
keep the same familiar setting in code and monitor, but do not interpret it as
the actual USB transfer rate.

### Conditionals and non-blocking timing

```cpp
const unsigned long nowMs = millis();

if (nowMs - lastHeartbeatMs >= kHeartbeatIntervalMs) {
  lastHeartbeatMs = nowMs;
  ++heartbeatCount;
}
```

`millis()` returns elapsed milliseconds since boot. The `if` body runs only when
at least one heartbeat interval has elapsed. Nothing pauses the processor while
it waits, so `loop()` remains available for later button and sensor work. This is
non-blocking timing.

`const` says `nowMs` cannot be changed after it is initialized. `++` increases
the counter by one.

The one-second `delay()` in `setup()` is different: it briefly blocks startup so
USB serial has time to become ready. It does not repeat during normal operation.

The line printed each second is a **heartbeat**: a simple sign that the program
is still looping and able to communicate. It is not a sensor reading and does
not prove an IMU works. A small heartbeat is useful in future embedded projects
when checking that a board boots, does not freeze, and can report status before
more hardware or features are added.

## Checkpoint 1 understanding check

Before adding the IMU, you should be able to explain:

1. Why `setup()` runs once but `loop()` repeats.
2. Why `printStartupBanner()` uses `void`.
3. What `nowMs - lastHeartbeatMs >= kHeartbeatIntervalMs` tests.
4. Why the heartbeat timing does not use `delay(1000)` inside `loop()`.

Later checkpoints will add sections here only when the corresponding C++ ideas
appear in real project code.

## Checkpoint 2: BNO086 initialization (physical test passed)

Current source: `src/main.cpp`. The photographed sensor is a SparkFun BNO086
Qwiic breakout, not the Adafruit BNO085 named in the original handoff. The
Qwiic cable supplies 3.3 V, ground, SDA, and SCL for I2C communication. `INT`
and `RST` are two additional signals that do not travel in that cable.

```cpp
BNO08x imu;
bool imuReady = false;
```

`BNO08x` is the class supplied by SparkFun's library; `imu` is one object of
that class. `bool` holds `true` or `false`. Here it records whether the sensor
initialization succeeded. It is **not** proof that motion readings work.

```cpp
imuReady = imu.begin(kImuI2cAddress, Wire, kImuIntPin, kImuResetPin);
```

`begin()` is a method call on `imu`. The four values in parentheses are
arguments: the sensor's I2C address, the I2C interface, the interrupt GPIO,
and the reset GPIO. The call returns a Boolean, which we assign to `imuReady`.
Then an `if` prints either READY or ERROR. Keeping the heartbeat in `loop()`
lets us distinguish a failed IMU initialization from a board that never booted.

The vendor pinout card, not the old PlatformIO A-pin aliases, determines our
physical wiring: BNO086 `INT` goes to the FeatherS3[D] hole marked `17`
(GPIO17), and BNO086 `RST` goes to the hole marked `18` (GPIO18). The I2C1
Qwiic socket uses GPIO8 for
SDA and GPIO9 for SCL. Raw GPIO numbers in the firmware avoid alias confusion.

### The I2C address `0x4B`

`0x` means the number is written in hexadecimal (base 16). `0x4B` is 75 in
decimal: `4 * 16 + 11`. It is the SparkFun breakout's default **7-bit I2C
address**. The Feather puts this address at the start of an I2C exchange so
the intended device knows to respond. It is not a memory location, a Windows
COM port, a sensor measurement, or a globally unique serial number. Devices
sharing one I2C bus ordinarily need different addresses. Two independent
Feather units can each use a sensor at `0x4B` because they are separate buses.
The IMU's ADR jumper can select `0x4A`, but we leave it unchanged here.

Checkpoint 2 understanding check (after seeing the physical result):

1. Which four connections does the Qwiic cable provide? Which two are separate?
2. What does `imu.begin(...)` return, and what is stored in `imuReady`?
3. If the firmware builds but prints `imu: ERROR`, what has and has not been
   proven?
4. Why do we use the Feather's marked `17`/`18` holes and numeric
   GPIO17/GPIO18 in code rather than older board-variant A-pin aliases?

## Checkpoint 3: three motion-report streams (physical test passed)

The current `src/main.cpp` requests acceleration, calibrated gyro, and
rotation-vector reports from the BNO086. The report interval is 20 ms for a
readable bench test, while Serial prints the latest values every 500 ms. The
output interval is not the same as the sensor's report interval.

`Vector3Sample` and `QuaternionSample` are `struct`s: each groups one reading
with its update time and report count. `pollImu()` uses a `switch` on the event
ID so acceleration, gyro, and quaternion events update their own samples.
Those report types may arrive at different moments; a printed line combines
the latest of each, not necessarily three simultaneously measured values.

`sampleFresh()` checks whether a report has arrived recently. This is stronger
than the Checkpoint 2 `imuReady` flag, which is set once during startup and
cannot tell whether data stopped later. Counts and changing measurements must
still be observed on the real board before Checkpoint 3 passes.

The quaternion is printed in `w,x,y,z` order. The SparkFun API calls its
components `real,i,j,k`, corresponding to `w,x,y,z`. Quaternion values are
unitless orientation components, not degrees; foot angle comes later.

## Checkpoint 4: provisional foot angle (stationary sim-rig test passed)

`src/main.cpp` now captures the first fresh quaternion after two seconds as a
**temporary neutral**. You must hold the shoe still during that interval; the
firmware does not yet check for stillness. A quaternion represents a 3D
orientation. The BNO086's sensor-fusion firmware estimates that orientation
from its motion sensors. The firmware calculates `neutral^-1 * current`, a
rotation relative to the starting shoe orientation. This makes the angle near
zero at neutral even if the sensor was not mounted perfectly level.

The three printed `candidate_xyz_deg` values are rotations around the IMU's
local X, Y, and Z axes. A firmly mounted sim-shoe test showed Y falling by
about 21–23 degrees on each of three pedal presses and returning near zero
after release. The selected `foot_angle_deg` now uses Y with a negative sign,
configured by `kFootAngleAxis` and `kFootAngleSign` near the top of the file.
After upload, three stationary sim-rig presses produced positive peaks of
25.7, 21.8, and 22.6 degrees, returning within about 2 degrees of neutral.
That confirms the selected axis/sign for this setup; kart calibration is
separate.

The formula uses the quaternion's scalar part `w` and the chosen axis
component with `atan2`; it reports degrees. `q` and `-q` describe the same
physical orientation, so the code chooses the shorter relative rotation to
avoid a false jump when the sensor changes quaternion sign. This simple
single-axis twist is useful for a hinge-like pedal motion, but mixed 3D foot
movements can couple into it. It is not a pressure reading or a verified
pedal-position estimate.

Neutral calibration is necessary because each time the enclosure is mounted,
the board may have a different starting orientation. Checkpoint 4 used an
automatic boot-time reference. Checkpoint 5 starts with an invalid neutral
and requires a deliberate two-second hold of a button wired between GPIO14
and GND. `INPUT_PULLUP` reads HIGH at rest and LOW when the switch closes.
The 40 ms debounce filters brief contact chatter, while the two-second timer
distinguishes calibration from a short tap. A successful hold copies a fresh
normalized quaternion to the neutral reference and marks it valid; an IMU
reset clears that flag. The mounted home-sim Checkpoint 5 functional test
passed, but kart validation has not. The earlier loose-box angle numbers were
not used to choose the axis; the secured sim-shoe press/release data were.

## Checkpoint 6: device states and guarded transitions

`DeviceState` in `src/main.cpp` is an `enum class`: a type whose values are
named modes such as `CALIBRATING`, `READY`, and `RECORDING`. Only one mode can
be current at a time. `setDeviceState()` changes the mode and prints the
transition. `updateDeviceState()` checks IMU health and calibration so a
disconnected or stale sensor cannot silently remain `READY` or `RECORDING`.
The `switch` in `deviceStateName()` translates an enum value into a readable
Serial label.

`handleShortPress()` is a guarded transition. A short press starts the
`RECORDING` **dry run** only from `READY` with valid calibration and fresh
sensor reports. Another short press stops it. A long hold while recording is
rejected because changing neutral in the middle of a future CSV recording
would make its angle values inconsistent. `RECORDING` currently means only a
state-machine test; it does not write to microSD until the next checkpoint.

The state machine is non-blocking: it checks button edges and elapsed time
in the normal `loop()` rather than waiting inside a long `delay()`. This lets
IMU polling and health checks continue while the user presses the button.

## Checkpoint 7: SPI and CSV files

`src/sd_logger.h` declares `TelemetryRow` and the logger functions;
`src/sd_logger.cpp` implements them. `main.cpp` includes the header because
`Arduino.h` does not declare our own functions in other project files. A
`const TelemetryRow &` parameter lets the logger read one row without copying
the whole struct or changing the caller's data.

SPI uses four signal roles: the Feather supplies clock (`SCK`) and data to
the card (`MOSI`/`MO`), receives data back (`MISO`/`MI`), and selects this
reader with `CS`. The exact FeatherS3[D] pinout assigns GPIO36/35/37 to
SCK/MO/MI; GPIO33 is a separate free pin chosen for CS. The reader's supply
is its photographed `3V3` pad, not the Feather's 5V or VBAT.

`startSdSession()` looks for an unused filename before opening in write mode,
because write mode would truncate an existing file. `appendSdSample()` formats
one CSV row into a small local array, then appends it to a larger RAM buffer.
The logger writes full buffers and calls `flush()` about once a second; stop
flushes the remainder and closes the file. This reduces per-row card writes,
but a sudden power loss can still lose recent buffered rows. A short write is
treated as an error rather than silently claiming a good recording.

`timestamp_us` comes from `esp_timer_get_time()`, a monotonic microsecond
counter since boot. It is not a wall clock. Independent brake/throttle units
will need post-recording alignment. A row is created when a fresh rotation
report arrives, and uses the latest accel and gyro reports; these streams are
not synchronized. The current 20 ms report requests do not prove 200 Hz.
