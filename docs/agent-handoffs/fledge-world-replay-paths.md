# Replay and lockstep paths in headless

Base 7520d3dbeb integrated in 4b1f957f5f. Implementation fbf6e499a4.
Latest coordinated progress.py reading 31.4% switched and 59.1% written.

## Native comparison

apps/headless/main.cpp uses filesystem relative paths for the recorded
generation request, parent_path for the replay project and filename for
the lockstep report label. JsonCompose.cpp reads composed rules with
generic separators. The pinned Fledge 7e23e18aa9 fs.base and the engine's
game_data.folder_of look for forward slashes. game/headless_paths.fdg
shares the actor's Windows root grammar and converts native separators
only on Windows. The replay file still records the supplied spelling.
headless_generate, headless_project, headless_replay and headless_desync
use the shared functions at these boundaries.

On macOS a generated project with a single filename containing a literal
backslash (maps\base.json) recorded successfully on C++. The old Fledge
executable exited 2 after trying to read maps/base.json instead. The
new headless_replay_paths_test fixture exercises the same two halls, field,
size 36 by 24, seed 7 and one second. The deterministic checksum was
a9a0b24d04233d1c on native and on the updated Fledge CLI in memory.
On the control filename base.json both prebuilt executables produced
that checksum and Replay OK with 20 ticks, 0 commands and 1 checkpoint
for both --workers 0 and 3.

There is no socket mode in this C++ CLI. It captures offline lockstep
reports from replay and compares two files. Native replaySimulation does
not attach the ordinary simulation worker pool. WorkerPool(0) starts no
helpers. The Fledge batch uses width one for zero and automatic width for
negative values. Kept the existing worker choices. The regression both
checks the captured label and compares the two reports with --desync-diff.

## Verification and follow-up

Pinned JIT passed 31/31 deterministic and 31/31 float in headless_replay_paths,
headless_actor, headless_generate, headless_desync, headless_replay and
headless_project. Both path grammars were exercised on macOS. Run a real
Windows project with nested includes and the new compiled standalone before
claiming cross-platform binary coverage. No generated files changed.
