# Standalone headless float mode · 2026-12-30

Implementation 1400d1fe29.

Isolated source snapshot `de0386eb1f`, compiler `daf7494932`.
Last integration measurement from `python3 tools/fledge/progress.py`
was 31.3% switched and 55.4% written.

The headless builder accepts `--numeric-mode float` and passes
`--feature float`. The CMake option follows NEMI_NUMERIC_MODE.
The default remains deterministic. Battle keeps its prior mode.
Program.cmake emits C separately per mode and target architecture.
CMake keeps only the C output. The intermediate host executable is
temporary because it can have a different CPU from the requested ID.

Compared `engine/sim/Replay.cpp` with `game/replay.fdg`. The first
interop run attempted cross-build float playback. Both implementations
require the same build ID. The test now verifies refusal in both
directions and verifies same-build playback in float. Deterministic
playback still crosses builds. Both modes also cross-load saves.

Checks on macOS with the installed skirmish template and seed 7:

* `fledge_headless_test.py` passed, 60 ticks and three checkpoints.
  Float checksum dd8d96c1b9e02b12, fixed 1632ef13df07a022.
* `fledge_headless_interop.py` passed against native float and fixed
  runners. Checked byte-identical saves, bot sidecars, logs and replay
  prefixes, three restores, COW and dumps. Both 300-tick games had 22
  commands and 15 checkpoints. Float ended at 5ff28d9a94c05197 and
  deterministic at 3c15a646098c2951.
* The existing compiled lua_lab registration test passed in fixed
  and a temporary copy with `--feature float` passed too.
* Isolated CMake project including the real Program.cmake built
  nemi_headless and passed CTest fledge_headless_cli 1/1. This was
  a targeted build. The initial snapshot missed six linked shaders
  and the first attempt at emitting C lacked the required release flag.
* `fledge_headless_actors.py` passed all five templates between native
  and CMake x64 runners. An earlier arm64 vs x64 float comparison
  differed for fps_arena and fps_survival. The first changed double
  differed by one ULP in each save. The initial CMake x64 executable
  inherited an arm64 replay ID. After passing --target-arch, checked
  the new apple-x64 ID and rejection of an arm64 Fledge replay.
  CTest checks the architecture and numeric mode in the replay now.

No multi-architecture binary, other OS or full-engine test suite here.
Use one architecture per standalone build. Retest after integrating
voxel and script hosts. The standalone target remains opt-in.
