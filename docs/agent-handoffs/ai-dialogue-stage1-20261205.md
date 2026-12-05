# Universal AI — Dialogue, Stage 1

Branch: feature/universal-ai-living-world-20261205
Parent: a5b64ba479265c4225dc20c42187a09ad85f0e4f
Planning: 836c699625d321d4bca49f532ccf84ad080cd98e
Core, ECS and narrative adapter: 37e66361f83c6740598823ad6620dd40c6908986
Budget and authoring: c0a11ace08513a7f8c14cffbba29658c65898e10
Studio and skill/catalog: a56d8b9f5bd11c579d84087a6422156d9f368cf0

## Delivered
- BehaviorDialogue.h: deterministic ranking of up to 128 owner-admitted authored choices, using trust/affinity/fear observations, character traits, affect and confidence-decayed memory matching listener identity. Reported memory excluded by default. SOCIETY knowledge and owner disclosure permission checked separately. No independent relationship or scene state.
- BehaviorDialogueEcs.h: persistent opt-in ai.dialogue.proposal v1, current speaker and listener, conversation/turn and observation revision fencing. Existing shared budget provides one Dialogue grant; existing dispatch stamp gates the owner callback. Knowledge is rechecked at dispatch; the owner must verify live disclosure, relationship, turn and choice.
- BehaviorNarrativeDialogue.h: optional adapter validates current narrative node, choice conditions and owner sequence, creates canonical NarrativeCommand::Choose. The existing narrative owner remains responsible for one stepNarrative per tick, report, side effects, localization and presentation. No direct narrative state mutation or synthetic spoken-line receipt.
- Shared budget resource v4 appends optional Dialogue cap (default 0); v1–v3 migration decoders retain earlier layouts. Existing native graph validation and Studio Runtime Settings accept this cap. Native and Studio runtime projection shows stored choice ID, score, listener and turn, not new dialogue text or disclosure mask.
- Roadmap, feature manifest and existing behavior skill/catalog updated.

## Changed paths
- libraries/include/aiverselib/BehaviorDialogue.h
- libraries/include/aiverselib/BehaviorDialogueEcs.h
- libraries/include/aiverselib/BehaviorNarrativeDialogue.h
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
- docs/features/ai-dialogue.json
- docs/agent-handoffs/ai-dialogue-stage1-20261205.md

## Evidence and limits
User requested feature-first, tests later. Committed source blobs inspected via GitHub. No native compile, CTest, new tests, schema/TS build, catalog generation, migration/replay verification, actual dialogue gameplay run, Mac gate or visual capture. No PASS or release readiness claim. This is authored-choice contextual AI, not free-text generation, LLM, voice synthesis or automatic translation. Actual project narrative host, scenario-specific option mappings, disclosure policy, confirmed spoken-line events and structured dialogue authoring UI are not yet wired. The owner must use its current narrative turn and authorization; no default permission to disclose. Budget covers bounded policy work, not provider sampling or narrative owner step. No main merge.

## Next
Next independent mechanism from original roadmap: AI Emergent Story, reusing Narrative Graphs, confirmed gameplay events, memory and existing quest/condition owners. Continue feature implementation before full QA; reconcile stacked parent dependency before main integration.
