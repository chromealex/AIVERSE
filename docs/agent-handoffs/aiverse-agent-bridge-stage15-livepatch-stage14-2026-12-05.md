# Agent Bridge Stage 15 / LivePatch Stage 14 — CPU-owned procedural graph pool sources

Branch feature/aiverse-agent-bridge. Base d7987e36c6d57e36158edc050cd8f91bee84a754. No main merge.

Added pool opt-in for CPU-owned compact procedural GPU graph source ownership. Existing spawn-index buffer gains disjoint uint64-per-slot tail; checked offset upload, dirty/retry lifecycle, budget charge, no added compute binding or vertex ABI change. GLSL/MSL record publication copies full numeric token lanes for both CPU gather and GPU indirect compaction. Existing draw-only tint table and authenticated paused transaction reused. Dedicated/volume/custom paths unaffected by tail allocation. Size fixed at 1. Expanded/custom materials still pending.

Changed: engine/fx/SpectraGpuParticles.h, engine/fx/SpectraGpuParticles.cpp, engine/fx/SpectraGpuShaders.h, engine/fx/SpectraGpuPoolWorld.cpp, apps/client/MarkupDebugHost.h, tests/livepatch/effect_patch.cpp, docs/livepatch.md, docs/agent-bridge.md, skills/core/aiverse-hot-reload/SKILL.md, docs/features/aiverse-livepatch.json, docs/features/aiverse-agent-bridge.json.

Extended existing effect fixture for exact packed token words, zero/reused token values and disjoint layout. Tests NOT RUN: native compile, actual GPU buffer-offset behavior, compact/indirect source isolation, paused screenshot, six platforms and catalog checks remain pending. Next: separate owner metadata for expanded/generated material paths without overwriting graph lanes; coupled gas/particles, reversible emission graph migration, PRISMA. Keep genre-neutral ownership and debug-only authenticated transport.
