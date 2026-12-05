# Agent Bridge Stage 16 / LivePatch Stage 15 — expanded/custom graph materials

Branch feature/aiverse-agent-bridge. Base 91f19385f6f065206321191e05cd067267783abc. No main merge.

Added pool-only expanded source record (56 bytes, unchanged 40-byte base plus four exact 16-bit numeric owner lanes) for plain and compatible generated material graphs. CPU/GPU allocation token transport, GLSL/MSL optional shader variants, final material tint, preserved graphData, same draw-only lookup and paused transaction. Charge 64 bytes per expanded physical slot in initial and growth allocation; compact/volume/ordinary records remain 40 bytes. Explicit sceneGpuMaterial opt-in retains existing eligibility/CPU fallback. Size fixed at 1.

Changed: engine/fx/SpectraGpuParticles.h, engine/fx/SpectraGpuParticles.cpp, engine/fx/SpectraGpuShaders.h, engine/fx/SpectraGpuMaterial.h, engine/fx/ParticleShaders.h, engine/fx/SpectraGpuPoolWorld.cpp, apps/client/ClientFx.cpp, apps/client/MarkupDebugHost.h, tests/livepatch/effect_patch.cpp, docs/livepatch.md, docs/agent-bridge.md, skills/core/aiverse-hot-reload/SKILL.md, docs/features/aiverse-livepatch.json, docs/features/aiverse-agent-bridge.json.

Extended existing effect fixture for stride and allocation accounting. Tests NOT RUN: no native compile, actual shader draw, material-output/source isolation, growth/shrink or paused screenshot acceptance, all six platforms or catalog check. Next: coupled gas/particles, reversible emission graph migration, PRISMA. Keep genre-neutral ownership and debug-only authenticated transport.
