# Universal AI — Gather Laboratory (stage 11c)

Opt-in native project with three autonomous workers (GOAP, HTN, BT), two
explicit one-unit AI slots, a shared depot, and a wall requiring a route
around it. Each worker aims for three actual deliveries of ten ore: expected
final player-2 stock is 90, with no outstanding AI tickets. These are intended
acceptance values, not measured results.

The existing GameCore vision/grid pathfinder, movement, Gather/Return,
economy and deposit event own all gameplay. The native project owns the one
ReservationBook for these two AI slots and a serialized scope of lease
references; no global harvester cap or copied stock. Current owner-authorized
observations are ranked by bounded actual path queries, then the common
planning admission grants a visit. One-shot Gather uses the existing
Order.param field; after deposit the worker must acquire a new slot. No
automatic resource retarget or repeat for this opt-in command. Return and
deposit are separate from accepted order and from hypothetical planner effects.

The demo uses fog=none for transparent competition, infinite nonblocking ore
nodes, and an exclusive scripted computer seat. If the owner denies or loses
a Gather lease, the module releases the ticket and uses the existing Stop
command for that exact active Gather only; it does not stop a human-owned
actor or cancel a Return trip. Failed Return with cargo is intentionally not
overwritten. Native setup and load validate bounded state. The rules-inline
planning document is the runtime authority; ai/gather.json is a matching
Studio inspection asset, not a hot-reload binding.

Open the project in native Studio with its C++ module built, run local Play,
select workers in Runtime Inspector, and inspect AI Graph using ai/gather.
The shipped source can also be selected with NEMI_CONTENT_DIR for
a project-native client/headless build. Native compilation, real gameplay,
screenshots, COW/save/replay and platform acceptance remain NOT RUN.

## Living World community — stage 6b
The shipped rules enable `community` (12 deliveries per worker, 200-tick delegation). This is a finite repeated-work scenario: three existing workers share two actual resource nodes and the depot. Expected target is 36 deliveries / 360 ore if all work succeeds; not a measured result. The depot doubles as the organization blackboard. The existing group election policy selects the foreman using authored discipline and prior deliveries, then fills coordinator and worker offices in stable member order; the foreman delegates coordination permission to the coordinator and refreshes it at expiry. Departed actors lose appointments; loss of the foreman triggers a new election. All three still have the same physical gather capability; their different offices are governance roles, not distinct production professions. Work authorization is rechecked at dispatch, while existing in-flight orders and lease reconciliation remain with GameCore/ReservationBook. Each confirmed deposit or terminated empty no-deposit order updates the corresponding node practice strength and the worker's learned preferences/memory/affect, using ordered owner receipts. Successful deposits publish a node-topic bit through existing SOCIETY directed contacts and disclosure scopes. Personal cultural preference biases the actual existing slot utility; coordination authority permits a stronger bounded bias, not additional slot capacity. Group teaching is the first training cohort, not birth or simulated population turnover. The same canonical path/visibility/capacity checks apply. Four visits reserve 1536 shared credits/tick (384 per visit); observation/path/cultural intake is still existing owner work outside the decision grant. Inspect workers or depot in Studio for organization and culture, memory and affect. Remove `community` and Organization cap, set tickCredits=128 to recover original three-delivery fixture. Existing test fixture preserves baseline, not community acceptance. No build, test, real visual capture or web publishing run.

### Stage 6c1: confirmed intelligence and story history
Successful deposits record independent firsthand evidence that the source node has yielded a delivery (not current availability). Existing SOCIETY topic knowledge gates assessment after its sampling barrier. Empty trips do not contradict historical delivery. The depot's existing Emergent Story ECS component independently projects confirmed GameCore deposit events into bounded history using its canonical cursor. No quest/scene start, dialogue, report relay or gameplay effect is wired in this substage. Default shared visit reserves 449 credits, 1796 total for four participants. Native acceptance deferred.

### Stage 6c2: emergent quest and contextual dialogue
Stage 6c2 source: repeated same-worker confirmed deliveries trigger an existing Quest Journal quest, three subsequent deposits complete it, and a later deposit may start a Narrative scene. A fixed live worker pair uses SOCIETY disclosure and trust plus contextual Dialogue scoring and the existing shared action gate. Canonical quest journal and narrative state persist on the depot; both owner policies step once per live tick. Acceptance deferred.
Demo definitions are native-authored and fixed: one nonrepeatable quest, one review scene, acknowledgment or node 1/2 topic choices. No quest reward or UI rendering. Default budget 68,876 credits/tick (17,219 reserved per visit); conservative full story-history scan, actual work not measured. Dialogue waits for an idle speaker; unavailable actors/contacts can leave a scene pending without blocking gathering. No report relay provenance yet.

### Stage 6c3: provenance-preserving report relay
Stage 6c3 source: directed SOCIETY contacts relay bounded snapshots of intelligence evidence with original source, root, observation tick and polarity preserved; credibility attenuates per hop. Persistent per-origin high-water marks prevent reinjection after evidence eviction, even when capacity rejects an intake. Current knowledge and disclosure scopes gate transfers. Historical supported beliefs add a bounded owner-side slot utility bonus, without overriding availability, visibility, navigation or reservation. Acceptance deferred.
Fixed three-member community, one origin watermark per member, at most 128 relay candidates per recipient per tick. Reports advance at most one hop per scheduled stage; older out-of-order roots below the watermark are intentionally ignored. The slot bonus is 0–20 utility points for support above 600/1000, based on the immediately previous SOCIETY sample and current receive scope. Intake and slot observation are bounded owner-side work outside the shared decision grant; CPU cost unmeasured. No new budget cap or runtime acceptance.

### Stage 6d1: evolutionary strategies
Stage 6d1 source: existing Evolution population on the depot, three strategy genomes (neutral, first-node preference, second-node preference), per-worker trial allocation and bounded genes applied to real admitted slot ranking. Verified accepted gather/deposit or terminal empty order provides fitness based on actual elapsed ticks; refused, ambiguous and departed trials are cancelled without reward. A generation requires one scored trial per worker/genome; deterministic elite selection, crossover and mutation reuse the shared Evolution channel. Acceptance deferred.
First delivery is excluded as warm-up. Three genomes, three samples each, nine scored trips per generation. Genes 0/1 provide up to ±200 utility points to nodes 1/2; other genes and nodes do not affect this demo. Reward is 1000 minus elapsed ticks capped at 999 on success, -1000 on verified empty termination. Rotated trial order reduces but does not remove contention and starting-position confounds; no controlled convergence claim. Configured shared budget 85,260 credits/tick, 21,315 per reserved visit. Owner-side trial allocation/ranking outside the grant; no measured CPU time. Native acceptance not run.

### Stage 6d2: creative alternatives
Stage 6d2 source: native GOAP worker uses authored two-action alternative definition with current owner-admitted node facts, shared Creativity credits and novelty/cost ranking. Current validated one-step creative plan is adopted at the existing Planning dispatch barrier. Logical planner actions map explicitly to the canonical physical Gather interaction; real reservation, permissions and GameCore order remain authoritative. Exact accepted trip identity persists and only a confirmed deposit records sequence completion. Scored evolutionary trials restrict facts to the genome-ranked node, with free exploration trips between trials. Acceptance deferred.
Default GOAP worker binds definition 4, with node 1/2 logical actions costing 1/2 authored units. These are policy costs, not measured travel time. HTN/BT workers retain their prior definitions. Every fourth completed-delivery boundary leaves a free trip for all workers, including the initial warm-up. No forced alternative if only one legal slot is available. The runtime budget is 93,452 credits/tick, 23,363 per visit, including 2048 Creativity credits. Source and JSON consistency checked; native acceptance not run.

## Local authoritative community host (stage 6e2)
Stage 6e2 source: opt-in real community dialogue uses a bounded curated snapshot (trust, sociability, authorized firsthand delivery-memory counts and legal authored choices), one pending request, stable observation revision, deterministic expiry and local dialogue fallback. Valid recorded reply biases existing Dialogue scoring; current permissions and Narrative owner still govern dispatch. Dedicated local authoritative headless host pumps Ollama spool outside simulation and submits only scoped future player-zero reply commands into the existing recorded stream; replay mode has no provider. Network server integration and acceptance pending.

Default rules set community.llmReplyTicks=0. Copy rules.json to a new file beside it and set nativeModules[0].config.community.llmReplyTicks to 600 (30 simulated seconds at 20 Hz); do not change the file during recording/replay. The shipped planning cap llmBridge=128 and tickCredits=93964 already cover this optional feature. Use an installed local Ollama model. Build with NEMI_BUILD_HEADLESS=ON on macOS/Linux:

```sh
cmake --build BUILD_DIR --target nemi_community_llm_host -j
BUILD_DIR/nemi_community_llm_host --live /absolute/path/rules-llm.json /absolute/path/maps/gather.json /private/path/fresh-spool /absolute/path/community.rpl 3000
```

In another terminal, after the host prints its spool path:

```sh
python3 tools/ai-llm-ollama-worker.py --spool /private/path/fresh-spool --model YOUR_INSTALLED_LOCAL_MODEL --timeout 20
```

After the run, use the same binary and original exact authored files:

```sh
BUILD_DIR/nemi_community_llm_host --replay /absolute/path/community.rpl
```

The host paces only the waiting speaker's simulated deadline at 20 Hz and runs other periods without pacing. It is a standalone local demonstration with no socket listener and no command sink. Model startup should precede the run. The existing worker supports one structured choice, not arbitrary dialogue text. If unavailable, stale or abstaining, local Dialogue chooses; other NPCs continue normally. No actual run or replay verification yet. General authenticated network/server ingress, strategy advice, generated text, UI and provider performance remain pending.

### Optional strategy advice (stage 6e3)
Stage 6e3 source: opt-in LLM strategy requests run during an already accepted GOAP gather trip without blocking gameplay. Authorized historical firsthand success/failure counts and curiosity inform a choice between two authored resource preferences. A recorded reply may cache a model-bound, expiring advisory preference for a later unscored trip; it can only select a current validated Creativity plan and never overrides Evolution trials or GameCore admission. Dialogue takes precedence over pending strategy; both share the existing per-actor bridge and monotonic request sequence. Local headless host routes both catalogs; network host and acceptance pending.
Set `nativeModules[0].config.community.llmStrategyTicks` to 600 in a separate authored rules copy to enable strategy advice. Default is zero. The fixed first speaker must use creative definition 4; existing llmReplyTicks independently enables dialogue. Both use the same 128-credit cap. Only a known, externally approved two-node choice vocabulary is exported. Strategy request lifetime is 1–1200 simulated ticks; accepted preference expires after 3600 ticks. A request still pending when the trip ends or dialogue begins is cancelled. Local host paces pending inference at 20 Hz outside the simulation; a moving worker continues normally. No request waits for the model before movement or resource delivery. The host command stream records replies; replay uses no provider. No live execution or measured benefit yet.

### Runtime community presentation (stage 6f1)
Stage 6f1 source: existing native inspectComponents hook publishes actual gather progress and reservations, SOCIETY directed contacts and topic masks, historical evidence provenance, completed Creativity sequence counts, bounded LLM preference metadata and depot members plus committed QuestLog/NarrativeState. Existing Studio Runtime panel displays compact read-only community cards with generation-safe navigation, quest progress, authored dialogue labels and confirmed choice ticks. Generic Living World diagnostics gain trait/affect and Evolution progress/fitness bars. No separate simulation, new IPC or remote telemetry. Acceptance deferred.
Open the Gather Lab with its compiled native module in Studio, start the local match, and choose a worker or depot in Runtime. Worker cards show accepted versus delivered trips, reservations, directed contacts and trust, retained firsthand/relayed evidence, confirmed creative sequences, and optional cached strategy preference. The depot shows actual member progress, quest objectives/journal, entered narrative lines and committed choice ticks. Use entity buttons to navigate in the same live epoch. Generic AI diagnostics separately show memory, personality, affect, proposals, culture and evolution. The narrative labels are authored presentation strings, not LLM-generated text. The contact display is a list of directed edges, not a full network graph. This is read-only developer inspection, not player-visible dialogue, a standalone dashboard, or a published playable web build. Native, TypeScript, Vite and visual acceptance NOT RUN.

### In-world spectator presentation (stage 6f2)
Stage 6f2 source: authored spectator HUD uses an explicit bounded viewer-authorized native view snapshot, independent of the privileged Runtime Inspector. Existing view Lua/RmlUi renders projected worker labels, actual order/delivery counters, dominant current affect, entered/committed narrative speech labels, directed trust links, quest and evolution status and a six-entry timeline of confirmed owner events. No new gameplay state, network replication, or secondary simulation. Desktop client source only; build and visual acceptance deferred.
Build the existing project-native client with NEMI_CONTENT_DIR pointing to this demo, then start the Gather laboratory map as observer seat 1. The rules opt into scripts/view/community.fdg and its ui/hud/community.rml. The HUD disappears if the expected live visible cast cannot be resolved. Worker labels follow view.visual_position and view.to_screen; social links use the existing client triangle canvas and can be toggled. The panel combines actual deliveries, quest counters, current generation/trial fitness and recent committed deposit, quest and dialogue events. Dialogue bubbles display fixed authored English labels on the first worker, during the entered review scene or within 80 ticks of a committed choice. All UI is presentation only. The client canvas path may not render in the editor Game viewport; inspect the actual client for acceptance. No screenshot or playable web build generated; no mobile layout, localization, overlap or performance verification. The local headless LLM host does not render this HUD. Default LLM remains disabled.

### Dedicated lockstep server LLM extension (stage 6g1)
Stage 6g1 source: optional server-owned system input producer in the existing lockstep relay, with a reserved system command type, confirmed-only reference simulation, bounded catch-up, and canonical command history routing. Dedicated Gather Lab server extension runs the existing LLM host pump and private spool outside simulation, admits only the authored match/content and fixed speaker, and locks the starting scripted bot slot against peer commands. Reference checksum mismatch or producer failure disables external advice. No new wire protocol; clients and replays use recorded commands without model calls. This is server-authoritative advice ingress, not a fully authoritative thin-client world server. Acceptance deferred.
Build a project-native `nemi_server` with `NEMI_BUILD_SERVER=ON` and `NEMI_CONTENT_DIR` pointing to Gather Lab. Use a dedicated server config whose `games` map contains only `org.aiverse.universal_ai.gather` and a nonempty `replays` directory. The exact server and client authored rules must enable `llmReplyTicks` and/or `llmStrategyTicks`; default remains zero. Set `community-llm.json` to `{"spoolParent":"/absolute/private/existing-directory"}` (owner-only permissions). Start:

```sh
BUILD_DIR/nemi_server --config server.json --extension community-llm=community-llm.json
```

Start a match on `maps/gather.json`, seat 1 human and seat 2 bot, 20 Hz. After the server prints the fresh room spool path, start the existing Ollama worker in a separate process:

```sh
python3 tools/ai-llm-ollama-worker.py --spool /absolute/private/existing-directory/room-N --model YOUR_INSTALLED_LOCAL_MODEL --timeout 20
```

The extension supports one reference match at a time, max 6000 observed ticks, one outstanding spool job, at most eight catch-up reference steps per relay update and 256 cached checksum checkpoints. It uses exact data hashes, existing secure/normal match admission and the existing confirmed command stream. Gather uses 0x7ffd for new replies. LiveEdit retains 0x7ffe. The local Gather replay reader accepts older recordings with well-formed 0x7ffe replies as historical no-ops and rejects mixed command types. Peer input frames cannot submit 0x7ffd or player-zero commands; the scripted bot seat is protected once the producer starts. If an eligible match cannot start the producer, it falls back to original relay behavior and autonomous AI. Provider failure, reference step failure, or a reported checksum mismatch disables further advice; this can be triggered by an incorrect peer checksum (availability tradeoff, not authority to generate advice). The reference simulation is a bounded extra CPU cost; filesystem I/O and model work are outside ECS, but host polling and reference stepping occur on the server thread. No inference waits or sleeps in that thread. The lockstep relay still determines confirmed input and existing replay/arbiter behavior; it does not gain authoritative thin-client replication. No network test, security audit, real provider execution or performance measurement has been run.
