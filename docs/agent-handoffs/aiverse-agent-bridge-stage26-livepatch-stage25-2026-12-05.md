# Agent Bridge Stage 26 / LivePatch Stage 25 — PRISMA scalar/RGB tuning

Branch feature/aiverse-agent-bridge. Base a194561645f2465e901b1abd4c0ea41eb59197c9. No main merge.

Added view-local sparse PrismaLiveTuning overlay and authenticated PresentationSettings adapter. Resident encoded primary camera targets, strict partial catalog values, scalar/RGB whitelist including Bloom, ColorGrade exposure, vignette and fixed-topology AO/SSR. Apply after camera volumes; preserve base/other views and avoid setSettings/history reset. Same paused lease and exact version; restore prior sparse overlay; gate preview/rollback on same-view encoded nondegraded pass. Invalidate identity on owner/config/view retirement, observations on quality/enabled changes. No HDR mode/tonemapping policy or automatic exposure switch, post graph migration or resource IO.

Changed: engine/render/Prisma.h, engine/render/Prisma.cpp, apps/client/GameClient.h, apps/client/GameClient.cpp, apps/client/MarkupDebugHost.h, tests/render/prisma_volume.cpp, docs/livepatch.md, docs/agent-bridge.md, skills/core/aiverse-hot-reload/SKILL.md, docs/features/aiverse-livepatch.json, docs/features/aiverse-agent-bridge.json, engine/render/PrismaLiveTuning.h, engine/livepatch/PrismaPatch.h.

Added headless PRISMA volume fixture coverage for view isolation, failed/accepted pass verification, strict values, stale identity and rollback. Tests NOT RUN: no native compile, actual HDR/SDR GPU acceptance, paused screenshot, six-platform or catalog checks. Next: manual exposure/tone mapping policy, HDR mode transactional resource preparation and post graph migration.
