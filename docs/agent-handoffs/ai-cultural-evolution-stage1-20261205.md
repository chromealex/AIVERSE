# Universal AI — Cultural Evolution, Stage 1

Branch: feature/universal-ai-living-world-20261205
Parent: 9ed1353d708ad1b132e21c2b9c37f0a982378d50
Planning: 1fd8175d92cab4890c12062fd26cfb18fe1a6366
Culture core and ECS: 6848350c012eefb6726f4bbded7ae5c9a0558b67
Shared budget and graph settings: ad8a8edda7b5f281647f948cf3d850a5fa549d01
Diagnostics and skills: 5d8a28ba6ba2cee64d6170e9412d99c5ca309492

## Delivered
- BehaviorCulture.h: up to 64 authored fictional norms with bounded integer strengths, adoption/retirement hysteresis, configurable outcome learning, social exchange and teaching rates; ordered verified receipt and revision fences. Group norm profile and individual learned preferences are separate from personality and permissions.
- BehaviorCultureEcs.h: persistent opt-in ai.culture.group and ai.culture.learner v1, existing blackboard membership and directed SOCIETY contact trust/credibility checks, owner-authorized subset exchange and generational teaching. Explicit generation advancement does not create population or advance the world clock. Cultural preferences can bias existing motivation utility via a bounded shared Culture grant; goal eligibility and command authorization unchanged.
- Shared budget v8 appends optional Culture cap, default zero, retaining v1–v7 migration readers. Existing graph validation, JSON schema and Studio AI settings expose the cap.
- Runtime inspector exposes group generation, norm strengths, adoption, rates and personal preferences. Existing behavior skill, aliases and tracked skill catalog, library dependencies and roadmap updated.

## Changed paths
- libraries/include/aiverselib/BehaviorCulture.h
- libraries/include/aiverselib/BehaviorCultureEcs.h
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
- docs/features/ai-cultural-evolution.json
- docs/agent-handoffs/ai-cultural-evolution-stage1-20261205.md

## Evidence and limits
Source uploaded through GitHub; committed headers and skill/catalog metadata read back. User requested features first and tests later; no compile, CTest, new tests, catalog generation/check, TypeScript build, save/rollback, migration verification, native or Studio gameplay, Mac gate or performance benchmark. No PASS or main merge. A project must author practice IDs, register components, map actual gameplay outcomes to norm feedback, map practice IDs to authorized SOCIETY knowledge/disclosure rules, supply population milestones and teaching receipts and consume the adjusted goals in existing motivation. Culture does not invent new practices, simulate reproduction or automatically transfer traits. No automatic culture scheduling or generic norm editing UI/MCP. Single-pair ECS contact exchange is sequential; deterministic multi-contact simultaneous exchange requires owner-provided frozen snapshots and ordered commit using pure policy. Outcome intake and teaching are lifecycle work outside shared decision credits. Integer rates can round small changes to zero; no claim of convergence. Norms are fictional gameplay choices, not real-world demographic attributes.

## Next
AI Counterfactual: bounded alternative-history and decision analysis over authorized observations and existing prediction policies. Continue feature-first workflow; regenerate/check skills catalog and perform full runtime acceptance before integration after stacked parent reconciliation.
