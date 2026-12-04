# Universal AI Living World — Stage 5b: shared advisory budget and planner binding

Branch: feature/universal-ai-living-world-20261205
Parent: 0157de59ba2883bb393fc5d60aca21134fbcaf26
Planning commit: 1c739765562ac5d6deb089e1b228e6fc01caa994
Implementation commit: 95bd645fba435d48c21fa7daa8c120db1f0f3b71
Stacked dependency: Universal AI PR #309.

## Delivered
- Append Motivation and Group to the existing shared-credit channel enum. Both are advisory and explicitly rejected by the existing action admission gate. Legacy bit positions and default 9121-credit reservation remain unchanged; new caps default to zero. No second scheduler or action gate.
- Native authored graph JSON accepts optional motivation/group caps and includes them in the existing total budget validation. Canonical export omits unused new caps. Existing Studio runtime settings exposes both caps through its existing channel field loop; schema and TS adapter updated.
- Shared budget resource schema v2 adds two caps; v1 migration decoder reads seven caps and zero-fills the remainder, rejects v1 grant masks outside the legacy set. Existing participant archive layout unchanged. Actual migration acceptance NOT RUN.
- chooseAiMotivationForGrant consumes one motivation allowance; bindAiMotivationToPlanning uses the same current observation revision and existing AiPlanningInputComponent, resolves an owner-admitted goal to existing planner definition and condition, refuses missing binding or revision-consumed goal switch rather than using a stale fallback. Optional pre-planning callback runs after existing budget stage and before existing ai.plan.
- Group plan ECS refresh consumes its own group entity grant if the shared scheduler is installed; task/reservation owner still validates and commits actual tasks. No automatic task claiming.
- Extend existing admission, authoring, JSON schema, Studio TS and native shared-channel fixtures. Native fixture checks motivation changes GOAP selected action, duplicate advisory grants refused, group plan publication, total credits and save/replay source.

## Changed paths
- libraries/include/aiverselib/BehaviorAdmission.h
- libraries/include/aiverselib/BehaviorData.h
- libraries/include/aiverselib/BehaviorBudgetEcs.h
- libraries/include/aiverselib/BehaviorGroupEcs.h
- libraries/include/aiverselib/BehaviorAuthoredEcs.h
- libraries/include/aiverselib/BehaviorPersonalityEcs.h
- libraries/include/aiverselib/BehaviorLivingWorldEcs.h
- docs/schemas/ai-authoring.schema.json
- apps/studio-web/src/graphs/aiRuntimeSettings.ts
- apps/studio-web/tests/aiRuntimeSettings.test.mjs
- tests/libraries/behavior_admission_tests.cpp
- tests/libraries/behavior_data_tests.cpp
- tests/tools/behavior_schema_test.py
- tests/ecs_ai_shared_channels_test.cpp
- skills/ai/aiverse-behavior/SKILL.md
- libraries/catalog.json
- docs/features/ai-living-world.json
- docs/genre-mechanics-roadmap.md
- docs/agent-handoffs/ai-living-world-stage5b-20261205.md

## Evidence and limits
Committed source blobs inspected via GitHub. Native compile, CTest, schema tests, TypeScript/WebView, migration, actual GameCore goal switching, group task delivery, Mac acceptance and performance NOT RUN. The native shared-channel fixture uses a GameModule and command callback; it is not proof of actual GameCore task completion. Credits are declared policy work limits, not wall-clock CPU; provider, fixed validation and sort work are not included. Motivation goal mapping is project-owned; HTN/BT can select existing graph definitions, but no runtime behavior change is automatic. Direct pure policy calls remain available for standalone consumers and diagnostics. Actual gameplay owner integration and authored activation of group/motivation/LOD remain future stages. No merge or release readiness claim.

## Next
Stage 5c: bind autonomous goal switching and collective role execution to actual existing GameCore task/command owner and validate real outcomes; then authored project configuration, Studio/MCP, demo and full QA. Preserve prior Universal AI PR and reconcile stacked dependency before integration.
