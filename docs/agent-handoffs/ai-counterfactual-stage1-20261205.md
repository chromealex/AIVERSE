# Universal AI — Counterfactual, Stage 1

Branch: feature/universal-ai-living-world-20261205
Parent: 895d0f8f63569362f4bdbf15dfedaea5d3d11f32
Planning: 64df2a67fbcf19e4334f1d954ab794ef15560b20
Reflection core and ECS: 5f736cd8ea1b55fe15d8c2b34003f2281ea73248
Shared budget and graph settings: 807d83092f16502b6e16ac59cd139feebcea5f9d
Diagnostics and skills: 51825531da35f8087ab4e659ce7055b1596c1e94

## Delivered
- BehaviorCounterfactual.h: bounded decision/outcome history (default eight, maximum 16), single pending receipt, timeout without invented evidence. Capture chosen forecast and highest risk-adjusted alternative from the existing ordered Prediction ranking. Independently verified later utility; exact context/model identity; signed and absolute forecast error, positive modeled risk regret, counts. No causal inference or live world mutation.
- BehaviorCounterfactualEcs.h: opt-in persistent ai.counterfactual v1, accepted action and existing Prediction/dispatch-revision fencing, verified delayed outcome and expiry, Counterfactual shared-credit evaluation with current observation/history revision. Detached motivation penalty adapter for repeated modeled regret; no eligibility, command permission or reward override.
- Prediction evaluation rejects a repeated consumed grant. Shared budget v9 appends optional Counterfactual advisory channel, default zero, retaining v1–v8 migration readers. Existing native graph validation, JSON schema and Studio AI settings expose the cap.
- Runtime inspector exposes decision history, actual outcomes, hypothetical alternatives, forecast errors and modeled regret. Existing behavior skill, aliases and tracked skill catalog, library dependencies and roadmap updated.

## Changed paths
- libraries/include/aiverselib/BehaviorCounterfactual.h
- libraries/include/aiverselib/BehaviorCounterfactualEcs.h
- libraries/include/aiverselib/BehaviorPredictionEcs.h
- libraries/include/aiverselib/BehaviorAdmission.h
- libraries/include/aiverselib/BehaviorBudgetEcs.h
- libraries/include/aiverselib/BehaviorData.h
- libraries/include/aiverselib/BehaviorDiagnostics.h
- docs/schemas/ai-authoring.schema.json
- apps/studio-web/src/graphs/aiRuntimeSettings.ts
- apps/studio-web/src/panels/AiLivingDiagnostics.tsx
- libraries/catalog.json
- skills/ai/aiverse-behavior/SKILL.md
- tools/skills/policy_aliases.json
- skills/catalog.json
- docs/genre-mechanics-roadmap.md
- docs/features/ai-counterfactual.json
- docs/agent-handoffs/ai-counterfactual-stage1-20261205.md

## Evidence and limits
Source uploaded through GitHub; committed headers and skill/catalog metadata read back. User requested features first and tests later; no compile, CTest, new tests, catalog generation/check, TypeScript build, save/rollback, migration verification, native or Studio gameplay, Mac gate or performance benchmark. No PASS or main merge. A project must register/attach the component, supply accepted-command receipts, ensure the Prediction ranking was sampled before the command, pin meaningful context and utility-model identities, verify delayed outcome utility in the same scale, and explicitly consume advice through existing motivation. Captured alternative is highest risk-adjusted candidate, not an observed trajectory or guarantee that the action would have succeeded. No historical world replay, causal discovery, automatic online reward update or general alternative-model editor/MCP. Intake/expiry and owner sampling are lifecycle work outside the advisory grant. Bounded history evicts oldest completed record. No measured improvement or learning convergence claim.

## Next
AI Creativity: bounded novel combinations of existing authored capabilities, owner-validated candidate plans, existing prediction/motivation and shared budget. Continue feature-first workflow; regenerate/check skills catalog and perform full runtime acceptance before integration after stacked parent reconciliation.
