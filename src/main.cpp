#include <Arduino.h>
#include <math.h>
#include <esp_timer.h>
#include <Wire.h>
#include <SparkFun_BNO08x_Arduino_Library.h>
#include "sd_logger.h"
#include "sd_pins.h"
#include "rtc_clock.h"

// LEARNING NOTE:
// The Arduino framework supplies the hidden `main()` entry point. It calls our
// `setup()` once and then calls `loop()` repeatedly.
//
// Learn:
// - functions
// - return values
// - variables
// - types
// - scope
// - includes

namespace {
// LEARNING NOTE:
// `constexpr` means this value is evaluated at compile time.
// It is a constant, so the compiler can optimize it.
//
// Learn:
// - const
// - constexpr
// - constant expressions
constexpr unsigned long kHeartbeatIntervalMs = 1000UL;
// Diagnostic output is slower than the sensor reports so Serial stays readable.
// This is not the final 200 Hz recording configuration.
constexpr unsigned long kTelemetryPrintIntervalMs = 500UL;
constexpr unsigned long kSampleStaleMs = 1000UL;
constexpr uint16_t kImuReportIntervalMs = 20;
constexpr unsigned long kButtonDebounceMs = 40UL;
constexpr unsigned long kCalibrationHoldMs = 2000UL;
constexpr float kCalibrationMaxGyroRadS = 0.15f;
constexpr float kRadiansToDegrees = 57.2957795f;
// Secured sim-shoe test: Y fell about 21-23 degrees on each press and returned
// near zero on release. Invert it so a press reads positive. Kart use and
// deliberate neutral calibration still require separate validation.
constexpr char kFootAngleAxis = 'Y';
constexpr float kFootAngleSign = -1.0f;

// FeatherS3[D] I2C1 uses GPIO8/9. Its physical A0/A1 pads use GPIO17/18.
// Use GPIO numbers, not the older `um_feathers3` variant's A0/A1 aliases.
constexpr int kImuSdaPin = 8;
constexpr int kImuSclPin = 9;
constexpr int8_t kImuIntPin = 17;
constexpr int8_t kImuResetPin = 18;
constexpr uint8_t kImuI2cAddress = 0x4B;
// The button connects this free FeatherS3[D] GPIO to GND when pressed.
// INPUT_PULLUP makes a released button read HIGH and a pressed button LOW.
#ifdef PEDAL_CALIBRATION_BUTTON_PIN
constexpr int kCalibrationButtonPin = PEDAL_CALIBRATION_BUTTON_PIN;
#else
constexpr int kCalibrationButtonPin = 14;
#endif
#ifdef PEDAL_RECORD_BUTTON_PIN
constexpr int kRecordButtonPin = PEDAL_RECORD_BUTTON_PIN;
static_assert(kRecordButtonPin != kCalibrationButtonPin,
              "Calibration and record buttons need separate GPIOs");
#endif

// LEARNING NOTE:
// `imu` is an object of the BNO08x class. Its `begin()` method will return a
// Boolean: true for successful initialization, false for a detected failure.
// Learn: classes, objects, methods, return values, bool.
BNO08x imu;
bool imuReady = false;
bool reportsReady = false;

// LEARNING NOTE:
// A struct groups values that describe one sensor report. A count of zero
// means we have not received that report type yet.
// Learn: structs, fields, fixed-width integers, initialization.
struct Vector3Sample {
  float x = 0.0f;
  float y = 0.0f;
  float z = 0.0f;
  unsigned long lastUpdateMs = 0;
  uint32_t count = 0;
};

struct QuaternionSample {
  float w = 0.0f;
  float x = 0.0f;
  float y = 0.0f;
  float z = 0.0f;
  unsigned long lastUpdateMs = 0;
  uint64_t lastUpdateUs = 0;
  uint32_t count = 0;
};

// Keep the reference separate from the sensor report's timing/count fields.
struct QuaternionValue {
  float w = 1.0f;
  float x = 0.0f;
  float y = 0.0f;
  float z = 0.0f;
};

Vector3Sample accelSample;
Vector3Sample gyroSample;
QuaternionSample rotationSample;
QuaternionValue neutralReference;
bool calibrationValid = false;

// LEARNING NOTE:
// An enum gives each device mode a name. The state machine allows only one
// mode at a time, so a short press cannot accidentally start a session before
// the IMU is healthy and neutral has been calibrated.
// Learn: enum class, state machines, and guarded transitions.
enum class DeviceState : uint8_t {
  BOOTING,
  INITIALIZING,
  READY,
  CALIBRATING,
  RECORDING,
  ERROR
};

DeviceState deviceState = DeviceState::BOOTING;
bool imuEverStreamed = false;
unsigned long recordingStartedMs = 0;
uint32_t lastLoggedRotationCount = 0;

// LEARNING NOTE:
// A button's contacts briefly bounce between open and closed. We keep the raw
// electrical reading separate from the debounced, stable button state.
// Learn: digital input, pull-up resistor, state, and elapsed-time comparisons.
bool lastRawButtonPressed = false;
bool stableButtonPressed = false;
bool calibrationAttemptedThisPress = false;
unsigned long lastRawButtonChangeMs = 0;
unsigned long buttonPressStartMs = 0;
#ifdef PEDAL_RECORD_BUTTON_PIN
bool lastRawRecordPressed = false;
bool stableRecordPressed = false;
bool recordButtonArmed = false;
bool recordPressBlocked = false;
unsigned long lastRawRecordChangeMs = 0;
#endif

// LEARNING NOTE:
// A variable stores data inside a program.
// These variables are inside an anonymous namespace, so only this source file
// can use them. Their values persist for the entire time the device is running.
//
// Learn:
// - variables
// - scope
unsigned long lastHeartbeatMs = 0;
unsigned long lastTelemetryPrintMs = 0;
uint32_t heartbeatCount = 0;
}  // namespace

void printStartupBanner() {
  Serial.println("\n==================================================");
  Serial.println("[BOOT] Race Pedal Sensor V1");
  Serial.println("[BOOT] Checkpoint 7: microSD CSV logging test");
  Serial.printf("[BOOT] Hold the shoe still and press GPIO%d-to-GND for 2 seconds to calibrate.\n",
                kCalibrationButtonPin);
  Serial.println("[BOOT] Neutral is invalid until that long press succeeds.");
#ifdef PEDAL_RECORD_BUTTON_PIN
  Serial.printf("[BOOT] GPIO%d-to-GND button starts/stops recording on release after calibration.\n",
                kRecordButtonPin);
  Serial.printf("[BOOT] GPIO%d is calibration only; release both buttons before recording.\n",
                kCalibrationButtonPin);
#else
  Serial.println("[BOOT] Short press starts/stops a microSD session after calibration.");
#endif
  Serial.println("[BOOT] Axis Y/sign - is provisional for the home sim rig.");
  Serial.println("==================================================");
}

void printLearningNotes() {
  Serial.println("[LEARN] C++ concepts in this file:");
  Serial.println("[LEARN] - variables, functions, constants, scope, includes");
  Serial.println("[LEARN] - Arduino setup()/loop() structure");
  Serial.println("[LEARN] - serial output for debugging");
  Serial.println("[LEARN] - object methods and a Boolean success/failure result");
  Serial.println("[LEARN] - structs and switch branches for sensor report types");
  Serial.println("[LEARN] - relative quaternions and axis/sign configuration");
  Serial.println("[LEARN] - pull-up button input, debounce, and long-press timing");
  Serial.println("[LEARN] - enum-based state machine and guarded short presses");
  Serial.println("[LEARN] - SPI, unique CSV files, buffering, and periodic flush");
}

const char *deviceStateName(DeviceState state) {
  switch (state) {
    case DeviceState::BOOTING: return "BOOTING";
    case DeviceState::INITIALIZING: return "INITIALIZING";
    case DeviceState::READY: return "READY";
    case DeviceState::CALIBRATING: return "CALIBRATING";
    case DeviceState::RECORDING: return "RECORDING";
    case DeviceState::ERROR: return "ERROR";
  }
  return "UNKNOWN";
}

void setDeviceState(DeviceState next, const char *reason) {
  if (deviceState == next) {
    return;
  }
  Serial.print("[STATE] ");
  Serial.print(deviceStateName(deviceState));
  Serial.print(" -> ");
  Serial.print(deviceStateName(next));
  Serial.print(" | ");
  Serial.println(reason);
  deviceState = next;
}

// Each unit keeps its own color; the blink pattern communicates its state.
// GPIO43 is the exposed TX pad, unused by native USB serial and this project.
void serviceStatusLed(unsigned long nowMs) {
#ifdef PEDAL_STATUS_LED_PIN
  bool lit = false;
  switch (deviceState) {
    case DeviceState::READY: lit = true; break;
    case DeviceState::RECORDING: {
      // Three 100 ms flashes, separated by 100 ms, then a 1.5 s pause.
      const unsigned long phase = nowMs % 2000UL;
      lit = phase < 500UL && phase % 200UL < 100UL;
      break;
    }
    case DeviceState::ERROR: lit = nowMs % 250UL < 125UL; break;
    case DeviceState::CALIBRATING: lit = nowMs % 2000UL < 150UL; break;
    default: lit = false; break;
  }
  digitalWrite(PEDAL_STATUS_LED_PIN, lit ? HIGH : LOW);
#endif
}

bool configureReports() {
  // SparkFun's interval argument is milliseconds. Three 20 ms reports are a
  // modest bench-test load; this does not promise final 200 Hz logging.
  const bool accelEnabled = imu.enableAccelerometer(kImuReportIntervalMs);
  const bool gyroEnabled = imu.enableGyro(kImuReportIntervalMs);
  const bool rotationEnabled = imu.enableRotationVector(kImuReportIntervalMs);
  reportsReady = accelEnabled && gyroEnabled && rotationEnabled;

  Serial.print("[IMU] Reports: accel=");
  Serial.print(accelEnabled ? "ON" : "ERROR");
  Serial.print(" gyro=");
  Serial.print(gyroEnabled ? "ON" : "ERROR");
  Serial.print(" rotation=");
  Serial.println(rotationEnabled ? "ON" : "ERROR");
  return reportsReady;
}

void initializeImu() {
  Serial.println("[IMU] I2C1: SDA GPIO8, SCL GPIO9; INT GPIO17, RST GPIO18");
  Serial.println("[IMU] Initializing SparkFun BNO086 at address 0x4B...");

  // LEARNING NOTE:
  // `Wire` is Arduino's I2C interface. `begin()` configures the two GPIO pins
  // that the FeatherS3[D] connects to its always-powered I2C1 Qwiic socket.
  // Learn: I2C, arguments, method calls.
  if (!Wire.begin(kImuSdaPin, kImuSclPin)) {
    Serial.println("[IMU] ERROR: I2C bus could not start.");
    return;
  }

  // LEARNING NOTE:
  // `begin()` returns a Boolean result. We store it so the heartbeat can keep
  // reporting status even if the sensor is absent or initialization fails.
  // `INT` and `RST` are extra signal wires; the Qwiic cable does not carry them.
  // Learn: return values, bool, conditional branches, sensor initialization.
  imuReady = imu.begin(kImuI2cAddress, Wire, kImuIntPin, kImuResetPin);
  if (imuReady) {
    Serial.println("[IMU] READY: BNO086 initialized.");
    if (!configureReports()) {
      Serial.println("[IMU] ERROR: one or more motion reports could not start.");
    }
  } else {
    Serial.println("[IMU] ERROR: BNO086 initialization failed. Check wiring and restart.");
  }
}

void pollImu() {
  if (!imuReady) {
    return;
  }

  // A sensor reset loses its report subscriptions. Request them again so the
  // data stream can recover without restarting the Feather.
  if (imu.wasReset()) {
    Serial.println("[IMU] Sensor reset detected; requesting reports again.");
    accelSample.count = 0;
    gyroSample.count = 0;
    rotationSample.count = 0;
    calibrationValid = false;
    Serial.println("[CAL] INVALID: IMU reset. Hold the button to recalibrate.");
    configureReports();
  }

  if (!reportsReady || !imu.getSensorEvent()) {
    return;
  }

  const unsigned long sampleMs = millis();

  // LEARNING NOTE:
  // `switch` chooses a branch based on the report ID. Each branch updates the
  // latest sample of one type; the values are not assumed to arrive together.
  // Learn: switch, cases, sensor events, independent data streams.
  switch (imu.getSensorEventID()) {
    case SENSOR_REPORTID_ACCELEROMETER:
      accelSample.x = imu.getAccelX();
      accelSample.y = imu.getAccelY();
      accelSample.z = imu.getAccelZ();
      accelSample.lastUpdateMs = sampleMs;
      ++accelSample.count;
      break;

    case SENSOR_REPORTID_GYROSCOPE_CALIBRATED:
      gyroSample.x = imu.getGyroX();
      gyroSample.y = imu.getGyroY();
      gyroSample.z = imu.getGyroZ();
      gyroSample.lastUpdateMs = sampleMs;
      ++gyroSample.count;
      break;

    case SENSOR_REPORTID_ROTATION_VECTOR:
      // SparkFun names quaternion x/y/z as i/j/k and w as "real".
      rotationSample.w = imu.getQuatReal();
      rotationSample.x = imu.getQuatI();
      rotationSample.y = imu.getQuatJ();
      rotationSample.z = imu.getQuatK();
      rotationSample.lastUpdateMs = sampleMs;
      // esp_timer_get_time() is monotonic microseconds since this boot. It is
      // not UTC; separate devices must be aligned after recording.
      rotationSample.lastUpdateUs =
          static_cast<uint64_t>(esp_timer_get_time());
      ++rotationSample.count;
      break;

    default:
      break;
  }
}

bool sampleFresh(uint32_t count, unsigned long lastUpdateMs,
                 unsigned long nowMs) {
  return count > 0 && nowMs - lastUpdateMs <= kSampleStaleMs;
}

bool allSamplesFresh(unsigned long nowMs) {
  return sampleFresh(accelSample.count, accelSample.lastUpdateMs, nowMs) &&
         sampleFresh(gyroSample.count, gyroSample.lastUpdateMs, nowMs) &&
         sampleFresh(rotationSample.count, rotationSample.lastUpdateMs, nowMs);
}

void updateDeviceState(unsigned long nowMs) {
  if (!rtcClockValid()) {
    if (sdSessionOpen()) {
      Serial.println("[REC] ABORTED: UTC invalid");
      stopSdSession();
    }
    calibrationValid = false;
    setDeviceState(DeviceState::ERROR, "UTC invalid; set RTC while stopped");
    return;
  }
  if (!sdLoggerHealthy()) {
    if (deviceState == DeviceState::RECORDING) {
      Serial.println("[REC] ABORTED: microSD unavailable or write failed.");
      if (sdSessionOpen()) {
        stopSdSession();
      }
    }
    calibrationValid = false;
    setDeviceState(DeviceState::ERROR, "microSD unavailable or write failed");
    return;
  }

  if (!imuReady || !reportsReady || !allSamplesFresh(nowMs)) {
    // A stream that has never started is still initializing. Losing a stream
    // that was running is a fault: stop the dry run and require recalibration.
    if (!imuReady || !reportsReady || imuEverStreamed) {
      if (deviceState == DeviceState::RECORDING) {
        Serial.println("[REC] ABORTED: IMU stream unavailable.");
        stopSdSession();
      }
      calibrationValid = false;
      setDeviceState(DeviceState::ERROR, "IMU unavailable or reports stale");
    } else {
      setDeviceState(DeviceState::INITIALIZING, "waiting for fresh IMU reports");
    }
    return;
  }

  imuEverStreamed = true;
  if (deviceState == DeviceState::INITIALIZING ||
      deviceState == DeviceState::ERROR) {
    setDeviceState(calibrationValid ? DeviceState::READY
                                    : DeviceState::CALIBRATING,
                   "IMU streaming; neutral calibration required");
  } else if (deviceState == DeviceState::READY && !calibrationValid) {
    setDeviceState(DeviceState::CALIBRATING, "neutral calibration required");
  } else if (deviceState == DeviceState::RECORDING && !calibrationValid) {
    Serial.println("[REC] ABORTED: calibration invalidated.");
    stopSdSession();
    setDeviceState(DeviceState::CALIBRATING, "neutral calibration required");
  }
}

bool normalizedRotation(QuaternionValue &result) {
  const float normSquared = rotationSample.w * rotationSample.w +
                            rotationSample.x * rotationSample.x +
                            rotationSample.y * rotationSample.y +
                            rotationSample.z * rotationSample.z;
  if (!isfinite(normSquared) || normSquared < 0.000001f) {
    return false;
  }

  const float inverseNorm = 1.0f / sqrtf(normSquared);
  result.w = rotationSample.w * inverseNorm;
  result.x = rotationSample.x * inverseNorm;
  result.y = rotationSample.y * inverseNorm;
  result.z = rotationSample.z * inverseNorm;
  return true;
}

void attemptCalibration(unsigned long nowMs) {
  if (deviceState == DeviceState::RECORDING) {
    Serial.println("[CAL] REJECTED: stop recording before recalibrating.");
    return;
  }
  if (!sdLoggerHealthy() ||
      (deviceState != DeviceState::CALIBRATING &&
       deviceState != DeviceState::READY)) {
    Serial.println("[CAL] REJECTED: device not ready; check IMU and microSD.");
    return;
  }

  if (!imuReady || !reportsReady || !allSamplesFresh(nowMs)) {
    Serial.println("[CAL] REJECTED: IMU reports missing or stale; neutral unchanged.");
    return;
  }

  if (fabsf(gyroSample.x) > kCalibrationMaxGyroRadS ||
      fabsf(gyroSample.y) > kCalibrationMaxGyroRadS ||
      fabsf(gyroSample.z) > kCalibrationMaxGyroRadS) {
    Serial.println("[CAL] REJECTED: shoe moving; hold it still and try again.");
    return;
  }

  QuaternionValue candidate;
  if (!normalizedRotation(candidate)) {
    Serial.println("[CAL] REJECTED: invalid orientation; neutral unchanged.");
    return;
  }

  setDeviceState(DeviceState::CALIBRATING, "capturing neutral");
  neutralReference = candidate;
  calibrationValid = true;
  Serial.println("[CAL] VALID: neutral captured. Release the button, then press the pedal.");
  setDeviceState(DeviceState::READY, "neutral captured");
}

void handleShortPress(unsigned long nowMs) {
  if (deviceState == DeviceState::READY && calibrationValid &&
      allSamplesFresh(nowMs)) {
    if (!startSdSession()) {
      Serial.println("[REC] ERROR: could not create a unique CSV session.");
      calibrationValid = false;
      setDeviceState(DeviceState::ERROR, "microSD session start failed");
      return;
    }
    recordingStartedMs = nowMs;
    lastLoggedRotationCount = rotationSample.count;
    setDeviceState(DeviceState::RECORDING, "short press");
    Serial.print("[REC] START file=");
    Serial.println(sdSessionPath());
  } else if (deviceState == DeviceState::RECORDING) {
    if (!stopSdSession()) {
      Serial.println("[REC] ERROR: session close or final write failed.");
      calibrationValid = false;
      setDeviceState(DeviceState::ERROR, "microSD session close failed");
      return;
    }
    Serial.print("[REC] STOP file=");
    Serial.print(sdSessionPath());
    Serial.print(" rows=");
    Serial.print(sdSessionRows());
    Serial.print(" elapsed_ms=");
    Serial.println(nowMs - recordingStartedMs);
    setDeviceState(DeviceState::READY, "short press");
  } else {
    Serial.print("[BUTTON] Short press ignored; state=");
    Serial.print(deviceStateName(deviceState));
    Serial.println(". Calibrate first or fix the IMU.");
  }
}

void pollCalibrationButton(unsigned long nowMs) {
  const bool rawPressed = digitalRead(kCalibrationButtonPin) == LOW;
  if (rawPressed != lastRawButtonPressed) {
    lastRawButtonPressed = rawPressed;
    lastRawButtonChangeMs = nowMs;
  }

  // LEARNING NOTE:
  // Unsigned subtraction keeps elapsed-time checks working across millis()
  // wraparound. A new state is accepted only after it stays unchanged for 40 ms.
  if (nowMs - lastRawButtonChangeMs >= kButtonDebounceMs &&
      rawPressed != stableButtonPressed) {
    stableButtonPressed = rawPressed;
    if (stableButtonPressed) {
      buttonPressStartMs = nowMs;
      calibrationAttemptedThisPress = false;
#ifdef PEDAL_RECORD_BUTTON_PIN
      Serial.println("[BUTTON] Calibration pressed; hold 2 seconds while stationary.");
#else
      Serial.println("[BUTTON] Press detected; hold 2 seconds to calibrate, or release for short press.");
#endif
    }
    else {
#ifdef PEDAL_BUTTON_DIAGNOSTICS
      Serial.printf("[INPUT] Calibration released: held_ms=%lu attempted=%s\n",
                    nowMs - buttonPressStartMs,
                    calibrationAttemptedThisPress ? "yes" : "no");
#endif
#ifndef PEDAL_RECORD_BUTTON_PIN
      if (!calibrationAttemptedThisPress) {
        handleShortPress(nowMs);
      }
#endif
    }
  }

  if (stableButtonPressed && !calibrationAttemptedThisPress &&
      nowMs - buttonPressStartMs >= kCalibrationHoldMs) {
    calibrationAttemptedThisPress = true;
#ifdef PEDAL_BUTTON_DIAGNOSTICS
    Serial.printf("[INPUT] Calibration threshold reached: held_ms=%lu\n",
                  nowMs - buttonPressStartMs);
#endif
    attemptCalibration(nowMs);
  }
}

#ifdef PEDAL_RECORD_BUTTON_PIN
void pollRecordButton(unsigned long nowMs) {
  const bool rawPressed = digitalRead(kRecordButtonPin) == LOW;
  if (rawPressed != lastRawRecordPressed) {
    lastRawRecordPressed = rawPressed;
    lastRawRecordChangeMs = nowMs;
  }

  // Require a stable release after startup so a held button cannot create a
  // recording when the device powers up. Each later press toggles on release.
  if (nowMs - lastRawRecordChangeMs < kButtonDebounceMs) {
    return;
  }
  if (!recordButtonArmed) {
    stableRecordPressed = rawPressed;
    if (!rawPressed) {
      recordButtonArmed = true;
    }
    return;
  }

  // Do not start from overlapping calibration and record gestures. Stopping
  // an existing recording remains available regardless of the other button.
  if (stableRecordPressed &&
      digitalRead(kCalibrationButtonPin) == LOW) {
    recordPressBlocked = true;
  }
  if (rawPressed == stableRecordPressed) {
    return;
  }
  stableRecordPressed = rawPressed;
  if (stableRecordPressed) {
    recordPressBlocked = digitalRead(kCalibrationButtonPin) == LOW;
    Serial.println("[BUTTON] Record pressed; release to start/stop.");
  } else if (deviceState == DeviceState::RECORDING ||
             (!recordPressBlocked &&
              digitalRead(kCalibrationButtonPin) == HIGH)) {
    handleShortPress(nowMs);
  } else {
    Serial.println("[BUTTON] Record ignored; release calibration and try again.");
  }
}
#endif

// LEARNING NOTE:
// A quaternion describes 3D orientation. The inverse of a unit quaternion is
// its conjugate. neutral^-1 * current gives rotation relative to our neutral.
// The X/Y/Z numbers are candidate twists around the IMU's local axes; the
// mounted shoe test selects which one tracks pedal motion. Learn: sensor fusion,
// quaternions, relative orientation, and why a repeatable neutral matters.
QuaternionValue relativeRotation(const QuaternionValue &neutral,
                                 const QuaternionValue &current) {
  QuaternionValue relative;
  relative.w = neutral.w * current.w + neutral.x * current.x +
               neutral.y * current.y + neutral.z * current.z;
  relative.x = neutral.w * current.x - neutral.x * current.w -
               neutral.y * current.z + neutral.z * current.y;
  relative.y = neutral.w * current.y + neutral.x * current.z -
               neutral.y * current.w - neutral.z * current.x;
  relative.z = neutral.w * current.z - neutral.x * current.y +
               neutral.y * current.x - neutral.z * current.w;

  // q and -q mean the same orientation. Choose the shorter rotation so a
  // harmless quaternion sign flip does not create an angle jump.
  if (relative.w < 0.0f) {
    relative.w = -relative.w;
    relative.x = -relative.x;
    relative.y = -relative.y;
    relative.z = -relative.z;
  }
  return relative;
}

bool calculateFootAngle(unsigned long nowMs, float &xDegrees,
                        float &yDegrees, float &zDegrees,
                        float &footAngleDegrees) {
  if (!calibrationValid ||
      !sampleFresh(rotationSample.count, rotationSample.lastUpdateMs, nowMs)) {
    return false;
  }
  QuaternionValue current;
  if (!normalizedRotation(current)) {
    return false;
  }

  const QuaternionValue relative = relativeRotation(neutralReference, current);
  xDegrees = 2.0f * atan2f(relative.x, relative.w) * kRadiansToDegrees;
  yDegrees = 2.0f * atan2f(relative.y, relative.w) * kRadiansToDegrees;
  zDegrees = 2.0f * atan2f(relative.z, relative.w) * kRadiansToDegrees;

  float selectedDegrees = xDegrees;
  if (kFootAngleAxis == 'Y') {
    selectedDegrees = yDegrees;
  } else if (kFootAngleAxis == 'Z') {
    selectedDegrees = zDegrees;
  }
  footAngleDegrees = kFootAngleSign * selectedDegrees;
  return isfinite(footAngleDegrees);
}

void printFootAngle(unsigned long nowMs) {
  if (!calibrationValid) {
    Serial.println("[ANGLE] WAITING_FOR_BUTTON_CALIBRATION");
    return;
  }
  if (!sampleFresh(rotationSample.count, rotationSample.lastUpdateMs, nowMs)) {
    Serial.println("[ANGLE] WAITING_FOR_FRESH_ROTATION");
    return;
  }

  float xDegrees = 0.0f;
  float yDegrees = 0.0f;
  float zDegrees = 0.0f;
  float footAngleDegrees = 0.0f;
  if (!calculateFootAngle(nowMs, xDegrees, yDegrees, zDegrees,
                          footAngleDegrees)) {
    Serial.println("[ANGLE] INVALID_QUATERNION");
    return;
  }

  Serial.print("[ANGLE] candidate_xyz_deg=");
  Serial.print(xDegrees, 1);
  Serial.print(',');
  Serial.print(yDegrees, 1);
  Serial.print(',');
  Serial.print(zDegrees, 1);
  Serial.print(" foot_angle_deg=");
  Serial.print(footAngleDegrees, 1);
  Serial.print(" axis=");
  Serial.print(kFootAngleAxis);
  Serial.println(" status=PROVISIONAL calibration=VALID");
}

void failRecording(const char *reason) {
  Serial.print("[REC] ERROR: ");
  Serial.println(reason);
  if (sdSessionOpen()) {
    stopSdSession();
  }
  calibrationValid = false;
  setDeviceState(DeviceState::ERROR, reason);
}

void serviceRecording(unsigned long nowMs) {
  if (deviceState != DeviceState::RECORDING) {
    return;
  }

  if (rotationSample.count != lastLoggedRotationCount) {
    lastLoggedRotationCount = rotationSample.count;
    float xDegrees = 0.0f;
    float yDegrees = 0.0f;
    float zDegrees = 0.0f;
    float footAngleDegrees = 0.0f;
    if (!allSamplesFresh(nowMs) ||
        !calculateFootAngle(nowMs, xDegrees, yDegrees, zDegrees,
                            footAngleDegrees)) {
      failRecording("fresh calibrated angle unavailable");
      return;
    }

    TelemetryRow row;
    row.timestampUs = rotationSample.lastUpdateUs;
    row.utcTimestampUs = rtcUtcUs(row.timestampUs);
#ifdef PEDAL_RTC_ENABLED
    if (!row.utcTimestampUs) {
      failRecording("UTC unavailable for sample");
      return;
    }
#endif
    row.accelX = accelSample.x;
    row.accelY = accelSample.y;
    row.accelZ = accelSample.z;
    row.gyroX = gyroSample.x;
    row.gyroY = gyroSample.y;
    row.gyroZ = gyroSample.z;
    row.quatW = rotationSample.w;
    row.quatX = rotationSample.x;
    row.quatY = rotationSample.y;
    row.quatZ = rotationSample.z;
    row.footAngleDeg = footAngleDegrees;
    if (!appendSdSample(row)) {
      failRecording("microSD row write failed");
      return;
    }
  }

  if (!serviceSdLogger(nowMs)) {
    failRecording("microSD periodic flush failed");
  }
}

void printTelemetry(unsigned long nowMs) {
  if (!imuReady || !reportsReady) {
    return;
  }

  if (!allSamplesFresh(nowMs)) {
    Serial.print("[IMU] WAITING/STALE reports | counts accel/gyro/quat: ");
    Serial.print(accelSample.count);
    Serial.print('/');
    Serial.print(gyroSample.count);
    Serial.print('/');
    Serial.println(rotationSample.count);
    return;
  }

  Serial.print("[IMU] t_ms=");
  Serial.print(nowMs);
  Serial.print(" accel_mps2=");
  Serial.print(accelSample.x, 3);
  Serial.print(',');
  Serial.print(accelSample.y, 3);
  Serial.print(',');
  Serial.print(accelSample.z, 3);
  Serial.print(" gyro_rad_s=");
  Serial.print(gyroSample.x, 3);
  Serial.print(',');
  Serial.print(gyroSample.y, 3);
  Serial.print(',');
  Serial.print(gyroSample.z, 3);
  Serial.print(" quat_wxyz=");
  Serial.print(rotationSample.w, 3);
  Serial.print(',');
  Serial.print(rotationSample.x, 3);
  Serial.print(',');
  Serial.print(rotationSample.y, 3);
  Serial.print(',');
  Serial.print(rotationSample.z, 3);
  Serial.print(" counts=");
  Serial.print(accelSample.count);
  Serial.print('/');
  Serial.print(gyroSample.count);
  Serial.print('/');
  Serial.println(rotationSample.count);
}

void setup() {
  // LEARNING NOTE:
  // `Serial.begin()` starts the serial connection. On this FeatherS3 target,
  // PlatformIO configures `Serial` to use the board's native USB connection.
  //
  // Learn:
  // - object
  // - method
  // - serial communication
  Serial.begin(115200);
  pinMode(kCalibrationButtonPin, INPUT_PULLUP);
#ifdef PEDAL_RECORD_BUTTON_PIN
  pinMode(kRecordButtonPin, INPUT_PULLUP);
#endif
#ifdef PEDAL_STATUS_LED_PIN
  digitalWrite(PEDAL_STATUS_LED_PIN, LOW);
  pinMode(PEDAL_STATUS_LED_PIN, OUTPUT);
#endif

  // During the SD diagnostic build, native USB needs time to re-enumerate
  // after RESET so the monitor can capture the SD library's startup warnings.
#if CORE_DEBUG_LEVEL >= 2
  delay(8000);
#else
  delay(1000);
#endif

  printStartupBanner();
  printLearningNotes();

  Serial.println("[BOOT] Serial ready.");
#if defined(PEDAL_BUTTON_DIAGNOSTICS) && defined(PEDAL_RECORD_BUTTON_PIN)
  Serial.printf("[INPUT] Button diagnostics v2: GPIO%d calibration, GPIO%d record; LOW=pressed.\n",
                kCalibrationButtonPin, kRecordButtonPin);
#endif
#ifdef PEDAL_DEVICE_ID
  Serial.printf("[BOOT] Device ID: %s\n", PEDAL_DEVICE_ID);
#endif
#ifdef PEDAL_STATUS_LED_PIN
  Serial.printf("[LED] GPIO%d: neutral=brief pulse, ready=solid, recording=3 quick flashes every 2s, error=4Hz\n", PEDAL_STATUS_LED_PIN);
#endif
#ifndef PEDAL_RTC_ENABLED
  Serial.println("[TIME] UTC INVALID: RTC disabled; timestamp_us is boot-relative only.");
#endif
#ifdef PEDAL_SD_ONLY
  Serial.println("[BOOT] SD-ONLY diagnostic: IMU and recording disabled.");
  initializeSdLogger();
#else
  setDeviceState(DeviceState::INITIALIZING, "starting IMU");
  initializeImu();
  initializeRtcClock();
  initializeSdLogger();
  Serial.println("[BOOT] RTC/UTC and battery operation require separate validation.");
#endif

  lastHeartbeatMs = millis();
  lastTelemetryPrintMs = lastHeartbeatMs;
  lastRawButtonChangeMs = lastHeartbeatMs;
#ifdef PEDAL_RECORD_BUTTON_PIN
  lastRawRecordChangeMs = lastHeartbeatMs;
#endif
}

void loop() {
#ifdef PEDAL_SD_ONLY
  if (millis() - lastHeartbeatMs >= 1000UL) {
    lastHeartbeatMs = millis();
    Serial.printf("[SD-ONLY] %s step=%s uptime_ms=%lu SPI_Hz=%lu\n",
                  sdLoggerHealthy() ? "PASS" : "FAIL", sdStartupFailureStep(),
                  static_cast<unsigned long>(millis()),
                  static_cast<unsigned long>(kSdSpiFrequencyHz));
  }
  return;
#endif
  // LEARNING NOTE:
  // This loop repeats forever while the device is running.
  // We use `millis()` to avoid blocking delays.
  //
  // Learn:
  // - loops
  // - conditionals
  // - non-blocking timing
  // - millis()
  pollImu();
  serviceRtcClock(deviceState == DeviceState::RECORDING);
  const unsigned long nowMs = millis();
  updateDeviceState(nowMs);
  pollCalibrationButton(nowMs);
#ifdef PEDAL_RECORD_BUTTON_PIN
  pollRecordButton(nowMs);
#endif
  serviceRecording(nowMs);
  serviceStatusLed(millis());

  if (nowMs - lastTelemetryPrintMs >= kTelemetryPrintIntervalMs) {
    lastTelemetryPrintMs = nowMs;
    printTelemetry(nowMs);
    printFootAngle(nowMs);
  }

  if (nowMs - lastHeartbeatMs >= kHeartbeatIntervalMs) {
    lastHeartbeatMs = nowMs;
    ++heartbeatCount;

    Serial.print("[BOOT] Uptime: ");
    Serial.print(nowMs);
    Serial.print(" ms | heartbeat count: ");
    Serial.print(heartbeatCount);
    Serial.print(" | imu: ");
    if (!imuReady) {
      Serial.println("ERROR");
    } else if (!reportsReady) {
      Serial.println("REPORT_ERROR");
    } else if (allSamplesFresh(nowMs)) {
      Serial.println("STREAMING");
    } else {
      Serial.println("WAITING_FOR_DATA");
    }
    Serial.print("[STATE] Current: ");
    Serial.println(deviceStateName(deviceState));
    Serial.print("[CAL] State: ");
    Serial.println(calibrationValid ? "VALID" : "INVALID");
#if defined(PEDAL_BUTTON_DIAGNOSTICS) && defined(PEDAL_RECORD_BUTTON_PIN)
    if (deviceState != DeviceState::RECORDING) {
      Serial.printf("[INPUT] cal%d=%s record%d=%s cal_stable=%s held_ms=%lu attempted=%s\n",
                    kCalibrationButtonPin,
                    digitalRead(kCalibrationButtonPin) == LOW ? "LOW" : "HIGH",
                    kRecordButtonPin,
                    digitalRead(kRecordButtonPin) == LOW ? "LOW" : "HIGH",
                    stableButtonPressed ? "pressed" : "released",
                    stableButtonPressed ? nowMs - buttonPressStartMs : 0UL,
                    calibrationAttemptedThisPress ? "yes" : "no");
    }
#endif
    Serial.print("[SD] State: ");
    Serial.print(sdLoggerHealthy() ? "READY" : "ERROR");
    if (!sdLoggerHealthy()) {
      Serial.print(" | startup_failure_step: ");
      Serial.print(sdStartupFailureStep());
    }
    if (sdSessionOpen()) {
      Serial.print(" | file: ");
      Serial.print(sdSessionPath());
      Serial.print(" | rows: ");
      Serial.print(sdSessionRows());
    }
    Serial.println();
  }
}
