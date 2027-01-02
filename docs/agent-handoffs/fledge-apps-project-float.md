# Float builds of the bundled project modules
Apps, claude/project-thread-85kgdi.
Implementation 5e10f9a81a.


AUTO now accepts both supported numeric modes for the original eight RTS
genre factories, four native demos, three AI labs and mechanics520.
Directory, replacement binding and hot reload guards still apply.
Separately linked Pulse, Strategy and Bunker Wars retain their own checks.

Built a native reference with the x86_64 macOS float target's flags,
including NEMI_NUMERIC_FLOAT, and its original link dependencies. Registered
the 16 original C++ factories together under the names and versions in the
projects' CMakeLists. The standalone runner uses game/project_modules.fdg.

All 17 maps agreed in 30-second matches at seed 7. Both requested eight
restore ticks at second 10. The stronger comparison is
tests/tools/fledge_headless_demos.py --float NATIVE FLEDGE.
All 17 completed 300 ticks, matched checkpoint logs, reports, saves, AI
sidecars and replay bytes up to the build ID, passed all three tick-zero
restore checks, replayed their own recordings, rejected the other build's
float replay and continued from the other build's save. The two Fog Memory
maps were selected independently.

The CMake default test first reproduced a native selection for float.
After the switch the AUTO Gather Lab fixture passed 8/8 CTests. With one
executable the float demo test compares uninterrupted and resumed runs
on that machine. Native comparison requires the two-runner invocation.
No native arm64 float or GUI comparison was run.
