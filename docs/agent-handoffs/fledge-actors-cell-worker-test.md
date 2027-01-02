# Distinguish cell worker tests from ECS constructors

Base 6d8ca86741. Registration 58705b69b2. Implementation 78c6d6e0be.

The new packed pool representation lets a sequential append factory capture a Pool with element-copy callbacks. Combined Fledge checks failed at cell_loads._start[int] with FDG0012. A diagnostic-only build of the pinned compiler logged the type traversal through ecs_cow_test._contiguous to raid_resolve, which captures a Game holding Gpu.door. The cell test worker receives a Place and returns the cell number. It does not read the match. Give that fixture its own value type for payloads, retaining the real spawn, failure, publication, eviction and close checks. No change to production streaming or the compiler pin.

Under the unmodified pinned compiler, the 15 suites together passed 422/422 deterministic and 422/422 float after the change. Imports included ecs_cow, ecs_packed, ecs_audit, ecs_registry, ecs_copy, ecs_journal, income_typed, native_registry, resource_goal, softlock_proof, project_amounts, project_attrition, project_programs, twin_fields and headless_lab. The same combined test failed before the change.

## Merged runtime evidence before the test-only change

- Mac arm64 Release desktop AUTO 32/32 CTests, deterministic 108/108 checksums, generic Income 16 to 8 ms median loop.
- Static typed Income float against the original float host with the matching factory linked in. Same saves and AI bytes, local replays, twin refusals and f0aec88f030ab91d at 200 ticks. At 11000 ticks over eight pairs median loop fell from 17 to 8 ms.
- The Lua amounts fixture matched both original logs and checksums, including grants at ticks 15, 30 and 45. Across 10000 ticks fixed measured 20.5 to 10 ms and float 21 to 11 ms.
- Five softlock vaults agreed both with frames and without. Ten paired runs of the stuck case with frames gave 21.24 to 6.71 ms fixed and 21.01 to 6.85 ms float.
- 31.4% switched and 59.4% written. Remaining native callers still need the old headers. Next verify native consumers of the regenerated exports.
