# CMake headless program · 2026-12-29

Implementation e2947b573d.

The native reference is from the 1f4bd65685 tree. Standalone modes
landed as 43bfdc4150. Configure with NEMI_FLEDGE_HEADLESS=ON and
NEMI_FLEDGE_SOURCE pointing at a release build of the pinned checkout.
The target keeps its name and location for the existing CTest suite.
The build currently compiles twice because Fledge emits C alongside
the optimized executable. Keep generated C in the build tree.

The first standalone C link lacked the GPU entry points and image
codecs. The second needed the PNG decompressor. Program.cmake now
builds the emitted program, gpu.c, jpeg.c, png.c, stb.c and deflate.c.
No C++ sources or engine archives appear in the link. The Apple arm64
binary lists only the system library. No Windows or Linux build here.

The Debug target passed fledge_headless_cli and playtest_headless
(0.20 s and 148.69 s), project_importer, world_importer, ta_importer,
and the direct softlock_mcp, lockstep_mcp and timetravel_mcp scripts with
the rebuilt MCP. Lockstep checked 1200 ticks, 60 checkpoints and 581
sections. Time travel caught a missing input at 109 on tick 110.

tests/tools/fledge_headless_actors.py takes the native and Fledge
runners plus the template directory. All five templates passed. After
one second their saves were identical. After loading each other's save
the two-second checksums agreed again.

| Project | 1 second | 2 seconds |
| --- | --- | --- |
| fps_training | 12580380798897585524 | 3911828356486635148 |
| fps_arena | 11019810592859287313 | 7045711280317220478 |
| fps_tactical | 9063931838435509206 | 4777065443040088370 |
| fps_survival | 9547719048345986537 | 197049910060932863 |
| racing | 8771115564738759802 | 15952955940007612269 |

The switch is opt-in. Work left includes voxel host systems, actual
Lua twin execution, project modules, worker paths and float builds.
Native open checks still fail in fledge_forest_draw, ground_tasks,
atlas, liquid_hold, match_people, match_config, planet_steps,
parallel_tick, shared_match and ecs_derived. The last one aborted.
The native fledge_voice_net and three MCP checks passed. No full rerun.
Tracker 31.3% switched, 55.4% written.
