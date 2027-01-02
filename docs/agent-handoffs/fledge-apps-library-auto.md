# The library example in generic offline headless

Base 785ea6cf85, plan 3278622444, implementation 3e509fa9f6. Last shared progress reading 31.4% switched and 58.7% written.

The compiler path already staged the full version 8 installer. Without a compiler the example used to need a dedicated project kit. The default `engine/fledge/project_native.fdg` now delegates only an explicit `nativeModules` request for `library_demo` to the same `game/library_startup.fdg` installer. The default executable can therefore also run that ID when given another project manually. A staged project installer replaces the default entirely. No registration runs on matches with no request.

`apps/headless/fledge/Default.cmake` and `UniversalKit.cmake` accept an unbound inventory only for the existing verified Skirmish factory with exactly its one installer and no custom rules. The 16-file fingerprint changed with a comment in `examples/native/libraries/project_native.fdg`. The usual recheck covers same-timestamp substitutions. A generic inventory from before registration fails the engine input digest check. Explicit project kits still require their exact binding if the generic check fails. No manifests or generated C files are checked in.

## Verification

- `tests/fledge/modules/library_auto_test.fdg` passed once in the generic package and once with the actual Strategy installer staged instead. Checked absent modules, version 8, unrelated IDs and isolation of a simultaneous empty match.
- `python3 -B tests/tools/fledge_headless_kit.py Kit.test_library_distribution Kit.test_universal_distribution` passed both fixtures. They include distribution pins, generic and bound explicit kits, stale engine inputs, source replacement, hot reload and the two macOS slices. The fixture run started before eliminating a redundant generic verification at configuration. Reconfigured and rebuilt the real target after that change.
- Created a generic deterministic arm64 kit with `tools/fledge/headless_kit.py create` and compiler 7e23e18aa9. Consumed it in Release with FLEDGE and FLEDGE_HOME unset, NEMI_HEADLESS_ONLY=ON, NEMI_FLEDGE_HEADLESS=AUTO, NEMI_NATIVE_DIR pointing to the example and NEMI_FLEDGE_HEADLESS_KIT to the generic kit. No C++ compiler in the cache. CTests fledge_headless_kit_verify and fledge_headless_libraries passed. Ordinary unmodified Skirmish with seed 3, 0 workers and 12 seconds gave ca61a4fd6c539d13 on both hosts.
- `tests/tools/fledge_headless_libraries.py` with the original optimized arm64 C++ example from the example-kits comparison passed. Default and tuned 300-tick runs gave 0706ba38d666476b and e032bc831d0efd2d on both sides. Compared checksum logs, saves, bot sidecars, malformed sidecars, replay bodies, cross-loads and the three rollback modes. No failures.
- One warmup then seven measured runs alternating order, 240 game seconds, 0 workers, seed 3, same Skirmish with the library enabled. Every run ended at d8e8e7d580c15a35. Median reported simulation time was 639 ms in C++ and 222 ms in the generic Fledge Release executable.

Real execution covered arm64 deterministic. Universal and float kit selection used fixtures. Refresh source kits after integration. The Strategy installer and the planet-specific PHYSIS override still require project-specific kits or a compiler.
