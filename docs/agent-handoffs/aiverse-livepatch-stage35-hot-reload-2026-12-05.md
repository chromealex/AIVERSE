# LivePatch Stage 35 — desktop C++ hot reload through a shared library (implemented, Mac run pending)

Branch feature/livepatch-dec05, commit cf25c1132. It sits on Stage 34 (5f520d9f0, handoff 5abd97cd0) and Stage 33 (c278bc8d7, handoff 70c668bf4).

## What changed
- engine/game/NativeAbi.h (new): the C ABI export `aiverse_native_module_abi_v1` and the `AIVERSE_NATIVE_MODULE_EXPORT` macro. It carries:
  - kNativeModuleAbi;
  - the sizes of NativeModule and NativeState;
  - the toolchain identity;
  - the module id;
  - create and destroy functions.
- engine/game/NativeHotReload.{h,cpp} (new, CMake library aiverse_native_hot, desktop only):
  - `loadNativeCode` computes the SHA-256, makes a unique temporary copy, loads the library and checks the ABI and the id.
  - `offerNativeCodeFolder` scans a folder for a module's libraries.
  - Libraries are never unloaded.
- engine/game/Native.{h,cpp}:
  - Entry instances are shared_ptr, and a registry of code versions is keyed by hash ("static" is the compiled-in version).
  - `NativeModules::offerCode` and `activeCode`, plus a non-const `GameCore::native()`.
  - The live data target `code:<id>`: the fold checks that the version is loaded, that hooks, live-edit fields and config support are compatible, and that adoptState accepts a copy of the state. Install swaps the instance and keeps NativeState.
  - New virtual `NativeModule::adoptState`.
- engine/sim: `Simulation::liveDataReplayRefusals()`.
- engine/game/native/Build.cmake:
  - Option `AIVERSE_NATIVE_HOT_RELOAD` and function `aiverse_native_hot_library` (MODULE library, hidden visibility, `-undefined dynamic_lookup` on macOS).
  - With the option on, every project module also builds as `<build>/livepatch-modules/<id>.<ext>`, and host executables get ENABLE_EXPORTS.
- CMakeLists.txt: the aiverse_native_hot library; aiverse_client links it with the option on; tests livepatch_hot and aiverse_livepatch_pulse_v2.
- apps/client/GameClient.cpp and engine/livepatch/LogicPatch.h: the `beforePrepare` host hook. With the option on, the client offers libraries from `AIVERSE_LIVEPATCH_MODULES` (default `livepatch-modules`) before it stages `code:<id>`.
- tools/agent_bridge/native_module.py: generated modules carry the export under `AIVERSE_NATIVE_HOT`. The golden files tests/livepatch/generated/PulseModule.cpp and v2/PulseModule.cpp were regenerated.
- Docs: docs/livepatch.md Stage 35, docs/native-modules.md, the hot-reload skill and the manifest.

## Evidence (real)
- `pytest tests/agent_bridge`: 24 passed, including the golden v1 and v2 equality with the export.
- `g++ -fsyntax-only` is clean for:
  - NativeHotReload.cpp, with and without NDEBUG;
  - Native.cpp and Simulation.cpp;
  - native_hot.cpp;
  - v2/PulseModule.cpp, with and without AIVERSE_NATIVE_HOT;
  - GameClient.cpp, with and without AIVERSE_NATIVE_HOT_RELOAD.
- check_layers, the skills catalog and check_feature are OK.
- No C++ test has run and no library has been loaded yet. The queued Mac job is now 47-livepatch-stage33-35.sh. It adds livepatch_hot and builds the v2 library.

## Risks to check on the Mac
- The macOS dlopen of the MODULE must resolve engine symbols from the test executable (ENABLE_EXPORTS plus dynamic_lookup).
- The executable must actually contain the Json and GameCore symbols that the library uses. The static v1 module uses the same ones, so they should be present.
- If the loader reports "does not load", check `nm -gU` on the test binary first.

## Next
Stage 36 and Stage 37: see aiverse-livepatch-continue-stage36-2026-12-05.md.
