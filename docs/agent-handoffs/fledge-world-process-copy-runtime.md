# Runtime comparison for a copied world_processes module

Base d0aca2d883, test 590ceb9ab4. Last shared progress.py result
was 31.4% switched and 59.3% written.

## Setup

The earlier [selection checks](fledge-apps-process-copy.md) verified the
factory pin. The runtime test now stages Skirmish as World Processes Copy
with exactly CMakeLists.txt and WorldProcessesModule.cpp in native.
Both files match the original C++ tree at 257968fad3 byte for byte.
The Fledge executable already registers the module. Neither runner
compiles the project directory at runtime.

Used the generic before64/nemi_headless and the existing deterministic
ARM64 perf-arm-reference Release libraries and main. Built only one
temporary translation unit including the copied WorldProcessesModule.cpp
and a NativeRegistrar with world_processes version 1 and
createWorldProcessesModule per engine/game/native/Build.cmake. Used the
original headless flags including -O3 and -DNDEBUG and added that object
to the original link command. No engine rebuild or tracked output.

## Verification

Ran python3 -B tests/tools/fledge_headless_world_processes.py "$RUNNER"
"$SKIRMISH" --native "$REFERENCE" on the designated volume. Both runners
rejected all four invalid configurations. Empty, circuit-only and
ten-schema saves passed. Seed 7 ended at 97b5b67e9de83d9d on tick 120
and 0c7581cd5b0e33cc on tick 300 with 22 commands and 15 checkpoints.
Compared save bytes, sidecars, checksum logs, replay payloads, malformed
sidecar diagnostics, rollback and both load and replay directions.

For the populated project after check(), ran --seed 7 --workers 0
--quiet --max-seconds 60 --tick-times timing. Warmed up once per
executable, then alternated order across nine measured pairs.
All 1,200-tick outputs ended at 6e4f3b434c968df5. Median summed tick
microseconds converted to milliseconds were 80.248 for C++ and 25.471
for Fledge. Ranges were 79.149–82.156 and 25.231–26.082 respectively.
Median process times were 126.946 and 48.647 ms. An older probe passed
parity but took 1,409.989 ms in ticks and lacked confirmed build flags,
so only the rebuilt registration above counts as the Release comparison.

No float runtime pair run in this stage. Repeat on matching float
executables when available. Run the existing world_processes CTest
after integration. No change to engine behavior or Ready status.
