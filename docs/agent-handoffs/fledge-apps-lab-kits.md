# The four project labs in checkout and kit AUTO

Base `69119fccd8`, implementation `5c4641807a`, branch codex/nemi-lab-kit. Latest integrated progress.py reading was 31.4% switched and 58.7% written.

## Scope

`apps/headless/fledge/Default.cmake` routes the four in-tree content and factory pairs through the same complete-directory admission as the twelve existing demos and RTS examples. Each new entry includes an explicit file count and SHA-256 over sorted filenames and LF-normalized content digests. Both implicit native and explicit NEMI_NATIVE_DIR matching the project native directory now work in generic kits. The previous lab branch admitted compiler builds by directory and installer presence alone and left the kit factory indicator unset.

| Project in examples/native | v1 native registration | Fledge owner via game/project_modules.fdg | Inputs |
| --- | --- | --- | --- |
| mechanics520 | project_mechanics, createWorkshopMechanics | workshop_module | 2 |
| universal_ai | ai_waypoints, createAiWaypoints | waypoint_module | 7 |
| universal_ai_director | ai_director_lab, createAiDirectorLab | director_module | 3 |
| universal_ai_gather | ai_gather_lab, createAiGatherLab | gather_module | 13 |

The Gather directory includes server-only files. Pin them with the complete directory inventory even though the game host has no server extension. The ordinary compiler and kit guards both recheck the selected directory before building. Keep the existing denials for modified samples, unverified kits, protected content, native hot reload and explicit OFF. Refresh a digest only after reviewing the updated sources against the corresponding owner.

## Checks

* `cmake -P tests/tools/fledge_headless_default.cmake` passed. `python3 -B tests/tools/fledge_factory_kits.py -v` passed Kit.test_sample_kit in 122.809 s on the standard build volume. The small fixture exercised explicit and distribution float kits and the compiler selection path with all four native paths inferred and supplied. Mutating CommunityStory.h with its original timestamp failed the incremental guard and both AUTO configurations. Restoring it restored selection. A subsequent registration edit failed the compiler guard.
* Ran the existing universal32 standalone programs on arm64 and via arch -x86_64. Deterministic reference checks passed on both architectures. fledge_headless_demos mechanics520 reached 11f2e5abed100876 at 30 seconds. My first probe accidentally used the helper default of 4 seconds and yielded e690bbf3a785ff46. The director and complete waypoints tests reached 3999bea5887467eb and 5048b4202d044f5a. The Gather community test reached b8c50de2da83eae9 at tick 6001 with 360 ore.
* The same four 15-second float scenarios from fledge_headless_demos resumed their saves successfully on each architecture. These float checks compare the continuation to the same executable. No fresh native comparison, large build or new packaged kit was run here.

Parent integration should retain the independent world_processes and libraries directory cases after the sample loop. Keep the default file count assignment before the loop so the new entries can override it.
