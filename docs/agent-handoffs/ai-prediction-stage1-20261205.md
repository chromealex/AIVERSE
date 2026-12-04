# Universal AI — Prediction, Stage 1

Branch: feature/universal-ai-living-world-20261205
Parent: bb2876277deb977f9f0b14708c719f86783f221d
Planning: 35a7481fd879c8d6f1a63f37086886567120cf2c
Core and ECS: cd343a3062121bc07957056c766b0ec7636b01a6
Shared credits and authoring: 8a3a6b06b1bf3adf7c9bb3cea2a797d9a0b24126
Studio and runtime projections: 801eababb7b69033f8a4070f4196fffc4f537507
Stacked dependency: Universal AI PR #309 and Living World source stages.

## Delivered
- BehaviorPrediction.h: confidence-weighted observed response estimation from authorized episodic memory, explicit unknown prior, optional reported evidence (off by default), deterministic probability rounding. No evidence means unknown, not invented knowledge.
- Forward evaluation over existing AiAction and fact vocabulary: up to 32 eligible actions, 16 explicit weighted scenarios per action, eight conditional future steps per scenario and 64 utility conditions. Positive integer probabilities sum to 1000 per action. Work preflight, expected utility, worst case, downside probability and configurable risk aversion. Contradictory modeled branch invalidates evaluation instead of silently improving the outcome distribution. Stable action ties.
- BehaviorPredictionEcs.h: persistent opt-in ai.prediction v1, current tick and revision fencing, trusted owner authorization and read-only current result. Existing shared budget provides one non-executable Prediction grant. No separate planner or action authority.
- Shared budget resource v3 adds the optional tenth channel; v1 and v2 decoders zero-fill later caps and validate old masks. Legacy authored cap defaults and previous channels preserved. Existing native graph schema/validation and Studio settings accept optional prediction cap.
- Existing runtime inspector shows hypothetical candidate rankings, risk, evaluation tick and declared work, clearly distinguishing historical output and executed commands.

## Changed paths
- libraries/include/aiverselib/BehaviorPrediction.h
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
- docs/genre-mechanics-roadmap.md
- docs/agent-handoffs/ai-prediction-stage1-20261205.md
- docs/features/ai-prediction.json

## Evidence and limits
Committed source blobs inspected via GitHub. User requested feature-first, tests later: no compilation, new test implementation, CTest, schema/TS build, migration verification, actual Studio run, Mac gate, screenshot or performance benchmark. No PASS or release readiness claim. The predictor uses owner-provided scenario models and authorized historical topic mappings; it does not autonomously discover causal rules, clone or advance GameCore, or learn a neural opponent model. Evidence sampling/provider cost is outside the forecast grant; the host must budget it separately. The result is advisory; the live planner and actual command owners still need explicit gameplay integration. No scenario authoring UI or dedicated live MCP operation. The existing Living World waypoint demo remains source-only; visual acceptance deferred.

## Next
Continue feature implementation in original order: finish Prediction host/scenario authoring and planner consumption or proceed to Learning 2.0 under feature-first scope; maintain genre independence and one action owner. Reconcile stacked dependency and run full acceptance only when requested. No main merge.
