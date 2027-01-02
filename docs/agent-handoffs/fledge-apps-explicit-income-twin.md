# Explicit script-only Income in headless AUTO

Release 6.0.0, base 44fedb8226, plan 3982b1444b, implementation 7a83396aa8. Progress at the base was 31.4% switched and 59.8% written.

## Scope

engine/game/native/Directory.cmake formerly stopped configuration when NEMI_NATIVE_DIR explicitly selected the local native directory without CMakeLists.txt or a Fledge installer. Reproduced on the root desktop Release build. Now the two Income layouts may wait for the full check in apps/headless/fledge/Default.cmake. Only verified interpreter projects can take this path with a checkout or generic kit. tools/fledge/headless_data.py rechecks the script when building. An explicit OFF, other modules without installers, conflicting C++ registrations and stale kit inputs still fail. The compiled Fledge registration runs by default. Use --fledge-twin income to execute the script.

## Checks

- Ran tests/tools/fledge_headless_native_dir.py against the pinned checkout and tests/tools/fledge_project_twins.py both standalone and with --kit (Pulse), --income-kit (generic) and --runtime. Passed flat and nested scripts, fixed and float selection, disabled modes, missing and corrupt files, duplicate registration, stale timestamps and mismatched offline bindings.
- Built nemi_headless twice with AUTO, explicit local directory, hot reload, deterministic Mac arm64 and the nested script. The old generic kit failed input verification after the ECS changes. Recreated generic and Pulse kits with tools/fledge/headless_kit.py and compiler 7e23e18aa9. Checkout and offline generated identical program.c. Both executables link nemi_script without Lua or C++ Income imports.
- CTest passed fledge_headless_data and fledge_headless_default on the checkout and fledge_headless_interpreted_twins and fledge_headless_income on both builds. Both --fledge-twin-parity runs covered 1200 ticks, seed 7, one worker, no differences.
- Compared the original C++ Income, both default runners, the earlier interpreter from the Income AUTO stage and both new interpreted runners. A single shared save oracle failed because the interpreted save records the fledge:income source. Within each mode the checksum logs, saves and save AI files matched byte for byte, including restore and cyclic cross-loading. Default ended at 67741af9658f5126 and interpreted at 9f335d625279b530. AI files also matched across modes.

## Timing

Rotating launch order, seed 7, one worker, quiet, 60 simulated seconds, 102 measured runs per binary. Median elapsed milliseconds including startup were 16.299 native C++, 7.937 checkout, 7.985 offline, 8.612 earlier interpreter, 8.859 checkout interpreter and 8.912 offline interpreter. The previous interpreter used an earlier generated program with a different ECS World layout. At 900 seconds over 40 runs C++ took 46.367 ms, earlier interpreter 28.002 ms, new interpreters 28.241 and 28.250 ms. Both beat the original C++. The slight slowdown versus the earlier interpreter remains to be isolated. Next measure with the same generated program and exercise cross-platform offline kits before changing Windows defaults.
