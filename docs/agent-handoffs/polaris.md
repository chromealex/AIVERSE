# POLARIS · 5.2.0

## Delivery · 2026-12-20

`feature/aiv520_polaris` at `403aea366e5a73828df70d158dde8a7f3f4e007a` from `origin/5.2.0` (`eef0da6d26a079655aa55a40acb3ca79723c0ee7`). Changed docs/devlog/systems.json and docs/devlog/live/site.json for gameplay/polaris, docs/agents/feature-policy.json for API scope, docs/features/polaris.json and docs/agent-handoffs/polaris-initial.md for delivery.

Ran `python3.12 -B tools/site/build.py feed` (24 files), `python3.12 -B tools/site/build.py check` (320 entries, zero errors), `python3.12 -B tests/site_web_demos.py` (11 passed, 1 skipped) and `python3.12 -B tools/agents/check_feature.py docs/features/polaris.json` (partial, 0 errors). Only gameplay/polaris changed status. Runtime and merged-tree Mac quick NOT RUN. No public publication. Next implement bounded pair policy and GPU parity fixtures before host wiring.

## Stage 1 · Pair force · 2026-12-20

Implementation `0894fd6b7cbeb3053625a0698dd3ff813e59352a` on `feature/aiv520_polaris`. [Delivery](polaris-initial.md), [manifest](../features/polaris.json), [composition](../ecs-mechanic-composition.md), [algorithm and usage](../gameplay/polaris.md). `engine/mechanics/Polaris.h` adds data-only Magnet and a stateless response. `engine/mechanics/GpuPolaris.h` shares admission and uses GpuReal with the common SPATIUM RHI kernel. SIMD exemption applies to one scalar pair without a CPU traversal. No ECS registrations, simulation writes or persistent IDs yet.

- [Recorded commands](../evidence/polaris-stage1.json) and [output](../evidence/polaris-stage1.log.txt). Apple Clang C++20 with warnings as errors, ASan and UBSan passed `tests/physics/polaris.cpp` for Fixed and FloatReal. Covered known forces, directional symmetry, neutral and susceptible materials, invalid parameters, coincidence, extreme values and radius boundaries. An early normalized calculation left two raw steps at a diagonal 3/4/5 boundary. The squared reach inset fixes that regression in both implementations.
- `tests/render/polaris_gpu_fixture.h` runs through `tests/render/spatium_gpu_fixture.h` on each SPATIUM backend. Apple M3 Ultra Metal, 4099 pairs in each mode. Fixed matched bit for bit. Maximum float component error normalized by the pair cap was 2.75395e-7 (limit 2e-6). Layer check zero inversions. Genre registry 49 areas.
- CMakeLists.txt registers the CPU test. Mac arm64 Release with tests, SPATIUM Metal and optional physics enabled. `cmake --build "$BUILD_ROOT/rel" --target aiverse_polaris_test aiverse_spatium_gpu_metal --parallel 4`, `AIVERSE_SPATIUM_GPU_ONLY=polaris ctest --test-dir "$BUILD_ROOT/rel" -R '^(polaris_pairs|spatium_gpu_metal)$' --output-on-failure` passed 2/2. Vulkan, GLES, full SPATIUM, Mac quick, Studio, physics integration, performance, CI and non-Mac targets NOT RUN. No release claim.
- Next implement an opt-in physics bridge before Scene step. Bind ECS generations to live body handles, use existing Scene::overlapSphere and applyImpulse, deduplicate unordered pairs and reject repeated ticks. Test two free bodies and a fixed magnet. Handed back after stage 1 for the remaining 5.2.0 queue.
