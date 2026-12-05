# Agent Bridge Stage 27 / LivePatch Stage 26 — HDR output policy

Branch feature/aiverse-agent-bridge. Base 315ffca1c25342b04bbe00d3f77d4b3669b2ffd1. No main merge.

Added prisma-output target with view-local sparse manual exposure/mode and existing tone mapper on/off. Shared exact publication/revision, strict values, no authored/native settings mutation. Preserve auto history during live manual override, reuse valid history on pending auto return; normal cuts/failures still apply. Require actual HDR composite and encoded exposure when edited. Rollback restores sparse prior override. HDR format switching, additional tone mapping operators and graph migration not implemented.

Changed: engine/render/PrismaLiveTuning.h, engine/render/Prisma.h, engine/render/Prisma.cpp, engine/livepatch/PrismaPatch.h, apps/client/GameClient.h, apps/client/GameClient.cpp, apps/client/MarkupDebugHost.h, tests/render/prisma_volume.cpp, docs/livepatch.md, docs/agent-bridge.md, skills/core/aiverse-hot-reload/SKILL.md, docs/features/aiverse-livepatch.json, docs/features/aiverse-agent-bridge.json.

Extended PRISMA volume headless fixture with view isolation, output receipt/rollback, SDR refusal, bounds. Tests NOT RUN: no native compile, actual HDR/EV shader result, history parity, paused screenshots, six platforms or catalog check. Next: transactional HDR resource switching and post graph migration.
