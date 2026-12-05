# Agent Bridge Stage 25 / LivePatch Stage 24 — deterministic legacy curves

Branch feature/aiverse-agent-bridge. Base fd892c2a46eae94801851ba0c946f7a290ad0bc7. No main merge.

Added deterministic legacy sizeOverLife/color LUT and FxRange drag curves to GPU graph eligibility and Metal/Vulkan compute publication. CPU nearest 32-sample size/color semantics; drag new-age piecewise and reciprocal damping. Existing default fade/constant drag unchanged. Immutable buffer-13 tail, no new binding or particle ABI; size before culling, color before packing. CPU fallback reconstructs keys; budget includes payload at growth. Reject random/emitter-time birth ranges and collision/depth/volume combinations. Compatible full graph migration preserves each generation's keys.

Changed: engine/fx/SpectraGpuParticles.h, engine/fx/SpectraGpuParticles.cpp, engine/fx/SpectraGpuShaders.h, engine/fx/SpectraGraphRuntime.cpp, tests/vfx_graph_runtime_test.cpp, tests/livepatch/effect_patch.cpp, docs/livepatch.md, docs/agent-bridge.md, skills/core/aiverse-hot-reload/SKILL.md, docs/features/aiverse-livepatch.json, docs/features/aiverse-agent-bridge.json, apps/client/MarkupDebugHost.h, engine/fx/SpectraLegacyCurves.h.

Updated eligibility fixture and payload tests. Tests NOT RUN: no native compile, actual shader dispatch, CPU/GPU parity, migration visuals, six-platform or catalog checks. Next: PRISMA LivePatch; remaining random/emitter-time range support is separate. Keep genre-neutral ownership and debug-only authenticated transport.
