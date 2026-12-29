# Caverns streaming test link during the Fledge port

2026-12-29. Base `c124d43d5f`, macOS x86_64 Debug archives from the full build started at `a69bfb15fc`. The branch measurement from `python3 tools/fledge/progress.py` was 31.2% moved and 55.4% written. This stage only changes a test dependency.

The streaming test calls `makeEntranceShaftSurface`. Its implementation in `engine/world/fledge/CavePlanets.cpp` shares an object with planet queries that use `Surface::bodyAt`, `Surface::findBody` and `Surface::facePoint`. All three symbols were undefined in the original link. As for `cave_show`, add `engine/game/Surface.cpp` privately to this one executable in `tests/caverns/CMakeLists.txt`. The other 16 CPU tests keep their original dependencies.

## Checks

- Replayed the target's generated link command with only the output redirected. It exited 1 with all three missing symbols. Compiled `Surface.cpp` with that target's flags, added its object to the command and ran the resulting test. It reported `streaming and shaft contracts OK`.
- Ran the other 16 executable tests from `tests/caverns` separately. All returned zero.
- Verified the changed `tests/caverns/CMakeLists.txt` in a separate CMake project using the same two static libraries from the full build. The target compiled both source files and linked. The linker warned about repeated static libraries in the copied link list. `ctest -R '^terraweave_caverns_streaming_test$'` passed 1/1.
- Next, rerun the target in the main build after CMake regeneration. Other platforms and the complete suite were outside this isolated check.
