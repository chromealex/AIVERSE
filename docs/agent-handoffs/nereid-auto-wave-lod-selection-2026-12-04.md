# NEREID automatic wave LOD selection — 2026-12-04

Continued from 7b1903567dd10d6fd618d42a8fa592e2b38d39a8 on codex/nereid-fragment-profile-dec04. Roadmap/manifest plan ee8b2b387a259c85c87e705a912fc08be73af509; implementation b6126187309f7915615f0f2a3d0762621e27d27f.

## Architecture / API

NereidWaveLodPolicy.h is presentation-only and reuses gfx::isWeakMobileGpu from GpuTier.h. Startup modes: unset or auto = automatic; 1/on = diagnostic ForceOn; 0/off = diagnostic ForceOff; invalid strings fail closed. Only GLES with no water inspection shader can request the experimental program. Auto additionally requires a weak GPU and an exact RHI device identity with a native acceptance evidence entry. The approval table is intentionally empty: previous Adreno 610 FPS evidence predates this shader. No physical device is promoted by this commit. Strong/unknown GPUs, Metal and other backends stay on the ordinary path. No new platform classifier, per-game flags, serialized settings or ECS changes.

Renderer3D evaluates the policy at initialization, attempts the existing optional mobile program only when requested, keeps the full-detail fallback if creation fails, and clears the decision on shutdown. Existing per-view mobileSingleCompare conditions still govern actual use (GLES Low, mobile shadow filter, no tap override or static light grid). ForceOn does not bypass those conditions. No additional permanent pipeline or shader source change. Public nereidWaveLodDecision(), nereidWaveLodActive(), and nereidWaveLodStatusName() separate policy request, startup result, and current view eligibility. Renderbench reports mode, requested, reason, status and active eligibility. Status is not proof of filtered fragments.

Canonical NEREID skill updated to distinguish implemented policy from pending automatic promotion; roadmap and manifest include the existing registered skill ID. Approval entries must be based on a recorded native full-image and performance run of this shader revision, not merely a renderer name or the historical result. No driver-specific claim is made by the current empty table.

## Actual verification

- Read back the committed header and runtime wiring.
- Copied the policy header and exact isWeakMobileGpu function into a temporary standalone C++20 harness, compiled with c++ -std=c++20 -Wall -Wextra -Werror -O1 -fsanitize=undefined, and ran it successfully. Output: PASS 64 decision rows, 256 status rows, 5 request rows, 9 parser and 5 device/approval checks. All boolean combinations of GLES, diagnostic, weak tier, accepted evidence and four modes were checked; all readiness/eligibility combinations were checked. This is a copied-header harness, not a clean repository build or live graphics failure injection.
- Added CPU regression cases to the repository renderer contract. Full repository compile, CTest, catalog check, native pipeline activation/fallback, physical Adreno visual/performance tests, feature compliance and exact merged-tree Mac quick gate NOT RUN. No new FPS result. Previous historical 14.9–15.3 FPS is not evidence for automatic promotion.

## Next

Build and run actual repository renderer contract and GLES full-lit --wave-lod / --wave-lod-profile tests. Run fixed-time native dry/wet and wave LOD force-off/on comparisons, inspect actual program status and near/shore/underwater/wake/flow/zoom/secondary-camera/dynamic-resolution quality; measure repeated production frame timing on the same physical GPU. Only after acceptable quality and measured benefit add exact RHI identity + evidence to the approval table, then confirm unset/auto selects the program and failed creation falls back. Full integrated Mac gate and compliance before squash to main.

Changed paths: engine/render/{NereidWaveLodPolicy.h,Renderer3D.h,Renderer3D.cpp}, apps/renderbench/Bench.h, tests/ecs_nereid_renderer_contract_test.cpp, skills/gameplay/aiverse-nereid-water/SKILL.md, docs/nereid/{ocean-lod,HANDOFF}.md, docs/devlog/systems.json, docs/features/nereid-ocean-acceptance.json and this handoff. No main merge.
