# Agent Bridge Stage 12 / LivePatch Stage 11 — per-source shared GPU billboard appearance

Branch feature/aiverse-agent-bridge. Base e0db3a9fa15f9f52f2d8d4767c7c66e872cdad3d. No main merge.

Implemented source-owned monotonic identity and independent tint/opacity/size for plain billboards in SpectraFxGpuSharedArena. Existing gpu-effect address routes via HybridPlayback. One optional two-texel-per-slot RGBA32F texture, generation-safe handles, neutral fallback for unowned slots, checked ordered uploads outside encoders, allocation ledger/fence retirement. GLSL/MSL use physical slot after compaction; one simulation dispatch and one draw retained. Paused refresh publishes appearance only; failed appearance draw/upload suppresses arena rendering and refuses verified screenshot without triggering destructive source recovery. Detached particles revert to authored appearance. No position readback or simulation mutation.

Changed: engine/fx/SpectraFxGpuBillboardRenderer.h, engine/fx/SpectraFxGpuSharedArena.h, engine/fx/SpectraFxHybridPlayback.h, apps/client/ClientFx.h, apps/client/GameClient.cpp, apps/client/MarkupDebugHost.h, tests/livepatch/effect_patch.cpp, docs/livepatch.md, docs/agent-bridge.md, skills/core/aiverse-hot-reload/SKILL.md, docs/features/aiverse-livepatch.json, docs/features/aiverse-agent-bridge.json.

Extended existing effect fixture for source isolation and recycled slot handling. Tests NOT RUN; native compile/shader validation, real GPU source isolation/compaction, screenshot rollback, allocation failure, all six platforms and catalog checks remain pending. Neutral path now binds third texture but does not sample it. No main merge.

Next: graph GpuPoolWorld and volumetric particle owners, reversible emission graph migration, then PRISMA. Validate accumulated features in working checkout. Keep debug-only authenticated transport and genre-neutral ownership.
