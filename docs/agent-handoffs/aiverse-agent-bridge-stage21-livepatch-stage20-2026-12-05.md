# Agent Bridge Stage 21 / LivePatch Stage 20 — multi-generation program migration

Branch feature/aiverse-agent-bridge. Base 87d31ff071c8f1426fa82aef58713c60bb68d2c9. No main merge.

Added bounded repeated compatible migrations on CPU-owned and GPU-owned graph pool allocation. Original shared group plus up to four retained private groups, immutable program JSON/VM, only newest receives births. Prior route restored by pre-normal-frame rollback, normal begin closes rollback. Host exact drain or GPU never-submitted/checked zero-alive full-free proof validated against birth epoch/capacity; throttled requests even without demand growth. Detached generations drain, explicit kill covers all groups, retirement uses existing ordered GPU fences. All previous group/memory budgets apply. Cross-generation optical edits, random stream, collision, new parameter lanes and arbitrary graph topology remain excluded.

Changed: engine/fx/SpectraGpuParticles.h, engine/fx/SpectraGpuParticles.cpp, engine/fx/SpectraGpuPoolWorld.h, engine/fx/SpectraGpuPoolWorld.cpp, apps/client/MarkupDebugHost.h, tests/livepatch/effect_patch.cpp, docs/livepatch.md, docs/agent-bridge.md, skills/core/aiverse-hot-reload/SKILL.md, docs/features/aiverse-livepatch.json, docs/features/aiverse-agent-bridge.json.

Extended existing effect fixture for generation bound and overflow rejection. Tests NOT RUN: no native compile, actual GPU readback/retirement, repeated migration or source kill/rollback integration, six-platform or catalog checks. Next: cross-generation appearance and compatible graph/schema migration, PRISMA. Keep genre-neutral ownership and debug-only authenticated transport.
