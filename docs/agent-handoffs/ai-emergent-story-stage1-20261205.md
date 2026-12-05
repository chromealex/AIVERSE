# Universal AI — Emergent Story, Stage 1

Branch: feature/universal-ai-living-world-20261205
Parent: 38dfe81a1f69da2c92616e5d53532eae10ee06be
Planning: 0e33cc91059a3c9831e7557bc8d449048a771247
Core, ECS, owner adapters: 4f00c8fdb76f4129b6d9b2ae087e16729253ed71
Budget and graph settings: 2d3f05b334e6ed7f45e18df92141abc6d54ab9e1
Studio and skill/catalog: 826c0a88422e44f72f648fab7283932660708c17

## Delivered
- BehaviorEmergentStory.h: bounded historical semantic event evidence, sorted owner rules, optional preceding event, same-subject correlation, trigger count/time window/intensity, relationship/memory scoring, stable deterministic selection. Rule IDs have bounded attempt ledgers and cooldown; a consumed event anchor cannot be replayed even on command refusal. History keeps at most 128 events and 64 rule watermarks.
- BehaviorEmergentStoryEcs.h: opt-in persistent ai.story.opportunity v1. Reuse AiOwnerEventCursor, stage cursor/history together, reject overflow without partial commit. Read-only owner callbacks map confirmed SimEvents to authorized historical semantic IDs. Shared budget and observation/history revisions fence proposals; existing per-actor command stamp gates dispatch.
- BehaviorStoryOwners.h: optional composition adapter constructs existing NarrativeCommand::StartScene or QuestCommand::Start. Checks scene availability and quest prerequisites/status. Existing owner performs stepNarrative/stepQuests once at its canonical barrier and verifies the actual report. No duplicate quest journal, direct world edits or automatic rewards.
- Existing shared budget v5 appends Story cap default zero, retains v1–v4 migration readers. Existing native graph validation and Studio AI Runtime settings accept this cap. Native Runtime projection and Studio show selected opportunity, event ID, rule, target, score and freshness; not a confirmed quest start.
- Feature manifest, roadmap and skill/catalog updated.

## Changed paths
- libraries/include/aiverselib/BehaviorEmergentStory.h
- libraries/include/aiverselib/BehaviorEmergentStoryEcs.h
- libraries/include/aiverselib/BehaviorStoryOwners.h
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
- docs/features/ai-emergent-story.json
- docs/agent-handoffs/ai-emergent-story-stage1-20261205.md

## Evidence and limits
Source uploaded through GitHub. User requested features first and tests later; no native compile, CTest, new tests, schema/TS build, skill generation, migration/replay verification, actual quest gameplay, Mac gate or visual capture. No PASS or release readiness claim. This is a rule-driven emergent opportunity policy, not autonomous generation of complete new narrative graphs, quests, text or rewards. Rule-to-content mappings and actual game event providers require project binding; structured rule authoring editor remains pending. History is bounded and not a durable lossless journal; same subject correlation is temporal evidence, not proof of causation. Conservative worst-case scan may reject larger rule/history combinations under the global maximum credits. Owner sampling and command application costs are not counted by this policy. No main merge.

## Next
Next independent mechanism from the original roadmap: AI Espionage, reusing Perception, SOCIETY, memory, knowledge permissions and existing action owners. Continue feature implementation before full QA; reconcile stacked dependency with parent before main integration.
