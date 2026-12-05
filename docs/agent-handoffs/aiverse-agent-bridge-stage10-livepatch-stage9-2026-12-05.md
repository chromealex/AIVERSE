# Agent Bridge Stage 10 / LivePatch Stage 9 — dedicated GPU billboard appearance

Branch feature/aiverse-agent-bridge. Base 1d65758c8957041308304cbdc867800aa1644105. No main merge.

Implemented dedicated SpectraFxHybridEmitter render-only RGB/opacity/radius overrides for actual GPU slot and packed CPU twin paths. Process-monotonic publication; stop/authored CPU fallback invalidates. Playback resolves active attachments and one-shots by exact publication. Effect adapter accepts gpu-effect:PUBLICATION with exact matching payload identity. GameClient uses existing authenticated paused preview/rollback owner lease; MARKUP emits bounded list. Renderer uses existing 128-byte uniform metadata.z for opacity in GLSL/MSL; default 1; crystals unchanged. No particle, scheduler, resource or authored config changes. Invalid composed radius rejected.

Changed: engine/fx/FxLiveAppearance.h, engine/fx/SpectraFxGpuBillboardRenderer.h, engine/fx/SpectraFxHybridEmitter.h, engine/fx/SpectraFxHybridPlayback.h, engine/livepatch/EffectPatch.h, apps/client/ClientFx.h, apps/client/GameClient.h, apps/client/GameClient.cpp, apps/client/MarkupDebugHost.h, tests/livepatch/effect_patch.cpp, docs/livepatch.md, docs/agent-bridge.md, skills/core/aiverse-hot-reload/SKILL.md, docs/features/aiverse-livepatch.json, docs/features/aiverse-agent-bridge.json.

Extended headless effect fixture with publication isolation, stale revisions, reset/rollback, strict address parsing and render composition. Tests NOT RUN: no native build or actual GPU shader, paused screenshot, six-platform, catalog or deployment verification. No main merge.

Next: validate actual GPU/twin owner and shader acceptance; implement per-source shared arena/graph pool and volume appearance with real owner identities; reversible emission graph migration, then PRISMA. Keep genre-neutral ownership and debug-only authenticated transport.
