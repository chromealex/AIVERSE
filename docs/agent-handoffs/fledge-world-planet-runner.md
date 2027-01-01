# Compiled Planet and Moon project smoke test

Implementation 81f520406c.

Base `b1aa379a83`. Shared progress 31.3% switched and 57.4% written.

## Reference

The example's `native/project_native.fdg` handles world_processes.
Like `native/PlanetDemoModule.h`, it requires a surface and authored
PHYSIS, sets a zero baseline with maximum acceleration 200 and hands off
to the existing process installer. The generic installer registers the
same process schemas. Checking the actual gravity settings in the save
distinguishes the project from a generic build.

`tests/tools/fledge_headless_planet.py` reuses project copying, checkpoints,
schema checks, AVS5 and bot sidecar checks from `fledge_headless_processes.py`.
It runs the original project for 120 ticks at 20 Hz with seed 1. It checks
a recorded Fledge replay, repeats the match from scratch with the three
restore checks, compares both saves and bot states, and starts a fresh
process from tick 40. Every remaining checkpoint must match.

The native reference is checkAuthoredPlanetDemo in
`tests/world_processes_gamecore_native_test.cpp`. At the CLI save point
the test checks two gravity fields, hearing at intensity 75, a powered
receiver, positive smoke at the receiver and conservation of all 250 units
of smoke. It joins the pools by entity. The original C++ test also inspects
other components and state after just five ticks. This smoke test covers
the observable subset above.

## Running

Configure a separate build with NEMI_FLEDGE_HEADLESS=ON, the pinned
NEMI_FLEDGE_SOURCE and NEMI_CONTENT_DIR pointing to
`examples/native/world_processes/planet-demo`. Set NEMI_NATIVE_DIR to that
project's native subdirectory. Build nemi_headless and run with TMPDIR on
the build volume.

```sh
python3 -B tests/tools/fledge_headless_planet.py "$FLEDGE_HEADLESS"
```

For a float build add `--numeric-mode float`. The test's argument parser
ran and a memory-only protocol check exercised the four invocations.
Synthetic fixed and float payloads each passed once and rejected four
faults in the gravity, hearing, gas and power values. These checks do not
establish native parity. No second compiler build was launched here.
The separate two-runner suite remains useful for cross-loading a C++
save with the same project and numeric mode.

Compiled acceptance on macOS arm64 passed with the pinned compiler.
CMake staged project_native.fdg for the deterministic runner. The four
invocations above passed on the actual project, including the authored
physics and ECS assertions. The tick 120 checksum was 57583523a734be82.
Float and cross-build playback were not tested in this stage.
