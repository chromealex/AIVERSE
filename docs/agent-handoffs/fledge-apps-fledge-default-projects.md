# Fledge project defaults and compiled-only selection

Target `6.0.0`, base `c11ad35c3a`, plans `624fc468e0` and `7b5ca32af8`, implementation `f5bd6dfcc7`.

## Behavior

The previous default for native_module.py new wrote a C++ module and two CMake files even for a four-word Fledge counter. New standalone projects use the same Fledge installer, editable script and rules registration as explicit --fledge. Python uses fledge=None by default. Existing native CMake registrations, explicit --cpp or a C++ logic region select C++ without rewriting a hand-written Fledge projection. Reject a mixed generated registry, linked outputs, changed C++ scaffolding and unowned module files. Regeneration retains edited logic. C++-only logic and interpreter-only imports still need an appropriate project implementation.

The compiler-backed AUTO path can now use a generated installer and keep its editable twins with NEMI_FLEDGE_INTERPRETER=OFF. The complete generated layout, ids and sources are checked again at build time. An editable tick has no effect on a compiled-only match until regeneration. The old explicit provider route, the interpreter's own checks and the source kit rules remain separate.

## Checks

- tests/agent_bridge/test_native_module.py passed 20 tests. fledge_module_generator.py compared actual files, dry run and patch bundle, C++ selection, refusal and regeneration. fledge_generated_twins.py checked both versions of Pulse against the explicit generator and 300 interpreter ticks. Income's separate interpreter-only body stays on the explicit extension test.
- Seven selected CTests passed, covering module generation, interpreted twins, AUTO, headless-only configuration, compiled selection, data and defaults. Missing, linked and conflicting inputs are rejected. A same-size edit with the old timestamp was refused at build time. Both library and skill catalog checks passed.
- Compared a freshly generated Pulse with the C++ fixture from `257968fad3` built with the first PulseModule.cpp. Both builds with and without the VM matched replay ticks 0 through 40 in both directions, save bytes and checkpoint logs. Without the VM checked loading both ways, three restore methods and unchanged behavior after editing the source twin. With the VM passed live Pulse v1/v2 edits, mixed Pulse/Income, source-free load and replay, and parity for 18000 ticks.
- An initial toolkit_tools.py run failed to link Simulation::takeStateBack, now used through NativeSystem setup. Linked the real Simulation.cpp and discarded unused sections. The Darwin probe ran the corrected test through the generated external target and passed. Compared its Python syntax tree to the checked-in Darwin branch. tests/libraries/run.py passed all 82 tests. tests/libraries/native_consumer.py compiled both the external and relocated modules. Its exit status was 1 during temporary directory cleanup (macOS recreated .DS_Store). Confirmed the leftover entries and removed this test's temporary tree separately.

## Performance

macOS arm64 deterministic Release, seed 5. tools/fledge/headless_speed.py with the VM available and the compiled tick active, 12 pairs with one worker over 18000 ticks. C++ 1.340 us per step and 32 ms per loop versus Fledge 0.278 us and 16 ms. p95 3 vs 1 us. Final checksum 555d4a6652f634a8. Another 12 rotations compared C++, compiled and active Fledge script at 32.5 / 16 / 19 ms, elapsed 48.881 / 24.898 / 28.440 ms. The interpreter records a script edit, hence a distinct replay checksum c2d89ca162440af5. The script parity check compares the underlying state. Without a VM, 11 alternating pairs at 2400 ticks and zero workers took 20.82 ms C++ vs 7.50 ms Fledge including process startup.

No full repository, GPU or cross-platform run. This prevents new C++ scaffolding for standalone counters. It leaves existing projects intact. Next address the remaining mixed headless dependencies.

`python3 tools/fledge/progress.py` reports 673575 of 981936 native lines left, 31.4% switched and 59.8% written.
