# Agent Bridge Stage 13 / LivePatch Stage 12 — independent volumetric particles

Branch feature/aiverse-agent-bridge. Base d03042ba08369703bea58b2528cb27d3c199ce51. No main merge.

Added volume-particle-effect:PUBLICATION, exact per-entry identity, optical tint/opacity in SceneVolumetricParticleWorld with ComputeParticles and GraphRuntime draw-only paths. Size=1 to preserve culling and sorting. Both GLSL/MSL volume shaders consume 320-byte packet, neutral default. RGB post-decode tint and alpha density; no particle or emission mutation. Inline and depth-aware HDR paths gate failed edited screenshot refresh; removal/revision replacement invalidates identity. Coupled gas/particle effects excluded.

Changed: engine/fx/SpectraGpuParticles.h, engine/fx/SpectraGpuParticles.cpp, engine/fx/SpectraVolumetricParticleShaders.h, engine/fx/SpectraGraphRuntime.h, engine/fx/SpectraSceneVolumetricParticles.h, engine/livepatch/EffectPatch.h, apps/client/ClientFx.h, apps/client/GameClient.cpp, apps/client/MarkupDebugHost.h, tests/livepatch/effect_patch.cpp, docs/livepatch.md, docs/agent-bridge.md, skills/core/aiverse-hot-reload/SKILL.md, docs/features/aiverse-livepatch.json, docs/features/aiverse-agent-bridge.json.

Extended existing effect fixture for address and optical contract. Tests NOT RUN: no native compile, actual shader draw/readback, sorted HDR/depth preview, rollback screenshots, six platforms or catalog check.

Graph GpuPoolWorld still pending: uint64 source ownership exists in GPU slot buffers and CPU metadata but not render vertex records. Need source token transport through compact and expanded vertices, bounded per-source shader lookup, and draw-only paused replay without stepping. Then reversible emission graph migration and PRISMA. Keep genre-neutral ownership and debug-only authenticated transport.
