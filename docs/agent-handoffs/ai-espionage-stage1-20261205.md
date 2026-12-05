# Universal AI — Espionage, Stage 1

Branch: feature/universal-ai-living-world-20261205
Parent: 849fe95957e60e2aa2a6856b5dcba971373fc845
Planning: f4a1d3f797d98f9af5a3bae3636f6aef6092889e
Evidence core and ECS: 344266876a33e9580e72bd82ef9801d5384cdb2e
Budget and SOCIETY scope: 6d343b16a4e1b94f0c77ace2ee23daf87b1ae227
Diagnostics, skills and catalog: 68be306bb9088b142a561b5bc496df133f61cca8

## Delivered
- BehaviorIntelligence.h: bounded fictional claim evidence, provenance-root deduplication within retained history, confidence decay from observation tick, credibility-weighted support/contradiction/unknown estimates and verification advice. No objective truth claims, world scanning or automated information gathering.
- BehaviorIntelligenceEcs.h: opt-in persistent ai.intelligence.evidence v1, trusted report intake and receipt/revision fencing. Assessment uses current authorized SOCIETY topic knowledge and owner permission, existing non-executable Intelligence grant, and observation/evidence revision checks.
- SOCIETY opt-in DisclosureScope filters future contact propagation via source shareTopics and target receiveTopics. Setup explicitly calls registerDisclosurePersistence. Unscoped legacy behavior unchanged; does not revoke previous knowledge or restrict canonical direct Message intake.
- Shared budget v6 appends optional Intelligence cap default zero, v1–v5 migration readers. Existing graph settings and Studio runtime diagnostics display aggregate belief estimates, not claim/source contents.
- Existing behavior and SOCIETY skill documentation extended. Added search vocabulary for all new AI capabilities in tools/skills/policy_aliases.json and mirrored corresponding tracked skills/catalog.json entry; library summary and header dependency list updated. Full generator/check not executed.

## Changed paths
- libraries/include/aiverselib/BehaviorIntelligence.h
- libraries/include/aiverselib/BehaviorIntelligenceEcs.h
- libraries/include/aiverselib/BehaviorAdmission.h
- libraries/include/aiverselib/BehaviorBudgetEcs.h
- libraries/include/aiverselib/BehaviorData.h
- libraries/include/aiverselib/BehaviorDiagnostics.h
- docs/schemas/ai-authoring.schema.json
- apps/studio-web/src/graphs/aiRuntimeSettings.ts
- apps/studio-web/src/panels/AiLivingDiagnostics.tsx
- libraries/catalog.json
- skills/ai/aiverse-behavior/SKILL.md
- docs/genre-mechanics-roadmap.md
- skills/world/aiverse-society/SKILL.md
- tools/skills/policy_aliases.json
- skills/catalog.json
- docs/features/ai-espionage.json
- libraries/include/aiverselib/world/SocietyEcs.h
- docs/features/ai-espionage.json
- docs/agent-handoffs/ai-espionage-stage1-20261205.md

## Evidence and limits
User requested features before tests. Source commits uploaded and header/skill/catalog content read back. No compile, CTest, catalog generation/check, TypeScript build, runtime, migration, Mac acceptance or performance benchmark. No PASS or main merge. Fictional game only: owner must supply real in-game observation/report receipts, original evidence roots and scoped knowledge permissions. Deduplication is bounded by retained roots; authoritative owner must prevent replay of evicted roots. No automatic rumor generation, hidden-world access, live verification command provider, gameplay scenario or authoring UI. Existing topic bitmask represents known topics, not validated factual truth. Disclosure filtering is not retroactive and depends on explicit setup. Dedicated gameplay bindings and QA pending.

## Next
AI Organization, using existing group plans, ECS hierarchy where appropriate and authoritative task/social owners. Continue feature-first workflow; regenerate/check skills catalog and acceptance before main after reconciliation with parent PR.
