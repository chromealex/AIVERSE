---
name: aiverse-behavior
description: Use AIVERSE C++ behavior capabilities for fsm transitions and utility selection, including native modules of external game projects.
---

# AIVERSE behavior

Resolve paths relative to the engine root. Read `libraries/catalog.json`,
`docs/libraries.md` and `docs/native-modules.md` before integration.

## Select and integrate

- Layer: **simulation**. Current coverage: FSM, utility, bounded GOAP/HTN/BT, shared blackboard, smart slot, environment and influence policies, adaptive director, social/negotiation, frozen learned policies.
- Read `libraries/include/aiverselib/Behavior.h` as the current API authority. No Lua implementation is required.
- Save current NativeState explicitly. Definitions are immutable. Utility ties choose smaller ID. GOAP/HTN searches and BT evaluation are side-effect-free; the ECS command owner revalidates and commits proposed actions.
- Call `aiverse_native_module(...)` in the external game native/CMakeLists.txt, then `target_link_libraries(aiverse_native_<id> PRIVATE AIVERSE::libraries)`. Include `<aiverselib/Behavior.h>`. The engine defines the target before loading game modules; do not add a second libraries subdirectory.
- Use `examples/native/libraries` as a compiling project-local example.
- Pin with `python3 tools/libraries/catalog.py pin behavior --project /absolute/game` for C++ foundation entries; verify with the same command using `verify` before upgrading.
- Do not copy algorithms into the game. Extend the common library if a reusable operation is missing.

## Contracts

IDs and indices are zero-based unless documented otherwise; task worker IDs are positive.
Keep definitions immutable. Store persistent gameplay values in NativeState values/arrays,
reconstruct transient structures locally and write changes back before returning from a tick.
Library containers do not register ECS pools, hash themselves or serialize automatically.
Never retain references across rollback. Validate commands before calling helpers.
No floating-point scores or platform RNG in simulation. Supply sim.rng() through an explicit adapter
with the documented integer range. Resolve ties deterministically; sort entity inputs by index.
Presentation.h is presentation only and must not drive simulation outcomes.

## Verify

Run `python3 tools/libraries/catalog.py check`, `python3 tests/libraries/run.py` and
`python3 tests/libraries/native_consumer.py` after integration changes.
For simulation integration run full engine tests and headless restore/template checks from AGENTS.md.
Coverage is deliberately bounded by the catalog. Pure policy checks do not certify native ECS, Studio, MCP, full behavior graph authoring or the entire universal AI block.

Build selection: `AIVERSE::lib_behavior`; native OBJECT modules call
`aiverse_native_use_libraries(target behavior)`. Only this header library and its
declared dependencies are selected. See `skills/catalog.json` for dependency and responsibility routing.

## AI planning API (0.3.0, integration in progress)

- `<aiverselib/BehaviorPlanning.h>`: `planActions` accepts a 64-bit Boolean fact snapshot, goal conditions, positive integer action costs, stable IDs and state/work bounds. It returns a minimum-cost plan only on Found; invalid definitions, exhausted bounds and unreachable goals are distinct outcomes. On ties, expansion orders action IDs and frontier (cost, facts). Budget refusal is conservative.
- `evaluateAiTree` accepts a validated rooted tree (sequence, selector, condition, intent), facts and a read-only intent status callback. It proposes at most one running intent per tick; no actions are executed by tree traversal. Max 1024 nodes / depth 64. Reactive, not a memoryful or parallel BT.
- `<aiverselib/BehaviorHtn.h>`: `planHierarchical` decomposes compound tasks into primitive action IDs. Method IDs define preference order, with backtracking when a method cannot satisfy later tasks. Work, depth and pending task limits refuse recursion and runaway plans; first feasible is not a cheapest-plan guarantee.
- `<aiverselib/BehaviorEcs.h>`: optional GOAP adapter; link engine simulation as well as behavior. During setup call `registerAiPlanningComponents` and `addAiPlanningSystem`; register after observation and before validated command dispatch. Input and output have v1 persistent schemas. Bind immutable definitions to the project content identity. The system never commits an action or maintains another facts owner. No per-genre branching.

Focused policy tests: `library_behavior_planning`. Native integration fixture: `ecs_ai_planning_test` (NOT RUN). Manifest: `docs/features/universal-ai.json`. Full AI graph editing, HTN/BT ECS binding, blackboard, global work scheduling and other AI capabilities remain in progress.

## AI context API (0.4.0, integration in progress)

- `BehaviorContext.h`: bounded 128-key shared integer blackboard, revision CAS, explicit exclusive expiry, monotonic revisions. Store only decision-specific facts; read existing perception, inventory, diplomacy and SOCIETY owners instead of mirroring their mutable state.
- `rankEnvironment`: integer tags/reachability, path cost, exposure and utility filters/weights; stable ID breaks ties, malformed/duplicate candidates and over-budget input refuse without partial results. The owner generates candidates, evaluates visibility, navigation, LOS and other expensive tests before passing the complete snapshot. Do not query hidden information.
- `buildInfluence`: positive/negative source strengths with linear attenuation over owner-supplied graph distances. Stable cell/source IDs, explicit link cap, duplicate rejection and integer sums. Missing link = zero contribution. Does not implement another path solver. Use scoped authorized samples, and do not treat absent cells as confirmed safe territory.
- `BehaviorSmartObjects.h`: rank slot descriptors and claim the live slot through existing `systems::reserve`; use `systems::release` for reusable capacity. Never maintain a second booking book or consume a reusable seat. The command owner must revalidate permission, live actor/object, spatial access, canonical capacity keys, owner identity and ticket; release on destruction/cancellation.
- `BehaviorBlackboardEcs.h`: optional v1 persistent blackboard/ref components, generation-safe lookup, authorized revision-checked writes and tick expiry. Read only through a valid ECS reference; authorization callbacks must not mutate the world.
- `BehaviorEnvironmentEcs.h`: opt-in v1 query/response components for EQS and a scalar influence sample, fresh tick output (missing sample invalidates stale output), deterministic read-only provider callbacks, live ECS smart slot entity and object validation. Full shared field cache belongs to the provider; no implicit allocation or reservation lifecycle manager.

Focused exact-blob regression: `library_behavior_context` source passed isolated GCC, Clang and ASan/UBSan. Native `ecs_ai_context_test` registered, NOT RUN. Full ECS runtime, graph/data authoring, real provider bindings, command permissions, performance, reservation cleanup and full block acceptance remain open. See `docs/agent-handoffs/universal-ai-stage2-20261204.md`.

## Adaptive and social AI (0.5.0, integration in progress)

- `BehaviorAdaptive.h`: `stepAiDirector` uses owner-sampled performance and pressure in 0..1000 milli-units; difficulty is clamped, changes by at most slew per evaluated interval and ignores errors inside the deadband. Rest/challenge cues have a separate cooldown. A sample inside the interval is a non-mutating read, not a new evaluation. This is a bounded feedback policy, not an automatic encounter spawner or hidden damage modifier.
- `trainAiImitation`: offline deterministic multiclass perceptron over at most 4096 labelled samples, 16 epochs, 32 action classes, 8 integer features and clamped weights. Sort by stable sample ID; duplicate IDs, unknown labels and invalid values refuse the model. `chooseLearnedAction` uses the frozen weights and the owner's eligible actions, with stable-ID ties. Training quality, feature selection and model release are project concerns; this is not neural-network inference or general reinforcement learning.
- `BehaviorSocial.h`: `chooseSocialAction` uses only the acting entity's knowledge, observed trust, required topics and owner-admitted actions. `chooseNegotiation` ranks complete participant utility vectors: all reservation utilities must be met, then maximize minimum surplus, then total surplus, then lowest stable offer ID. No treaty/wallet mutations or hidden participant values. Reuse diplomacy and economy to value and authorize offers; a multi-party transaction still needs an atomic owner implementation.
- `BehaviorAdaptiveEcs.h`: v1 persistent director config/state, tick-stamped input/intent, one shared frozen model entity, generation-safe input references, action eligibility mask and current-tick inference. Weights participate in save/checksum; never mutate/train a live model. No stale sample can reissue a cue or action.
- `BehaviorSocialEcs.h`: v1 social/negotiation query and proposal components. Register after the existing SOCIETY stage; read its actual `Person.knowledge` only when enabled and sampled at this tick. Provider resolves owner-authorized trust/options; never install a second society instance. Negotiation provider reads canonical owner quotes and yields advisory offer IDs. Dispatch must revalidate current permissions and terms.

Focused policy regression `library_behavior_adaptive` source passed isolated GCC, Clang and ASan/UBSan with exact committed blob hashes. Native `ecs_ai_adaptive_test` registers two host types, real SOCIETY one-hop propagation, bilateral resource-only diplomacy utility quotes, save/load, COW and stale model refusal. It has NOT been compiled or run. Full runtime command lifecycle, training data importer/export pipeline, authored graphs and global budgets remain incomplete. See `docs/agent-handoffs/universal-ai-stage3-20261204.md`.

## Unified planning runtime (0.6.0, integration in progress)

- `BehaviorRuntime.h`: `AiPlanningDefinition.kind` selects GOAP, reactive HTN or BT without genre routing. All use the same validated action vocabulary. `evaluateAiDefinition` returns the first proposed action, outcome, cost and waiting flag. BT owner feedback is sorted by action ID; absent = Ready, Active suppresses duplicate proposal, Success/Failure drive reactive traversal. Ready BT actions with unmet preconditions fail inside traversal. HTN currently recomputes from fresh facts; no durable task cursor.
- `scheduleAiVisits` uses existing `work-budget` recurring visit policy. Sorted packed Entity IDs (zero is valid), persistent last visited ID, wrap and insertion/removal resilience. Each visit reserves the maximum declared planner work allowance; total reserved credits never exceed the configured tick credits. Credits bound planner expansion/visits, NOT wall time, validation/sorting/world scan or other AI subsystems. Scheduler only covers the unified planner.
- `BehaviorEcs.h` replaces its draft GOAP-only owner. Register components once, refresh `sampleTick` in the observation stage and advance the per-entity revision on semantic change or explicit retry. `addAiPlanningSystem(sim,name,definitions,tickCredits,desiredPeriod)` installs a single scheduling resource and immutable definition fingerprint; persistent load validator refuses different graph/budget identities. Input/intent schema v2 replaces unpublished draft v1; no v1 save migration. Unscheduled outputs retain their old tick and are not executable.
- Attach `AiDispatchComponent` to an agent, call `dispatchAiIntent(sim,entity,commit)` only at the canonical command barrier after planning. Reads the actual simulation tick, checks generation-safe component lookup, fresh observation, definition/revision, action status and one attempt per monotonic revision/tick. Refused authorization consumes the attempt; the owner advances revision explicitly to retry. Callback performs atomic authorization and commit in the existing command owner, may not throw, and must validate action permissions, targets and live world state. No direct damage, inventory or movement effects are performed by the dispatcher. Other AI proposal channels are not yet unified under this gate.

Focused `library_behavior_runtime` source passed isolated GCC, Clang and ASan/UBSan on six exact committed blobs. Updated `ecs_ai_planning_test` and added `ecs_ai_runtime_test` (mixed planner fairness, stale/duplicate dispatch, save identity, COW) but native compilation/runtime NOT RUN. See `docs/agent-handoffs/universal-ai-stage4-20261204.md`.

## Authored data and offline tooling (0.7.0, integration in progress)

- `BehaviorData.h` reads/writes schema-1 planning documents (GOAP, HTN, BT), frozen model and labelled dataset documents; reads director and environment/EQS tuning. It uses the engine Json parser and exact `from_chars` integers, never `Json::integer`'s Fixed conversion. 64-bit masks/sample IDs are decimal strings, preserving JS precision. Unknown/duplicate fields, malformed values, invalid IDs, graph links, conflicting masks and invalid budgets fail with field paths. BT root is node 0, child order matters, cycles/shared nodes fail; HTN recursion is allowed only within the runtime bounds. Existing Json lexical grammar is reused; this is strict field/schema validation, not a separate RFC JSON parser.
- Canonical export sorts definitions, actions, methods, model actions and samples by stable ID; node/child and task order are retained. The authored planning scheduler accepts the validated definitions and config directly. No new runtime state/schema or genre owner is introduced. Use `AIVERSE::lib_behavior` and the existing engine Json/simulation target for consumers.
- `docs/schemas/ai-authoring.schema.json`: select `#/$defs/planning`, model, dataset, director or environment; structural preflight only. C++ reader owns cross-reference, precision and semantic validation.
- Desktop `aiverse_ai_tool` supports planning/model/dataset canonicalization, director/environment validation and offline train. Bounded input 8 MiB per file, no live model mutation, no network, writes stdout only. Eight feature meanings and action admission remain project-owned. See `examples/libraries/behavior/README.md` and the five data files for native wiring.
- Optional Python schema preflight (requires jsonschema for development only) passed on exact committed script/schema/examples: 5 valid samples, 16 malformed cases rejected. `library_behavior_data`, `library_behavior_cli` and authored `ecs_ai_runtime_test` registered but NOT RUN; native compile, actual training CLI, graph UI, MCP, full runtime and Mac gates remain open.

See `docs/agent-handoffs/universal-ai-stage5-20261204.md`.

## Shared decision channels and training capture (0.8.0, integration in progress)

- `BehaviorAdmission.h` defines seven channels (planning, environment, influence, director, learned, social, negotiation), per-channel work-credit caps, grant consumption and the shared full-width action admission policy. Context queries are not executable commands. All action channels use the same persistent `AiDispatchStamp` and monotonic actor revision/tick gate.
- `BehaviorBudgetEcs.h`: install `installAiSharedBudget(sim,name,config)` once during setup, **after registering the observation/SOCIETY stages and before registering decision stages**. Attach `AiBudgetParticipant` to participating entities. The observation owner publishes current sampleTick, enabled channel mask and semantic revision. For planners, the revision must match the existing planning input. The scheduler reuses `scheduleAiVisits`/recurring work; reserves the sum of configured channel caps per visited actor and grants each enabled channel at most once. Default reservation is 9121 credits/actor; lower caps to fit a smaller project. The cap for influence includes 4096 source credits in addition to the declared link budget. The uniform worst-case reservation is conservative, not a millisecond guarantee. Pool traversal, sorting, validation, provider implementation work and mandatory lifecycle stages are not covered by this metric. Provider code must honor its own declared work bound. Zero cap disables that channel. Shared mode bypasses the prior standalone planner budget; only shared resource owns reservation telemetry. Standalone channel APIs remain available when no shared resource or participant exists.
- `BehaviorDecisionEcs.h`: `currentAiEnvironment`/`currentAiInfluence` require a consumed grant, matching revision and fresh successful output. Missing influence cell is unavailable, not zero/safe. `dispatchAiDecision` supports planner, director cue, learned action, social action and negotiation proposal; same stamp prevents two channel attempts on one actor revision/tick. The host chooses channel priority and calls at the canonical command barrier, revalidating permission, target, action vocabulary and live terms. It must not bypass existing command owners or assume a proposal commits a treaty or spawns an encounter. Independent director/agent decisions may live on different entities. Attach `AiDispatchComponent`; planning registration includes it, nonplanning projects can use `registerAiDispatchComponent` once.
- `BehaviorPerception.h` adapts existing authorized `systems::PerceptionMemory` into EQS samples; expired observations are excluded, malformed/future data and incomplete owner measurements refuse the whole query. Caller measures path/LOS through existing navigation/spatial owners; remembered positions are not proof of current visibility.
- `cleanupAiSmartReservations` accepts explicit owner-provided smart lease references (ticket/owner/capacity key plus generation-safe actor and slot). Only matching one-unit reservations are released via the existing `ReservationBook` after validating the whole scope. Missing tickets are idempotent; unrelated bookings remain untouched. Existing capacity owner must supply references, invoke this at its exclusive lifecycle barrier and release cancelled/dead leases; no automatic game-wide owner migration.
- `BehaviorCapture.h`/`BehaviorCaptureEcs.h`: optional `installAiTrainingCapture` registers bounded v1 resource, sorted immutable label vocabulary and load validation. `recordCommittedAiSample` must be called after an authorized accepted command; verify callback checks the receipt and pre-action observation. Only monotonic accepted-event IDs, eight integer features and action labels are stored. Duplicate same payload is idempotent, conflicting/older samples refuse, full capture stops recording without eviction. No automatic player logging, identifiers, wall clock or online training. Outside simulation export a copy via `writeAiDataset`, then use offline trainer. Capture is in save/checksum when enabled; project peers must enable the same config.

Focused `library_behavior_admission` and `library_behavior_capture` sources passed GCC 14.2, Clang 17 and ASan/UBSan on five exact matching blobs. Native `ecs_ai_shared_channels_test` registers all channels with SOCIETY and a receipt-owning fixture, replay/save/COW and dataset export; context fixture exercises PerceptionMemory and scoped smart-lease cleanup. These native tests have NOT been compiled/run. Real production owner wiring, shared-budget JSON/Studio/MCP, performance and merged-tree Mac gate remain open. See `docs/agent-handoffs/universal-ai-stage6-20261204.md`.

## Studio and MCP AI graph authoring (stage 7a, source implementation)

- Open the **AI Graph** panel via Studio panel menu, using the existing native Workspace bridge. GOAP fact/action links and HTN method/task links are projections, not runtime execution. BT supports reparent, leaf insertion/deletion and selected-entry edits. Full JSON remains available for all graph kinds; structural edits are validated natively before acceptance. Draft history is bounded and transient; saved-asset history and live debugging are not yet integrated.
- Native tools: `ai_graph_catalog`, `ai_graph_list`, `ai_graph_get`, `ai_graph_validate`, `ai_graph_set`. List returns current projectLifetime; get returns canonical graph and original document. Validate takes exactly one graph object or text. Set requires name, candidate, original document (null for explicit create), current projectLifetime. Assets are `ai/<name>.json` with 256 KiB cap and existing graph asset CAS transaction. No browser-side filesystem writes or implicit application to a running simulation. Studio also checks expected project/document epoch.
- Reuse the same BehaviorData loader and existing GraphCanvas/DraftHistory; no duplicated simulation graph. Canvas limit 256 nodes/2048 edges, with full document access retained. Actual native project setup must bind the saved definition; saving alone does not install AI systems.
- Isolated graph adapter: 5/5 Node tests and strict TypeScript check PASS on exact committed source blobs. Full Studio build/WebView, native Workspace/MCP server, built-server `ai_graph_mcp_stdio`, registry audit and real gameplay integration NOT RUN. See `docs/agent-handoffs/universal-ai-stage7a-20261204.md`.
