# Universal AI — Evolution, Stage 1

Branch: feature/universal-ai-living-world-20261205
Parent: 869f17787189abfb0a3367fd2fabd9326d2e8ac1
Planning: b35cf7bcf047cfa18d252be4f1d69f426f2cf1f4
Core and ECS: b4a6f96bfc5bc51bca29839d8451066ee94bc815
Shared budget and graph settings: 2057eebfdf8614bd7212baad8e3abe9a74f34cae
Diagnostics and skills: 6b1786609a381543cc8d4c8a78fc2ebbcf1e08ab

## Delivered
- BehaviorEvolution.h: bounded population of 2–32 abstract strategy genomes, eight signed integer coefficients each; comparable verified fitness samples, equal configured trial count, deterministic ranking and elite retention, crossover and bounded mutation using existing portable PCG32 with derived generation/slot seeds. One generation transition after all required trials. No mutation of entities, immutable learned models, permissions or biological traits.
- BehaviorEvolutionEcs.h: opt-in persistent ai.evolution.population and ai.evolution.trial v1, existing blackboard membership scope, explicit generation/slot/assignment-fenced actor trials, owner-confirmed fitness with receipt and revision fences, cancellation without fabricated reward. Shared budget admits generation transition and detached goal-utility adaptation; actual motivation, planning and command owners retain authority.
- Shared budget v12 appends optional Evolution advisory cap default zero, retaining v1–v11 migration readers. Existing graph validation, JSON schema and Studio AI settings expose the cap.
- Runtime inspector exposes population, generation, trial counts, fitness, previous-generation aggregate fitness, coefficients and trial assignment. Existing behavior skill, aliases, tracked skill catalog, random library dependency and roadmap updated.

## Changed paths
- libraries/include/aiverselib/BehaviorEvolution.h
- libraries/include/aiverselib/BehaviorEvolutionEcs.h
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
- docs/features/ai-evolution.json
- docs/agent-handoffs/ai-evolution-stage1-20261205.md

## Evidence and limits
Source uploaded through GitHub; committed headers and skill/catalog metadata read back. User requested features first and tests later; no compile, CTest, new tests, catalog generation/check, TypeScript build, save/rollback, migration verification, native or Studio gameplay, Mac gate or performance benchmark. No PASS or main merge. A project must author strategy coefficient meanings and initial genomes, choose comparable trial conditions, supply real fitness receipts, assign actors, prevent trial overbooking, handle departed/stale assignments and confirm all outstanding trials cleared before advancing. No automatic spawning, genetic evolution of entities, general configuration editor or dedicated MCP mutation. The host must explicitly consume the goal utility adapter in existing motivation; no automatic improvement, convergence or measured performance claim. Package and skill catalog generation needs verification.

## Next
All 15 requested mechanics now have first-stage source implementations. They are not 15 verified end-to-end systems. Continue with a shared native Living World integration scenario, canonical owner bindings and explicit authoring for remaining mechanics, concrete LLM transports if wanted, then catalog regeneration, compilation, tests and cross-platform acceptance. Reconcile stacked dependency with parent PR before main integration.
