# PHYSIS authored fields in Fledge

Branch `codex/nemi-dec29-port`, implementation `e39bd0c42e`, based on the untested draft `33d84fa96d` named by `fledge-motion-codex.md`. Last shared progress reading was 31.3% switched and 58.1% written.

## Scope

- `engine/fledge/field_changes.fdg` uses the existing climate parser, validation, change planner, component archive and ECS. `install_tracked` uses the complete map installer, including tornadoes, weather, the water query and the ignition schedule. The match path in `engine/fledge/game/nature_setup.fdg` uses `auto_install` and `tracked_part` in place of its private registry writer. Static maps keep their original schemas.
- `submit` makes independent copies of caller data for the queue and journal. `apply` validates every set for a tick before the first structural change. The external journal stays outside the save. `checkpoint`, `restored` and `host_tick` support an explicit host.
- `install_editable`, `encode_map`, `route`, `obey`, `edit` and `editable_part` implement revisioned updates. The host supplies permission and scheduling callbacks. The draft used hex fingerprints. C++ stores the exact binary archive string. The planner consumes sorted rows in linear time after validation and preserves the ECS free-list order. A no-op consumes its revision and leaves simulated components untouched.
- Plan and manifest are `docs/fledge/sim.md` and `docs/features/fledge-sim.json`.

## Checks on Mac

A temporary C++ driver included `tests/physis_field_runtime_test.cpp` with its entry point renamed, linked against the existing fixed and float engine builds and ran the original suite in each. Both printed PASS. Using its setupMap, make and AlternateInstallHost(true), the driver encoded the initial set, archived both registries, renamed wind-b to wind-new while changing wind-a speed to 19, then replaced storm-c with a copy of wind-a under the storm ID. The final entity index/generation pairs were 4/0, 5/1, 6/0, 7/1. This covers PhysisFieldRuntime, PhysisFieldRuntimeState, PhysisFieldChangePlan, PhysisRuntimeFields and tracked map installation. Queue, journal, checkpoint and admission checks also follow PhysisFieldCommands, PhysisFieldJournal, PhysisFieldCommandHost and the server ingress in `tests/physis_live_edit_test.cpp`.

Pinned `fledge test --interpret --filter "field changes"` on the two staged modules, repeated with `--feature float`:

- `tests/fledge/modules/field_changes_test.fdg` passed 5/5 in each mode. All 56 command words in each arithmetic, lengths and FNV-1a of all registry bytes from C++ (editable 530/534/495, tracked 84/86/86), exact Fledge read/write round trips, refusal ordering, stale entities, immutability, atomicity and rebuilding pending sets were checked.
- `tests/fledge/modules/field_match_test.fdg` passed 1/1 in each mode. The shared tracked registry survives a COW restore and a file restart. Initial and first-step checksums agree with old_match.cpp.
- A temporary Fledge run compared the previous match writer with the shared writer on the same 64 bindings. Bytes agreed. After warming each path, eight alternating pairs of 2,000 archives gave medians of 12.988 and 10.507 ms. This measures serialization only. The per-tick match callback is unchanged.

## Boundary

No engine headers were removed or marked Ready. No editor or remote transport suite, full PHYSIS CTest or full match benchmark was run. Normal matches keep the existing automatic map policy. The optional command host still needs explicit system registration and a restore hook if a project requests it. The only in-tree caller of installFieldCommandHost found in native code was `tests/ecs_world_access_test.cpp`. Compare that opt-in path and its access declaration before wiring any additional host. Avoid adding a queue to ordinary matches.
