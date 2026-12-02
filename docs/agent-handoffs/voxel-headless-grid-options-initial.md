# Handle grid options for voxel projects

PR 282, issue 270. Headless dump and benchmarks check whether a grid exists.

Implementation paths: apps/headless/main.cpp, engine/voxel/CMakeLists.txt.

Combined native and platform verification is pending.

Source verification for https://github.com/chromealex/AIVERSE/pull/282 at e68d7b636. The author ran voxel_bot_match, voxel_bot_match_dump and voxel_bench_refused on Linux x64; all three passed. Voxel sandbox remains in the cross-platform checksum workload, including matches reaching the time limit. Crash fixes under the covered paths require a manifest and handoff.
