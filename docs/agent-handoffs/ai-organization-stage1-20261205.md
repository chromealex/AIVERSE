# Universal AI — Organization, Stage 1

Branch: feature/universal-ai-living-world-20261205
Parent: 2c8457c650529678c43e3db300f1933001c93674
Planning: 21fcef83a573fee07c9b6bf23eb53d5e1245e4c4
Governance core and ECS: c4d673ff030bbc9f19e0dd3a051eca7c70b0f6ad
Shared budget and graph settings: 1309079389d418c4e801363b336f14c9c6891de3
Diagnostics and skills: 14ae0276e86e8dfdcb6d105fa1b5f9a98ac6f88a

## Delivered
- BehaviorOrganization.h: bounded hierarchical offices, one root, topological IDs and permission containment; unique occupants, vacancies, appointment and revocation via revision CAS, direct subordinate delegations with expiry and no borrowed-right re-delegation. Appointment change clears delegations conservatively. Office succession reuses the group election policy, stable ties and incumbent hysteresis.
- BehaviorOrganizationEcs.h: persistent opt-in ai.organization.governance v1 on existing blackboard entity. Membership uses the existing blackboard reference. Generation-safe live superior-chain authorization; trusted owner appointments, delegation and revocation; autonomous succession uses Organization credit and existing command stamp. Task advice validates authority and current group assignment without altering Tasks or ReservationBook.
- Shared budget v7 appends optional Organization cap, default zero, retaining v1–v6 decoders. Native graph validation, JSON schema and existing Studio settings expose the cap.
- Runtime inspector exposes office hierarchy, occupant, effective authority, delegation expiry and historical proposal. Existing behavior skill, catalog aliases/entry, header list, ECS composition guide and roadmap updated.

## Changed paths
- libraries/include/aiverselib/BehaviorOrganization.h
- libraries/include/aiverselib/BehaviorOrganizationEcs.h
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
- docs/ecs-mechanic-composition.md
- docs/genre-mechanics-roadmap.md
- docs/features/ai-organization.json
- docs/agent-handoffs/ai-organization-stage1-20261205.md

## Evidence and limits
Source uploaded through GitHub; committed headers and skill/catalog metadata read back. User requested features first and tests later; no compile, CTest, new tests, catalog generation/check, TypeScript build, save/rollback, migration verification, native or Studio gameplay, Mac gate or performance benchmark. No PASS or main merge. A project must author office definitions, explicitly create/register the organization and supply appointment/competency policy, live membership lifecycle and canonical task owner bindings. No autonomous hiring/founding, inter-organization diplomacy, generic office authoring UI or dedicated MCP mutation. Vacant/departed chains deny authority; explicit lifecycle removal is required to prevent restoration of a departed member's office on rejoin. Expired delegations are ignored, not automatically removed; explicit revoke or replacement manages bounded storage. One office per member within an organization; multiple organizations and cross-organization membership policy are host concerns. No transform hierarchy changes or task ownership duplication. Fixed bounded validation work and provider costs are not fully accounted by declared credits.

## Next
AI Cultural Evolution, reusing existing SOCIETY, memory, organization, population and world-process owners. Continue feature-first workflow; regenerate/check skills catalog and complete runtime acceptance before integration after stacked parent reconciliation.
