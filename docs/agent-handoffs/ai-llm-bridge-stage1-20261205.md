# Universal AI — LLM Bridge, Stage 1

Branch: feature/universal-ai-living-world-20261205
Parent: 06a278a7b099cc5289a4c1288f6f24c30470de83
Planning: 0153919392a63ae69047c90fb9adef52105ad8e4
Protocol and recorded ingress: 46b99c13414a72b921ee56cd6aac8bf0b31b8263
Shared budget and graph settings: 50237146749be1ebae5db3b1926ec0cd3035f568
Host transport contract and routing: 9518cdd8bc1d4323d9770262159e8dbceebeeff1
Diagnostics and skills: 0fa1d462b8a3fc596e21b1a4c6823671256b09f2

## Delivered
- BehaviorLlmBridge.h: bounded provider-neutral numeric context, existing choice IDs, Goal/Dialogue/Strategy purposes, explicit abstention, deterministic request identity, expiry and cooldown. One pending request per actor.
- BehaviorLlmBridgeEcs.h: opt-in persistent ai.llm.bridge v1, current observation and shared grant checks, explicit disclosure policy, detached egress, replayable reply decoder on an owner-reserved shared system-command ID, revalidated one-shot advisory consumption, tick-based expiry independent of decision LOD. Existing game owners retain command authority.
- BehaviorLlmHost.h: strict bounded JSON, exact decimal IDs, trusted catalog labels, host-only actor/session routing, interface for externally implemented local/remote transports and validated future reply-command construction. No external I/O or provider credentials inside the simulation.
- Shared budget v11 appends optional LlmBridge advisory cap (default zero), retaining v1–v10 migration readers. Existing native graph validation, JSON schema and Studio AI settings expose the cap.
- Runtime inspector exposes only bridge lifecycle, request timing, counts and freshness. Existing behavior skill, aliases and tracked skill catalog, library dependencies and roadmap updated.

## Changed paths
- libraries/include/aiverselib/BehaviorLlmBridge.h
- libraries/include/aiverselib/BehaviorLlmBridgeEcs.h
- libraries/include/aiverselib/BehaviorLlmHost.h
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
- docs/features/ai-llm-bridge.json
- docs/agent-handoffs/ai-llm-bridge-stage1-20261205.md

## Evidence and limits
Source uploaded through GitHub; committed headers and skill/catalog metadata read back. User requested features first and tests later; no compile, CTest, new tests, catalog generation/check, TypeScript build, save/rollback, migration verification, native or Studio gameplay, Mac gate, model call or performance benchmark. No PASS or main merge. A project must implement bounded local/remote transport, reserve a collision-free command ID, authenticate player-zero system inputs at ingress, supply fresh authorized facts and option labels, preserve exact host routing identity, invalidate sessions on rollback/load/authority changes, suppress provider requests in replay, submit through existing authoritative input path and explicitly map advice to existing motivation/planning/dialogue owners. Fingerprint is not authentication. No built-in provider SDK, real external model request, free-text dialogue, tool execution, automatic fallback wiring, dedicated provider UI/MCP, or proof of network/replay parity. Per-actor cooldown and shared credits do not enforce global API quota; host transport must do so. Expiry system scans participating component pool; performance remains unmeasured.

## Next
AI Evolution: bounded population-level adaptation of existing authored strategy parameters, verified fitness, deterministic mutation/selection and existing owner lifecycle. Continue feature-first workflow; regenerate/check skills catalog and perform full runtime acceptance before integration after stacked parent reconciliation.
