# C practice

- [Fan control](fan-control) covers hysteresis, invalid samples, and a [24-sample sequence](fan-control/vectors/fan_sequence.txt).
- [Telemetry codec](telemetry-codec) encodes and decodes a two-byte sensor packet.

Build each exercise separately with CMake and a C17 compiler. From the repository root, run these commands for fan control.

    cmake -S fan-control -B fan-control/build
    cmake --build fan-control/build
    ctest --test-dir fan-control/build --output-on-failure

Use telemetry-codec in place of fan-control to build and test the packet exercise. For a Visual Studio multi-configuration build, use --config Debug when building and -C Debug with CTest.
