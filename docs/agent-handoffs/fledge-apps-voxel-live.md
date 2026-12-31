# Mixed voxel endpoints and explicit headless factories

Base c750d8dcb3, client probe 121948f942, CTest 35323ac0ea, target 771d377e13,
host validation e728ad4bb4, factory selection 80fef6700e. Compiler 7e23e18aa9.
macOS arm64 Release, deterministic. Progress 31.3% switched, 58.4% written.

## Voxel

Before the switch the real AUTO project compiled apps/server.cpp even when
the other network applications used Fledge. The same configuration now
compiles voxel_server.c plus eight C transport/runtime files. Only libSystem
was dynamically linked. Explicit OFF and AUTO float retain the native server.
The game client, host registration and tests still consume the native library.

Compared the original server and a protocol probe linked with the existing
Release native archives to the CMake Fledge server. The probe uses the same
connectTo, Client::poll and Client::submit calls as the graphical client.
Run the following with the standard voxel sandbox template:

```sh
python3 -B tests/tools/fledge_voxel_server.py "$NATIVE" "$SERVER"
python3 -B tests/tools/fledge_voxel_live.py "$SERVER" "$PROJECT" "$CLIENT" --native "$NATIVE"
```

- Both passed the small CLI/diagnostics suite and the live checks. Empty
  sessions matched at ticks 1 and 100 (15552792582012990044 and
  2377265875353663793). Both servers delivered 216 chunks, slot one and
  input acknowledgement one over each of UDP and WebSocket. Both sent
  61119 bytes in 200 ticks. Live input arrival is wall-clock dependent.
  Do not compare final checksums across differently timed inputs.
- After warmup, alternating the servers, median elapsed / child CPU in ms
  was 232.44 / 180 native vs 204.92 / 150 Fledge at one tick (15 runs),
  5180.46 / 230 vs 5155.67 / 200 at 100 ticks (three runs). The server
  intentionally paces the clock at 20 Hz. CPU timing has coarse resolution.
- Four CMake target configurations passed. Root CTest passed voxel_server,
  fledge_headless_auto, fledge_headless_default and fledge_headless_only.
  The mixed client test ran directly with a separately linked probe. The
  complete test build and graphical client were not rebuilt.

## Factory integration

Created and verified a fresh deterministic distribution. With CXX unavailable,
Fledge unset and Fog Memory's native directory explicitly supplied, the root
headless-only build verified factory and kit before compiling the six C files.
Both new production binaries passed the release path scan.

Compared the arm64 kit to saved x86_64 native references using
fledge_headless_demos.py (10 cases) and fledge_headless_modules.py (9 cases).
All matched, including save exchange. Timings compare only same-architecture
Fledge runners. Seed 7, workers 0, 30 seconds, 21 rotated trials after warmup.
Previous standalone vs new kit median elapsed / simulation in ms:
Fog valley 9.92 / 3 vs 10.00 / 3 and MOBA 15.64 / 8 vs 15.21 / 8.

Next verify the remaining custom factories and optional projects before
retiring the fallback. No C++ files removed at this stage.
