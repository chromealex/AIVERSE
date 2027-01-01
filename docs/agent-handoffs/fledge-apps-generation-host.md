# Shared headless map generation I/O

Base 4cff5991f7, registration a2c42a5e03, implementation 35a5f7b708 on 6.0.0.
Replaced native request construction, scratch naming, map hash and export
orchestration with game/headless_generate.fdg. The project loader selects
the template for standalone runs. The native host passes its resolved source
and retains Simulation::setup for registered game modules. Silent setup
without export avoids serialization. Normal CLI prints the summary even if
the destination fails to open.

## Checks on Mac arm64 Release

- First library generation pulled simulation globals through headless_project
  (FDG0019). Moved project lookup to the caller. The wasm32 generation step
  rejected process.cwd (FDG0017). Used fs.real for existing paths and the
  current directory. Updated a missed call in headless_generation_guard.
  Fixed and float library generation then passed. No float or web execution.
- generation_cli, headless_generate, headless_generation_guard,
  headless_playtest_finish and headless_playtest_files passed.
- Compared tests/tools/fledge_headless_generation_cli.py against the mixed
  binary saved before the change, once per rebuilt host. Both matched the
  exact request and export, replay, map hash 5c60962bee7424b2 and match sum
  a9a0b24d04233d1c. Covered scratch paths with spaces, quiet, invalid params
  and refused recording and export. All 108 standalone checksum rows matched.
- Field 128x96, seed 7, workers 0, setup only with recording. Warm-up then
  51 alternating triples, median process time in milliseconds. Compared
  stdout and request bytes on every run, plus 13883 bytes on export.

| Mode | Previous mixed | New mixed | Standalone |
| --- | ---: | ---: | ---: |
| Summary | 16.274 | 16.230 | 7.787 |
| Export | 16.374 | 16.391 | 7.908 |
| Quiet | 16.051 | 16.036 | 7.693 |

The mixed export median increased 0.017 ms (0.10%). A 15-run sample
also showed a small increase of 0.011 ms. No demonstrated mixed export
speedup. Standalone was over twice as fast on all three workloads.

An additional 41 alternating triples against original C++ 257968fad3
measured 18.030 / 15.906 / 7.591 ms for summary, 18.346 / 16.378 / 7.644
for export and 17.852 / 15.700 / 7.336 for quiet in the same column order.
Successful output matched. The original executable returned success for a
refused export, failing the new failure test. Used 4cff5991f7 for the fixture
setup and error assertions. Only successful runs were timed against 257968fad3.

Progress remains 31.4% switched and 59.8% written at displayed precision.
Next address native project selection and parity without breaking registered
C/C++ modules. Protected content still requires the native host.
