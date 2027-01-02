# Prefab settings in headless ECS checks

Release 6.0.0, base 93f00ef728, plans ebf8908b8f, 25c382b12c and 39132bebe5, implementation 22d46481ce.
The previous release measurement was 31.4% switched and 59.8% written. This stage keeps the native headers and CTests.

## Changes

- engine/fledge/scene_configs.fdg registers a component and a snapshot resource with both fingerprints. It borrows packed rows, rejects corrupt slot numbers, checks world and column ownership before spawning and offers a read-only fold. engine/fledge/ecs_world.fdg checks identity during owner-only setup.
- engine/fledge/config_inspectors.fdg orders descriptors and rejects duplicate IDs. Direct append follows the native rule that the 128-byte limit only applies on registration.
- tests/fledge/modules/prefab_{catalog,domains,inspector}_test.fdg exercise shared preview data, rollback, persistence, failed scene replacement, detached inspector JSON and schema checks.

## Checks

Recompiled and ran tests/ecs_{prefab_static_catalog,static_scene_multidomain,static_scene_editor_contract,static_scene_integration}_test.cpp with the existing engine libraries. All four passed. A separate native PersistentEcsRegistry probe confirmed both fingerprints, changed alias and both hashes and byte checksums for 640 and 652 bytes.

Initial failures included a final int expression in an initializer, treating an absent resource as a write failure, a direct inspector ID limit and a comparison of an optional to an integer. Fixed and reran with compiler 7e23e18aa9. Use python3 tools/fledge/module_tests.py prefab_catalog prefab_domains prefab_inspector scene_residency (4 passed). Run fledge test --feature float and fledge test --interpret in a locked project with each new fixture and scene_configs.fdg (42, 29, 30 and 27 checks respectively in each mode). The module runner expects separate fixture names, so use fledge test directly for scene_configs.fdg.

## Performance and limits

Release ARM, 10,000 entities, every third one an archer starting at index zero, others guards. Sum health across 100 passes, 12 trials, discard first, median. Every sum was 166660000. Native catalog read by entity took 3.109 ms, registered cfg.of 9.745 ms and cfg.fold in ECS order 1.661 ms. The latter is a different access pattern. Keep native point reads until competitive.

The fixture compares persistent chunks independently of the full v10 Simulation envelope. It uses synchronous polling for scene data. Fledge callers must treat shared values as immutable. Domain uniqueness uses registered columns, without native type reflection. Next cover full simulation restore, distinct pools of a repeated native type and real consumer timings before retiring C++.
