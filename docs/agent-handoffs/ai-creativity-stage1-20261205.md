# Universal AI — Creativity, Stage 1

Branch: feature/universal-ai-living-world-20261205
Parent: df6ecf1bb5282d3f72c56b6f81df06c73db2ac34
Planning: a84f7cce1a2ed8c765fe33846e06bd2667acbaa3
Core and ECS: 2666bcb812c470d365bfddf23db6691b4e37fb4b
Shared budget and graph settings: 11b0781107a136dfb9a48c4ca4e8b14789282feb
Diagnostics and skills: e129c5370ac2bf1ca13a267ebbc793e76e67d131

## Delivered
- BehaviorCreativity.h: reuse existing GOAP search to produce baseline and action-exclusion variants, bounded up to eight search attempts, 64 sorted admitted actions, 16 steps per retained sequence. Failed feedback excludes actions, active feedback blocks exploration. Full sequence fact/cost validation, deduplication, deterministic ranking by cost, novelty and optional Prediction first-action risk score. Explicit limited-search flag; no exhaustive alternative claim.
- Bounded completed-sequence history (16 exact context/model/action sequences) with monotonic verified receipt/revision, visit counts and oldest-receipt eviction. Proposals and accepted first steps are not completed experiences.
- BehaviorCreativityEcs.h: opt-in persistent ai.creativity v1, current GOAP input and owner-approved definition, shared advisory credits, context/model/observation/history fencing. First-action advice only; existing planner and action owners remain authoritative.
- Shared budget v10 appends optional Creativity cap default zero, retaining v1–v9 migration readers. Existing native graph validation, JSON schema and Studio AI settings expose the cap.
- Runtime inspector exposes alternative sequences, cost, visits, score, search limitation and reserved credits. Existing behavior skill, aliases and tracked skill catalog, library dependencies and roadmap updated.

## Changed paths
- libraries/include/aiverselib/BehaviorCreativity.h
- libraries/include/aiverselib/BehaviorCreativityEcs.h
- libraries/include/aiverselib/BehaviorDiagnostics.h
- libraries/include/aiverselib/BehaviorAdmission.h
- libraries/include/aiverselib/BehaviorBudgetEcs.h
- libraries/include/aiverselib/BehaviorData.h
- docs/schemas/ai-authoring.schema.json
- apps/studio-web/src/graphs/aiRuntimeSettings.ts
- apps/studio-web/src/panels/AiLivingDiagnostics.tsx
- libraries/catalog.json
- skills/ai/aiverse-behavior/SKILL.md
- tools/skills/policy_aliases.json
- skills/catalog.json
- docs/genre-mechanics-roadmap.md
- docs/features/ai-creativity.json
- docs/agent-handoffs/ai-creativity-stage1-20261205.md

## Evidence and limits
Source uploaded through GitHub; committed headers and skill/catalog metadata read back. User requested features first and tests later; no compile, CTest, new tests, catalog generation/check, TypeScript build, save/rollback, migration verification, native or Studio gameplay, Mac gate or performance benchmark. No PASS or main merge. A project must register/attach the component, supply an authorized pinned GOAP definition, current facts, goal and feedback, meaningful context identity and actual completed-sequence receipts. Optional Prediction bias scores only the first action, not whole-plan future outcomes. Single exclusions do not enumerate all alternatives, and long plans or exhausted variant searches can be omitted. No automatic planner override, graph mutation, action synthesis, live world simulation, automatic rewards, new ability generation or dedicated authoring UI/MCP. Owner must explicitly consume advice through canonical Planning admission, revalidate and replan after actual feedback. No claim of measured novelty, quality or performance.

## Next
AI LLM Bridge: optional external model adapter with bounded structured proposals, explicit owner validation, deterministic replay and no direct state authority. Continue feature-first workflow; regenerate/check skills catalog and perform full runtime acceptance before integration after stacked parent reconciliation.
