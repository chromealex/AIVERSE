# Planet demo headless comparison

Implementation 4582607581.

Base 072060e7b2. Migration before landing stood at 31.3% switched and 55.9% written.

## Scope

tests/tools/fledge_headless_processes.py compares two independent nemi_headless binaries. It copies game.json, rules.json and maps/planet.json into a private directory. The demo case is unmodified. The banks, forest and grass cases use the edits in checkScheduledPlanetBanks and checkScheduledPlanetForest in tests/world_processes_gamecore_native_test.cpp. The example's native/PlanetDemoModule.h and native/project_native.fdg configure PHYSIS with a zero baseline.

The protocol follows apps/headless/main.cpp, engine/sim/Simulation.cpp and PersistentEcs, game/headless_cli.fdg and game/match_run.fdg. At seed 1 and 20 Hz the harness checks all six seconds, including the repeated terminal checksum at tick 120. It verifies deterministic result, player and event reporting separately for full matches and continuations. A second run enables COW and requires successful snapshot, serialized and fresh serialized restore of 40 forward ticks starting at tick 40. Native and Fledge then each load the other runner's two-second save and bot sidecar and compare every remaining checksum with uninterrupted native play. The harness checks the AVS5 header and trailer, presence of the ten process schemas and PHYSIS, optional pipeline schemas, archive byte equality and JSON bot state equality.

## Checks and next run

Only the Python harness ran. The command below passed three unittest methods including all four project preparations, simulated runner invocation and deliberately incorrect evidence.

```sh
python3 -B tests/tools/fledge_headless_processes_test.py
```

The fault cases include early checksum divergence despite equal final checksums, both directions of cross-loading, omitted restore evidence, missing schema, truncated or contradictory terminal rows, modified archive, bot state mismatch and nonzero process exit. The tests use mocked subprocess output and synthetic files. They establish no engine parity.

Build the two runners in separate trees with identical numeric mode and NEMI_NATIVE_DIR pointing to examples/native/world_processes/planet-demo/native. Explicitly set NEMI_FLEDGE_HEADLESS=ON for the Fledge build and OFF for the C++ reference. With TMPDIR on the build volume, run the following command first with `--case demo` and then without a case filter for all four fixtures.

```sh
python3 tests/tools/fledge_headless_processes.py "$FLEDGE_HEADLESS" "$NATIVE_HEADLESS" --case demo
```

Real binaries were neither built nor invoked in this stage. The optional forest cases require the linked forest pipeline. A first difference in this comparison should be investigated against native state before marking the installer switched.
