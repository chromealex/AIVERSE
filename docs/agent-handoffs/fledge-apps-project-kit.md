# Project installers in compiler-free headless builds

Implementation c75d6d6843.

Compared engine/game/native/Build.cmake, the Pulse C++ registry and
build_battle.stage_sources. AUTO now accepts a trusted local source kit
with the same project_native.fdg, project_ai.fdg and AI dependencies as
the selected project. The project still has to qualify for ordinary
Fledge selection. The native CMake registry is for other hosts only.
Hot reload, protected content, explicit rule bindings and arbitrary C++
factories remain outside this path.

Pass `--native-dir tests/fledge/pulse/native` when creating or verifying a
Pulse kit. For the second test version also pass `--pulse-v2` and configure
CMake with NEMI_TEST_PULSE_V2=ON. Select NEMI_FLEDGE_HEADLESS_KIT as usual.
The manifest stores relative module names and digests only. An unbound
kit keeps its original format. Regenerate after changes to engine or
project inputs. Only use trusted producers.

Five tests in tests/tools/fledge_headless_kit.py passed including project
changes, added decisions and removed AI. fledge_headless_default.cmake
passed. fledge_headless_kit_auto.py passed for a generic kit and the real
Pulse v1 kit. The same build cache rejected v2 and a generic project with
that bound kit and accepted the matching explicit native directory.

Real Release test on arm64 at base 12c3713755 with the pinned compiler
and tests/fledge/pulse/native. Root CMake linked six C objects without
the compiler on PATH, main.cpp or the game library. Both twin variants
passed the v1 acceptance check (300 matching ticks and a mismatch at tick
one for the wrong twin). For the reference, linked the existing Release
objects from 257968fad3 with the unchanged native PulseModule.cpp and
the v1 registry from CMake, using the original compiler and flags.
The first speed invocation lacked the reference cache next to the newly
linked binary. Reused the original build directory after checking the
binary copy. Cross-replay checksums matched on ticks 0 through 40.
Save files and checksum logs were byte-identical.

headless_speed.py with seed 5, one worker and 12 alternating pairs
measured 4 to 3 ms for 2400 ticks (59a6665bc43b5d6a) and 36 to 24 ms
for 20001 ticks (a4e53aa54e9b565d). Both p95 samples went from 3 to
2 microseconds. Progress before integration was 31.3% switched and
58.4% written. Windows and a full v2 build were not run. Next, close
the remaining project-specific rule binding dependency.

## Combined sources at 09e65356ef

Recreated the Pulse kit and rebuilt the root Release target after merging
the Lua constructor, deformation and presentation checks. Pulse v1 twin
checks, cross-replays at 0 through 40, saves and logs passed again. The
12-pair comparison at 20001 ticks retained a4e53aa54e9b565d, 36 versus
24 ms and p95 of 3 versus 2 microseconds. The five integrated module
fixtures passed. All seven previously failing presentation invocations
also passed through module_tests.waiting_tests after adding tools/fledge
to the import path of the driver. This does not resolve the two earlier
kernel discrepancies documented in fledge-core-presentation-sums-mac.md.
