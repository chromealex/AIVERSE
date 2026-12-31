# Planet-demo distributions for compiler-free headless

Registration 1b8f380dff, implementation f3306e20be on the merge of 38a59ed0ec. Latest shared progress was 31.4% switched and 58.7% written.

The two `world_processes` factories use the same ID. The ordinary Skirmish factory preserves baseline gravity. `examples/native/world_processes/planet-demo/native/PlanetDemoModule.h` calls PHYSIS, requires Surface and clears the baseline. Its Fledge counterpart `game/process_demo.fdg` sets the same resource before installing the processes. A linked physics library alone does not grant forest physics authority.

## Selection

Use `tools/fledge/headless_kit.py create` with `--native-dir examples/native/world_processes/planet-demo/native`, numeric mode and target architecture. Include that directory as `apps/headless/fledge/distribution/<platform>-<arch>-<mode>-planet` alongside its own `.sha256` file containing the manifest digest. This is the existing bound kit format. No distribution or release tooling changed. An explicit trusted kit path still works independently.

The compiler and offline paths now both check the complete five-file factory. The universal macOS path checks both separate manifests and compares their runtime inventories. The generic installer remains unchanged. A missing planet variant, wrong binding or stale inputs cannot activate the generic program for this project.

## Verification

- Ran `Kit.test_planet_distribution` from `tests/tools/fledge_headless_kit.py` and as CTest `fledge_headless_planet_kit`. Covered a valid generic manifest under the planet name, incorrect digest, absent kit, explicit selection, timestamp-preserving replacement of each factory input, hot reload, universal slice substitution and return to generic Skirmish in the same cache. `Kit.test_universal_distribution` and `Kit.test_offline_distribution` passed. These use a compiler double. Separately confirmed compiler AUTO and the build guard with the pinned checkout in both number modes.
- Generated a real 179 MiB deterministic arm64 planet kit, staged the fixture and the complete native factory on the build volume, unset the compiler environment, selected AUTO and built Release with the C compiler. `fledge_headless_kit_verify` passed. `fledge_headless_planet.py` checked saved gravity, field effects, continuation, replay and the authority gate. `fledge_headless_processes.py` matched the earlier native arm64 Release planet runner on all four 120-tick cases, including exact saves, sidecars, cross-resume and restore checks. Final checksums were 57583523a734be82 (demo), 519e73aa751e8c3b (banks), 661e828c95e3ce2e (forest) and 346b89cb0f9eb0f8 (grass).
- Compared the same binaries via `tools.fledge.headless_speed.measure` and `compare`. The selection fixture enables only C, so checked matching Release C flags, architecture, mode and the native C++ flags separately. Three batches of 12 alternating runs, seed 1, one worker, 2400 ticks gave 89d8f705059f9cc4 every time. Median native versus kit step times were 11.94/10.21, 12.92/9.00 and 12.33/9.72 µs. Loop times were 36/26, 41.5/29 and 39.5/25 ms. Tail latency varied: p95 was 15 µs native and 21, 11 and 16.5 µs for the kit. Both mean-step and loop checks passed each batch. Do not infer a consistent tail improvement.

Next step: exercise real universal planet binaries before distributing that pair. Only arm64 ran a production planet binary here.
