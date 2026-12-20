# UMBRA · 5.2.0

## Delivery · 2026-12-20

feature/aiv520_umbra at 644e3679465d29bf3e780cce99289d526ff75a00 from origin/5.2.0 (eef0da6d26a079655aa55a40acb3ca79723c0ee7). Changed docs/devlog/systems.json and docs/devlog/live/site.json for gameplay/umbra, docs/agents/feature-policy.json for API scope, docs/features/umbra.json and docs/agent-handoffs/umbra-initial.md for delivery.

Ran python3.12 -B tools/site/build.py feed (24 files), python3.12 -B tools/site/build.py check (320 entries, zero errors), python3.12 -B tests/site_web_demos.py (11 passed, 1 skipped) and python3.12 -B tools/agents/check_feature.py docs/features/umbra.json (partial, 0 errors). Only gameplay/umbra changed status. Runtime and merged-tree Mac quick NOT RUN. No public publication. Next implement the scalar policy and GPU parity fixtures.

## Stage 1 · Native policy · 2026-12-20

Implementation `cc4b5d8a18e1331a76eea0378fe96838bcdf0e1e` on `feature/aiv520_umbra`. [Delivery](umbra-initial.md), [manifest](../features/umbra.json), [composition](../ecs-mechanic-composition.md), [algorithm and usage](../gameplay/umbra.md). `engine/mechanics/Umbra.h` provides the CPU policy. `engine/mechanics/GpuUmbra.h` uses GpuReal with the common SPATIUM RHI kernel. One triangular primitive in a bounded local frame, one point light and a horizontal receiver (scalar query, SIMD exemption). No ECS registration or persistent IDs yet.

- [Recorded commands](../evidence/umbra-stage1.json) and [output](../evidence/umbra-stage1.log.txt). Apple Clang C++20 with warnings as errors, ASan and UBSan passed `tests/physics/umbra.cpp` for Fixed and FloatReal. `tests/render/umbra_gpu_fixture.h` runs through `tests/render/spatium_gpu_fixture.h` on each SPATIUM backend. Apple M3 Ultra Metal. Checked known coordinates, motion, raised receiver, invalid depth and scale, degeneracy and replay. 4099 triangles in each mode. Fixed matched bit for bit. Maximum absolute float error 0.00032918 m (limit 0.0015 m). Layer check zero inversions. Genre registry 49 areas.
- CMakeLists.txt registers the CPU test. Focused binaries built directly. CTest and live client/server sessions NOT RUN for this stage. Vulkan, GLES, full SPATIUM, Mac quick, Studio, performance, CI and non-Mac targets NOT RUN. No release claim.
- Next bind generation-safe scene selections and compare client/server contours with shadow quality off and high. Then resolve support contacts, intersections and rider motion through existing owners.
