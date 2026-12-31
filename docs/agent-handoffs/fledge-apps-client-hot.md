# Standalone matches in a desktop build with the hot loader

Base a02abb8cbf. Registration fd712e7435. Implementation 9ff6b2b266.

Compared apps/headless/main.cpp, engine/game/native/Build.cmake and the
client link in CMakeLists.txt. Shared modules and exported host symbols
belong to builds with native factories. The desktop client links
nemi_native_hot. The old headless entry never calls the loader.

In AUTO with a real desktop loader target and no native project or plugin
inputs, the standalone runner can now coexist with that client. C-only
builds still refuse the loader option. Preserve fallback for any native
directory, explicit factory or exported registration beside the engine.
The first cache-transition test caught a same-timestamp glob change. Added
a build dependency checking for newly introduced inputs independently of
the generator. The fixture tests both the direct guard and the generator
after its filesystem timestamp advances.

## Verification

- tests/tools/fledge_headless_default.cmake and fledge_headless_auto.cmake
  passed. The latter adds a native registration and removes it again in
  the same cache, checks the guard, and exercises protected and plugin cases.
- tests/tools/fledge_headless_kit.py passed test_offline_distribution and
  test_universal_distribution with the small compiler fixture.
- In the production macOS arm64 desktop Release tree enabled hot reload,
  checked the client link line for the native loader, and checked that
  headless linked program.c without main.cpp, native registry or game and
  net archives. Built nemi_headless. The standalone program itself was
  unchanged and reused. All 108 headless-checksums.sh results matched
  257968fad3. The Income comparison at 11000 ticks, seed 1 and one worker
  over eight Release pairs measured 16 to 8 ms median simulation time.
  Reconfigured with the new guard, built it and the runner, restored the
  option to OFF and checked the guard disappeared. No client reload session
  was run.

Next retain the real native module and rollback tests before extending
selection to a project that loads dynamic code.
