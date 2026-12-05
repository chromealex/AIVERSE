# Agent Bridge Stage 22 / LivePatch Stage 21 — cross-generation source appearance

Branch feature/aiverse-agent-bridge. Base 033c793982efef58deb3d21b46ac59fa29803bfd. No main merge.

One source RGBA revision spans original and retained private current/prior groups. Membership bounded to five unique slots; group readiness and tint table capacity checked atomically before publication. Every required draw or explicitly published empty stream must be acknowledged within one draw invocation; neutral rollback uses identical gate. Accepted tint propagates to future program successors; pre-first-normal-frame successor is not exposed for optical edits. No change to particles, VM programs, material inputs, simulation or draw grouping. Size remains 1. Existing retirement prunes old verified-drained generations.

Changed: engine/fx/SpectraGpuParticles.h, engine/fx/SpectraGpuPoolWorld.h, engine/fx/SpectraGpuPoolWorld.cpp, apps/client/MarkupDebugHost.h, tests/livepatch/effect_patch.cpp, docs/livepatch.md, docs/agent-bridge.md, skills/core/aiverse-hot-reload/SKILL.md, docs/features/aiverse-livepatch.json, docs/features/aiverse-agent-bridge.json.

Added headless membership/all-groups/same-frame gate checks. Tests NOT RUN: no native compile, actual multi-generation Metal/Vulkan preview/rollback, GPU isolation, six-platform or catalog checks. Next: compatible full graph/schema migration and PRISMA. Keep genre-neutral ownership and debug-only authenticated transport.
