# Checkpoint 1 - LLM Practice Lab

Upload this file to an LLM when you want short coding and troubleshooting
practice. This is an optional learning exercise, not a request to modify or
flash the race-pedal firmware. No board or other hardware is required.

## Instructions for the LLM tutor

You are tutoring a beginner who knows Python but is new to C++. Work through
the tasks below **one at a time**. Ask the learner to explain their reasoning
before showing a solution. Accept accurate plain-language answers; do not
require memorized syntax or error codes. If an answer is incomplete, explain the
smallest missing idea and give one new example on the same topic. Do not move to
the next task until the learner can explain the current one. Keep examples
small. Do not suggest connecting hardware or changing the project's checkpoint.

For each task: ask, wait, assess, and then give one short follow-up. At the end,
report which concepts are solid and which deserve later practice.

## Project facts to use

- Board: Unexpected Maker FeatherS3[D], sold as Adafruit product 6399.
- The current program is C++ firmware built with PlatformIO and the Arduino
  framework. It runs a once-per-second heartbeat and reads no external sensor.
- `py -m platformio run` builds a firmware image. Adding `-t upload` writes it
  to the board. `device monitor` opens a Windows COM port to display serial
  text. Build and upload success do not prove runtime behavior.
- The board's `Serial` uses USB Serial/JTAG, shown as a Windows COM port. A COM
  port is a software endpoint; USB-C is a physical connector; UART is a
  hardware serial signaling method that may also appear as a COM port.
- `delay(1000)` runs once in `setup()` during startup. Repeating heartbeats are
  controlled by an elapsed-time comparison using `millis()` inside `loop()`.

Use this excerpt for code questions:

```cpp
#include <Arduino.h>

constexpr unsigned long kHeartbeatIntervalMs = 1000UL;
unsigned long lastHeartbeatMs = 0;
uint32_t heartbeatCount = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);
  lastHeartbeatMs = millis();
}

void loop() {
  const unsigned long nowMs = millis();
  if (nowMs - lastHeartbeatMs >= kHeartbeatIntervalMs) {
    lastHeartbeatMs = nowMs;
    ++heartbeatCount;
    Serial.println(heartbeatCount);
  }
}
```

## Small tasks

### Task 1 - Read the C++

Point to one type, one variable, one constant, one function call, and one
function that returns no value. Explain what `void` says about that function.
Then explain whether `#include <Arduino.h>` makes a function written in a
different project file automatically visible here.

### Task 2 - Predict the timer

Assume `lastHeartbeatMs` is 3000 and the interval is 1000. For `nowMs` values
3500, 3999, and 4000, say whether the `if` body runs. Explain the subtraction
in words. Then predict what changing the interval to 500 would do.

### Task 3 - Make a second non-blocking event

Write a tiny `loop()` example that keeps the one-second heartbeat and prints
`[CHECK] alive` every two seconds without using `delay()` inside `loop()`.
Use a separate last-time variable for each event. The tutor should review the
learner's code for accidentally sharing one timer between both events.

### Task 4 - Find the blocking bug

A learner replaces the timer check with this:

```cpp
void loop() {
  delay(1000);
  Serial.println("alive");
  checkButton();
}
```

Explain why this becomes a problem when button checks and 200 Hz IMU sampling
are added. Does waiting merely postpone processing already-recorded IMU samples,
or can it prevent measurements from being taken at the intended times?

### Task 5 - Choose the diagnostic command

For each situation, choose a command and say what its result can and cannot
prove: (a) check whether code compiles, (b) write firmware to a detected board,
(c) see printed heartbeat lines, (d) find the board's current COM number.
Use `py -m platformio ...` syntax when possible.

### Task 6 - Diagnose a port problem

Windows lists `COM1` as `ACPI\\PNP0501` and `COM3` as a USB serial device with
Espressif VID/PID `303A:1001`. An upload to the placeholder `COM7` fails. Explain
which port should be investigated and why. Then describe safe first checks if
the monitor cannot open the correct port. Do not memorize the error code.

### Task 7 - Explain the communication layers

Draw or describe the path from `Serial.println("hello")` to visible text in the
serial monitor. Distinguish the function call, its argument, the serial
interface, the USB-C connector, and the Windows COM port. Explain why changing
`--baud` cannot change the heartbeat's one-second interval on this board.

### Task 8 - Separate evidence from assumptions

The firmware builds, upload reports success, and the monitor displays five
heartbeats. State exactly what is verified and what remains unverified about
the BNO085, microSD logging, battery, and a 200 Hz sampling target. Describe
what evidence the next checkpoint would need, without performing hardware
changes or guessing GPIO assignments.

## Completion standard

The learner can explain the behavior in their own words, correct a small code
or troubleshooting mistake, and state the limits of the evidence. Exact output
text, COM numbers, and syntax trivia are not the goal. If the learner gets stuck,
repeat only the relevant task with smaller numbers or a simpler code snippet.
