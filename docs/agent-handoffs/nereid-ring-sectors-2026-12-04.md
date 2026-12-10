# NEREID outer ring sectors — 2026-12-04

Continued from 458077a828e8ff8f54f6ac61590a807832050069 on codex/nereid-fragment-profile-dec04. Plan 687098a92a8f20b250e2f54479c57b81517e60f9; sector and reactive range implementation 818654703c1e7337ce950e1282d068f4f9181640; reactive opacity guard a6cba760ac7ce735bfdc7e0ae71b148b5f67859a.

## Architecture / API

For rippleTileGrid > 1, each outer annulus is four contiguous index strips. North/south include corners, west/east cover the middle band. The existing cell emitter, shared lattice, edge midpoint fans and exact oriented triangle geometry are preserved. Vertex allocation and index traversal order may change. Grid=1 preserves the original one-draw traversal and behavior. No new topology, vertex attributes, GPU buffers, authored setting, shader or serialized data.

WaterTileRange::materialSampleContinues marks the next three strips of an outer ring. They retain the original whole-ring world material region and center. NereidWaterScene evaluates the original ripple packet, wind and fallback hydraulics once per group, then forwards the same values and flow binding for all strips. The resident's exact indexed bounds and existing LENS packet/replay path provide independent per-view rejection. No new texture ownership.

The main reactive mask formerly replayed the full shared water mesh for every range. It now replays the actual index interval, rejects revoked flow leases and malformed indexed ranges, and applies the same per-view visibility policy. Existing nonwater opacity eligibility is retained, including rejection of NaN. Capture-only still means main translucent color draws only; other water effects may remain. No reflection selection or capture-demand change.

For a 6 km requested radius, k=16, h0=4, grid=4, L=8: 6,689 vertices and 13,248 triangles as before. Submitted range count increases from 23 to 44, while material sampling groups remain 23. Geometry outside the camera can now be culled at strip granularity. Draw-call overhead can outweigh saved geometry in some views; no guaranteed speedup. Maximum range count with current grid and level caps is 64 + 4*15 = 124.

## Verification actually performed

- Compiled an isolated copied sector emitter and minimal equivalent mesh/math types in C++20 with -O1 -Wall -Wextra -Werror -fsanitize=undefined,address. Executed successfully: 135 sector/untiled comparisons (k=4,8,16,32,64; grid=2,4,8; radius=32,2000,6000; camera=0,-371.25,1e8+5). For every case: equal vertex counts and sorted exact oriented triangle coordinates, positive winding, area equal to outer square, no singly used interior edges, contiguous nonempty index ranges, correct sector bounds, preserved material sample groups. Also checked max-vertex budget rejection. Output: default: 6689 vertices, 13248 triangles, 44 ranges, 23 samples; PASS 135 sector/untiled comparisons, topology, group and bounds checks; budget rejection PASS.
- This used copied emitter code and minimal types, not a full repository build. Added native ocean LOD regression cases for grid 1/2/4/8, exact triangle parity, material grouping and indexed bounds. Those repository tests, reactive-mask integration, GPU image parity, LENS, real device FPS and Mac quick/compliance are NOT RUN.
- The previous accepted 14.9–15.3 fps remains historical. Keep in progress; no main merge.

## Reproduce / next

Build and run the actual ocean LOD, renderer contract, camera snapshot/LENS and clipmap targets, then the existing renderbench control and culling A/B fixtures with frozen time. Compare against previous checkpoint 458077a8 with the same resolution and device, including reactive/TAA enabled scenes. Measure triangles submitted, draw calls, CPU encode cost and GPU timing, and inspect reflections, underwater views and retained cameras. If extra strip submissions dominate, investigate merging contiguous visible ranges with identical material state after per-camera rejection. Do not silently change material sampling or culling decisions. Full Mac merged-tree quick and feature compliance required before squash into main.

Changed paths: engine/world/nereid/NereidWaterSurfaceMesh.h, engine/world/NereidWaterScene.h, engine/render/Renderer3D.cpp, tests/ecs_nereid_ocean_lod_test.cpp, docs/nereid/ocean-lod.md, docs/features/nereid-ocean-acceptance.json, docs/nereid/HANDOFF.md and this handoff.
