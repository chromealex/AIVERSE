## Stage 6c7k9 CPU tests on Mac • 2026-12-05

Branch feature/terraweave-clipmap-dec05 from origin/main f723e550b. Records existing Mac results; no code change.

Two full Mac test runs of main (Apple Silicon, AppleClang, default generator, MAIN integrator's quick gate) built and ran
the Stage 6c7k9 CPU regressions and the other clipmap tests:

| test | main 43fb670dd (666 tests) | main 0a08d06ab (648 tests) |
|---|---|---|
| geometry_clipmap | Passed 4.80 s | Passed 3.82 s |
| geometry_clipmap_height | Passed 0.27 s | Passed 0.36 s |
| geometry_clipmap_gpu_contract | Passed 4.78 s | Passed 2.78 s |
| geometry_clipmap_coverage | Passed 0.31 s | Passed 0.42 s |
| geometry_clipmap_masked | Passed 2.68 s | Passed 2.00 s |
| terraweave_horizon (6c7k9) | Passed 1.21 s | Passed 0.94 s |
| terraweave_forest_scene (6c7k9) | Passed 10.95 s | Passed 7.45 s |
| rt_deform_visibility_caster (6c7k9) | Passed 1.44 s | Passed 1.05 s |
| terraweave_mixed_luma_scene_metal | Passed 5.14 s | Passed 31.34 s |

The failures in those runs (6 and 1) are outside TerraWeave (aiverse_tests abort and others fixed by fix/dec05-main-tests).
Both commits are ancestors of main. The test sources above are unchanged between 43fb670dd and origin/main f723e550b; other
manifest-scoped files (engine/render/Prisma.*) did change, so this is not a fresh evidence.py report and the manifest
`tests` check stays not_run.

Still open (roadmap): MinGW build of the atlas dirty-rectangle path (Windows), decoded material raster integration,
GCC far-page update build, Clang Vulkan test compile on Linux, native pixel parity on Vulkan, Studio/inspector,
performance. Next: record an evidence.py report from a focused Mac job when the clipmap code next changes.
