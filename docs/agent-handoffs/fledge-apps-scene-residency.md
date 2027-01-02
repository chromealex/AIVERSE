# Headless ECS scene residency

6.0.0 base 22a27d7fed, plan 5e5912fadd, implementation d52eabcdf0. Removed 161 nonblank C++ lines from the count. 31.4% switched, 59.8% written.

The only current consumer of SceneResourcePipeline was testPipeline. The historical cmp25 still needs the old headers from the comparison tree. scene_loading now uses the successfully pinned names as the readiness list and reports a missing manifest in READY. Avoid sorting ended jobs below the retention limit. Call drop_all before closing the loader and stock.

- Original C++ fixture from 22a27d7fed passed. The retained backend fixture passed 20 runs including worker versus owner thread, byte and operation budgets, late cancellation, re-pin and retirement. Compiled with the Release target flags and existing engine and Fledge archives. No complete native suite.
- module_tests.py scene_residency, scene_hierarchy and scene_colliders passed. Float scene_residency including dependencies passed 24 checks. The fixed lost-manifest and repeated drop_all test passed separately. The migrated scenario keeps a single shared render publication across replacement, rollback and forward restoration and also checks an entity owner after COW restore.
- Release Mac arm64 medians for the scenario, 11 batches of 30 after warmup. C++ testPipeline 164.50 microseconds and Fledge 23.18. The Fledge fixture uses immediate in-memory preparation while the old fixture creates async workers. This does not measure disk or GPU latency. The first timing harness used a fallible main, corrected before measurement.
- Post-stage check of the prior match change using identical desktop flags and libraries for both programs. Previous vs new at 1200 ticks 11.10 vs 10.96 ms in 250 pairs, at 4800 ticks 45.10 vs 44.53 ms in 80 pairs. Same compiled saves.

Next migrate the remaining generator symmetry test and check its native exports before retirement.
