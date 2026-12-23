# Two-byte sensor packet

The first exercise uses two unsigned bytes, each in the range 0–255. Byte 0 is the sensor ID. Byte 1 is the temperature in the fan controller's sample units.

## Predict the bytes

For sensor 7 and temperature 25, the expected inputs for the decoder are

| Case | C byte array | Expected result |
| --- | --- | --- |
| Complete | `{0x07, 0x19}` | ID 7, temperature 25 |
| Truncated | `{0x07}` | Failure, output unchanged |

The temperature is written as `0x19` because 25 is 1 × 16 + 9. Use the same two arrays for the Rust decoder.

## Try it yourself

Predict the bytes for sensor 12 and temperature 30. Add another call to `check_round_trip` in `test_packet.c` with your expected bytes and rerun the tests. Why could a round trip pass even if the encoder and decoder both reversed the fields?

## Contract

Both functions return `false` for a null pointer or a buffer shorter than two bytes. They check first, so failure leaves the destination unchanged. With a longer buffer they use only the first two bytes. This exercise has no checksum or framing.

## Verification · 15 December 2026

Run in PowerShell from the folder containing this README. The build used MSYS2 UCRT64 GCC 16.1.0.

```powershell
$env:PATH = 'C:\msys64\ucrt64\bin;' + $env:PATH
cmake -S . -B build -G Ninja -DCMAKE_C_COMPILER=C:/msys64/ucrt64/bin/gcc.exe -DCMAKE_MAKE_PROGRAM=C:/msys64/ucrt64/bin/ninja.exe
if ($LASTEXITCODE) { exit $LASTEXITCODE }
cmake --build build
if ($LASTEXITCODE) { exit $LASTEXITCODE }
ctest --test-dir build --verbose --output-on-failure
```

Observed CTest output

```text
1: PASS: ID 7, temperature 25 -> [07 19] -> ID 7, temperature 25
1: PASS: one-byte encode and decode rejected, destinations unchanged
1: PASS: empty buffers and null pointers rejected
1: PASS: extra byte preserved and ignored
100% tests passed, 0 tests failed out of 1
```
