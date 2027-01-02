# Fledge in the engine: world

Reduce per-cell checkpoint cost for territorial maps. Verify byte order, signed room ids, optional walls and dig health against GameCore::hashDungeon and preserve diagnostic words. Measure every-tick restore and ordinary matches independently. See [checks](../agent-handoffs/fledge-world-territory-checkpoints.md).

Retire the unused C++ vision cache and test wrapper. Remove the six unused C exports for planetary vision and flat cache maintenance while retaining the GPU viewer API. Verify direct Fledge match dispatch, five-tick cadence and ordered visibility against the historical flat and planetary digests. Reuse planetary visibility rows and avoid redundant copies in the pass. Measure both full matches and standalone system calls. Eliminate per-candidate coordinate buffers from the planetary placement search while preserving the original traversal and scoring order. Compare checkpoint cost and retain byte-for-byte match checksums, lazy ECS rows and diagnostic traces. See [checks](../agent-handoffs/fledge-world-vision-dispatch.md).

Retire the test-only generator symmetry bridge after checking layout selection, folded cell and corner coordinates against the native fixture. Keep the public generator, noise and GPU twins intact. See [checks](../agent-handoffs/fledge-world-generator-symmetry.md).

Restore matching ECS rows in place and decode scalar lists in one allocation. Compare against native takeRows and the existing Fledge snapshot path. See [checks](../agent-handoffs/fledge-world-crossing-restore.md).

Verify road rasterization and vehicle lanes against native rules and retire the unused map clearance entry point after comparing both map topologies. See [checks](../agent-handoffs/fledge-world-road-clearance.md).

Compare native and Fledge placement queries and construction. Keep standalone placement in Fledge and defer the individual native calls until the match can stay in Fledge. See [checks](../agent-handoffs/fledge-world-placement-calls.md).

Reduce shared character match overhead by writing grid columns directly and avoiding unnecessary copies on the ending pass. See [checks](../agent-handoffs/fledge-world-actor-grid-columns.md).

Avoid rebuilding untouched rewind state during a native Lab session and compare both hosts. See [checks](../agent-handoffs/fledge-world-lab-state-loan.md).

Run Lab with persistent grid thresholds and deliver native queued ability effects once at the Fledge script tick. See [checks](../agent-handoffs/fledge-world-host-lab.md).

Bind entity script tables to the native ECS for bench and verify data hashes, save, rollback and performance against Lua. See [checks](../agent-handoffs/fledge-world-host-bench-data.md).

Run validated scripted orders in the Fledge match, keep native command extensions and verify pricing, cooldowns and long timers against Lua. See [checks](../agent-handoffs/fledge-world-host-orders.md).

Exercise direct C++ action and veto calls, command costs and cooldowns with compiled templates. Avoid repeated handler validation during session restore. See [checks](../agent-handoffs/fledge-world-host-rules.md).

Bind compiled template handlers to native GameCore sessions and persist their state through the existing ECS store. Check native extensions, snapshots, replay and mixed host timing. See [checks](../agent-handoffs/fledge-world-host-rules.md).

Use Fledge declarations for native GameCore scheduling. Check all 45 against the prior table, repair three audited writes and repeat the sample parity suite. See [checks](../agent-handoffs/fledge-world-access-switch.md).

Run standard Fledge systems and external native commands without starting a simulation Lua VM. Preserve explicitly exported module libraries, script overrides, diagnostics and archive behavior and compare Release timings. See [checks](../agent-handoffs/fledge-world-standard-no-vm.md).

Share [World Processes installation](../agent-handoffs/fledge-world-process-installers.md) across the default host and custom map installers. Compare native missing-owner checks, area placement, system order and opt-in flags.

Complete [map hydration](../agent-handoffs/fledge-world-process-hydration.md) with native component counts, quotas, stable entity resolution and validation order. Check actual opt-in installation and empty maps.

Expose [trigger records and flags](../agent-handoffs/fledge-world-project-core-defs.md) to project callbacks through script_triggers. Compare nested fields, omission, detached tables and runtime writes against native Lua.

Share [root support transitions](../agent-handoffs/fledge-world-root-registry.md) between planetary falls, planar excavation and replay. Verify one-shot events, selection order and reload heights against native simulation.

Port [forest harvest and replant](../agent-handoffs/fledge-world-forest-harvest.md) with ECS rollback, native save records and opt-in owner filters. Verify deadwood conservation and time the command barrier.

Finish the [shared driving rules](../agent-handoffs/fledge-world-vehicle-rules.md) with direct document reads, type lookup, surface overrides and controller validation. Check duplicates and diagnostics against the native parser.
Expose the [wave and entity primitives](../agent-handoffs/fledge-world-project-core-waves.md) to standard project Lua. Compare route assignment, events, spawning, RNG and wave snapshots against ScriptStd.cpp.
Bind [trigger event queries](../agent-handoffs/fledge-world-project-core-events.md), area changes and campaign actions in project scripts. Verify native Lua order, return values and checksums.

Expose the [standard Lua core API](../agent-handoffs/fledge-world-project-core.md) for player, victory, trigger action and command rules through the existing typed match owners. Compare results with ScriptStd.cpp.

Run [project overrides](../agent-handoffs/fledge-world-project-standard.md) for standard victory, waves, triggers and commands. Compare tick scheduling and command arguments with ScriptEngine.
Share [vehicle dispatch](../agent-handoffs/fledge-world-vehicle-host.md) between grid and actor matches. Check driver and pilot selection, occupant poses, ordered impacts and frame generations against the native systems.
Share [vehicle dispatch](../agent-handoffs/fledge-world-vehicle-host.md) between grid and actor matches. Check driver and pilot selection, occupant poses, ordered impacts and frame generations against the native systems. Compare both stick modes with the shared vehicle solver.

Reuse stable voxel stream selections, ordered resident chunks and the current growth chunk. Check invalidation, restoration and random draws against existing native fixtures. See [checks](../agent-handoffs/fledge-world-voxel-resident.md).

Run project Lua territory brushes, formation placement, authored routes and screen queries through shared match systems. Compare ordered frontiers, movement cancellation, clamping and validation against native Lua. See [checks](../agent-handoffs/fledge-world-project-spatial.md).

Expose traffic services to project Lua through ServiceLedger and direct control. Compare claims, walking requests, vehicle signals, citizen state and empty queries against native Lua. See [checks](../agent-handoffs/fledge-world-project-services.md).

Run project Lua prompt menus and their named command callbacks on the shared prompt store. Compare choices, menu replacement, clipping and failures with native Lua. See [checks](../agent-handoffs/fledge-world-project-prompts.md).

Expose the shared commerce system to Lua projects. Compare banking, properties, private storage, accounts, deals and fines against native Lua. See [checks](../agent-handoffs/fledge-world-project-commerce.md).
Share [race respawn candidates](../agent-handoffs/fledge-world-race-positions.md) across hosts. Check canonical order, current and possible next gates, stale controllers, archive phase validation and resource reads against VehicleRace.cpp.

Retain [authored vehicle zones and tracks](../agent-handoffs/fledge-world-match-vehicle-damage.md) in the shared loader. Check damage, repairs, penalties, checkpoints and the library example against C++.

Run project Lua career ladders through the shared career owner. Compare script-only joins, rank changes, status tables and perk checks with native Lua. See [checks](../agent-handoffs/fledge-world-project-career.md).
Check [vehicle controllers](../agent-handoffs/fledge-world-match-vehicles.md) against the original six drives on both Mac architectures. Compare full trajectories and finish typed controller validation and body writes.

Complete [traffic queries for matches](../agent-handoffs/fledge-world-match-traffic.md). Verify grid and curved roads, signals, vehicle input and walking against the public native API.
Run customized Perk Arena scripts with the shared progression ECS and file-level state defaults. Compare cards, hero stats, vetoes and pickups with native Lua. See [checks](../agent-handoffs/fledge-world-project-progression.md).

Complete [campaign perception](../agent-handoffs/fledge-world-match-senses.md) with typed sampling, search, validation and cleanup. Compare the native query results and guard memories in both numeric modes.
Run customized Extraction Raid scripts against the shared raid ECS. Check inventory, points, actions and receipt bytes against Lua. See [checks](../agent-handoffs/fledge-world-project-raid.md).

Load customized boss arena stories through the project VM. Bind the encounter API to ECS and allow immutable phase label arrays. See [checks](../agent-handoffs/fledge-world-project-encounters.md).

Fold documented fixed point expressions for Lua project constants and recurring event periods. Compare the original script log and checksums. See [checks](../agent-handoffs/fledge-world-project-amounts.md).

Import immutable configuration rows and resolve scalar defaults for user scripts. Verify the copied Wizard meta bonus through the generic project VM. See [checks](../agent-handoffs/fledge-world-project-config.md).

Allow read-only program rows and anonymous callbacks in project settings and run the original programs.lua. See [checks](../agent-handoffs/fledge-world-lab-programs.md).

Allow immutable file integers in registration arguments and execute the original attrition script and grid helper through the generic project VM. See [checks](../agent-handoffs/fledge-world-lab-attrition.md).

Run the original Lua Lab fire script outside its pinned group. Share field operations and report the same burning-cell count in the compiled Lab. See [checks](../agent-handoffs/fledge-world-twin-fields.md).

Admit literal integer and string formats in deterministic project scripts and twins. Check the original Lua sandbox, project selection and hook output. See [checks](../agent-handoffs/fledge-world-twin-format.md).

Test a renamed project with the two-file world_processes factory against native and generic headless. See [checks](../agent-handoffs/fledge-world-process-copy-runtime.md).

Verify save-version selection and reject incomplete command cooldown rows in native and scripted matches. See [checks](../agent-handoffs/fledge-world-native-cooldowns.md).

Check the direct trigger diagnostics with and without a named project source, including per-handler disablement. See [checks](../agent-handoffs/fledge-world-project-trigger-errors.md).

Match the isolated per-call work limit of live Lua twins and compare recovery, reports and diagnostics to the native host. See [checks](../agent-handoffs/fledge-world-twin-scope.md).
Match NativeLua load-time visibility, local hook names and retired callbacks declared by assignment. See [checks](../agent-handoffs/fledge-world-twin-loading.md).

Share script execution limits across callbacks per tick and isolate command work by player, including rewinds. See [checks](../agent-handoffs/fledge-world-project-limits.md).
Separate module and script command dispatch after shared validation and before payment. See [checks](../agent-handoffs/fledge-world-script-dispatch.md).

Preserve platform filename semantics for recorded generation templates, replay assets and desync report labels. See [checks](../agent-handoffs/fledge-world-replay-paths.md).

Reject restore verification after script errors leave the visible log. See [checks](../agent-handoffs/fledge-world-restore-error-count.md).

Parse literal require expressions and standalone calls in project callbacks. See [checks](../agent-handoffs/fledge-world-project-require.md).

Parse project module table functions, export values and indexed calls for lua_lab. See [checks](../agent-handoffs/fledge-world-project-methods.md).

Bind immutable scalar declarations in project helper and callback scope. See [checks](../agent-handoffs/fledge-world-project-constants.md).

Parse project helper functions using the existing Lua local function grammar and project state. See [checks](../agent-handoffs/fledge-world-project-helpers.md).

Parse indexed project callback parameters and preserve both veto results. See [checks](../agent-handoffs/fledge-world-project-parameters.md).

Expose named, simulation, area and field event tables to project Lua callbacks. See [checks](../agent-handoffs/fledge-world-project-events.md).

Parse game.after and named project callbacks with a serialized argument. Keep tick parameters distinct from timer payloads. See [checks](../agent-handoffs/fledge-world-project-after-syntax.md).

Parse persistent project state and game.data fields through the ordinary Lua table operations. Keep direct native state separate. See [checks](../agent-handoffs/fledge-world-project-table-syntax.md).

Expose core.trig_started and direct std.triggers schedules to project Lua callbacks while keeping native twins isolated. See [checks](../agent-handoffs/fledge-world-project-triggers.md).

Match NativeLua resource and type lookup arguments, function aliases and diagnostics in real headless twins. See [checks](../agent-handoffs/fledge-world-twin-names.md).

Convert twin tables with the Script.cpp safe_tostring prelude and Lua result rules. Compare real income twin logs and state with the [native runner](../agent-handoffs/fledge-world-twin-tostring.md).

Reduce building route query cost in both modes. Keep complete native digests and compare a second trace with no path or state hashing. See [checks](../agent-handoffs/fledge-world-agent-query-cost.md).

Connect ECS building agent routes to the shared walker and rider steps. Compare generated and authored routes with the native agent traces. See [checks](../agent-handoffs/fledge-world-building-agents.md).

Compare regular world_processes registration on Skirmish against the original GameCore installer. Verify schema admission, authored links, saves and replay in the [runner checks](../agent-handoffs/fledge-world-skirmish-processes.md).

Compare application scenarios, ordered reconnect and match reward receipts against their native contracts. See [checks](../agent-handoffs/fledge-world-app-session.md).

Compare the runtime toolkit example with the native library consumer. See [checks](../agent-handoffs/fledge-world-library-toolkit.md).
Compare the standalone AppConsumer screen, command output and presentation policies to the original C++ example. See [checks](../agent-handoffs/fledge-world-library-app.md).

Measure reading locomotion settings from one schema traversal at startup. See [checks](../agent-handoffs/fledge-world-library-locomotion-cost.md).

Reuse the narrative state writer while keeping community review limits strict. See [checks](../agent-handoffs/fledge-world-library-narrative.md).

Share ammo feed settings between action bots and weapons. See [checks](../agent-handoffs/fledge-world-library-weapons-objectives.md).

Compare library demo spawn startup against the native consumer. See [checks](../agent-handoffs/fledge-world-library-spawn.md).

Compare library demo cinematic startup against the native consumer. See [checks](../agent-handoffs/fledge-world-library-cinematic.md).

Compare library demo narrative startup against the native consumer. See [checks](../agent-handoffs/fledge-world-library-narrative.md).

Compare library demo interaction startup against the native consumer. See [checks](../agent-handoffs/fledge-world-library-interaction.md).

Compare library demo weapons objectives startup against the native consumer. See [checks](../agent-handoffs/fledge-world-library-weapons-objectives.md).

Compare library demo production survival startup against the native consumer. See [checks](../agent-handoffs/fledge-world-library-production-survival.md).

Compare library demo cards turns startup against the native consumer. See [checks](../agent-handoffs/fledge-world-library-cards-turns.md).

Compare combat and senses startup records with the native library consumer. See [checks](../agent-handoffs/fledge-world-library-combat-senses.md).

Check the puzzle solver projection for library startup against PuzzlesConsumer. See [checks](../agent-handoffs/fledge-world-library-puzzles.md).

Exercise action bot startup against the original library examples. See [checks](../agent-handoffs/fledge-world-library-action-bots.md).

Check the library encounter startup projection against its native consumer. See [checks](../agent-handoffs/fledge-world-library-encounter.md).

Port the bot startup example and authored waypoint input against Commander, Waypoints and the original FPS archive. See [checks](../agent-handoffs/fledge-world-library-bots.md).

Port the library_demo simulation and version 8 archive. Compare ongoing workshop operations to the original project. See [checks](../agent-handoffs/fledge-world-library-demo.md).

Check per-tick wheel controller packing and independent telemetry. See [checks](../agent-handoffs/fledge-world-vehicle-batch.md).

Preserve entity-index order across vehicle collisions and share the actor contact kernel with the native adapter. See [checks](../agent-handoffs/fledge-world-vehicle-order.md).

Measure wheel forces and check equivalence against the previous drive step. See [checks](../agent-handoffs/fledge-world-vehicle-forces.md).

Compare racing ticks with the old session and measure repeated work. See [checks](../agent-handoffs/fledge-world-race-jit.md).

Share fixed text and explicit integer conversion across the compatibility VM and standalone Fledge. Check numeric boundaries and deterministic key order. See [checks](../agent-handoffs/fledge-world-script-numbers.md).

Preserve independent rewind snapshots and compare the actor history with native movement and restore checks. See [checks](../agent-handoffs/fledge-world-actor-history.md).

Compare packed race data and standings with the previous implementation on real and malformed courses. See [checks](../agent-handoffs/fledge-world-race-packing.md).

Check per-tick vehicle contact order and reuse entity rows while positions and health change. See [checks](../agent-handoffs/fledge-world-vehicle-frame.md).

Move native match order batches into the existing Fledge worker lanes. Check the submitted job count, serial and changing widths, checksums and rollback. See [checks](../agent-handoffs/fledge-world-match-worker-lanes.md).

Compare racing bot decisions against native actions and time the full decision loop. See [checks](../agent-handoffs/fledge-world-race-bot-fast.md).

Check idle cars against the seat solver including occupant validation and forced ejections. See [checks](../agent-handoffs/fledge-world-vehicle-idle.md).

Reuse validated course rows in a single session step. Check invalid drivers and compare race archives. See [checks](../agent-handoffs/fledge-world-race-session.md).

Finish [bot settings](../agent-handoffs/fledge-world-bot-config.md), [combat decisions](../agent-handoffs/fledge-world-combatant.md), [waypoint navigation](../agent-handoffs/fledge-world-bot-navigation.md) and [race tracks](../agent-handoffs/fledge-world-race-bot.md). Check native output and [match timings](../agent-handoffs/fledge-world-bot-hosts.md) before retiring any callers.

Release measurements for the [bot hosts](../agent-handoffs/fledge-world-bot-hosts.md) on seed 1, workers 0, up to 120 seconds. Median deterministic simulation in ms, original C++ to Fledge. fps_survival 1968 to 1375, road_race 25 to 28, racing 57 to 73. Both races still need work. The native headers remain for callers. Ready below records implementation and parity, with the remaining speed gap tracked here.

Check [wheel data](../agent-handoffs/fledge-world-wheel-rows.md) against the original controller and retain independent telemetry per car.

Compare [race tick costs](../agent-handoffs/fledge-world-race-ticks.md) in both hosts. Reuse static vehicle settings and keep failed session updates atomic.

Check [match transfer](../agent-handoffs/fledge-world-match-transfer.md) against the original section boundaries, pending commands and Lua replay timings.

Code: `game`, `world`, `buildings`, `actor`, `character`, `gameplay`, `strategy`, `bots`. Rules: [Fledge in the engine](../fledge-in-engine.md).

Share [event names](../agent-handoffs/fledge-world-event-names.md) and [match results](../agent-handoffs/fledge-world-outcome.md) between native and Fledge matches. Verify stable names, result order and timings in [integration](../agent-handoffs/fledge-world-match-shared.md).

[Script loading and state queries](../agent-handoffs/fledge-world-script-shared.md) share the Fledge [literal scanner](../agent-handoffs/fledge-world-literal-scan.md), [key lookup](../agent-handoffs/fledge-world-blob-key.md) and [require paths](../agent-handoffs/fledge-world-required-files.md). Compare original native diagnostics, serialized tables and traversal order before changing callers.

[Blocked flat goals](../agent-handoffs/fledge-world-flat-blocked.md) compare exact partial paths against the full queue and measure the second minute of Skirmish with both occupied and free approaches.

[Native actor timeline](../agent-handoffs/fledge-world-actor-timeline.md) shares validation, post-step verification and save boundaries, collision timeout and result formatting between the native and standalone runners.

[Streamed actor setup](../agent-handoffs/fledge-world-actor-stream-nature.md) binds collision content only after successful map and PHYSIS setup. Compare tracked storms and streamed climate through save and continuation.

[Arena map environment](../agent-handoffs/fledge-world-actor-nature.md) runs the common PHYSIS map installer before sealing the actor match, with native archive and restore checks.
[Avoidance rows](../agent-handoffs/fledge-world-avoidance-rows.md) retain active constraint slots and solve into one velocity per CPU lane. Checks cover neighbouring rows of changing length, fixed and float velocities and two-minute Skirmish against native Release.

[Sparse movement](../agent-handoffs/fledge-world-movement-sparse.md) preserves native spatial hash order while refilling buckets in place and visiting sparse avoidance windows in cell order. Includes fixed and float restore tests and Release timings for Skirmish.

[Mesh scratch](../agent-handoffs/fledge-world-nav-scratch.md) reuses the search frontier for room and door queries and compares routes against the native Release path owner.

[Flat search queue](../agent-handoffs/fledge-world-front.md) compares bounded grid search against the resumable solver, including blocked destinations and soft occupancy.

[Path search costs](../agent-handoffs/fledge-world-nav-topology.md) compares a bounded flat A* frontier, funnel work and reused hybrid crossings against the Release Skirmish host with 1024 requests per mode.

[Restore checksum cost](../agent-handoffs/fledge-world-restore-digest.md) reduces repeated work on small integer fields in ordinary simulation checksums. Tests compare against the native accumulator and verify section traces.

[Prepared grid setup](../agent-handoffs/fledge-world-restore-parsing.md) uses the parsed map and rules from host selection for both ordinary and fresh matches.

[Restore inputs](../agent-handoffs/fledge-world-restore-inputs.md) preserve the initial map and composed rules for fresh verification. Both snapshot modes rebuild independent script state from the embedded sources.

[Offline replay submission](../agent-handoffs/fledge-world-replay-submit.md) applies native input delay and sequence assignment to ordinary headless playback and desync reports. Replay-only worlds retain direct injection.

[Playtest and softlock map files](../agent-handoffs/fledge-world-headless-map-files.md) use native file diagnostics before generation or tile preparation. Map syntax errors carry the source name, while tile and parameter errors retain their own messages.

[Actor CLI failures](../agent-handoffs/fledge-world-actor-errors.md) restores native filename diagnostics and setup order for explicit maps. CLI tests cover saved matches, worker settings, invalid saves and optional modes against ActorRunner.h.

[Deformation motion](../agent-handoffs/fledge-world-deformation-authority.md) registers the motion component and its migrations only for dynamic mesh recipes in an explicitly authorized simulation. Tests cover six world roles, session admission, rollback and ordinary headless matter saves with zero, one and four workers.

[PHYSIS wind falls](../agent-handoffs/fledge-world-nature-rigid.md) connect the fall ledger to a host-owned rigid scene. Tests compare C++ bytes for the wind ledger and post-step frame and cover shrubs, rollback, repair and delayed physics creation.

[Planar movement](../agent-handoffs/fledge-world-planar-movement.md) now collects separation bodies alongside movement weights, checks pushes without temporary coordinate arrays and reuses ORCA projections per lane. Both numeric modes preserve the previous crowd trajectories through rollback.

[Planet headless selection](../agent-handoffs/fledge-world-planet-headless-physics.md) uses the ordinary Fledge demo installer even when the native build includes Box3D. Only the explicitly selected host can run forest physics. Both numeric modes preserve the command-line rejection and save compatibility.

[Optional planet forest physics](../agent-handoffs/fledge-world-forest-physics.md) connects the explicitly selected single-authority demo to rigid scenes. Tests cover contact with the terrain, selective tile replacement, natural falls and checkpoint recovery. Default headless still rejects the option and requires no rigid package.

[Large CPU heat fields](../agent-handoffs/fledge-world-heat-speed.md) now reuse material spans across matching rows and prepare air only where a face can exchange heat. ARM64 release measurements and the original C++ results cover both heat and soft ground.

[Soft ground and bodies](../agent-handoffs/fledge-world-ground-field.md) share construction, individual saves, step state and field observations with the headless ECS. Both trajectories match the seven original C++ material pairs.

[Heat fields](../agent-handoffs/fledge-world-heat-field.md) expose single-cell edits, bulk observations, split steps and field saves on the same matter used in headless matches. All six original C++ digests match.

[Direct map generation](../agent-handoffs/fledge-world-map-generation.md) uses the same generation rules and navigation host for standalone requests and match startup, including optional visual layers, seed literals and symmetry.

[Legacy save validation](../agent-handoffs/fledge-world-native-legacy-load.md) checks unmodified saves against setup fields and permits dynamic maps for validated twins, including a recorded return to static code.

[Native command dispatch](../agent-handoffs/fledge-world-native-dispatch.md) runs declared filters in project order and delivers a custom command to its first matching module.

[NativeState fields and arrays](../agent-handoffs/fledge-world-native-fields.md) use the native checksum and save order. Restore validates both maps before replacing any live data.

[Imported twin API](../agent-handoffs/fledge-world-twin-api.md) exposes the match roster, resource names and Q16 grants to imported tick hooks. Grants follow the same economy rules as Lua game.give.

[Script command cooldowns](../agent-handoffs/fledge-world-script-cooldowns.md) convert accepted orders to the same whole-tick deadlines as ScriptEngine in both numeric modes. Game-defined and native commands use the same seat timers.

[Weapon cadence](../agent-handoffs/fledge-world-weapon-cadence.md) reuses the four weapon slots across attackers within a pass and evaluates attack speed only where the phase needs elapsed time.

[HeroDuel bot](../agent-handoffs/fledge-world-battle-duel-check.md) uses the match numeric type explicitly so the standalone battle host can type-check the dash and steering flags together.

[Server match data](../agent-handoffs/fledge-world-server-data.md) connects the project reader, tile preparation and compiled rules to the existing match judge. The server and bot can use the same prepared game. The C++ applications still own their entry points.

[Planet demo headless comparison](../agent-handoffs/fledge-world-headless-processes.md) checks two runners against the authored map and scheduled bank, forest and grass fixtures, including restore and cross-loading. The Python harness has been tested separately. The two-runner comparison is pending.

[AETHER stratification](../agent-handoffs/fledge-world-process-stratification.md) samples PHYSIS gravity and optional co-located air at live duct endpoints. The transport system refuses cross-body ducts before committing any mass.

[Planetary IMPRINT](../agent-handoffs/fledge-world-process-imprint-surface.md) reads movement from GameCore transforms and resolves trace destinations from the active Surface. Each tracker keeps its own accepted position, body and source across saves and rollback.

[IMPRINT trails](../agent-handoffs/fledge-world-process-imprint.md) sample CROWD or host movement, stamp traces and diffuse their three channels on authored cells.

[CIRCUIT map components](../agent-handoffs/fledge-world-process-circuit.md) apply switch inputs, route power, evaluate delayed logic and sample device outputs in the match.

[EVOLVE planetary deadwood](../agent-handoffs/fledge-world-process-deadwood.md) records each dead tree or shrub once and tracks organic matter through decomposition, uptake and water transport across sphere faces.

[EVOLVE planetary roots](../agent-handoffs/fledge-world-process-roots.md) evaluate recorded plant positions on the edited sphere and keep a durable queue of unacknowledged falls. TerraWeave retains the rooted plant records and support revision.

[FRACTURE planetary foundations](../agent-handoffs/fledge-world-process-foundation.md) check recorded contact positions against terrain edits and feed lost anchors to the existing support graph. Structural poses remain under host control.

[FRACTURE map components](../agent-handoffs/fledge-world-process-fracture.md) connect placed members and bonds to the match support graph and its persistent collapse records.

[Courtyard rules](../agent-handoffs/fledge-world-courtyard-rules.md) schedule the guard house upgrade and let its player restart it.

[Workshop rules](../agent-handoffs/fledge-world-workshop-rules.md) bind Nexus, Oath, Forensics and Glyph to existing match entities and dispatch five authorized actions.

[Authored plans](../agent-handoffs/fledge-world-authored-plans.md) share definition decoding and order eligibility across project modules.

[Waypoint planners](../agent-handoffs/fledge-world-waypoints.md) observe actual arrivals and dispatch movement through the match command owner. [Learned routes](../agent-handoffs/fledge-world-waypoint-learning.md) use a pinned policy and can learn from observed movement outcomes. [Collective routing](../agent-handoffs/fledge-world-waypoint-collective.md) assigns lanes through mind_groups and synchronizes the second leg. [Decision analysis](../agent-handoffs/fledge-world-waypoint-analysis.md) forecasts the next action and checks its observed outcome. [Authorized training capture](../agent-handoffs/fledge-world-waypoint-capture.md) records accepted planner actions.

[Resource victory and income](../agent-handoffs/fledge-world-resource-goal.md) check the configured stock threshold at the sample’s period and credit living players at the start of each second.

[Headless progression and raid checks](../agent-handoffs/fledge-world-headless-rewards.md) compare both runners on native test fixtures and script-free copies of the installed templates. [Standard rule checks](../agent-handoffs/fledge-world-standard-rewards.md) use the original packages with their scripts.

[Voxel player actions](../agent-handoffs/fledge-world-voxel-actions.md) handle command sequence numbers, movement, targeting, attacks and edits to loaded blocks.

[Voxel block updates](../agent-handoffs/fledge-world-voxel-turns.md) schedule falling blocks and fluids, visit resident chunks for growth and save pending turns in queue order.

[Match numbers](../agent-handoffs/fledge-world-match-real.md) retain their 64 bits across the C++ and Fledge boundary. Navigation uses the numeric mode selected for the build.

[Match checksums by numeric mode](../agent-handoffs/fledge-world-match-numeric-modes.md) cover the heat and liquid fixtures and the terrain distance field in a floating-point save.

[Headless actor matches](../agent-handoffs/fledge-world-headless-actor.md) use the actor host for game state and the shared match archive for saves. [Region ownership](../agent-handoffs/fledge-world-actor-region-archive.md) registers persistent components and resources for actor matches, including sleeping entities.

[Headless restore verification](../agent-handoffs/fledge-world-headless-restore.md) checks snapshots and two archive continuations against the original ticks, command stream and bot memory. [Copy-on-write snapshots](../agent-handoffs/fledge-world-headless-cow.md) share a whole world at a tick boundary and copy its state before the next write.

The [headless save and load](../agent-handoffs/fledge-world-headless-save.md) use the match archive and a separate optional file for bot memory.

The [headless checksum log](../agent-handoffs/fledge-world-headless-sums.md) uses the match replay checkpoints. The normal runner records after each completed interval and writes the final tick again even when it falls on a checkpoint.

[Projectile contact and motion checks](../agent-handoffs/fledge-world-projectile-contacts.md) compare the two Fledge helpers with the original C++ headers.

Whole-build checks (2026-12-29). Fledge tests prompt decisions. The native fixture checks ECS access and snapshots. See [the stage record](../agent-handoffs/fledge-world-prompt-ecs.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| Projectile wall contact and motion completion | `game/projectile_walls.fdg`, `game/projectile_events.fdg` | `engine/game/ProjectileWalls.h`, `engine/game/ProjectileEvents.h` |
| Trees: growth towards light, whorls, palms, 16 species; the older recipe of trunk, limbs and twigs; what an old tree loses | `trees.fdg`, `tree_species.fdg` | C++ of `engine/world/TerraWeaveArbor.h`, `TerraWeaveArborGrowth.h`, `TerraWeaveArborForms.h`, `TerraWeaveArborGrownTree.h` |
| Pictures of grown trees: the light in a crown, sprigs, wood and cards for four levels of detail | `tree_foliage.fdg` | C++ of `TerraWeaveArborGrowthMesh.h` |
| The older trees: curves of limbs, bark, roots, needles and leaves, capsules of limbs for collisions | `tree_curves.fdg`, `tree_mesh.fdg` | C++ of `TerraWeaveArborMesh.h`, `TerraWeaveTreeLimbColliders.h` |
| Shoots, leaves and cones on them, copies of whole sprigs | `tree_shoots.fdg` | C++ of `TerraWeaveArborShoots.h`, `TerraWeaveArborCones.h` |
| The whole life of one tree: growth, death, colours, ages to draw it from | `tree_life.fdg` | C++ of `TerraWeaveArborLife.h` |
| Leaves: outline, veins, relief down to pores, for 18 species; sprigs and boughs of them; their pictures for cards | `leaf.fdg`, `sprig.fdg`, `sprig_picture.fdg` | C++ of `TerraWeaveLeafForm.h`, `TerraWeaveLeafSprig.h`, `TerraWeaveSprigAtlas.h` |
| Close-ups: real leaves, skins of leaves and bark, the stem of a palm | `plant_macro.fdg` | C++ of `TerraWeavePlantMacro.h` |
| Far plants: pictures from a dome of directions | `plant_far.fdg` | C++ of `TerraWeavePlantImpostor.h` |
| Tufts of grass, sedge and flowers, and their picture | `grass_tuft.fdg`, `grass_strip.fdg`, `grass_picture.fdg` | C++ of `TerraWeaveGrassTuft.h` |
| Where rocks lie | `rocks.fdg` | C++ of `TerraWeaveRocks.h` |
| Water of the simulation: what a pool or river covers, currents, banks, waves of a round planet, joints and falls of rivers | `water.fdg` | C++ of `engine/world/nereid`: `NereidFootprintDistance.h`, `NereidCurrentField.h`, `NereidRiverGrade.h`, `NereidFlowObstacles.h`, `NereidSphereWater.h`, `NereidConfluenceFlow.h`, `NereidCascadeFlow.h`, `NereidBuoyancySystems.h` |
| Floods along rivers; banks that wash away and sand that settles | `flood.fdg`, `shore.fdg` | C++ of `NereidFloodRouting.h`, `NereidErosion.h`, `NereidSedimentTransport.h`, a part of `NereidPlanetSedimentTransport.h` |
| Pools and rivers from the wet cells of old maps | `water_cells.fdg` | C++ of `NereidRasterImport.h` |
| Plants in the ground: how they look, roots that hold or fall, patches of grass | `plant_soil.fdg`, `game/root_registry.fdg` | C++ of `TerraWeaveVegetationSoil.h`, `TerraWeaveRootEvents.h`, a part of `TerraWeaveVertexWind.h` |
| The life of a forest: growth, shade, seeds, death; dead wood, and what it gives to soil and water | `forest.fdg`, `dead_wood.fdg`, `squares.fdg` | C++ of `TerraWeaveForestEcology.h`, `TerraWeaveForestDeadwood.h`, `TerraWeaveForestNutrientCycle.h`, `TerraWeaveForestMicroNutrients.h` |
| Grass on ground that changes, banks after a flood, strokes of digging | `grass_cover.fdg`, `earthworks.fdg` | C++ of `TerraWeaveGrassCover.h`, `TerraWeaveShoreRecovery.h`, `TerraWeaveEarthworks.h` |
| Landscapes: heights, climate, kinds of land, where plants stand; mountains; round planets | `lattice.fdg`, `land.fdg`, `mountains.fdg`, `globe.fdg` | C++ of `TerraWeave.h`, `TerraWeaveAlpine.h`, `TerraWeaveSphere.h`, a part of `TerraWeaveHeightmap.h` |
| Forests and ground on the horizon | `horizon.fdg` | C++ of `TerraWeaveHorizon.h` |
| Maps from a seed: noise, relief, rivers, cliffs, caves, lanes, symmetry, where players start; mines, trees and beasts on them, and what joins their parts | `map_noise.fdg`, `map_ground.fdg`, `map_shape.fdg`, `map_join.fdg`, `map_fill.fdg` | C++ of `engine/game/gen/GenNoise.cpp`, `GenField.cpp`, `GenDistance.h`, `GenTerrain.cpp`, `GenContent.cpp` |
| A whole map from a request: ready sets, settings, symmetry, starts, fair ways, regions, the document that comes out; cities and worlds too | `map_request.fdg`, `map_build.fdg`, `city_build.fdg`, `planet_build.fdg`, `map_maker.fdg` | The rest of `engine/game/gen`; `MapGen.cpp` there answers what the makers ask about a grid or a started match |
| Planets and moons of maps; a sphere of six squares | `planet_land.fdg`, `planet_fill.fdg`, `cube_sphere.fdg` | C++ of `GenPlanet.cpp` |
| Cities of maps: streets, blocks, houses, parks, people and cars | `city_plan.fdg`, `city_fill.fdg` | C++ of `GenCity.cpp` |
| Caves: how far a wall is, blocks of walls, an index of places, shafts to the ground, rays | `cave_field.fdg`, `cave_mesh.fdg`, `cave_index.fdg` | C++ of `engine/world/TerraWeaveCaverns.h`, `...Mesh.h`, `...Entrances.h`, `...VolumeSnapshot.h`, `...SdfSpatialIndex.h`, `...Raycast.h`; where bodies go: [caves](caves.md) |
| Walls of caves in different detail fit each other | `cave_seam.fdg` | C++ of `...SeamAudit.h`, `...LodWeld.h`, `...LodTransition.h`, `...LodPolicy.h`, `...MixedLodPlan.h` |
| Holes in the ground above caves, collars that close them, caves in planets, walls as solid bodies | `cave_hole.fdg`, `cave_rim.fdg`, `cave_chart.fdg`, `cave_body.fdg`, `edge_set.fdg`, `solid_triangle.fdg` | C++ of `...SurfaceCut.h`, `...SurfaceGroup.h`, `...RimTransition.h`, `...PlanetCut.h`, `...PlanetSurface.h`, `...VolumeCollision.h`, `...OwnedRimGroup.h`, a part of `...OwnedRimChunk.h` and `engine/render/TerraWeaveCavernsRimPayload.h` |
| Fields over a map: fire, water, gas, creep, how they grow, flow and burn; as text and in saves | `map_fields.fdg` | the steps in C++ of `engine/game/GridFields.cpp`, text of `GridFieldData.cpp` |
| The surface of pools, rivers and falls to draw | `water_sheet.fdg` | C++ of `NereidWaterSurfaceMesh.h`, `NereidCascades.h` |
| What a unit sees: lines of sight over relief, woods and walls, the fog of war on flat and round maps | `fog_sight.fdg`, `planet_sight.fdg` | `game/vision.fdg` handles matches. `VisionLos.h` retains the flat GPU viewer interface. |
| Streets for traffic: lanes, crossings, what is joined to what | `traffic_net.fdg`, `road_rows.fdg` | C++ of `engine/game/TrafficRoads.cpp` |
| Cells of a map: where one may walk, room for large units, steps, sand, heights | `map_cells.fdg` | C++ of `engine/game/MapGrid.cpp` |
| Shapes a face can be bent to: packed lists, moved vertices, brushes, transfer to simpler meshes; the nearest place on a surface | `face_shapes.fdg`, `near_surface.fdg` | C++ of `engine/character/vivid`: `SparseMorph.cpp`, `MorphLod*.h`, `MorphAuthoring.h`, a part of `SkinSeamSplit.h` |
| Which vertex of a posed mesh an author points at | `skin_pick.fdg` | C++ of `ViewportSculptPick.h`, `SkinnedWeightPick.h`, `SculptPickBvh.h`, `SculptSkinningPlan.h` |
| Weights of skin: seams, brush, transfer to simpler meshes | `skin_weights.fdg` | C++ of `SkinSeamAnalysis.h`, `SkinWeightAuthoring.h`, `SkinWeightLodTransfer.h` |
| Hair: growth, movement, contacts with the head and with other strands, ribbons | `hair.fdg`, `hair_contacts.fdg` | C++ of `HumanGroom.cpp`, `GroomSelfCollision.h`, `GroomSegmentCollision.h` |
| Looks of people: controls, graphs of skin, eyes, hair, teeth and cloth, their pictures, the shape of the body | `look_fields.fdg`, `look_graph.fdg`, `people_look.fdg`, `people_surfaces.fdg`, `body_shape.fdg` | C++ of `HumanAppearance.h`, `HumanAppearanceBake.h`, `HumanMaterials.cpp` |
| Faces: moods, mouths of speech, blinks and glances of a face that idles; controls that shape a face, scans, boards to pick on | `face_mix.fdg`, `face_idle.fdg`, `face_form.fdg` | C++ of `Face.cpp`, `HumanIdleFace.h`, `HumanFaceShape.cpp` |
| People from MetaHuman: what names tell, skin under clothes, weights that jump, the way of hair cards | `metahuman.fdg`, `dressed_body.fdg`, `skin_repair.fdg`, `card_ways.fdg` | C++ of `MetaHumanAdapter.cpp` |
| People as files: what describes a person, what belongs to an imported one, how a coarse face lies on a fine one | `people_dna.fdg`, `people_files.fdg`, `lod_map.fdg` | C++ of `HumanDNA.cpp`, `HumanImport.cpp`, `MorphLodMapping.h`, `SkinLodSeamRemap.h`, `SkinSeamSplit.h` |
| Jaw and eyes over a pose, bones that an author moves, skins tied again; clothes and a body with its build worked in; a person of round shapes | `people_rig.fdg`, `wardrobe.fdg`, `people_doll.fdg` | C++ of `HumanRig.cpp`, `RigAuthoring.h`, `BindPoseRebind.h`, `HumanWardrobe.cpp`, `HumanPreview.cpp` |
| Previews: breath, glances, weight on one leg; skeletons of clothes that follow; scalps; light in a mouth | `people_motion.fdg`, `mouth_shade.fdg` | C++ of `HumanPreviewAnimation.h`, `HumanWalkPreview.h`, `ScalpSkinning.h`, `HumanMouth.h`, `ActorMouth.h` |
| Streets of a city for cars and people: crossings, where to walk, turns of long and wide cars, the way to an address, stops and lines of buses | `traffic_map.fdg`, `traffic_walks.fdg`, `traffic_turns.fdg`, `traffic_routes.fdg`, `traffic_stops.fdg` | C++ of `engine/game/Traffic.cpp`, `TrafficCity.cpp`, `TrafficCommute.cpp` |
| The step of a character's body: stance, slide along walls, steps, walls at its side, the rope | `body_walk.fdg` | C++ of `engine/actor/ActorMotor.cpp` |
| Bots that fight: whom they see, where they go, when they shoot; ways over points, floors for a navigation mesh | `bot_mind.fdg`, `bot_ways.fdg` | C++ of `engine/bots/Combatant.h`, `Navigation.h`, `NavMesh.h` |
| Sums of products and angles in 32-bit floats for scripts, the way of a straight line over a grid | `script_float.fdg` | C++ of `engine/game/ScriptIeee.cpp` |
| Tiles of 2D games: files of tiles, which tiles a cell shows, the ground that tiles make | `tile_maps.fdg` | C++ of `engine/game/Tiles.cpp` |
| The ground as a computer player sees it: how wide ways are, what is overlooked, ways that avoid it, distances | `rival_ground.fdg` | C++ of `engine/game/ComputerPlayerTerrain.cpp` |
| Lanes between buildings, on flat maps and planets | `lanes.fdg` | C++ of `engine/game/Lanes.cpp` |
| Diplomacy of campaigns: requests, treaties, lords and their vassals, payments, saves and what players see | `campaign_treaties.fdg`, `json_out.fdg` | C++ of `engine/game/StrategicDiplomacy.h`, `StrategicTreatyEconomy.h` |
| Routes of a map: their data, lines that units walk, flights, a screen | `routes_data.fdg` | C++ of `engine/game/RoutesData.cpp` |
| Rules of a game: resources, types, weapons, effects, techs, modes, raids, fields and all other blocks | `rules_data.fdg`, `rules_doc.fdg`, `rules_names.fdg`, `rules_game.fdg`, `rules_effects.fdg`, `rules_originals.fdg`, `rules_modes.fdg`, `rules_mech.fdg`, `rules_raid.fdg`, `rules_fields.fdg`, `rules_packets.fdg`, `rules_read.fdg` | C++ of `engine/game`: `GameData.cpp`, `EffectsData.cpp`, `OriginalsData.cpp`, `FidelityData.cpp`, `ModesData.cpp`, `MechData.cpp`, `MechData4.cpp`, `RaidData.cpp`, `GridFieldData.cpp` |
| What happens in a match on a grid: economy, building, orders, movement, targets, weapons, shots, effects, abilities, dungeons, raids, traffic, progress, modes, triggers, the computer player | `game/*.fdg` (228 modules), a library of its own: `nemi_game_fdg.fdg` | C++ of the systems, commands and `ComputerPlayer*.cpp` of `engine/game` |

## The systems of a match

`engine/fledge/nemi_game_fdg.fdg` with `engine/fledge/game/` is a library of its own (`engine/game/fledge/generated`). It is made in both number modes into one
C file; `NEMI_NUMERIC_FLOAT` chooses.

- **The match is lent.** `engine/game/fledge/MatchSession.cpp` hands the whole match to Fledge (`MatchCrossing.cpp` writes every pool and resource as words) and
  takes back only the sections that changed. While systems registered by `sim.addFledgeSystem` follow each other the match stays in Fledge. Whoever asks the
  simulation for its world, events, players or random numbers takes it back first (`Simulation::settle`), so C++ never sees an old state.
- **A system** is a case of `run` in `nemi_game_fdg.fdg`, an item of `MatchSystem` and a line `run("name", MatchSystem::Name)` in `GameCore::setup`. Order is part
  of the rules.
- **A call from C++** (`dealDamage`, `castAbility`, ...) is a case of `calls.fdg`, an item of `MatchCall` and `callMatch(sim, MatchCall::Name, args)`.
- **A new component or field** goes into the struct of its module in `engine/fledge/game/` and into both directions of `MatchCrossing.cpp`, in the same place.
- **Scripts and native modules** still work on the world of C++: Fledge asks `Session::host`, the match goes back, they act, the match goes over again.
- Changes of rules of a match belong in the Fledge module only. What is left in `engine/game/*.cpp` reads rules, sets a match up, saves it and answers views.

Slow places, to be tuned after the move (`grid_fields_perf_256` fails until then): handing a match over and back 3 to 5 ms in a tick, a hook of a script about 10 ms, every call of C++ from a script
is a round trip of its own. All of it goes away when setup, saves and the world itself are in Fledge.

## Measurements and differences

Linux, x64, Release, GCC. Results are the same to the bit; `tests/fledge/trees.cpp` and `water.cpp` keep digests of the C++, `tree_foliage.cpp`, `tree_mesh.cpp`
and `plants.cpp` keep sums of its meshes and pictures.

| Work | Before | Now |
| --- | --- | --- |
| An oak grows, 29742 nodes | 311 ms | 57 ms |
| A London plane grows, 16029 nodes | 177 ms | 26 ms |
| A spruce grows, 25179 nodes | 6.5 ms | 5.1 ms |
| A small tree by recipe, near and far | 0.78 us, 0.21 us | 0.82 us, 0.26 us |
| A tree by recipe with all twigs | 11.0 us | 10.1 us |
| Dead wood of that tree | 3.7 us | 4.3 us |
| Light and sprigs of a grown oak | 21.5 ms | 21.2 ms |
| Its mesh: near, middle, far | 4.7, 2.65, 2.3 ms | 4.8, 1.6, 1.2 ms |
| Meshes of ten older species, 120 trees | 278 ms | 121 ms |
| Their meshes at an age, 144 trees | 559 ms | 268 ms |
| Capsules of their limbs, 120 trees | 4.55 ms | 4.45 ms |
| Shoots of 80 crowns, 1.35 million leaves | 88 ms | 91 ms |
| Copies of sprigs, cones, plans of a life | 12.0, 3.2, 14.3 ms | 11.3, 1.3, 11.7 ms |
| 3200 views of a life | 30.7 ms | 32.4 ms |
| Close-ups of plants: sprigs, their pictures | 0.12, 8.2 s | 0.12, 7.0 s |
| Skins of leaves, bark, bark of a palm | 208, 738, 172 ms | 169, 684, 160 ms |
| Tufts of grass, close-up, film, game | 71.6, 59.2, 6.5 ms | 64.9, 57.9, 6.8 ms |
| Pictures of grass | 13.6 s | 11.9 s |
| Pictures of plants far away, two sets | 2.64, 2.24 s | 2.79, 2.12 s |
| Where 123492 rocks lie | 79 ms | 77 ms |
| Is a place in the water, how far is the bank | 211, 487 ns | 156, 354 ns |
| Current at a place: open, past obstacles | 891, 106 ns | 881, 84 ns |
| Height of a river, joint of rivers, a fall, wave of a planet | 137, 1386, 1421, 244 ns | 197, 1723, 1942, 328 ns |
| A bank washes away, sand settles | 155 ns, 79 us | 185 ns, 70 us |
| A flood runs down | 189 us | 192 us |
| Boxes and rings from the cells of a map | 19.8 us, 3.4 ms | 16.4 us, 1.6 ms |
| Meshes of a pool and of a fall | 147, 10 us | 174, 12.5 us |
| A step of a forest: 4600, 6100, 61390 plants | 2.9, 3.4, 74.7 ms | 0.6, 1.7, 30.2 ms |
| Dead wood rots, what it feeds | 2.2, 2.0 ms | 1.1, 0.55 ms |
| Roots of a plant, look of a patch of grass | 168, 40 ns | 195, 61 ns |
| A stroke of digging, grass that it takes | 5.1, 0.46 ms | 4.9, 0.40 ms |
| 3000 patches of grass: put in, after a flood, as a shield of 16000 places | 0.93, 0.12, 2.8 ms | 0.55, 0.08, 2.4 ms |
| Height, slope, climate at a place | 137, 533, 176 ns | 163, 493, 218 ns |
| Height on a planet, on mountains | 231, 332 ns | 235, 363 ns |
| A piece of land, its plants | 1.12, 1.10 ms | 0.27, 0.84 ms |
| The horizon on a phone, usual, high | 2.1, 9.6, 25.5 ms | 1.5, 8.3, 23.7 ms |
| 2160 maps of 12 kinds, the sum | 10.1 s | 8.6 s |
| 69 cities and planets of `tests/fledge/map_fill.cpp` | 1.48 s | 1.25 s |
| Caves: is a place empty, how far is a wall, with changes, with their index; 48000 places, 7200 with changes | 59, 51, 37, 173 ms | 50, 50, 38, 182 ms |
| Blocks of caves, the index of changes | 304, 16 ms | 45, 1.6 ms |
| Walls of blocks: 16, 33 places wide, with changes, with their index | 1640, 379, 594, 260 ms | 81, 33, 44, 43 ms |
| Walls from a function of the caller | 10.3 ms | 8.8 ms |
| Shafts to the ground, rays with an index and without | 1604, 229, 15.5 ms | 355, 151, 7.4 ms |
| Room to stand, ways between two places | 149, 76 ms | 131, 32 ms |
| Walls of neighbours: weld, plan, faces, stitch, detail | 338, 483, 605, 40, 5.1 ms | 105, 155, 415, 39, 2.4 ms |
| Holes: in ground, in tiles, a group of tiles, corners on the grid of caves | 91, 80, 148, 46 ms | 52, 39, 85, 47 ms |
| Shafts trimmed, collars, both for blocks of caves, one block | 103, 44, 646, 273 ms | 20, 17, 233, 80 ms |
| Walls as solid bodies | 286 ms | 81 ms |
| Caves in planets | 7.2 ms | 4.7 ms |
| Fields over a map of 256 by 256 cells, all in use: fire, water, mud, creep, heat | 1.14, 2.22, 1.81, 0.83, 1.78 ms | 0.82, 1.18, 1.56, 0.40, 0.63 ms |
| Fields saved, as text, from text, nothing in use | 991, 829, 374, 0.44 us | 328, 631, 389, 0.33 us |
| One cell of a field, a circle of 3 or 20 cells | 14 ns, 0.78, 26.5 us | 62 ns, 0.84, 23.0 us |
| Sight over hills; round maps: hills, sight | 794 to 1421, 377 to 3835 us | 314 to 1171, 170 to 3093 us |
| Streets of 132 roads | 3.64 ms | 3.26 ms |
| Cells of a map: room, a block, steps, sand, heights | 2631, 12, 1509, 1740, 3359 us | 378, 2.8, 1185, 1443, 465 us |
| Shapes of faces: pack, move, gather, project, spread, copy, merge, match, brush | 5.86, 1.12, 1.57, 17.1, 9.35, 8.61, 11.3, 135, 7.69 ms | 5.1, 1.02, 1.04, 6.73, 4.30, 7.09, 4.65, 1.25, 0.95 ms |
| Picking: plan, tree, pose, refit, 1000 picks | 4.30, 26.4, 0.98, 1.03, 11.2 ms | 1.37, 8.31, 0.71, 1.02, 10.7 ms |
| Weights of skin: seams, brush, apply, transfer | 21.0, 50.7, 1.82, 26.6 ms | 0.31, 0.33, 0.29, 5.65 ms |
| Hair: growth of 3000 strands, a step, with contacts of points; 900 with contacts of lines; on a surface | 1.06, 5.7, 94, 98, 267 ms | 0.85, 5.0, 23, 35, 17.8 ms |
| Hair: ribbons, 100 poses of an actor, a surface made, roots put on it, moved | 0.99, 0.51, 1.25, 4.1, 0.18 ms | 1.03, 0.51, 0.44, 0.89, 0.09 ms |
| Looks: 7 surfaces, 12 materials, 12 pictures of 512, 100 bodies | 0.49, 2.86, 1700, 18.9 ms | 0.50, 2.92, 276, 0.49 ms |
| Shape of a head of 22801 points: 2 controls, all, 128 places, a scan, a board to pick on, skin at 1000 places | 86, 109, 80, 47, 15, 8.5 ms | 7, 22, 26, 11, 1.6, 0.85 ms |
| Faces, 1000 times: mixed, a mood, mouths, idle, an idle that lives, talk | 165, 12, 70, 228, 598, 84 us | 156, 42, 90, 173, 471, 130 us |
| MetaHuman: skin under clothes, weights that jump, 6000 cards, names, joints that follow | 1790, 43.7, 6.2, 0.78, 0.75 ms | 1150, 26.4, 5.3, 0.054, 0.017 ms |
| Preview: a clip, skeletons found and moved, a scalp of 6000, light in a mouth | 2722, 14.1, 7.4, 473, 19.3 us | 1325, 8.9, 6.1, 89, 6.3 us |
| Meadows: 4608 blades of two kinds, one blade | 1821, 1575, 0.39 us | 1350, 1074, 0.35 us |
| Brushes 40 wide on 513 x 513 samples: raise, smooth, noise, erode, stamp, material, things strewn | 243, 439, 1009, 817, 419, 374, 93 us | 196, 381, 810, 681, 411, 362, 93 us |
| Fire and wind for a picture: a view, a signature, effects, tornadoes with 593 scars, a field of wind | 468, 0.26, 15.2, 18.4, 19.6 us | 472, 0.22, 13.4, 20.3, 12.6 us |
| A page for a building of 8000 triangles, its triangles by room | 997, 0.33 ms | 180, 0.16 ms |
| Slides of 16384 and of 3 corners, erosion zones read, one place in 13 zones | 11937, 1.79, 11.9, 0.086 us | 3233, 1.32, 10.7, 0.094 us |
| Rings on water, 256 of them: for a tile, for all water, grow and one tile, for the card | 82, 813 ns, 6.1, 3.3 us | 100, 775 ns, 6.4, 2.4 us |
| Map of the current of a lake, of a river | 614, 1623 us | 243, 1128 us |
| Snow: a fine tile of 65, a height with tracks, what changed by 2000 tracks, tiles for them | 15.5, 0.174, 58, 60 us | 17.1, 0.145, 51, 56 us |
| A tile of ground of 65 on dug heights 25 cm and 1 m apart, snow on it | 841, 566, 609 us | 282, 154, 418 us |
| A person as text: checked, read, written | 0.40, 9.6, 17.7 us | 0.63, 10.3, 11.7 us |
| What belongs to an imported person: checked, read, written | 0.22, 2.0, 2.4 us | 1.06, 7.5, 6.9 us |
| A face over a pose of 300 nodes, two moved bones, a skeleton of 300 tied again | 4.39, 5.53, 35.7 us | 2.68, 4.27, 43.5 us |
| A coarse face of 5000 spots: checked, read, written; seams of 3000 split | 17.6 us, 2.15, 6.0, 4.25 ms | 31 us, 2.68, 5.9, 1.26 ms |
| Clothes: a recipe checked, a body of 60000 vertices with its build | 14.0 us, 40.1 ms | 5.4 us, 9.7 ms |
| A figure of round shapes | 18.5 ms | 7.2 ms |
| A city of 256 x 256 tiles with its crossings; a net of streets at once | 276 us, 2.66 ms | 258 us, 2.3 ms |
| Stops of buses, their lines, on curved streets | 10.7, 122 us | 8.7, 81 us |
| A car goes on: a new way, to an address, a long car, a wide one | 0.76, 1.62, 4.2, 4.4 us | 0.77, 1.9, 2.6, 3.3 us |
| A wide car on a square net | 28.5 us | 10.7 us |
| A step of a body, among boxes; with modes | 0.23, 0.75 us; 0.94, 1.36 us | 0.28, 0.84 us; 1.08, 1.55 us |
| A bot thinks, among 12 people; over 14 points | 2.66, 30.3 us | 2.57, 15.5 us |
| A way over 60 points between boxes; the floors and rooms of 60 x 60 m | 141 us, 22.1 ms | 41 us, 20.7 ms |
| Scripts: a sum, a sum of two products, an angle, sine with cosine, a line over a grid | 40, 49, 1478, 1602, 627 ns | 37, 65, 281, 561, 679 ns |
| Tiles: a file of 12 sorts; a layer of 256 x 256 read, written; the ground of it; all its cells | 6.9, 523, 130, 979, 1570 us | 13.7, 62, 91, 399, 1477 us |
| Ground of 256 x 256 cells with cliffs for a computer player, a way, distances | 4.6, 9.0, 2.9 ms | 1.4, 8.4, 2.0 ms |
| The lanes of 9 buildings with their ways: flat, on a planet | 0.44, 5.5 ms | 0.44, 5.6 ms |
- Leaves, grass and rocks against the old C++ built by Clang: 123492 rocks, all sizes, close-ups, skins, sheets, bark, far plants and the pictures of 20
  species of 21 are the same to the bit. In 14 of 135 meshes of grass a few numbers have another last bit, because GCC works out powers of
  constants itself. The skin of an acacia leaflet now ends at the edge of the leaflet; the C++ took the edge of the whole leaf for it (3 %
  of the pixels, at most 60 of 255).
- A sprig is not kept in C++: `LeafSprig` is its species, seed, form and size, and Fledge makes it again (0.05 ms) where it is drawn.
- Lights in a crown are compared only with the nodes that are new to them. The C++ began again with all nodes for every light when one
  node was full.
- `GPU-TWIN: exempt` and `SIMD: exempt` for trees: once for each tree when a place loads, and each branch depends on the ones before it.
- Still slower than the C++: views of a dying tree (1.05), one of two pictures of far plants (1.05), and single questions of less than 2 us, by the 20
  to 80 ns of a call from C++. The entry of small calls gets quicker with the compiler; systems that ask them move to Fledge with the ECS, and then
  nothing crosses the border. The times of one run differ by a tenth on the shared machine.
- Water: all numbers of the simulation are the same to the bit. The 2973 meshes of water have the same points and triangles; a place differs by at most
  0.02 mm, because GCC joined multiplications and additions differently.
- Forests, soil, land, horizon and maps are the same to the bit; `tests/fledge/forest.cpp`, `land.cpp`, `horizon.cpp`, `map_make.cpp` keep digests of
  the C++.
- Maps: where a rotated start fell outside of a narrow map, the C++ read beyond its memory. Now a place is taken whose images all lie on the map, and
  all other maps are what they were. `cellMin` and `cellMax` of the grid had no caller and are gone.
- `GPU-TWIN` for land and noise of maps: the shader of the noise of maps stays the twin of `map_noise.fdg`, `tests/render/compute_gpu_*` compare them.
  The rest is made once when a place loads.
- Cities: the C++ gave other cities with GCC than with Clang, because it drew several random numbers in the arguments of one call. Now every build gives
  the cities of Clang.
- Caves are the same to the bit, and the same requests are refused; `tests/fledge/caves.cpp`, `cave_seams.cpp`, `cave_holes.cpp` keep digests of the C++.
  The index of changes has cells whose size is a power of two, and the limits on its lists are gone from `CaveSdfIndexConfig`: nothing is cut off.
- Slower than the C++: single questions about a hole or a height in caves and one cell or a small circle of a map field, by the time of a call from C++
  (1.1 to 1.6 ms for 240 of the first with their setup, 1.3 to 1.5 ms for 8200 of the second, about 50 ns for a cell).
- `CubeSphere` of `engine/world` stays in C++ next to `cube_sphere.fdg` as long as its users ask for one place at a time from C++.
- Sight, streets, cells of maps, shapes of faces, picking, weights of skin, hair and looks are the same to the bit; `tests/fledge/fog_sight.cpp`,
  `planet_sight.cpp`, `traffic_net.cpp`, `face_shapes.cpp`, `skin_pick.cpp`, `skin_weights.cpp`, `hair.cpp`, `people_looks.cpp` keep digests of the C++.
  Two exceptions: on a surface of triangles hair takes the first of equally near triangles, the C++ took the one its tree met first; and a graph of
  a look has each constant once, so looks with nearly all controls set fit the 192 nodes of a graph where the C++ refused them.
- Most of the time of a look goes into the compiler of graphs in C++ (`engine/render/graph`), which belongs to the renderer.
- Faces, MetaHuman, previews, scalps and mouths are the same to the bit; `tests/fledge/people_faces.cpp`, `people_metahuman.cpp` and
  `people_motion.cpp` keep digests of the C++. Slower are only calls of less than 0.15 us (moods, mouths, talk, how far lips are open), by the
  time of a call from C++.
- Meadows, brushes, fire and wind for a picture and pages of buildings are the same to the bit; `tests/fledge/meadow.cpp`, `ground_brush.cpp`,
  `nature_cues.cpp`, `building_pages.cpp` keep digests of the C++. Where two flames or scars have the same key, their order was not fixed
  before; now it is. If a building has several faults, another one of them may be named.
- Buildings as `.glb` files (`glb_out.fdg`, `engine/buildings/BuildingGlbWriter.h`): 40 made-up buildings give the same data to the byte and the same
  JSON as the C++, only its numbers now have all digits of a float (the C++ wrote six) and empty lists are left out. A mesh of 200,000 points takes
  as long as before (20 to 30 ms on a busy machine).
- Slower are one look into the field of fire and wind (12 to 79 ns), the sounds of fires and tornadoes (0.85 to 1.4 us) and the smallest dab (58 to
  79 ns), by the time of calls from C++, and the choice among hundreds of scars (up to 1.1).
- Slides, zones, rings, currents, snow on flat ground and tiles of ground are the same to the bit; `tests/fledge/water_banks.cpp` and `snow_ground.cpp`
  keep digests of the C++. The index of rings puts them in stripes instead of an exact order: it looks at the same rings or a few more.
- Slower: a few calls of less than 0.3 us (a place among zones, a height of snow without tracks, 12 rings that grow), by the time of calls from C++.
- People as files, joints, clothes and the figure of round shapes are the same to the bit; `tests/fledge/people_dna.cpp`, `people_files.cpp`,
  `people_rig.cpp`, `people_doll.cpp`, `lod_map.cpp` and `wardrobe.cpp` keep digests of the C++. A whole number with an exponent, such as 1e2, is now taken
  where a count stands.
- Slower: files of an imported person and of a coarse face, which are read once at an import and pass as text from C++, and a skeleton tied again (1.2),
  which an author does by hand. They wait for JSON values that stay in Fledge.
- The ground and the ways of a building between its boxes (`building_ground.fdg`, `engine/buildings/BuildingNavSource.h`), the packets of the
  states of lifts (`lift_frames.fdg`), the parts and stops of a drawn lift and the check of its model file (`lift_layout.fdg`, `lift_model.fdg`)
  are the same to the bit in both numeric modes, also for 2800 damaged documents and models; `tests/fledge/building_ways.cpp` keeps digests.
  All steps between neighbouring columns are found once with the heights: 60 buildings with all questions take 42 ms instead of 72.
- Documents of water, waterfalls and mouths of rivers (`water_files.fdg`, `engine/world/Nereid*Manifest.h`) are read from the rows of the JSON
  without copies of the tree, also the water of entities: a map with nine of them in 0.035 ms instead of 0.041. Numbers and messages are the same
  for 3000 changed documents in both modes (`tests/fledge/water_files.cpp`). A map whose mouths have two faults may name the other one.
- Traffic is the same to the bit; `tests/fledge/traffic_ways.cpp` keeps digests of the C++. One difference: where the way to an address led into a one-way
  road from the wrong side, the C++ read before the start of a list. Now the car takes that road.
- Slower in traffic: single questions on streets without curves (a new way 0.04 to 0.2 us, a door 0.08 to 0.15 us, the axles of a car 12 to 31 ns), by
  the time of a call with many lists from C++.
- The step of a body and bots are the same to the bit, with and without modes; `tests/fledge/actor_motor.cpp` and `actor_bots.cpp` keep digests of the
  C++. The world of boxes (`SpatialWorld`) is an object of its own in Fledge that answers questions through C++. A step of a body is slower by 50 to 190 ns: the entry from C++, and with modes
  a second one for `locomotion.fdg`. Both go when bodies ask the world of boxes in Fledge.
- A bot asks only for the ways between points that its search meets, if its budget would allow all of them; else in the order of the C++.
- Arithmetic of scripts, tiles, the ground of a computer player and lanes are the same to the bit; `tests/fledge/script_float.cpp`, `tile_maps.cpp`,
  `rival_ground.cpp` and `lanes.cpp` keep digests of the C++. The view of 2D maps now asks for all cells at once (`resolveCells`).
- Slower: a file of tiles (7 us once in a game), one cell of tiles (24 to 66 ns), the sum of two products and a line over a grid in scripts, by the
  time of a call from C++.
- The walk of a person in a preview, captured walks, the light of a studio, pictures of cards and the lists for picking on the graphics card while
  sculpting (`people_walk.fdg`, `people_studio.fdg`, `sculpt_draw.fdg`) are the same to the bit; `tests/fledge/people_walk.cpp`,
  `people_studio.cpp` and `sculpt_draw.cpp` keep digests of the C++. Walks and lists of corners take 0.35 to 0.95 of the time before.
- Slower, to be tuned at the end: skin for the graphics card of a sculpted person (3.7 to 5.5 and 3.8 to 6.5 ms), looking a skin over again
  (too short to measure to 1.2 ms), the four lamps of a hall (0.05 to 0.11 us) and the wall of a studio (1.8 to 2.7 us), both once for a change of
  the light. A picture of a card of a megapixel takes 82 us, once when it is read; the compiler had left the C++ version out of the test program, so there
  is no time to compare it with.
- Faces of people on the graphics card and without it (`morph_bounds.fdg`, `face_routes.fdg`), the idle of a bust and the checks of what a view has
  sent to the card while sculpting (`sculpt_sent.fdg`) are the same to the bit; `tests/fledge/face_stream.cpp` and `sculpt_sent.cpp` keep digests of
  the C++. A face that is on the card already takes 11 ms instead of 34 for its second person, the box of a moved face 0.8 us instead of 1.1.
- Slower, to be tuned at the end: the check of a view of 8 parts (0.2 to 1.9 us; of 400 parts 166 to 183), a mesh with holes in front (1.1 to 2.1,
  180 to 212 us), numbers of the author's vertices (27 to 38 us for 100000, once for a mesh), weights of a face (0.08 to 0.11 us) and its shapes in a
  pose (0.02 to 0.05 us).
- What people do in a tick of a match (`match_people.fdg`: shots, harm, actions, blades, thrown things, plain bots, rounds, the end) works in the
  components of the ECS themselves; `engine/actor/ActorPeople.cpp` lends the columns and answers for the world of boxes, bags, gear and events. Whole
  random matches of six kinds are the same to the bit; `tests/fledge/match_people.cpp` keeps digests of the C++.
- Slower, to be tuned at the end: a tick of 40 people by 0 to 20 % (95 to 106 us plain, 122 to 144 us with a bomb, 106 to 105 us with blades), 300 ticks
  of 100 clients 246 to 317 ms. The columns are lent anew three times in a tick, and every sweep through the boxes is a question to C++.
- Errands of bots, people in the air, bodies and cars pushed apart (`people_places.fdg`) and programmed shots (`flights.fdg`) are the same to the bit in
  fourteen kinds of random matches. A tick of 40 people takes, C++ before and now: with programmed shots 666 and 678 us, houses 288 and 118, bots in
  houses 901 and 480, a car park 64 and 62.
- Slower, to be tuned at the end: a tick of 40 people with 30 units of a grid around (102 to 124 us, with buildings among them 115 to 136), in the
  air of the last standing (51 to 57 us).
- Joints of imported people that follow others and what hangs on the head (`follow_rig.fdg`) are the same on 400 random skeletons
  (`tests/fledge/follow_rig.cpp`, numbers to 1/512). Slower, to be tuned at the end: 12 joints, a jaw and eyes 1.6 to 2.3 us.
- Files of people, coarse faces and skeletons read and write JSON in Fledge now. Reading and checking an imported person is still slower (0.31 instead of
  0.20 us, 2.7 instead of 1.9 us), 100,000 offsets of shapes take 147 ms instead of 128; a coarse face is written in 3.4 instead of 5.6 ms and split along its
  seams in 2.0 instead of 3.9 ms; checking it takes 21 instead of 17 us, tying 300 bones again 46 instead of 40 us.
- Diplomacy is the same to the bit (`tests/fledge/campaign_treaties.cpp`) and quicker: the end of a turn 6 instead of 10 us, a save 50 instead of 60 us.
- Routes are the same to the bit (`tests/fledge/routes_data.cpp`, 60,000 documents). Slower: the rules of routes (0.1 to 0.6 us), one route read (1.2 to
  3.8 us), six lines of a route (14 to 16 us), how long a computer player feels a route is (0.06 to 0.84 us). A route is written in 10 instead of 30 us.
- Rules are the same to the bit, with the same messages and the same keys asked for: 107,000 documents, 358 of games, examples and tests and 300 changes of
  each; `tests/fledge/rules_files.cpp` keeps a digest of 149 of them. They take as long as before (a twentieth more on a busy machine). Differences: a kernel
  "consume" of a field without a "fuel" is refused (the C++ read behind the end of a list); keys of "raid.extraction" and "showUpgradeTarget" are heard
  by the tools that ask which keys a reader knows, the C++ asked a copy. Where rules have several faults, another one of them may be named.
- A struct of rules is one list of numbers between C++ and Fledge: a new field goes into `rules_data.fdg`, `rules_packets.fdg` (there and back) and
  `engine/game/fledge/RulesFields.h`, in the same place of each.
- Triggers and the environment (`rules_triggers.fdg`, `rules_environment.fdg`): 10,011 documents, whole and damaged, 0 differ from the C++.
- Rules "progression" are in [clients](clients.md). Still in C++: `expandDesigns`, `effectiveModes`, `buildInitialField`.

## Ready, waits for its callers

- `libraries/include/nemilib/world/WorldProcessesSuite.h` — `game/process_map.fdg` and `game/process_suite.fdg` read flags and install all seven groups with optional host callbacks. The original C++ hydration header still calls this API. [Native order and checks](../agent-handoffs/fledge-world-process-installers.md).
- `engine/world/TerraWeaveRootEvents.h`: `game/root_registry.fdg`, `game/process_roots.fdg` and `game/process_forest_falls.fdg` share planar and surface changes. [Native traces](../agent-handoffs/fledge-world-root-registry.md).
- `engine/world/TerraWeaveForestHarvestEcs.h`: `game/process_harvest.fdg` and `game/process_deadwood.fdg` persist removals, export wood and restore rooted recruits. [Archive and timing checks](../agent-handoffs/fledge-world-forest-harvest.md).
- `engine/vehicles/VehicleRules.cpp`: `game/vehicle_rules.fdg` reads driving settings and resolves types. Grid matches and actor files share the surface and wheel readers. [Native checks](../agent-handoffs/fledge-world-vehicle-rules.md).
- `engine/vehicles/Vehicles.h`: `game/vehicles.fdg` owns the types, defaults, seating and control API. The common host, step, rules and persistence modules below supply the remaining operations.
- `engine/vehicles/VehicleSystems.h`: `game/vehicle_host.fdg` owns the shared traversal and race lifecycle. Grid and actor matches supply bindings. [Native checks](../agent-handoffs/fledge-world-vehicle-host.md).
- `engine/vehicles/Vehicles.cpp`: `game/vehicles.fdg` owns ordered queries, vehicle creation, seats, locks and pilots. `game/vehicle_drive.fdg` uses the common stick solver.
- `engine/vehicles/VehicleStep.cpp`: `game/vehicle_step.fdg` handles settling, motion, impact attribution and occupant poses in both hosts.
- `engine/vehicles/VehiclePersistence.cpp`: `game/persistence.fdg` and `game/outside.fdg` cover controller, seat and occupant records, validation and both deck hash layouts.
- `engine/vehicles/VehicleRace.cpp`: `game/vehicle_race.fdg`, `game/race_files.fdg`, `game/drive_setup.fdg` and `game/persistence.fdg` cover setup, positions, racer views, checksum and bytes. [Native traces](../agent-handoffs/fledge-world-race-positions.md)
- `engine/vehicles/VehicleRace.h`: `game/vehicle_race.fdg` owns the resource and queries, `game/vehicle_host.fdg` provides start, pedals and after.
- `engine/mechanics/VehicleData.h`: `rule_cars.fdg` and `game/vehicle_files.fdg` load vehicles, damage zones, tracks, surfaces and map zones. [Native comparisons](../agent-handoffs/fledge-world-match-vehicle-damage.md)
- `engine/mechanics/VehicleDamage.h`: `game/vehicle_damage.fdg` and `vehicle_harm.fdg` own health, nearest zones, ordered damage and repair events and performance.
- `engine/mechanics/Vehicles.h`: `game/vehicle_files.fdg` combines controllers, zones and seats in `Kind` with `valid_kind`.
- `engine/mechanics/VehicleControllers.h`: `vehicle.fdg` and `game/vehicle_controllers.fdg` cover four controller types, state and configuration checks, suspension access, reports, respawn and collision response. [Mac float differences and independent traces](../agent-handoffs/fledge-world-match-vehicles.md)
- `engine/mechanics/Traffic.h`: `traffic.fdg`, `game/traffic_setup.fdg` and `game/traffic.fdg` cover road networks, lane and kerb queries, lights, steering and walking. [Comparisons and separate vehicle results](../agent-handoffs/fledge-world-match-traffic.md)
- `engine/mechanics/Senses.h`: `senses.fdg` and `game/senses.fdg` own step, validation, perception queries, search and despawn cleanup. `game/dungeon.fdg` uses the campaign defaults. [Comparisons](../agent-handoffs/fledge-world-match-senses.md)
- `engine/buildings/BuildingAgentNavigation.h`: `game/building_agents.fdg`, `game/building_agent_systems.fdg`

C++ that calls these moves soon itself, so nothing in C++ calls them yet. The old C++ goes together with its callers.

`engine/fledge/archive.fdg` is the bytes of a save, for `engine/core/Archive.h`. Its test holds the bytes that the C++ gave. Everyone who
reads or writes a save in Fledge takes this module instead of a reader of their own.

- `engine/world/ground/SoftGround.h`: `soft_ground.fdg`, `ground_world.fdg`, `archive.fdg`
- `engine/world/ground/SoftGround.cpp`: `soft_ground.fdg`, `ground_world.fdg`
- `engine/world/ground/SoftBody.h`: `soft_body.fdg`, `ground_world.fdg`, `archive.fdg`
- `engine/world/ground/SoftBody.cpp`: `soft_body.fdg`, `soft_ground.fdg`, `ground_world.fdg`
- `engine/world/heat/HeatField.h`: `heat.fdg`, `heat_world.fdg`, `archive.fdg`
- `engine/world/heat/HeatField.cpp`: `heat.fdg`, `heat_world.fdg`, `game/matter_setup.fdg`
- `engine/game/gen/MapGen.h`: `game/match_setup.fdg`, `game/map_made.fdg`, `game/battle_map.fdg`, `map_request.fdg`, `map_maker.fdg`, `hashes.fdg`
- `engine/game/gen/GenDistance.h`: `map_ground.fdg`
- `engine/game/gen/GenNoise.h`: `map_noise.fdg`, `hashes.fdg`, `soft_ground.fdg`
- `engine/game/gen/GenNoise.cpp`: `map_noise.fdg`, `hashes.fdg`, `soft_ground.fdg`
- `engine/game/gen/GenSeed.h`: `map_request.fdg`, `rules_doc.fdg`
- `examples/native/universal_ai_gather/native/GatherModule.h`: `game/gather_module.fdg`, `game/gather_slots.fdg`
- `examples/native/universal_ai_gather/native/CommunityInspector.h`: `game/gather_inspector.fdg`, `game/gather_journal.fdg`
- `examples/native/universal_ai_gather/native/Community.h`: `game/gather_community.fdg`, `game/gather_culture.fdg`, `game/gather_society.fdg`, `game/gather_offices.fdg`, `game/gather_lab.fdg`
- `examples/native/universal_ai_gather/native/CommunityCreativity.h`: `game/gather_creativity.fdg`, `game/gather_module.fdg`
- `examples/native/universal_ai_gather/native/CommunityEvolution.h`: `game/gather_evolution.fdg`
- `examples/native/universal_ai_gather/native/CommunityLlmStrategy.h`: `game/gather_llm_strategy.fdg`
- `examples/native/universal_ai_gather/native/CommunityReports.h`: `game/gather_reports.fdg`
- `examples/native/universal_ai_gather/native/CommunityStory.h`: `game/gather_story.fdg`, `game/gather_journal.fdg`
- `engine/game/Script.h`: `game/rule_scripts.fdg`
- `engine/game/ScriptEngine.cpp`: `game/rule_scripts.fdg`
- `engine/game/ScriptInternal.h`: `game/rule_scripts.fdg`
- `engine/game/ScriptCommands.cpp`: `game/script_commands.fdg`, `game/rule_scripts.fdg`
- `engine/game/ScriptCommandWire.h`: `game/rule_scripts.fdg`
- `engine/game/ScriptTerritory.cpp`: `game/rule_api.fdg`
- `engine/game/RaidApi.cpp`: `game/rule_heroes.fdg`
- `engine/game/ProgressionApi.cpp`: `game/rule_heroes.fdg`
- `engine/game/EncountersApi.cpp`: `game/rule_heroes.fdg`
- `engine/game/CareerApi.cpp`: `game/rule_town.fdg`
- `engine/game/PromptApi.cpp`: `game/prompts.fdg`
- `engine/game/CommerceApi.cpp`: `game/rule_town.fdg`
- `engine/game/ServicesApi.cpp`: `game/rule_town.fdg`
- `engine/game/DrivingApi.cpp`: `game/driving.fdg`
- `engine/game/GridFieldsApi.cpp`: `game/rule_fields.fdg`
- `engine/game/ScriptGrid.cpp`: `game/rule_grid.fdg`
- `engine/game/ScriptRoutes.cpp`: `game/routes.fdg`
- `engine/game/ScriptApi.cpp`: `game/rule_api.fdg`
- `engine/game/Campaign.h`: `game/carrying_over.fdg`
- `engine/game/Campaign.cpp`: `game/carrying_over.fdg`
- `engine/core/Archive.h`: `archive.fdg`, `game/archive.fdg`
- `engine/game/Save.cpp`: `game/save.fdg`
- `engine/game/Save.h`: `game/save.fdg`
- `engine/game/TriggerArchive.h`: `game/trigger_archive.fdg`
- `engine/game/EncounterCastArchive.h`: `game/encounter_cast_archive.fdg`
- `engine/sim/Simulation.h`: `game/match_run.fdg`
- `engine/sim/Simulation.cpp`: `game/match_run.fdg`
- `engine/sim/Execution.h`: `game/match_run.fdg`
- `engine/sim/PersistentEcs.h`: `game/persistent_ecs.fdg`
- `engine/sim/LiveEdit.h`: `game/live_command.fdg`
- `engine/sim/LiveData.h`: `game/live_command.fdg`
- `engine/sim/Replay.h`: `game/replay.fdg`
- `engine/sim/Replay.cpp`: `game/replay.fdg`
- `engine/sim/ReplayKeyframes.h`: `game/replay.fdg`
- `engine/sim/ReplayKeyframes.cpp`: `game/replay.fdg`
- `engine/sim/ScenarioTimeline.h`: `game/timeline.fdg`
- `engine/sim/ScenarioTimeline.cpp`: `game/timeline.fdg`
- `engine/sim/TimelinePrefix.h`: `game/timeline.fdg`
- `engine/sim/ExecutionTrace.h`: `game/execution_trace.fdg`
- `engine/game/GameCoreAccess.cpp`: `game/core_access.fdg`, `game/system_access.fdg`, `game/match_run.fdg`
- `engine/game/GameState.h`: `game/game_state.fdg`, `game/sides.fdg`, `game/pools.fdg`
- `engine/sim/SystemAccess.h`: `game/system_access.fdg`
- `engine/sim/PresentationEventQueue.h`: `game/held_events.fdg`
- `engine/sim/SharedStaticComponents.h`: `game/shared_values.fdg`
- `engine/sim/SharedStaticPersistence.h`: `game/shared_values.fdg`
- `engine/sim/RecurringWork.h`: `game/recurring_work.fdg`
- `engine/game/ColliderShape.h`: `game/collider_shape.fdg`
- `engine/game/GameCore.cpp`: `game/game_core.fdg`
- `engine/game/GameData.h`: `game/game_data.fdg`
- `engine/game/Encounters.cpp`: `game/encounters.fdg`
- `engine/game/Components.h`: `game/components.fdg`
- `engine/game/Traffic.cpp`: `game/traffic_reader.fdg`, `game/traffic_setup.fdg`, `game/traffic.fdg`, `game/saved_parts.fdg`
- `engine/game/TrafficPriority.h`: `game/traffic_priority.fdg`
- `engine/game/Driving.cpp`: `game/drive_setup.fdg`, `game/driving.fdg`, `game/vehicles.fdg`, `game/vehicle_race.fdg`
- `engine/game/Traffic.h`: `game/traffic.fdg`
- `engine/game/Planets.cpp`: `game/planets.fdg`
- `engine/game/DirectControl.cpp`: `game/direct_control.fdg`
- `engine/game/Raid.cpp`: `game/raid.fdg`
- `engine/game/Modes.cpp`: `game/modes.fdg`
- `engine/game/Routes.cpp`: `game/routes.fdg`
- `engine/game/Progression.cpp`: `game/progression.fdg`
- `engine/game/AbilityData.h`: `game/ability_data.fdg`
- `engine/game/FlowField.cpp`: `game/flow_field.fdg`
- `engine/game/Surface.cpp`: `game/surface.fdg`
- `engine/game/Environment.h`: `game/environment.fdg`, `game/weather_setup.fdg`, `game/match_run.fdg`, `rules_environment.fdg`
- `engine/game/Environment.cpp`: `game/environment.fdg`
- `engine/game/Arsenal.cpp`: `game/arsenal.fdg`
- `engine/game/FieldOps.cpp`: `game/field_ops.fdg`
- `engine/game/Originals.cpp`: `game/originals.fdg`
- `engine/game/Dungeon.cpp`: `game/dungeon.fdg`
- `engine/game/Fidelity.cpp`: `game/fidelity.fdg`
- `engine/game/MechData.h`: `game/mech_data.fdg`
- `engine/game/Effects.cpp`: `game/effects.fdg`
- `engine/game/DirectControl.h`: `game/direct_control.fdg`
- `engine/game/Encounters.h`: `game/encounters.fdg`
- `engine/game/Commerce.h`: `game/commerce.fdg`
- `engine/sim/ProjectileProgram.h`: `game/projectile_program.fdg`
- `engine/game/Triggers.h`: `game/triggers.fdg`
- `engine/game/Settlers.cpp`: `game/settlers.fdg`
- `engine/game/ServiceState.h`: `game/service_state.fdg`
- `engine/game/MapGridSphere.cpp`: `game/map_grid_sphere.fdg`
- `engine/game/ComputerPlayerHost.cpp`: `game/computer_player_host.fdg`
- `engine/game/MapHpa.cpp`: `game/map_hpa.fdg`
- `engine/game/Avoidance.cpp`: `game/avoidance.fdg`
- `engine/game/ModesData.h`: `game/modes_data.fdg`
- `engine/game/Mech.cpp`: `game/mech.fdg`
- `engine/game/RaidData.h`: `game/raid_data.fdg`
- `engine/game/Stats.h`: `game/stats.fdg`
- `engine/game/Arsenal.h`: `game/arsenal.fdg`
- `engine/game/GridFields.h`: `game/grid_fields.fdg`
- `engine/game/StdRules.cpp`: `game/std_rules.fdg`
- `engine/game/Raid.h`: `game/raid.fdg`
- `engine/game/Progression.h`: `game/progression.fdg`
- `engine/game/ProgressionData.cpp`: `game/progression_data.fdg`
- `engine/game/Driving.h`: `game/driving.fdg`
- `engine/game/ProgressionData.h`: `game/progression_data.fdg`
- `engine/game/FieldOps.h`: `game/field_ops.fdg`
- `engine/game/Mech.h`: `game/mech.fdg`
- `engine/game/Combat.cpp`: `game/combat.fdg`
- `engine/game/Tiles.h`: `game/tiles.fdg`
- `engine/game/GameplayActions.cpp`: `game/gameplay_actions.fdg`
- `engine/game/Damage.h`: `game/damage.fdg`
- `engine/game/RoutesData.h`: `game/routes_data.fdg`
- `engine/sim/ProjectileData.cpp`: `game/projectile_data.fdg`
- `engine/game/Colliders.h`: `game/colliders.fdg`
- `engine/game/HeatMap.cpp`: `game/heat_map.fdg`
- `engine/game/Career.h`: `game/career.fdg`
- `engine/game/Routes.h`: `game/routes.fdg`
- `engine/game/NativeRegistry.cpp`: `game/native_registry.fdg`, `game/project_modules.fdg`
- `engine/game/Native.h`: `game/native.fdg`, `game/native_registry.fdg`, `game/native_system.fdg`, `game/native_fields.fdg`, `game/native_views.fdg`, `game/native_code.fdg`. [Linked module API and limits](../agent-handoffs/fledge-world-native-config.md). C++ factories and consumers still include this header.
- `engine/game/Native.cpp`: `game/project_modules.fdg`, `game/native.fdg`, `game/native_registry.fdg`, `game/native_system.fdg`, `game/native_fields.fdg`, `game/native_code.fdg`, `game/native_views.fdg`, `game/twin_hook.fdg`, `game/match_run.fdg`. [Configuration, archive and hash checks](../agent-handoffs/fledge-world-native-config.md). C++ simulation and view callers still use this implementation.
- `engine/game/NativeSystem.h`: `game/native_system.fdg`, `game/native_registry.fdg`, `game/native_views.fdg`, `game/native.fdg`, `game/project_modules.fdg`, `game/match_audit.fdg`. [Binding checks](../agent-handoffs/fledge-world-native-ledger.md). C++ factories and scene producers still use the header.
- `engine/game/HostSystems.h`: `game/headless_hosts.fdg`
- `engine/game/HostSystems.cpp`: `game/headless_hosts.fdg`, `game/headless_project.fdg`, `game/headless_actor.fdg`
- `engine/game/MatchChat.h`: `game/match_chat.fdg`, `game/command.fdg`
- `engine/game/GameData.cpp`: `game/game_data.fdg`, `game/rules_ready.fdg`, `game/match_setup.fdg`, `rules_game.fdg`, `rules_read.fdg`
- `engine/game/GridFieldData.h`: `game/grid_field_data.fdg`, `game/grid_field_setup.fdg`, `rules_data.fdg`, `rules_fields.fdg`, `field_start.fdg`, `map_fields.fdg`
- `engine/game/Prompts.cpp`: `game/prompts.fdg`, `game/town_setup.fdg`, `game/core_access.fdg`
- `engine/game/Prompts.h`: `game/prompts.fdg`
- `engine/game/TransmuteMap.cpp`: `game/transmute_map.fdg`
- `engine/game/MechUnits.cpp`: `game/mech_units.fdg`
- `engine/game/ServiceCustody.h`: `game/service_custody.fdg`
- `engine/game/SkillObjects.cpp`: `game/skill_objects.fdg`
- `engine/game/PlanetSeaVolume.h`: `game/planet_sea_volume.fdg`, `game/planet_setup.fdg`, `game/saved_parts.fdg`
- `engine/game/PlanetSeaGrid.h`: `game/planet_sea_grid.fdg`
- `engine/world/nereid/NereidBuoyancySystems.h`: `game/nereid_buoyancy_systems.fdg`
- `engine/world/nereid/NereidInteractions.h`: `game/nereid_interactions.fdg`
- `engine/world/nereid/NereidSphereDrift.h`: `game/planet_water.fdg`
- `engine/world/nereid/NereidSphereInteractions.h`: `game/nereid_interactions.fdg`
- `engine/world/nereid/NereidSphereWater.h`: `game/nereid_sphere_water.fdg`
- `engine/world/nereid/NereidWakeDirection.h`: `game/nereid_interactions.fdg`
- `engine/sim/CommonComponents.h`: `game/common_components.fdg`
- `engine/game/Sensors.h`: `game/sensors.fdg`
- `engine/game/MechLogistics.cpp`: `game/mech_logistics.fdg`
- `engine/game/RaidQueries.cpp`: `game/raid_queries.fdg`
- `engine/game/PlanetSurfaceState.h`: `game/planet_surface_state.fdg`
- `engine/game/FogMemory.cpp`: `game/fog_memory.fdg`
- `engine/game/MapZone.h`: `game/map_zone.fdg`
- `engine/game/MechSociety.cpp`: `game/mech_society.fdg`
- `engine/game/ComputerPlayerTerrain.h`: `game/computer_player_terrain.fdg`
- `engine/game/GateLock.h`: `game/gate_lock.fdg`
- `engine/game/ProjectilePrograms.cpp`: `game/projectile_programs.fdg`
- `engine/game/SharedMatch.h`: `game/shared_match.fdg`
- `engine/gameplay/ConstructionGrid.h`: `game/construction_grid.fdg`
- `engine/game/Units.cpp`: `game/units.fdg`
- `engine/game/MechWorld.cpp`: `game/mech_world.fdg`
- `engine/game/MechBattle.cpp`: `game/mech_battle.fdg`
- `engine/game/MechSpace.cpp`: `game/mech_space.fdg`
- `engine/sim/ProjectileData.h`: `game/projectile_data.fdg`
- `engine/game/StdRules.h`: `game/std_rules.fdg`
- `engine/game/AIControllers.cpp`: `game/ai_controllers.fdg`
- `engine/game/MechTurns.cpp`: `game/mech_turns.fdg`
- `engine/game/Localize.h`: `game/localize.fdg`
- `engine/game/DirectControlInput.cpp`: `game/direct_control_input.fdg`
- `engine/game/ComputerPlayer.cpp`: `game/computer_player.fdg`
- `engine/game/CampaignFight.h`: `game/campaign_fight.fdg`
- `engine/game/TrafficRoads.h`: `game/traffic_roads.fdg`
- `engine/game/ComputerPlayerSystem.h`: `game/computer_player_system.fdg`
- `engine/game/MapRules.h`: `game/map_rules.fdg`
- `engine/game/PlaytestHost.h`: `game/playtest.fdg`
- `engine/game/PlaytestHost.cpp`: `game/playtest.fdg`
- `engine/game/PlaytestIntent.cpp`: `game/playtest.fdg`
- `engine/playtest/Playtest.h`: `game/playtest.fdg`
- `engine/playtest/Playtest.cpp`: `game/playtest.fdg`
- `engine/game/MechanicTrial.h`: `game/mechanic_trial.fdg`
- `engine/game/MechanicTrial.cpp`: `game/mechanic_trial.fdg`
- `engine/bots/Config.h`: `game/bot_config.fdg`
- `engine/bots/Navigation.h`: `game/bot_navigation.fdg`, `bot_ways.fdg`, `world_solids.fdg`
- `engine/bots/Combatant.h`: `game/actor_bots.fdg`, `bot_mind.fdg`, `game/bot_navigation.fdg`
- `engine/bots/RaceBot.h`: `game/race_bot.fdg`, `race_driver.fdg`, `game/race_session.fdg`
- `engine/bots/voxelnav/VoxelNav.h`: `block_walks.fdg`
- `engine/game/DeformationMotion.h`: `game/deformation_motion.fdg`
- `engine/game/InitialVars.h`: `game/match_host.fdg`
- `engine/game/UserScriptEvidence.h`: `game/match_host.fdg`
- `engine/game/LocalComputerAdmission.h`: `game/match_host.fdg`
- `engine/core/Staged.h`: `ecs_world.fdg`
- `engine/core/Columns.h`: `ecs_world.fdg`

The setup and the reading of rules of these files are in `match_setup.fdg` and in the readers beside it. `change_journal.fdg` is the change journal of
World (`engine/core/ECS.h`): whoever writes a component says so by `note`. A host with physics calls `saved_parts.carried_dents` in its `begin`.

Rules of a game are Fledge files now, see [rule-scripts.md](rule-scripts.md). `Script.cpp` (Lua itself) goes away with the last Lua file.

`match_run.fdg` is the match itself. Whoever sets one up makes it by `match_run.new_run`, adds its systems by `add_core` and `add`, and ends by
`finish_setup`. What it does not do yet:

- automatic observation of ECS writes for diagnostics. Core declarations are available on each registered core system and on the command phase.
- the systems of shared matches (bodies, characters, harm), of heat, ground, LIQUA, PHYSIS and native modules: their setup adds them by `add`;
- the parts of a game that a save keeps by name are in `saved_parts.fdg`: services of the traffic, dents, poses, fights of a campaign, rests of
  waves, the sea of a planet. `planet_water.fdg` has those of swimming things. The setup calls those that the game uses. Still without one:
  the water of flat maps, bodies of the grid, video, splats;
- The function `ScenarioTimeline::writeAsync`: the host writes the bytes of `timeline.encode`.

### Authorized waypoint capture

Record only confirmed planner actions when both the project and its
planning configuration authorize capture. Keep native sample IDs, labels
and signed features in the persistent ECS archive. Check the original
capacity-five example in both numeric modes, including restore.

### Gather Lab

[Gather orders](../agent-handoffs/fledge-world-gather-module.md) use the host's visibility, path, command and deposit events. The same persistent reservation book supplies available capacity to ranking and dispatch. A pending movement or a released slot gives no delivery credit. Community extensions share this stage through callbacks. Comparison with native matches is pending.

[Optional AI advice](../agent-handoffs/fledge-world-ai-llm-bridge.md) persists bounded requests and replies. The owner approves disclosure and checks the current context before using a choice. Expiration uses simulation ticks. The module performs no provider I/O.

[AI advice host](../agent-handoffs/fledge-world-ai-llm-host.md) exports approved labels at a completed match tick. A valid response can only propose a future command through the application's submission callback. The host resets routing after rollback, load, scope or authority changes and calls close on shutdown.

### Headless actor command history

Keep the command history of an actor save when a loaded order runs,
including restore verification before the next save. The external
`--record` switch remains unsupported. See
[the actor command handoff](../agent-handoffs/fledge-world-actor-commands.md).

### Headless shared actor maps

Use the grid setup for actor maps with a grid size and rules with types.
Install characters in the same match and restore their save through the
actor CLI. Keep world-space maps without grid content on the standalone
path. See [the shared actor handoff](../agent-handoffs/fledge-world-actor-shared.md).

### Shared match damage

Check a character's bullets against grid bodies and a guard's arrows
against the character. Cover death, respawn, cover, ally rules and
fractional health on the [shared arena](../agent-handoffs/fledge-world-shared-damage.md).
A hit now enters the current grid queue in time for the shared
character system to apply armor and credit the attacker. Actor-only
recordings retain their local queue when no grid resource exists.

### Project AI policies for headless matches

Supply `project_ai.fdg` beside `project_native.fdg` in the selected native
directory to provide `fn policies() -> [ai_controllers.Policy]` for the
Fledge headless runner. Either module can be used alone. Direct builds
can select an AI file with `tools/fledge/build_battle.py --app headless
--ai path/to/project_ai.fdg output`. See the
[staging checks](../agent-handoffs/fledge-world-headless-ai-staging.md).

### Bunker Wars map scripts

Read recorded openings and bot triggers with the shared AI configuration
reader. Preserve map order for simultaneous actions, timer names and
group switches. See [the script data checks](../agent-handoffs/fledge-world-bw-ai-scripts.md).

### Bunker Wars bot skills

Select casters from the current ability level and its payloads. Apply
project overrides and profile slot delays before asking the existing
Bunker Wars algorithms for targets. See the
[skill host checks](../agent-handoffs/fledge-world-bw-ai-skills.md).

### Bunker Wars AI6 scheduling

Measure human commands in 15-second windows, reserve delayed group
attacks, and evaluate surrender through the shared bot command host.
See [AI6 timing checks](../agent-handoffs/fledge-world-bw-ai-worker.md).

### Gather Lab in standalone matches

The project registry installs the same before-plan stage with or without a community.
The headless test restores active leases, compares continued matches and checks which
computer seat can keep an order after a transfer.
See [Gather Lab headless coverage](../agent-handoffs/fledge-world-gather-headless.md).

### Local Gather Lab inspection

Read the six native component views and their field schemas from existing
ECS columns. Keep this local developer query independent of player snapshots.
See [Gather component inspection](../agent-handoffs/fledge-world-gather-inspector.md).

### Headless traffic and driving

The grid match keeps vehicle and traffic state across a save. Junction queries
square distances in 64 bits. Vehicle hosts receive both enabled and disabled
signals in entity order, with explicit beacon and siren overrides.
See [Headless traffic checks](../agent-handoffs/fledge-world-traffic-headless.md).

### Access declarations for core systems

Core systems and commands carry their declared component and resource dependencies.
The table also exposes the damage callback declaration. Incomplete archive rows
are discarded and invalid weapon slots return no estimate.
See [Core declarations and state](../agent-handoffs/fledge-world-core-access.md).

### Project module lifecycle

Validate the whole module list before setup, order module ticks after
installers and retain their declared access when swapping logic. Bound
player snapshots separately from local read-only inspection.
See [Project module registration](../agent-handoffs/fledge-world-native-system.md).

### Host selection and gameplay data

World-space maps select the actor host first. Other hosts match in
registration order. Chat commands share word packing with live edits.
Menus own their text. Rules validate controller settings before setup,
and grid fields inherit their views unless a map supplies an override. See [Host and game data](../agent-handoffs/fledge-world-host-data.md).

### Planet sea volume and environment zones

Keep a single mean sea level per body, validate opt-in before writing its
target volume and apply terrain changes atomically. Preserve custom zone
tags and their slowdown independently of rainfall.
See [Sea and environment checks](../agent-handoffs/fledge-world-sea-environment.md).

### Native registration and typed resources

Collect compiled declarations in order, reject ambiguous factories at
admission and restore encoded module state only after checking its full
wire representation. See [Native registry and codecs](../agent-handoffs/fledge-world-native-registry.md).

### Scripted construction commands

Expose the typed build and sale queries from ScriptStd, keeping payment,
placement and completion with the match ECS. Check returned costs for
isolation and rejected purchases for the event visible to the player.
See [Script build commands](../agent-handoffs/fledge-world-script-build.md).

### Wizard simulation data and upgrades

Read the data tables emitted by the game wizard. Apply starting resources
and permanent upgrades through the existing match components, once per
unit. Check generated data, rejected code, and repeated delivery of events.
See [Wizard upgrades](../agent-handoffs/fledge-world-wizard-bonus.md).

### Race saves before the first tick

Check the archive written between race setup and the first vehicle tick.
Verify shared snapshots, disk state and fresh loads against the first three
ticks and reject malformed sessions. See [Race restore](../agent-handoffs/fledge-world-race-restore.md).

### Planet demo executable

Check the compiled project installer through the saved PHYSIS baseline
and real process state, then compare a second process, a resumed save and
replay. See [Planet runner](../agent-handoffs/fledge-world-planet-runner.md).

### World Processes project admission

Keep host, authored map and bank checks in native order. Check that bad
settings on the same project yield the same first rejection independently
of component key order. See [process admission](../agent-handoffs/fledge-world-process-admission.md).

### Planet physics checkpoints

Validate the full terrain of each active planet and publish forest motion
to the existing ECS resource in one transaction. Keep the physics option
unavailable until the actual Box3D scenes can supply the checkpoints.
See [planet checkpoints](../agent-handoffs/fledge-world-planet-checkpoints.md).

### Planet forest source colliders

Collect standing capsules from rooted plants and feed their planet IDs to
scene planning. Preserve a pending tree until its replacement or terminal
receipt, and size ARBOR trunks from current growth and remaining mass.
See [forest sources](../agent-handoffs/fledge-world-forest-sources.md).

### Planet forest source publication

Apply the complete standing capsule set to a scene owner. Preserve existing
handles through preflight and creation, roll back partial additions, and
retire only the publisher's previous handles after success.
See [source publisher](../agent-handoffs/fledge-world-source-publisher.md).

### Planet structure sources

Bind structural colliders to live FRACTURE members. Check planetary
ownership, stable identity, mesh budgets, acknowledged collapse and
repair in the same complete-set publication as standing trees.
See [structure sources](../agent-handoffs/fledge-world-structure-sources.md).

### Planet consequence publication

Publish the active forest's moving bodies before retiring standing source
colliders. Read body-local snapshots, sample PHYSIS with the correct world
offset and prepare motion checkpoints for the existing atomic commit.
See [consequence publisher](../agent-handoffs/fledge-world-consequence-publisher.md).

### Headless save loading diagnostics

Preserve the native sequence of setup, match load, optional AI restore
and exit. Test malformed AI JSON, invalid encodings and state failures
in both output modes. See [headless load](../agent-handoffs/fledge-world-headless-load.md).

### Headless playtest admission

Check the installed host before creating observer output. Preserve setup
and generation reports and run the same match through the observer.
See [playtest admission](../agent-handoffs/fledge-world-playtest-admission.md).

### Headless playtest file protocol

Resolve template and generated map names relative to the project. Preserve
native JSON layout and include the failing run file in report diagnostics.
See [playtest files](../agent-handoffs/fledge-world-playtest-files.md).

### Headless observed runs and replay errors

Launch softlock analysis once and retain setup and generation messages on
failure. Keep the playtest report when an optional frame or replay fails to
save. Distinguish replay admission failures from simulation setup errors.
See [observed run completion](../agent-handoffs/fledge-world-playtest-finish.md).

### Headless benchmarks on sparse ground

Keep sampling the same seeded stream until flat path benchmarks have all
requested pairs. Retain the navigation and local tile budgets and the
fully blocked map diagnostic. See [sparse paths](../agent-handoffs/fledge-world-bench-sparse.md).

### Match checksum sections and optional values

Collect per-section hashes and optional primitive values from the same
digest stream for replay diagnostics. Preserve labels, skipped detail
marks and the initial unnamed bytes. The headless CLI retains compact
reports by default. See [checksum sections](../agent-handoffs/fledge-world-hash-sections.md).

### Parallel gameplay tick

Compare mixed orders and repeated eager and copy-on-write rollback with
workers enabled, disabled and switched during a match. Verify path batches
against individual grid queries and retain each lane's actual search
scratch for inspection. See [parallel tick](../agent-handoffs/fledge-world-parallel-tick.md).

### Parallel gameplay tick at original scale

Exercise the native grid sizes, all mixed-order scene profiles, and
installed skirmish and planet templates. Compare the serial reference,
worker batches, and both snapshot modes. Resolve pending avoidance into
Mobile plans before saving the world for rollback. See
[full parallel tick checks](../agent-handoffs/fledge-world-parallel-full.md).

### Snapshot command delivery

Keep computer-player memory and orders together across immediate and
shared snapshots. Preserve queued inputs through rollback without sending
them twice to an attached session. See
[snapshot orders](../agent-handoffs/fledge-world-snapshot-orders.md).

### Reproducible actor matches

Sequence random draws in the original fixture order before building rules
and maps. Check the first sampled inputs separately from match results.
See [actor match inputs](../agent-handoffs/fledge-world-match-people-order.md).

Compare the match digests with native actors on both sides of the steering
change in 404e3c7734. Check the exact yaw of an untyped car on the first input tick
and after applying the opposite steering input. The existing vehicle tests
cover both car types over longer drives.

### Host selection for network games

Use the shared project launcher for both a network peer and the arbiter
in [server host selection](../agent-handoffs/fledge-world-server-hosts.md).
Compare actor-only, shared actor and grid, and ordinary grid matches
with GameData.cpp, including command playback and checkpoint checks.

### Streamed collision during server replay

[Judge streaming](../agent-handoffs/fledge-world-server-stream.md) retries
a paused actor step without taking the server loop hostage. Exercise a
real streamed map, the per-tick timeout and cancellation.

### Streamed network peer

[Netbot stream lifetime](../agent-handoffs/fledge-world-netbot-stream.md)
checks input admission on the first frame, resending unconfirmed commands,
reconnection and ownership of streamed collisions when the peer leaves.
For a room created by the bot, derive the actor clock from its map and
rules. Preserve the server's clock on joins, queues and resumption.

### Repeated network matches

Finish a bot session at MatchEnd before asking for the next game.
Rejoin matchmade queues, retain manual room seats and stop at
the configured count. See [repeated games](../agent-handoffs/fledge-world-netbot-repeat.md).

### Live fields of project modules

Allow a legacy project factory to declare its object fields in the
current match. Reuse the built-in edit and trace paths, including
validation, replay and rollback. See [field registration](../agent-handoffs/fledge-world-native-edit.md).

### Typed module commands

Bind direct and script commands to the module resource used by the
tick. Check access declarations, refusal, cost and cooldown on the
Accounting example and route Strategy commands through the same owner.
See [typed commands](../agent-handoffs/fledge-world-native-commands.md).

### Linked versions of legacy modules

Let a trusted project offer compiled Fledge callbacks for an existing
module. Validate declarations and state before a code edit. Restore the
selected version from the existing log on rollback, replay and load.
See [linked versions](../agent-handoffs/fledge-world-native-code.md).

### Legacy project module state

Reproduce the NativeProbe lifecycle, including arrays populated before
tick zero, new scalar keys, command replay and save restoration.
Apply deferred world changes between module installers. See
[legacy probe](../agent-handoffs/fledge-world-native-probe.md).

The same stage opens typed project libraries for compiled rule scripts.
Preserve the order and visibility checks of openNativeLua before the
first script registers its callbacks.

### Mixed native resources

Check the native_system.cpp Ledger matrix with command cooldowns,
typed and legacy modules, scripted state, zones and both snapshot modes.
Observe each resource under its declared access key. See
[the Ledger matrix](../agent-handoffs/fledge-world-native-ledger.md).

The installer check covers its viewer bodies, bounded snapshots, live
entity inspection, script command access and typed library initialization
from a registered factory.

### Presentation callbacks across code changes

Keep the scene, snapshot and inspection hooks bound to the selected
linked version through edits, rollback and archive restoration.
See [relink checks](../agent-handoffs/fledge-world-native-relink.md).

### Live module configuration

Register native configuration migrations on the legacy module's own
state. Fold archived changes against the corresponding linked version.
Cover refusals, shared rollback and load without duplicate migration.
See [configuration checks](../agent-handoffs/fledge-world-native-config.md).

### Script data tables

Match Script.cpp ordering, nesting limits, boolean keys and direct key
probes in serialized tables. Preserve nested references through snapshot
and archive restoration. See [script data checks](../agent-handoffs/fledge-world-script-blob.md).

### Dedicated server extensions

Check replacement and unavailable extension factories, configuration order,
listener startup, the statistics clock and teardown against the native
server. Compare the arbiter and its project loader with GameData.cpp.
See [server checks](../agent-handoffs/fledge-world-server-extension.md).

### Script persistence diagnostics

Report the first omitted state value and each accessed entity's first
omission on script flush, capture or save. Keep diagnostic effects out
of hashing and access audits. See [flush checks](../agent-handoffs/fledge-world-script-flush.md).

### Scalar table flush cost

Skip scalar-only leaves while retaining depth tracking for later group
insertion. Compare generation-aware dirty tracking and the native script
diagnostics. See [leaf checks](../agent-handoffs/fledge-world-script-leaf.md).

### Cost of planet bank edits

Compare mixed-width planet rows, slopes and bank restoration with Surface.cpp
and MapGridSphere.cpp. Check all four process scenarios and time each
against the original native runner. See [bank timings](../agent-handoffs/fledge-world-bank-cost.md).
