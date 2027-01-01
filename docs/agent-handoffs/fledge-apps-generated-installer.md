# Standalone generated counter and interpreter

Plan 75bc0868a7, implementation 149e2304fa on 4f5c5c9888. Target 6.0.0. Progress 31.4% switched, 59.8% written.

The previous native_module.py always emitted a C++ factory and build definitions. The installer test renamed a Pulse fixture and ignored that generated factory. The --fledge mode now emits native/project_native.fdg, a nested tick and the rules registration. Both implementations derive from the same self-contained tick, and the installer registers native configuration, save validation and script projection. See docs/fledge/apps.md for usage. Only one generated counter is supported per installer. Existing C/C++ providers and native generation remain available.

## Verification

- tests/agent_bridge/test_native_module.py passed 14 tests. tests/tools/fledge_generated_twins.py passed 300 ticks per trace against the pinned interpreter. tests/tools/fledge_module_generator.py exercised preview, bundle, regeneration, conflict handling and AUTO selection.
- tests/tools/fledge_project_interpreter.py fetched the locked packages and passed the selected test with a freshly generated Clockwork installer. Checked all five config kinds, 40 ticks against expected values, three invalid configurations, deliberate first divergence at tick 21 and fresh restore.
- Built deterministic Release arm64 nemi_headless with AUTO and the interpreter using generated Pulse and the original Pulse rules. All six selected CTests passed including both new registrations, interpreted twins, Income, modules and CLI.
- Compared against original C++ 257968fad3 linked with Pulse v1 and Income. tests/tools/fledge_headless_pulse.py matched save bytes, checksum logs and cross-replay at every tick 0 through 40. The interpreter parity check accepted v1 and detected v2. Three restore checks, save/load and replay passed with the generated script.
- Seed 5, one worker, 1200 ticks, 24 rotating samples per mode after warmup. Median wall time including startup and save was 18.36 ms original, 9.42 ms compiled and 10.21 ms interpreted. Checked the saved counter in every run. The compiled checksum matched 07fec7d51b579220. The live script adds its source to state and produced 07722374015da59d.

No platform other than macOS arm64 was built here. The next step is to migrate stateful factories beyond single-word counters and cover command effects against a real native extension before retiring the mixed host.
