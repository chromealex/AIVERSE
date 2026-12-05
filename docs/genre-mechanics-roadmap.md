# Cross-genre mechanics: proposed library roadmap

Status: all four steps of the suggested sequence have a first implementation (see the lines below and
[mechanics-packages.md](mechanics-packages.md)). The packages are library policies with tests and executable examples; wiring
them into the FPS/RTS modules and editor workflows is separate work. Items in the table not named below stay proposed.
Genre bot policies: a first slice (melee/shooter bots, squad roles, objective choice) is the `action-bots` package
([mechanics-packages.md](mechanics-packages.md#action-bots-action-bots-010)); race and sports bots ship with vehicle-controllers/sports-rules, turn and card bots with cards-turns-bots, the puzzle bot with puzzle-solvers and the colony planner with settlement-production.
Narrative and social scenes: relationships, knowledge, consequences, cue requests, barks and visual-novel helpers are in
`narrative-graphs` 0.2.0 ([mechanics-packages.md](mechanics-packages.md#narrative-scenes-narrative-graphs-020)); cue playback belongs to cinematic owners.
Physical interaction: kinematic carry/throw, push/pull, ropes, doors, moving platforms and breakables are the
`physical-interactions` package ([mechanics-packages.md](mechanics-packages.md#physical-interactions-physical-interactions-010));
those policies are authoritative and Box3D stays presentation-only for them.
Puzzle solvers: match-3, flood/connectivity, sliding/packing, Sokoban rules, constraint checking, solvable shuffles,
hints and a puzzle bot are the `puzzle-solvers` package ([mechanics-packages.md](mechanics-packages.md#puzzle-solvers-puzzle-solvers-010)).
Cards and turn strategy: card rules with stacks and hidden information (`card-games`), tactical grids with AP,
initiative, cover, overwatch and WeGo (`tactics-grid`) and their card/turn bots (`cards-turns-bots`) are implemented
([mechanics-packages.md](mechanics-packages.md#cards-and-turn-strategy-card-games-010-tactics-grid-010-cards-turns-bots-010)).
Vehicles and sports (step 4 batch): wheeled/tracked/hover/flight controllers, damage zones, seats, race positions and the race bot are
`vehicle-controllers`; ball rules, formations and the positioning bot are `sports-rules`, both with an executable example
([mechanics-packages.md](mechanics-packages.md#vehicles-vehicle-controllers-020)). Whole races (grid, countdown, phases, results) are the race
session of `vehicle-controllers`; any project with cars gets them from a map `"race"` block (docs/races.md, `templates/racing`).
Settlement/production and survival/ecology: needs, schedules, jobs, recipes, hauling, power/fluid graphs, disasters and a colony
planner bot are `settlement-production`; body model, weather modifiers, ecosystems, animal behavior and resource renewal are
`survival-ecology` ([mechanics-packages.md](mechanics-packages.md#settlement-and-production-settlement-production-010)), with the executable
20-day example `examples/libraries/mechanics/production-survival`.
Audit each area against the current engine modules and libraries/catalog.json before implementing.
The engine is expanding across genres; shared mechanics should have one owner and genre presets.
Existing attributes, statuses, abilities, inventory, progression, interactions, meta economy,
construction and AI packages should be extended or composed where applicable.

| Library group | Mechanics to expose | Genres and example presets |
|---|---|---|
| Character locomotion | Ground/air movement, acceleration, coyote time, input buffering, slopes, ledges, ladders, swimming, climbing, mantle | FPS/TPS, platformer, adventure, action RPG |
| Combat actions | Wind-up/active/recovery phases, hitboxes/hurtboxes, combo branching, cancel windows, dodge invulnerability, parry/block, stagger, lock-on | Fighting, beat-em-up, soulslike, action RPG |
| Weapons and ballistics | Recoil/spread, projectiles, penetration/ricochet, explosions, ammo feeds, charge modes, attachments, ballistic aiming | FPS/TPS, arena shooter, artillery, vehicle combat |
| Vehicles | Wheeled/tracked/hover/flight controllers, gears, traction, damage zones, seats, entering/exiting, checkpoints, race positions | Racing, transport simulation, open world, flight |
| Physical interaction | Pick/carry/throw, push/pull, ropes/joints, doors, moving platforms, breakable objects | Puzzle, immersive sim, platformer, survival |
| Stealth and senses | Sight/hearing/footprints, suspicion and alert propagation, searches, disguises, noise budgets, hiding | Stealth, horror, immersive sim, action |
| Narrative and social scenes | Dialogue graph, conditions, choices, relationships, facts/knowledge, branching consequences, cinematic cues | Interactive movie, adventure, visual novel, RPG |
| Match and objective rules | Rounds, capture/hold, payload, elimination, extraction, bomb/defuse, checkpoints, overtime, spectator transitions | Shooter, MOBA, sports, racing, co-op |
| Sports | Ball possession, passes/shots, interception, goal/field rules, periods, fouls, team formations | Football, basketball, hockey, arcade sports |
| Puzzle solvers | Match-3/cascades, flood fill/connectivity, sliding/packing, Sokoban rules, constraint checking, shuffle solvability and hints | Casual puzzle, logic games, escape room |
| Cards and board games | Deck/discard, draw/mulligan, legal action generation, phases, effect stack, hidden information, rule variants | CCG/deckbuilder, board game, auto-battler |
| Turn strategy | Action points, initiative, cover/flanking, hex/grid movement, line-of-fire previews, reservations and simultaneous resolution | Tactical RPG, turn-based strategy, 4X |
| Settlement and production | Needs, schedules, job preferences, production recipes, transport networks, power/fluid graphs, disaster response | Colony sim, city builder, factory/logistics |
| Survival and ecology | Temperature/wetness, hunger/thirst, shelter, weather influence, ecosystems, animal behavior, resource renewal | Survival, life sim, colony, open world |
| Procedural encounters | Rooms/dungeons, biome/spawn constraints, encounter budgets, difficulty director, fairness checks, seeded runs | Roguelike, ARPG, survival, strategy |
| Rhythm and timing | Beat maps, timing windows, input judgement, combos, tempo changes, latency calibration | Rhythm, musical runner, timing mini-games |
| Cinematic gameplay | Time scaling domains, dialogue/animation synchronization, QTE, interaction staging, checkpoints around scenes | Interactive movie, adventure, story action |
| Genre bot policies | Squad/team roles, melee spacing, race overtaking, sports positioning, turn planning, card evaluation, puzzle solving | Policies built on shared sensing/navigation/decisions |

## Implementation contract

Deliver C++ runtime API + configurable validated data + a real native consumer + targeted AI recipe
+ catalog entry/AGENTS guidance + tests. Add a small executable gameplay example when behavior needs
integration evidence. Expose mechanics independently of genre labels. Keep authoritative simulation,
presentation, host services and offline tools separate. Route player/bot requests through the same
validation and commands. Include all outcome-affecting state in save/hash/rollback.

For continuous physics and authored animation, specify the determinism/network model explicitly:
Fixed/integer simulation policy does not by itself make an external physics backend deterministic.
Rhythm judgement uses recorded authoritative input timestamps; device/audio timing remains a host concern.
Do not extend this roadmap into engine code until the requested batch is selected.

## Suggested sequence

1. Character locomotion, combat actions and weapons: broadest reuse across playable action genres.
2. Match rules, senses and genre bot adapters: common gameplay structure and testable opponents.
3. Narrative/cinematic and physical interaction: supports story games and immersive puzzles.
4. Vehicles/sports, cards/turns, production/survival and puzzle solvers as focused batches with real examples.

## Active world feature: Caverns Stage54p (2026-11-24)

IN PROGRESS — planetary chart cut/collar preflight on the existing Caverns owner. Use the exact authored coarse body triangles, preserve the solid preview until the matching volume is published, and report rejected cuts. Acceptance: unchanged MapDoc schema, shared cut planner, bounded inputs, no extra gameplay/renderer authority, revision-aware diagnostics, targeted regression tests and a separate handoff. GPU paired publication, full chart LOD, globe picking and game authority loading remain separate follow-up work. Native/Mac and frontend validation pending.

### Stage54q — IN PROGRESS

Connect the certified coarse chart cut to the existing exact collar owner and stage the replacement surface in Studio. Acceptance: a single immutable refined chart plan, Q16 grid and exterior boundary certificate, bounded demand restored on refusal, revision-safe same-frame draw selection, original solid surface on failure, no new physics or gameplay owner. Register regression source in the existing Studio test target. Native GPU/CPU and frontend acceptance remains pending.

### Stage54r — IN PROGRESS

Full bounded local chart volume, preserving non-rim slots during paired preview. Acceptance: chart-covering <=64 slot lattice with bounded presentation field, camera-distance per-slot LOD with hysteresis, exact rim slots forced to finest LOD, complete same-revision chart batch and conservative finest-lattice fallback on incompatible contours. No new authority, no gameplay field change; regression source and handoff required. Native/hardware acceptance pending.

### Stage54s — IN PROGRESS

Versioned multi-region planetary MapDoc, stable region IDs and explicit v1 migration, non-overlap across cube faces, region-scoped edit/readback and Studio selection with a single active chart owner (shared 64-slot preview budget). Acceptance: independent volumes and revisions, no stale cross-region brush writes, lossless save/undo and invalid edit refusal. Simultaneous same-body native cut publication is a separate runtime stage; do not imply it is supported. Native and frontend validation pending.

### Stage54t — IN PROGRESS

Native Studio single-body globe overview using bounded authored coarse surface triangles and the existing camera/Renderer3D. Acceptance: rotate/zoom, nearest hit against the exact displayed overview triangles, canonical cube-sphere anchor conversion, region selection and creation through existing validated Workspace operations, revision/project/map fences and local brush disabled in globe coordinates. Overview may downsample high-resolution bodies; full native CDLOD and runtime physics are separate. Register regression source and handoff; hardware/frontend QA pending.

### Stage54u1 — IN PROGRESS

Load v1/v2 planetary regions into one persistent ECS region-set resource using the actual immutable gameplay Surface. Share existing stamp transaction logic, validate stable IDs/anchors and conservative same-body separation, retain independent revisions, expose native freeze/edit API, and load from the standard planetary GameCore setup. Acceptance: bounded canonical archive and staged save validator, no editor/GPU dependency, no competing flat authority, deterministic state/hash/rollback via PersistentEcs. Physical publication and aggregate renderer leaf ownership are subsequent 54u slices, not asserted by loading alone. Native QA pending.

### Stage54u2 — IN PROGRESS

One complete body-level cut transaction over disjoint chart leaf sets. Acceptance: stable region-qualified slots, common surface epoch/revision, exact combined exterior/rim certificate, aggregate surface/volume/triangle budgets, current-epoch fencing, shared native owner and a single existing renderer publication. Preserve legacy single-chart API, reject conflicting leaf ownership and collider ranges before installation. Automatic GameCore physics/streaming demand remains later work. Native QA pending.

### Stage54u3 — IN PROGRESS

Native planet leaf baseline collision ownership in existing Box3D and SpatialWorld, exact renderer-captured original triangles, disjoint host-reserved ID namespace and explicit exclusion proof. Publish baseline before accepting cut; retire baseline exactly once on native cut commit, restore before reopening readers on close, quarantine irreversible failures. Standard spherical GameCore has grid movement rather than an existing Box3D planetary owner, so automatic actor locomotion and runtime demand remain separate integration work. Register real scene regression; native QA pending.

### Stage54u4a — IN PROGRESS

Deterministic body-local observer demand with hysteresis and pins, global bounded region/slot budget; immutable ECS snapshots and rollback-safe candidate identity; reuse existing stream worker tickets and exact native collar helpers to prepare a full body candidate. No clipped preview fields in gameplay; refuse incomplete exterior/shaft geometry. Host collision binding activation and safe baseline coverage transfer remain 54u4b. Native QA pending.

### Stage54u4b — IN PROGRESS

Genre-independent native host frame coordinator for planetary demand, shared builder and collision binding, exact source/epoch checks, explicit nav/GI hooks and actual host exclusion. Preserve old coherent cohort during rebuild; close/restore and release only under host proof of no occupied volume and safe baseline coverage. Bound pending jobs and resident cohorts; fail closed on pin/budget conflicts. Native API and example/test source, no automatic legacy motor conversion; no claim of tested traversal until native QA.

### Stage54v1 — IN PROGRESS

Use PHYSIS gravityAt as the sole field policy; expose exact local tangent motion frame and native residency admission; extend the existing Box3D character solver with a gravity-oriented query basis, preserving flat defaults and proxy orientation, and adapt existing Fixed locomotion policy without new position writers. Zero gravity rejects grounded motor and routes to existing host free-flight policy. Regression source for tilted/ceiling support, jump and PHYSIS radial fields; native QA pending. No default legacy host migration.

### Stage54v2a — IN PROGRESS

Bind immutable planetary navigation sources to the actual complete volume cohort and current native publication, not the chart extent alone. Share existing SDF provider and solver APIs; sample NEREID in simulation-anchor coordinates and require explicit PHYSIS cell mapping for planetary environment costs. Preserve conservative chart-Y support until oriented clearance and solver acceptance are implemented. Acceptance: region/native/source/environment epoch fences, bounded coverage, rejection outside actual lattice, no live ECS capture by worker callbacks, flat compatibility and registered regression source. Native QA pending.

### Stage54v2b — IN PROGRESS

Extend the shared SDF provider with deterministic gravity-oriented ground clearance, support, swept residency and step checks; preserve flat defaults and use existing graph algorithms. Restrict existing chart-Y NavMesh to compatible samples and validate all native/resident route segments, including projections. Fence native mesh caches by immutable provider identity across regions. Add registered fixtures for floor/wall/ceiling/zero gravity and invalid routes. Native QA pending; no arbitrary-gravity 2.5D mesh or host migration claimed.

### Stage54v2c1 — IN PROGRESS

Extend shared motor-neutral ECS navigation to resolve a scoped immutable provider per entity and persist stable region ID separately, preserving flat schemas. Search and steering use matching scope and canonical SDF/environment epochs; native residency remains a separate host admission fence, never a process-local lockstep epoch. Provide deterministic planetary region source capture and chart position/goal adapters. Test source for same-revision region separation and shared graph solvers. Native host commit/GI integration and QA remain follow-up.

### Stage54v2c2 — IN PROGRESS

Optional native committed navigation lease set owned by each existing planetary body cohort; stage complete region set from frozen authoritative environment before native commit, expose only after all-owner success, abort/retire/rollback revoke stale access. Environment-only refresh atomically replaces leases without rebuilding collision, with explicit canonical environment epoch and immutable mappings. Existing host GI hooks remain mandatory. Add native motor admission adapter and fixture source; keep persistent lockstep paths separate. Native QA pending.

### Stage54v2c3a — IN PROGRESS

Derive canonical navigation environment revisions from actual frozen PHYSIS gravity/traction and NEREID water/flood/sphere state, with persistent deterministic monotonic change tracking, explicit policy version and simulation wave time. Use the actual PHYSIS grid projection and existing NEREID sphere sampling. Register a shared fixed-tick capture before scoped repath/steering and reuse unchanged providers. Native input callback reads the same committed environment state. Acceptance: static state does not churn revisions; relevant changes/restore invalidate; no native epoch in lockstep, no second environment or motor owner. Real host/native QA remains pending.

### Stage54v2c3b — IN PROGRESS

Native Box3D host adapter consumes only admitted region-scoped steering against the current canonical environment lease, reuses existing oriented character motor and proxy, and leaves the single scene step to the host. Add a fixed-tick native Simulation fixture for canonical capture, scoped route, environment change, persistence and rollback, with actual PHYSIS/NEREID owner schemas. Default GameCore migration and full native GPU/GI transaction QA remain separate.

### Stage55a — IN PROGRESS

Restore CTest coverage of the existing Caverns fixtures, explicitly enable optional Box3D in the acceptance build, and run the existing unified runner plus native Studio/MCP and frontend checks. Record exact commit, configuration, inventory and logs. CPU/contract tests do not certify live GPU/GI publication or playable traversal; those need separate native evidence. No merge until acceptance.

### Stage56a — IN PROGRESS

Connect planetary native cohort publication to the actual shared GiGeometryScene and existing CPU/GPU GI target. Stage an isolated copy of the shared scene; require host-reserved volume IDs, exact existing baseline leaf IDs and one GI-space projection; validate baseline triangle identity, replace rather than overlay, restore original materials/triangles on retire, fence stale snapshots and refuse unowned collisions. Publish only in the existing exclusive native barrier. Prepare retirement before irreversible native teardown. Managed ECS navigation leases remain owned by the runtime; actual host wiring, moving-body/rebase lifecycle and live GPU QA remain later stages. No new authored schema.

### Stage56b — IN PROGRESS

Compose the existing planetary runtime, canonical ECS environment and GI publication into one optional native host lifecycle. Bind actual existing Scene, SpatialWorld, GameView, GI scene and CPU/GPU target, retain explicit external owner proofs, and install restore notification without storing native handles in ECS. Gate frame publication on target readiness, refresh native environment leases at the actual motor boundary, and suppress stale GI after restore or irreversible failures. No automatic creation of a second Scene or migration of grid-based GameCore. Native game-specific host adoption and actual baseline GI source ownership remain required.

### Stage56c — IN PROGRESS (GI coordinate transaction)

Retain exact body-space triangle/material sources for leased cut, volume and original leaves. Reproject active GI cohorts atomically with the existing scene/target at the exclusive frame barrier, including host-supplied nonleased chunk coordinate mapping. Force full GI invalidation; refuse stale scene, invalid projection and unavailable fences without advancing the projection. Preserve collision/navigation native revision and ECS state. Host must supply frozen transforms and coordinate nongeometry GI inputs before presentation. Source regression: target refusal, moved cut, restored moved baseline and unrelated chunk mapping. Default native host adoption and real GPU/Mac acceptance remain separate.

### Stage56d — IN PROGRESS (native baseline source and frame adapter)

Connect the actual PlanetRenderer leaf capture to the existing native GI scene before cave publication. Opt-in host proofs reserve exact disjoint leaf IDs and material source; never overwrite external geometry or fabricate ownership. Baseline target refusal remains retryable before native commit. Capture the existing SphereViewFrame and PlanetWorld body centers by value for GI projection, provide old/new frame mapping for other registered producers. Keep native simulation anchors unchanged. Default client has no authoritative native planetary physics owner; no automatic adoption or live acceptance claimed.

### Stage56e — IN PROGRESS (native volumetric locomotion)

Expose an oriented 3D velocity sweep through the existing Box3D character query/plane solver, without ground snap or duplicate gravity. Admit swimming and flying route intents only against the current committed region/environment lease; sweep the same existing proxy, validate SDF segment and commit once. Swimming uses existing fixed LocomotionModes policy and actual NEREID immersion in the PHYSIS frame. Flight accepts the existing host motor's proposed velocity under route speed limits; zero gravity uses the chart frame. No extra simulation tick, second position owner or new schema. Surface transitions and default playable host integration remain separate.

### Stage57a — IN PROGRESS (portal and traversal handoff)

Add opt-in persisted cave occupancy and pending mouth transition distinct from route intent. Pin occupied and requested charts independent of route arrival/cancel, validate the actually committed cut rim and current native/environment lease at transition, require the existing collision owner's swept-crossing/exterior-coverage proof and authoritative position readback, then switch route scope without writing positions. Support in-chart traversal change through the existing provider and route assignment; retain pins on refusal or interrupted transition. No second motor, no native revision in persistence. Native host consumes automatic pins. Actual exterior motor integration, live traversals and acceptance remain pending.

### Stage57b — IN PROGRESS (multi-tick native crossing)

Extend optional persisted travel state with a crossing/clearance phase and monotonic movement receipt tick. Derive approach and clearance guidance from the exact committed rim; require the existing motor's real swept segment, exterior/cave coverage and whole-capsule side classification each tick. Keep the pending region pinned until destination-side clearance and legal interior landing; do not change the route or position during approach or partial crossing. Handle return through the rim and safe cancellation, revalidate current SDF after restore; no process-local native epochs in saved data. Explicit schema v2, no old-save compatibility claim. Native host example and source regressions; live acceptance later.

### Stage57c — IN PROGRESS (staged native crossing and feasible mode selection)

Select supported traversal from the current committed provider, PHYSIS support, NEREID immersion and explicit project capabilities; preserve swimming hysteresis and do not grant flight. Stage the existing oriented character/velocity sweep before publishing proxy or receipt, require genuine host exterior/cave coverage for the swept envelope, classify actual capsule clearance and commit only after admission. Quarantine if an irreversible native/ECS publication fails. No extra Scene step or new saved state. Native project adoption and live QA remain separate.

### Stage58a — IN PROGRESS (single native motor dispatch)

Bind existing Simulation and Box3D Scene identities to native host dispatch. Once per actual physics tick/entity/proxy, select exterior, crossing or occupied interior; use committed environment/navigation leases, optional capability-based mode change and canonical repath, existing motor/velocity policy, and exactly one host position publication. Duplicate attempts, wrong owners and stale restoration reject; irreversible failures quarantine. Integrate dispatch in the native example with no additional ECS motor or physics step. Actual runnable planet host with exterior coverage and GI target remains a subsequent bounded stage; no live QA claim.

### Stage58b — IN PROGRESS (exterior collision leaf ownership)

Reuse the existing baseline collision stage for exact PlanetRenderer leaves in the same Box3D/SpatialWorld and reserved ID pool. Transfer live solid leaf entries (not rebuilt colliders) between exterior registry and cave cohort at the exclusive owner barrier; transfer restored baseline back on retirement. Validate source geometry, revision, disjoint leaf/cell ownership and shared scene identity; refuse absent coverage and keep loaned IDs until return. Expose bounded leaf residency and real owner checks for project coverage policy. No independent simulation, no automatic global collision coverage claim. Native example and regression sources; runnable world and acceptance remain next.

### Stage58c — IN PROGRESS (runnable native chamber example)

Add opt-in desktop executable using actual shared Surface, PlanetRenderer/GameView, Simulation/PHYSIS/NEREID schemas, Box3D, SpatialWorld, exterior baseline registry, GiGeometryScene and CPU GI bridge. Bounded authored chamber and scripted native flight route; real resident leaf/volume IDs and no duplicate motor or Scene step. Fixed render frame to avoid continuous GI resets in this first example; draw through existing cave callback. Fail closed on owner refusal/recovery, explicit shutdown. Source-only until built/run; open-mouth traversal, moving frame, swim, restore and full coverage selection remain Stage58d and acceptance.

### Stage58d1 — IN PROGRESS (native portal and swim scenarios)

Extend opt-in planet demo with explicit shaft entry, canonical interior route and exit, and separate submerged chamber traversal using existing NEREID and locomotion. Keep one native dispatcher, persistent scenario phase and motion state, actual accepted rim and live coverage checks. Conservative swept-envelope proof restricted to known local patch and chart bounds. No simulated success or teleport at crossings; source only until real acceptance. Moving frame and native restore follow.

### Stage58d2 — IN PROGRESS (orbital presentation and floating-origin scenario)

Add opt-in moving planet demo with real Surface parent/orbit, one frozen LENS render/GI frame per publication, discrete rebases under actual native exclusion, coherent lights and focus. Remap unleased baseline vertices directly from canonical fixed body positions, rejecting ambiguous/missing identity instead of accumulating drift. Preserve ECS checksum, native physics tick and SpatialWorld mutation across presentation changes. Bounded CPU GI lattice and full invalidation per rebase; no claim of continuous scrolling or live acceptance. Restore scenario follows.

### Stage58d3 — IN PROGRESS (synchronized native checkpoint)

Bounded native demo checkpoint joins Simulation serialization with exact airborne controller state, real proxy orientation and entity/tick/checksum identity; no saved native handles. Restore only outside readers and after actual physics step; validate payload, restore ECS and reapply one kinematic proxy, invalidate native generations/steering, block admission until owner proof and rebuilt coverage. Add scripted save/advance/restore smoke including pending portal receipt and swimmer state. Restore render frame from saved simulation tick via exact GI reprojection. Dynamic body/ground support restoration is outside this bounded example; no live acceptance until built/run.

### Stage59a — IN PROGRESS (native acceptance wiring)

Register optional desktop native demo smoke tests in CTest; exercise chamber, portal, swim, orbit and restore, require explicit scenario and teardown markers and a nonzero failure for premature exit. Enable the demo and smoke matrix in existing Caverns CI with software GL/Xvfb; keep native and Studio artifacts. Add Mac launcher and source fixes identified during review. No success until actual CI/merged-tree Mac evidence; main untouched.
Resource HUD (#131), in progress: allow a project to set each resource label format.

Selection outlines (#174), in progress: let projects disable selection and hover silhouettes independently of authored overlays.

Camera edge scrolling (#128), in progress: configurable desktop pointer zone, dwell time and speed.

Camera projection (#175), in progress: support an authored design aspect and matching pointer projection on any viewport size.

Build placement feedback (#167), in progress: check the immediate construction charge when the player chooses a building.

Repeated selection audio (#169), in progress: unit-specific cue, repeat count and timing window for explicit selection clicks.

Game FX budgets (#152), in progress: configure combat events per frame and particle capacity by quality tier; expose skipped events for tuning.

#171 — configurable hit feedback on unit models. Carry authored strength, duration and colour through the existing model renderer, with a per-entity intensity multiplier in view scripting.

#173 — paint a flat map overview in game or map data and composite existing fog, scene marks and camera framing over it.

#172 and #179 — keyboard shortcuts for production actions, named command keys and view-script HUD handlers.

#170 — HUD click classes, error feedback, map pings and rally orders through the existing game audio bank.

#168 — positional script voice handles and per-type construction loops with visibility and match-lifetime cleanup.

#158 — durable-in-match message history, per-message lifetime and project style classes in the HUD.

#161 — in-match chat enters the ordered simulation command stream, drives script handlers and appears in match history.

#162 — authoritative slot controller state, persisted in snapshots and saves; server control transitions recorded in confirmed input and observable by Lua.

#129 — project-configured unit selection shortcut adjoining the minimap, with repeat press to focus.

#157 — typed HUD selection rows and local view-script selection handles.

#130 — Play authored model effect anchors in the primary client particle pass and retire missing emitters.

#145 — Drive looping particles from visible holders’ active ECS statuses.

#151 — Expose script-owned particle handles and entity attachment to view Lua.

#150 — Preserve chain endpoints at impact and resolve ability/effect-specific two-point FX.

#156 — Main-camera shake reuses the LENS noise sampler, driven by visible confirmed events or presentation Lua.

#159 — Display project cursor images, hotspots and animated states across desktop and browser clients.

#160 — Add authored command-card cells and nested selection-specific pages to the normal HUD.

#164 — Local single-player match slots and a replay viewer using the simulation snapshot, bot state and native replay timeline.

#163 — Start an embedded lockstep relay from the native lobby and discover matching games on the local network.

#127 — Bind the selected unit to the existing GamePortrait renderer and RmlUi dynamic image path.

#144 — Animated model effects use the shared FX instance lifetime, native model assets, skeletal clips and material tracks.

#125 Campaign first-person encounter in progress. Reuse possession commands and CameraLook. Campaign results, wounds, perception and integrated acceptance pending.

## Universal AI block — IN PROGRESS (2026-12-04)

Owner: shared behavior library and opt-in ECS systems, never a genre module. Extend existing FSM, utility, perception, navigation, tasks and reservation owners. Deliver in stages: (1) deterministic BT, GOAP, HTN and blackboard policies; (2) smart-object reservations, EQS and influence maps; (3) director/adaptive policy, social knowledge, negotiation and bounded offline learning; (4) typed ECS state, explicit scheduling and commands, JSON validation, Studio/MCP graph authoring, two independent native consumers, rollback/replay and platform acceptance. No main integration until the complete block and merged-tree Mac quick gate pass. Manifest: [universal-ai](features/universal-ai.json).

2026-12-04 stage 2: bounded Blackboard, Smart Objects, EQS and Influence Maps pure policies and optional native ECS adapters implemented. Focused exact-source Linux tests pass; native, provider, Studio/MCP, global budgets and Mac acceptance remain NOT RUN. Next: director/adaptive policies, SOCIETY/diplomacy adapters, frozen learning weights, then full runtime authoring/validation.

2026-12-04 stage 3: all twelve Universal AI capability areas now have bounded first policy implementations (behavior 0.5.0). Added director/adaptive, SOCIETY-backed social actions, owner-valued negotiation and deterministic offline imitation/frozen inference, with opt-in native ECS schemas and fixtures. Focused exact-source Linux tests pass. Do not mark the AI block complete: native runtime and combined gameplay, graph/data/Studio/MCP, global budgets, command lifecycle, training data tools and Mac merged-tree gate remain open. Next stage: unified planning/BT/HTN runtime binding and scheduler.

2026-12-04 stage 4: unified GOAP/HTN/BT planning system, deterministic recurring-credit scheduling and persistent revision dispatch gate (behavior 0.6.0) implemented. Focused exact-source Linux tests pass; native fixtures remain NOT RUN. Next: strict authored JSON/graph definitions and offline model IO, real gameplay owner bindings, extend admission to other AI proposal channels, Studio/MCP and complete acceptance. No main merge until whole block passes.

2026-12-04 stage 5: strict authored planning/graph JSON, director/EQS tuning, frozen model/dataset import and canonical export, deterministic offline training CLI, schema fragments and native usage examples added (behavior 0.7.0). Exact-blob Python schema preflight passed five positive and sixteen negative cases; native C++ authoring/CLI/runtime CTests remain NOT RUN. Next: all-channel intent admission and scheduling, owner bindings, Studio/MCP graph authoring and full acceptance. No main integration before the entire AI block passes.

2026-12-04 stage 6: optional shared seven-channel budget, one common action gate, PerceptionMemory adapter, scoped Smart Object reservation cleanup and accepted-command training capture added (behavior 0.8.0). Focused admission/capture tests pass GCC, Clang and ASan/UBSan on exact committed blobs. Native all-channel and context fixtures are registered, NOT RUN. Next: authored shared-budget/recording settings, actual gameplay owner wiring and Studio/MCP graph authoring, integrated demonstrations and full acceptance. No main integration before the entire AI block passes.

2026-12-04 stage 7a: dedicated native AI graph authoring operations and Studio AI Graph panel source implemented. Shared GraphCanvas for GOAP/HTN/BT, native validation, draft editing and explicit guarded project asset saves. Isolated Node 5/5 and strict TS PASS. Full Studio build, MCP stdio/registry audit, saved-asset history, generic graph facade, authored shared-budget/recording settings, actual gameplay binding and Mac acceptance remain unfinished. No main integration until the complete AI block passes.

2026-12-04 stage 7b: behavior 0.9.0 authored shared-budget and opt-in capture settings, explicit native runtime setup, Studio settings controls and common AI graph facade added. Isolated Node 4/4 and strict TS PASS. Native settings/setup and common graph MCP regression registered, NOT RUN. Saved-asset history remains pending owner integration (no unsafe extension of manifest/rules journal). Remaining: richer GOAP/HTN visual editing, live diagnostics, production game host bindings and demo scenes, all native/editor acceptance and merged-tree Mac gate.

2026-12-04 stage 7c: visual GOAP action/fact and HTN method/root/subtask editing, existing Runtime Inspector AI owner-state diagnostics (behavior 0.10.0) added. Isolated three Studio adapter suites 13/13 PASS, strict TS PASS. Native checksum-neutral diagnostics fixture registered via existing shared-channel test but NOT RUN. Saved graph history, graph-linked live debugging, actual gameplay bindings/demos and full native/Studio/MCP/Mac acceptance remain open. No main integration before whole block passes.

2026-12-04 stage 8a (planned): opt-in native GameCore movement demonstration using the same authored GOAP/HTN/BT definitions, persistent ECS task progress, shared credit grants, actual order admission/read-back and real movement. No simulation-internal network submission, no replacement of existing movement owner. Add native deterministic replay/save/COW regression and project package; production owner integrations and full acceptance remain open.

2026-12-04 stage 8a: native waypoint laboratory project and explicit GameCore movement command adapter added. GOAP/HTN/BT share a budget, existing movement owner and persistent task milestones; actual arrival advances facts. Isolated GCC/Clang/ASan+UBSan PASS (3 runs, two matching blobs). Registered real native GameCore movement/peer/save/COW regression NOT RUN. No verified playable build, screenshot or web demo. Other production owner bindings and release gates remain pending.

2026-12-04 stage 8b (planned): canonical reservation availability read API, capacity-aware smart slot ranking, current-tick perception sampling and owner query integration regression. Verify existing CI for prior HEAD; production encounter/diplomacy bindings remain pending until native acceptance is available.

2026-12-04 stage 8b: canonical reservation availability, capacity-aware smart discovery and fresh authorized perception/EQS adapters added (behavior 0.11.0, reservations 0.2.0). Focused GCC/Clang/ASan+UBSan PASS (3 binary runs, six matching blobs, 252 capacity parity combinations). Existing native context fixture extended for generation-safe discovery and contention, NOT RUN. Prior HEAD CI layer check PASS, remaining jobs cancelled. Next prioritize actual native compilation, production owner bindings and complete release gates; no main merge.

2026-12-04 stage 8c (planned): optional bounded rest in the canonical encounter ordinary-wave gate, project-authorized director cue delivery, and bilateral treaty-only quote/admission through existing diplomacy policy. Preserve boss schedule and economy ownership; no automatic spawn, money transfer or force-accept. Verify pure policies and register native owner tests; keep the release gate open.

2026-12-04 stage 8c: behavior 0.12.0 / boss-encounters 0.2.0 adds opt-in canonical ordinary-wave rest admission, native director cue event adapter, and bilateral treaty-only quote/revalidation/Propose adapter through existing diplomacy. Focused wave pacing GCC/Clang/ASan+UBSan PASS (3 binary runs, two matching blobs). Treaty policy and native owner delivery fixtures registered, NOT RUN. No automatic boss spawn or economy transfer; production content wiring, remaining native errors, saved asset history, live trace and full Mac release gate remain open.

2026-12-04 stage 9a (planned): route existing AI graph replacement through Studio's existing coordinated Asset History document transaction, persist exact AI asset fingerprints and support guarded undo/redo for replacements. Keep creation/headless saves explicitly outside this history until a reversible creation owner is available. Tests deferred by owner request.

2026-12-04 stage 9a: existing saved AI graph replacements now route through the optional native Studio Asset History publisher and coordinated existing-file journal. Exact byte history, retained graph fingerprints, undo/redo validation and UI reload/status added. First creation and standalone headless MCP writes remain outside the reversible owner; graph-linked execution tracing remains open. Tests deferred by owner request (NOT RUN). No main integration.

## Universal AI — Living World extension — IN PROGRESS (2026-12-05)
Stacked on Universal AI until PR #309 is accepted. Stage 1: personal episodic memory with bounded retention, provenance and deterministic recall; use existing Perception/SOCIETY owners for observations and shared knowledge. Stage 2: personality/motivation. Stage 3: shared group plans and roles. Stage 4: simulation LOD under existing shared budgets. All opt-in ECS, no genre split. Native persistence, Studio/MCP, examples and acceptance required before integration. Manifest: [ai-living-world](features/ai-living-world.json).

2026-12-05 Living World stage 2: personality traits, event-driven emotional state and memory-informed selection among owner-admitted goals. Existing needs, relationships and planners remain authoritative. Opt-in persistent ECS, deterministic integer policy, no live training or hidden world reads. In progress; native acceptance pending.

2026-12-05 Living World stage 3: group coordinator election with hysteresis, bounded role matching and revision-fenced shared advisory plans on the existing blackboard group entity. Task/slot ownership remains canonical; no duplicated membership or reservations. Native acceptance pending.

2026-12-05 Living World stage 4: optional AI decision cadence reuses world SimulationLodConfig and the existing shared-credit scheduler. Persistent grant history prevents missed phase starvation; owner-sampled distance and critical state, conservative hot fallback and promotion. No camera, no skipped gameplay lifecycle or duplicate scheduler. Runtime and performance acceptance pending.

2026-12-05 Living World stage 5a: pair memory/affect intake at an actual native command receipt barrier, reuse the existing waypoint demonstration and runtime inspection. Next bind motivation/group work to existing shared budget and planner. No release readiness until full acceptance.

2026-12-05 Living World stage 5b: extend the existing shared-credit scheduler with opt-in advisory motivation and group channels, retain old authored defaults, version the persisted shared budget and bind owner-approved motivation goals before the existing planner. No independent execution gate or task owner. Runtime acceptance pending.

2026-12-05 Living World stage 5c: opt-in waypoint GameCore lab uses group-assigned route lanes, motivation-selected goals and a real first-arrival barrier; canonical movement commands and observer-distance LOD. Existing standalone waypoint mode retained. Native acceptance pending.

2026-12-05 Living World stage 5d: reusable authored personality/memory profiles in the existing AI graph asset and explicit native setup bindings, existing optimistic Asset History and MCP graph validation, read-only Runtime Inspector presentation. No live NPC state mutation. Native acceptance pending.

## Universal AI — Prediction — IN PROGRESS (2026-12-05)
Next independent Living World roadmap capability: observed response distribution from authorized personal episodes and deterministic bounded forward outcome ranking over existing fact/action vocabulary. Explicit scenario probabilities, uncertainty, downside and risk policy; no omniscience, live simulation clone or direct dispatch. Opt-in shared advisory credits, native ECS projection and existing Studio settings. Feature implementation first; visual demo and QA deferred by request. Manifest: [ai-prediction](features/ai-prediction.json).

## Universal AI — Learning 2.0 — IN PROGRESS (2026-12-05)
Deterministic bounded contextual bandit adaptation from verified accepted-action receipts and subsequent owner-confirmed outcomes. Preserve immutable frozen models; per-actor reward history, exploration, replay fence, delayed reward and explicit timeout, existing Learned budget and command gate. This is a first online reinforcement-learning slice, not neural network training or multi-step Q-learning. Feature-first, acceptance deferred. Manifest: [ai-learning-online](features/ai-learning-online.json).

## Universal AI — Dialogue — IN PROGRESS (2026-12-05)
Contextual localized narrative choice selection from personal memory, personality, affect, owner-authorized relationships and SOCIETY knowledge. Knowledge and disclosure admission separate; existing Narrative Graphs remains sole scene/effect owner. One shared Dialogue credit and existing command gate, revision-fenced conversation turn, no generated text or duplicated dialogue state. Feature-first, acceptance deferred. Manifest: [ai-dialogue](features/ai-dialogue.json).

## Universal AI — Emergent Story — IN PROGRESS (2026-12-05)
Generate context-dependent story opportunities by correlating verified owner events, author-defined trigger chains, observed relationship and episodic-memory context. Bounded history, deterministic ranking, cooldown and replay fences, existing shared AI budget and command gate. Narrative Graphs and Quest Journal remain sole execution/progression owners. Feature-first, acceptance deferred. Manifest: [ai-emergent-story](features/ai-emergent-story.json).

## Universal AI — Espionage — IN PROGRESS (2026-12-05)
Fictional game intelligence: bounded per-observer evidence assessment, conflicting in-world reports, source-root deduplication, confidence decay, disclosure permissions and verification advice. Use existing authorized perception, SOCIETY topic knowledge, episodic history and command owners; no hidden-world scans or second propagation engine. Feature-first, acceptance deferred. Manifest: [ai-espionage](features/ai-espionage.json).

## Universal AI — Organization — IN PROGRESS (2026-12-05)
Persistent organization governance with explicit hierarchical offices, vacancies, appointment and succession proposals, scoped delegation and canonical command authorization. Offices are not transform parents or task reservations. Reuse shared blackboard membership, group matching and task owners, bounded shared Organization credits, stable generation-safe references and revision fences. Feature-first, acceptance deferred. Manifest: [ai-organization](features/ai-organization.json).

## Universal AI — Cultural Evolution — IN PROGRESS (2026-12-05)
Fictional group practices: persistent bounded norm strengths, verified outcome feedback, adoption/retirement hysteresis, trusted cultural exchange and explicit next-generation teaching. Existing blackboard membership and SOCIETY knowledge/contact permissions remain authoritative. Cultural preferences inform existing motivation, not permissions or biological traits. Shared Culture advisory credits, deterministic lifecycle. Feature-first, acceptance deferred. Manifest: [ai-cultural-evolution](features/ai-cultural-evolution.json).

## Universal AI — Counterfactual — IN PROGRESS (2026-12-05)
Capture bounded pre-action forecast rankings from the authorized Prediction channel; bind an actual accepted action receipt and independently confirmed outcome; compare alternatives, forecast error, risk and hypothetical regret without live world rewinds, causal guarantees or fabricated learning rewards. Persistent bounded history, shared Counterfactual advisory credits, existing motivation utility adapter. Feature-first, acceptance deferred. Manifest: [ai-counterfactual](features/ai-counterfactual.json).

## Universal AI — Creativity — IN PROGRESS (2026-12-05)
Generate diverse valid plans by bounded reuse of existing GOAP search under explicit action exclusions, validate full sequences, rank against prior confirmed plan usage and optional current Prediction advice. Existing authored action vocabulary, planning input and command owners remain authoritative. Persistent bounded usage and advisory results, optional shared Creativity credits. Feature-first, acceptance deferred. Manifest: [ai-creativity](features/ai-creativity.json).

## Universal AI — LLM Bridge — IN PROGRESS (2026-12-05)
Provider-neutral external model advisory bridge: explicitly authorized bounded numeric context and option vocabulary, detached host request and strict structured response, request identity and expiry fences, recorded server-owned command ingress, one-shot advisory consumption after fresh observation and existing shared credits. No model network calls in simulation, arbitrary tool execution or direct state authority. Provider transport and authenticated server binding remain explicit host responsibilities. Feature-first, acceptance deferred. Manifest: [ai-llm-bridge](features/ai-llm-bridge.json).

## Universal AI — Evolution — IN PROGRESS (2026-12-05)
Bounded population of abstract strategy parameters, verified comparable fitness trials, deterministic elite selection, crossover and mutation using existing portable RNG, explicit generation transition and owner-approved strategy binding. No biological trait evolution, entity spawning, immutable model mutation or execution permission changes. Shared Evolution advisory credits, persistent ECS and inspector. Feature-first, acceptance deferred. Manifest: [ai-evolution](features/ai-evolution.json).

2026-12-05 — Universal AI 15-mechanic roadmap: first-stage source coverage completed across Memory, Personality, Group Intelligence, Simulation LOD, Prediction, Learning 2.0, Dialogue, Emergent Story, Espionage, Organization, Cultural Evolution, Counterfactual, Creativity, LLM Bridge and Evolution. This is source coverage only, not end-to-end completion or release readiness. Next: combined native Living World owner integration, remaining authoring/provider adapters and full QA after feature implementation. All deferred checks remain NOT RUN.

## Universal AI — Living World Integration — IN PROGRESS (2026-12-05)
Stage 6a: use the existing native collective waypoint laboratory to integrate Prediction, Counterfactual and online Learned outcomes with real accepted GameCore movement receipts and later observed arrival. Enable an authored demo configuration while retaining the legacy baseline mode; owner legal action mask and lifecycle remain authoritative. Calibrate only from confirmed route outcomes; finite route has no meaningful alternative action, no fake counterfactual or convergence claim. Next: social/community owner integrations, expanded repeatable choices and visual presentation. Feature-first, acceptance deferred. Manifest: [ai-living-world-integration](features/ai-living-world-integration.json).

2026-12-05 Living World Integration stage 6a: native waypoint lab default rules enable verified route Prediction/Counterfactual/online Learned bindings and retain legacy fixture scope. No alternative action on the finite route, no convergence claim, no build or visual acceptance. Next: social/community gameplay owner integration and repeatable decisions.

2026-12-05 Living World Integration stage 6b IN PROGRESS: extend native universal_ai_gather (actual GameCore gather/return/depot and ReservationBook) rather than introduce a second economy. Community governance on depot blackboard, recurring resource deliveries, leader/coordinator/worker offices, owner-confirmed cultural feedback, social topic propagation and bounded preference-based selection between existing slots. Preserve previous gather fixture, tests deferred.

2026-12-05 Living World Integration stage 6b: existing Gather Lab source now enables repeated community deliveries with depot governance, leader/coordinator/worker offices, temporary delegation, verified cultural outcome feedback, worker preferences and SOCIETY contact propagation. Existing economy/leases retained. Separate waypoint lab unchanged. Build and visual acceptance NOT RUN. Next: dialogue, intelligence and story on real community events.

2026-12-05 Living World Integration stage 6c1: native Gather Lab records firsthand intelligence from confirmed deposits, evaluates it under shared Intelligence credits and fresh SOCIETY permissions, and collects bounded depot story history using canonical owner-event cursor. No quest/scene or dialogue dispatch yet. Native acceptance NOT RUN.

2026-12-05 Living World Integration Stage 6c2 source: repeated same-worker confirmed deliveries trigger an existing Quest Journal quest, three subsequent deposits complete it, and a later deposit may start a Narrative scene. A fixed live worker pair uses SOCIETY disclosure and trust plus contextual Dialogue scoring and the existing shared action gate. Canonical quest journal and narrative state persist on the depot; both owner policies step once per live tick. Acceptance deferred. Next: provenance-preserving report relay and alternative strategy/evolution integration.

2026-12-05 Living World Integration Stage 6c3 source: directed SOCIETY contacts relay bounded snapshots of intelligence evidence with original source, root, observation tick and polarity preserved; credibility attenuates per hop. Persistent per-origin high-water marks prevent reinjection after evidence eviction, even when capacity rejects an intake. Current knowledge and disclosure scopes gate transfers. Historical supported beliefs add a bounded owner-side slot utility bonus, without overriding availability, visibility, navigation or reservation. Acceptance deferred. Next: meaningful alternative strategies and evolutionary trial integration.

2026-12-05 Living World Integration Stage 6d1 source: existing Evolution population on the depot, three strategy genomes (neutral, first-node preference, second-node preference), per-worker trial allocation and bounded genes applied to real admitted slot ranking. Verified accepted gather/deposit or terminal empty order provides fitness based on actual elapsed ticks; refused, ambiguous and departed trials are cancelled without reward. A generation requires one scored trial per worker/genome; deterministic elite selection, crossover and mutation reuse the shared Evolution channel. Acceptance deferred. Next: Creativity over meaningful owner-admitted action alternatives.

2026-12-05 Living World Integration Stage 6d2 source: native GOAP worker uses authored two-action alternative definition with current owner-admitted node facts, shared Creativity credits and novelty/cost ranking. Current validated one-step creative plan is adopted at the existing Planning dispatch barrier. Logical planner actions map explicitly to the canonical physical Gather interaction; real reservation, permissions and GameCore order remain authoritative. Exact accepted trip identity persists and only a confirmed deposit records sequence completion. Scored evolutionary trials restrict facts to the genome-ranked node, with free exploration trips between trials. Acceptance deferred. Next: external LLM provider and broader presentation.

2026-12-05 Living World Integration Stage 6e1 source: bounded host-only spool transport, local Ollama structured choice worker and authoritative completed-tick host pump with session/actor/request fences, deadlines, duplicate suppression and recorded future command routing. No external I/O inside ECS; provider failure abstains and deterministic bridge retains expiry. Actual gameplay/host installation and acceptance pending. Next: actual NPC request/consume binding and authenticated authoritative host installation.

2026-12-05 Living World Integration Stage 6e2 source: opt-in real community dialogue uses a bounded curated snapshot (trust, sociability, authorized firsthand delivery-memory counts and legal authored choices), one pending request, stable observation revision, deterministic expiry and local dialogue fallback. Valid recorded reply biases existing Dialogue scoring; current permissions and Narrative owner still govern dispatch. Dedicated local authoritative headless host pumps Ollama spool outside simulation and submits only scoped future player-zero reply commands into the existing recorded stream; replay mode has no provider. Network server integration and acceptance pending. Next: strategy advice, broader presentation, network host authentication and acceptance.

2026-12-05 Living World Integration Stage 6e3 source: opt-in LLM strategy requests run during an already accepted GOAP gather trip without blocking gameplay. Authorized historical firsthand success/failure counts and curiosity inform a choice between two authored resource preferences. A recorded reply may cache a model-bound, expiring advisory preference for a later unscored trip; it can only select a current validated Creativity plan and never overrides Evolution trials or GameCore admission. Dialogue takes precedence over pending strategy; both share the existing per-actor bridge and monotonic request sequence. Local headless host routes both catalogs; network host and acceptance pending. Next: broader presentation, network host authentication and acceptance.

2026-12-05 Living World Integration Stage 6f1 source: existing native inspectComponents hook publishes actual gather progress and reservations, SOCIETY directed contacts and topic masks, historical evidence provenance, completed Creativity sequence counts, bounded LLM preference metadata and depot members plus committed QuestLog/NarrativeState. Existing Studio Runtime panel displays compact read-only community cards with generation-safe navigation, quest progress, authored dialogue labels and confirmed choice ticks. Generic Living World diagnostics gain trait/affect and Evolution progress/fitness bars. No separate simulation, new IPC or remote telemetry. Acceptance deferred. Next: player-facing presentation and network host integration, then QA.

2026-12-05 Living World Integration Stage 6f2 source: authored spectator HUD uses an explicit bounded viewer-authorized native view snapshot, independent of the privileged Runtime Inspector. Existing view Lua/RmlUi renders projected worker labels, actual order/delivery counters, dominant current affect, entered/committed narrative speech labels, directed trust links, quest and evolution status and a six-entry timeline of confirmed owner events. No new gameplay state, network replication, or secondary simulation. Desktop client source only; build and visual acceptance deferred. Next: authenticated network host integration and consolidated feature/visual acceptance.

2026-12-05 Living World Integration Stage 6g1 source: optional server-owned system input producer in the existing lockstep relay, with a reserved system command type, confirmed-only reference simulation, bounded catch-up, and canonical command history routing. Dedicated Gather Lab server extension runs the existing LLM host pump and private spool outside simulation, admits only the authored match/content and fixed speaker, and locks the starting scripted bot slot against peer commands. Reference checksum mismatch or producer failure disables external advice. No new wire protocol; clients and replays use recorded commands without model calls. This is server-authoritative advice ingress, not a fully authoritative thin-client world server. Acceptance deferred. Next: consolidated compile/runtime/network/replay and visual acceptance; thin-client authority integration remains separate.
