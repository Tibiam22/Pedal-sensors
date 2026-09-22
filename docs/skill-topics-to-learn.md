# Skill Topics to Learn After the Race Weekend

The immediate project goal is reliable pedal telemetry, not broad study. Use
this as a review roadmap after the Saturday test and Sunday data collection.
Learn each topic by making one small example and explaining what it proves.

## 1. C++ foundations - highest priority

- Functions: declarations, definitions, calls, parameters, arguments, return
  types, and `void`. These appear in embedded firmware and CUDA kernels.
- Types and values: integers, floating point, `bool`, fixed-width integers,
  units, `const`, and `constexpr`. Sensor timestamps and GPU arrays depend on
  precise types and units.
- Control flow: `if`, `switch`, loops, and state machines. These drive device
  behavior and data-processing decisions.
- Scope and lifetime: local variables, file scope, `static`, and object lifetime.
  This matters for persistent device state and safe resource management.
- Headers and source files: `#include`, declarations, linking, and why including
  `Arduino.h` does not share our own functions between files.
- Arrays, references, pointers, and memory ownership. Learn these gradually;
  they are especially important for CUDA buffers and high-performance code.
- Structs, enums, classes, constructors, and methods. Use them to represent
  telemetry records, device states, and reusable components without excess
  abstraction.
- Debugging and tests: compile errors versus runtime failures, small test cases,
  assertions, and reading exact error messages.

## 2. Embedded systems and robotics

- GPIO, voltage levels, power paths, and safe board-specific pinout checks.
- USB serial versus UART, COM ports, I2C, and SPI; know which layer each name
  describes before wiring hardware.
- USB troubleshooting: power versus data, device enumeration versus opening a
  COM port, VID/PID identification, reset/re-enumeration, and why an LED or a
  listed port alone does not prove communication.
- Diagnostic experiments: reproduce the failure, change one variable (such as
  the USB cable), keep a timeline, and separate observation from likely cause.
  Use `docs/checkpoint-2-usb-upload-incident.md` as a practice case.
- Monotonic timestamps, sampling frequency, timer rollover, and non-blocking
  scheduling with `millis()` or `micros()`.
- Sensor initialization, status checks, retries, and fault states; a fixed delay
  is not proof that a device is ready.
- Button debouncing, calibration, state machines, buffering, and safe file flush.
- IMU axes, coordinate frames, acceleration, angular velocity, sensor fusion,
  quaternions, relative orientation, and drift.
- Robotics data flow: sensor messages, publish/subscribe, and choosing between
  continuous streams and request/response interfaces.

## 3. Data engineering and machine learning

- Preserve raw data; separate raw measurements from derived pedal estimates.
- CSV schemas, units, device/session identifiers, missing values, timestamp
  monotonicity, gap detection, and data-quality checks.
- Synchronize independent time series using identifiable events and measure
  uncertainty in the alignment.
- SQL, data modeling, transformations, and reproducible pipelines; later learn
  columnar formats such as Parquet for larger analysis workloads.
- For ML: train/validation/test separation, leakage, baselines, metrics,
  feature engineering, and uncertainty. Time-series splitting matters for
  race-session data.
- Numerical reasoning: sampling, filtering, normalization, floating-point
  precision, and checking whether a derived signal matches physical behavior.

## 4. CUDA and GPU programming - after the C++ basics

- Host CPU versus GPU device code; kernel launches and thread indexing.
- Host/device memory, data transfers, buffer sizes, pointers, and ownership.
- Parallel correctness: synchronization, race conditions, and deterministic
  tests before optimization.
- GPU performance: profiling, memory-access patterns/coalescing, launch
  overhead, and measuring throughput rather than guessing.
- Connecting GPU work to ML frameworks: tensor devices, data movement,
  reproducibility, and CPU reference implementations.

## Suggested order

1. After Sunday: revisit the Checkpoint 1 practice lab and C++ functions,
   types, scope, headers, and control flow.
2. As this firmware grows: learn each embedded topic when it appears in a real
   checkpoint, with a physical test and a teach-back.
3. After collecting clean CSV: practice data validation, synchronization,
   SQL, and basic time-series ML on your own sessions.
4. Then study pointers/ownership and CUDA with small CPU-versus-GPU examples.
5. For robotics projects, build on the IMU/coordinate-frame work and then
   learn ROS 2 nodes, topics, services, and actions.

## Reference starting points

- C++ beginner examples: https://www.w3schools.com/cpp/default.asp
- CUDA programming model: https://docs.nvidia.com/cuda/cuda-programming-guide/01-introduction/programming-model.html
- CUDA best practices: https://docs.nvidia.com/cuda/cuda-c-best-practices-guide/contents.html
- PyTorch CUDA behavior: https://docs.pytorch.org/docs/stable/notes/cuda.html
- Apache Arrow and Parquet: https://arrow.apache.org/docs/python/parquet.html
- ROS 2 communication interfaces: https://docs.ros.org/en/rolling/Concepts/Basic/Interfaces-Topics-Services-Actions.html

The specific library versions and APIs may change. Recheck current official
documentation when you reach those later topics.
