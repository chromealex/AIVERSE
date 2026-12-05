# Agent Bridge Stage 14 / LivePatch Stage 13 — GPU-owned procedural graph pools

Branch feature/aiverse-agent-bridge. Base ca9edfbcc1bf6a3e49b221dddb471b1088db8d96. No main merge.

Implemented individual logical source appearance for GPU-owned allocation compact procedural billboard groups. Exact monotonic publication, full uint64 owner token passed as four numeric 16-bit float lanes in unchanged 40-byte record; GLSL/MSL bounded 16-entry tint lookup, no per-source draw or extra simulation dispatch. Size fixed at 1 for culling/LOD. Existing gpu-effect route reports source count unknown, prepared replay uses last accepted record stream/view without simulation. Retired/replaced owners invalidated. Pending edited draws gate screenshot verification. Expanded/custom-material, CPU-owned allocation and coupled graph paths excluded.

Changed: engine/fx/FxLiveAppearance.h, engine/fx/SpectraGpuShaders.h, engine/fx/SpectraGpuParticles.h, engine/fx/SpectraGpuParticles.cpp, engine/fx/SpectraGpuPoolWorld.h, engine/fx/SpectraGpuPoolWorld.cpp, apps/client/ClientFx.h, apps/client/GameClient.cpp, apps/client/MarkupDebugHost.h, tests/livepatch/effect_patch.cpp, docs/livepatch.md, docs/agent-bridge.md, skills/core/aiverse-hot-reload/SKILL.md, docs/features/aiverse-livepatch.json, docs/features/aiverse-agent-bridge.json.

Extended effect fixture for exact token lane encoding, collision avoidance, table bounds and fixed size. Tests NOT RUN: no native compile, actual GPU record/draw/allocator acceptance, paused screenshots, six platforms or catalog check. Next: CPU-owned and expanded/custom material graph pools, coupled gas/particles, reversible emission graph migration, PRISMA. Maintain genre-neutral ownership and debug-only authenticated transport.
