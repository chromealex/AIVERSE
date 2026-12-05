# Agent Bridge Stage 28 / LivePatch Stage 27 — bounded HDR format switching

Branch feature/aiverse-agent-bridge. Base 0057d0e75529ecc5b64fa8ed141766417429b503. No main merge.

Added prisma-hdr authenticated PresentationSettings target, shared source revision, sparse on/off/auto override. Fixed-resolution compatible profile only, 64 MiB extra color bound. Preflight opposite scene color, current depth and base composite. Retain original/alternate in size cache and swap by format; lazy post targets use existing allocation/retirement. Strict actual format/dimensions/tier/compatible pass receipt; rollback restores inheritance, unused reserve fence-retired after resolution. Preserve valid exposure history during live SDR override, normal cuts/failures apply. No temporal/upscale/compositor/sky/fog/underwater or arbitrary profile migration. Native acceptance pending.

Changed: engine/render/PrismaLiveTuning.h, engine/render/Prisma.h, engine/render/Prisma.cpp, engine/livepatch/PrismaPatch.h, apps/client/GameClient.h, apps/client/GameClient.cpp, apps/client/MarkupDebugHost.h, tests/render/prisma_volume.cpp, docs/livepatch.md, docs/agent-bridge.md, skills/core/aiverse-hot-reload/SKILL.md, docs/features/aiverse-livepatch.json, docs/features/aiverse-agent-bridge.json.

Extended PRISMA volume fixture for eligibility, memory bound, exact receipt, rollback, view isolation and address. Tests NOT RUN: no native compile, actual HDR allocation/refusal and fence/GPU capture, six-platform or catalog checks. Next: postFX shader graph and compositor migration, then complex HDR profiles.
