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

## Stage 2 · 2026-12-20

Implementation `b143a6dc85f5e1772d1d8e212be44a10ced3b119` on `feature/aiv520_polaris`. Merged the common gameplay roadmap from `dbbf6c8f6c` and kept its identical generated feed. [Delivery](polaris-initial.md), [implementation notes](../gameplay/polaris.md), [manifest](../features/polaris.json), API coverage in docs/agents/feature-policy.json. Changed engine/physics/PolarisBox3D.h, tests/physics/polaris_scene.cpp and CMakeLists.txt (optional polaris_scene).

The optional pre-step bridge applies one impulse per dynamic endpoint via Scene::overlapSphere and Scene::applyImpulse. The ordered native adapter is exempt from a separate GPU kernel and SIMD lane traversal. The first debug link of the probe against the release dependency lacked b3InternalAssert. Matching NDEBUG and the deployment target fixed it. ASan and UBSan covered C++ tests and Scene integration in both numeric modes with the pinned Release Box3D C library. Checked two free bodies, repulsion, a fixed magnet, sensors, duplicates, unordered bindings, wrong tick, recycled ECS generation, replaced body and retry. Apple M3 Ultra Metal reran the pair reference on 4099 pairs in each mode. Fixed matched bit for bit and float maximum normalized error was 2.75395e-7.

- [Recorded commands](../evidence/polaris-stage2.json) and [log](../evidence/polaris-stage2.log.txt). Apple Clang arm64. Layers and registry checked. Direct focused builds only. CTest, merged-tree Mac quick, Studio, network sessions, non-Mac targets, Vulkan, GLES, WebGPU demo and CI NOT RUN. No release or site publication.
- Requires explicit host opt-in and one authoritative Scene. No cross-device trajectory guarantee or disk schema. Next connect CIRCUIT, acceleration limits and grip release.

## Stage 3 · Confirmed host · 2026-12-20

Implementation `7beaad9fd473e43a94010136803286bf5e87f331` on `feature/aiv520_physics_host` from `5aa63c4ea151d1dcf14af63e6e1d81c7af050ac7`. Changed `engine/physics/Scene.h`, `engine/physics/PolarisBox3D.h`, `libraries/include/aiverselib/world/PolarisHost.h`, `tests/libraries/mechanics520_physics_host_tests.cpp`, [delivery](polaris-initial.md), [manifest](../features/polaris.json), [plan](../gameplay/mechanics-5.2.md) and [usage](../gameplay/polaris.md).

Confirmed an accelerated free part stayed within its magnetic impulse cap. Applied a transverse impulse under a native weld and verified the held position. Verified reversal, power loss, stale sample, owner recycling, native body deletion and replay rejection. One controlled pair consumes this Scene pass. Rebuild transient grip handles with the Scene. Next test multi-part sorting, deflection, a suspended platform and sparse/dense performance.

[Recorded commands](../evidence/mechanics520-physics-host.json) and [output](../evidence/mechanics520-physics-host.log.txt). Apple Clang C++20 with warnings as errors, ASan and UBSan on the C++ host passed Fixed and Float using the unchanged Release Box3D archive from POLARIS stage 2. ECS and layer audits passed. Genre registry checked. Feature checks remain partial. The standalone compute catalog check flagged the two new host exemption records. The integrator owns these entries, feature policy and CMake test registration. No new compute kernel. CTest, full Mac quick, Studio, network, non-Mac targets, device backends, CI and AIVERSE demos NOT RUN for stage 3. No release claim.
