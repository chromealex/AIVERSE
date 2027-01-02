// Setup, commands, shared queries and state hashing for the generic unit module.
#include "DeformationCollision.h"
#include "engine/game/fledge/MatchSession.h"
#include "fledge/generated/nemi_game_fdg.h"
#include "DeformationMotion.h"
#include "engine/game/ObjectDeformation.h"
#include "engine/game/MapZone.h"
#include "TriggerArchive.h"
#include "engine/physis/PhysisTornadoAccess.h"
#include "Save.h"
#include "Internal.h"
#include "PlaytestHost.h"
#include "engine/gameplay/ConstructionGrid.h"
#include "MatchChat.h"
#include "TransmuteMap.h"
#include "engine/mechanics/WeaponCadence.h"
#include "../data/JsonCompose.h"
#include "InitialVars.h"
#include "MapRules.h"
#include "../core/FixedMath.h"
#include "gen/MapGen.h"
#include "engine/world/nereid/NereidSphereInteractions.h"
#include "PlanetSeaGrid.h"
#include "engine/world/TerraWeaveCavernsPlanetRegionSet.h"
#include "engine/video/VideoSourceDocument.h"
#include "engine/render/splat/SplatSceneDocument.h"
#include "engine/game/HeatMap.h"
#include "engine/game/GroundMap.h"
#include "engine/fluid/LiquaData.h"
#include "engine/fluid/LiquaInstall.h"
#include "engine/fluid/LiquaGpuStep.h"
#include "engine/world/NereidWaterManifest.h"
#include "engine/world/nereid/NereidWaterSystems.h"
#include <algorithm>
#include <cstdlib>
#include <stdexcept>

namespace nemi::game {

const TriggerSet& triggerSet(const World& w) {
    static const TriggerSet kNone;
    const auto* c = w.resourceConst<TriggersConfig>();
    return c && c->set ? *c->set : kNone;
}
const ModesRules& modesRules(const World& w) {
    static const ModesRules kNone;
    const auto* c = w.resourceConst<ModesConfig>();
    return c && c->rules ? *c->rules : kNone;
}
const AIPlayerRules* aiPlayerRules(const Simulation& sim, uint8_t slot) {
    const auto* c = sim.world().resourceConst<AIPlayersConfig>();
    return c && slot < c->bySlot.size() ? &c->bySlot[slot] : nullptr;
}

using namespace detail;

// ================================================================= setup

// GameCore systems that run Lua or tick a subsystem: free functions over the World. Rules, triggers and the
// gameplay clock are World resources; the Lua VM and shared host services are reached through hostOf(sim), the
// module registration, exactly like the sys* systems. No system captures the host.
namespace {
void sysScripts(Simulation& s) { hostOf(s).scripts()->tick(s); }
void sysScriptsFlush(Simulation& s) { hostOf(s).scripts()->flush(s); }
} // namespace

void GameCore::setup(Simulation& sim, const Json& rulesIn, const Json& map) {
    systems_ = makeHostSystems(rulesIn, map);
    grid_ = !systems_ || gridContent(rulesIn, map);
    if (!grid_) { systems_->setup(sim, rulesIn, map); return; }
    if (systems_ && !systems_->canShareMatch())
        throw std::runtime_error("this project's host systems cannot share a match with grid content (map \"size\" + rules \"types\")");
    // every block below reads entries with their "extends" applied (engine/data/JsonCompose.h)
    const Json resolvedRules = needsExtends(rulesIn) ? resolveExtends(rulesIn) : Json();
    const Json& baseRules = resolvedRules.isObject() ? resolvedRules : rulesIn;
    // map "rules": per-map overrides of tuning blocks, merged before anything parses them (MapRules.cpp)
    const Json mapRules = applyMapRules(baseRules, map);
    const Json& rulesJson = mapRules.isObject() ? mapRules : baseRules;
    rules_ = std::make_shared<Rules>(loadRules(rulesJson));
    bool deformable=rulesJson.getBool("objectDeformation");
    for(const auto& type:rules_->types)
        deformable|=type.view.has("deformation")||type.view["sprite"].has("deformation");
    for(const auto& placed:map["entities"].items())
        deformable|=placed["components"].has("Deformation");
    if(deformable){
        sim.registerPersistentComponent<ObjectDeformation>("game.deformation",1);
        if(sim.canUseSingleAuthorityPhysics())for(const auto& type:rules_->types){
            const auto& sprite=type.view["sprite"];
            if(dynamicDeformationMesh((sprite.isObject()?sprite:type.view)["deformation"])){
                sim.registerPersistentComponent<DeformationMotion>("game.deformation.motion",3);
                sim.registerPersistentComponentMigration<DeformationMotion>(
                    "game.deformation.motion",2,DeformationMotion::readV2);
                sim.registerPersistentComponentMigration<DeformationMotion>(
                    "game.deformation.motion",1,DeformationMotion::readV1);
                break;
            }
        }
        sim.world().setResource<DeformationContacts>(*rules_);
    }
    liveRulesBase_ = std::make_shared<const Json>(rulesJson);   // LivePatch rules tuning folds over this (Stage 33)
    sim.world().setResource<GameState>();
    sim.world().setResource<SettlerRoads>();   // ECS-only E5: settler roads and lanes beside GameState
    sim.world().setResource<LaneNetwork>();
    sim.world().setResource<PlanetSurfaceState>();
    sim.world().setResource<DungeonRooms>();
    sim.world().setResource<ResurfaceQueue>();
    sim.world().setResource<TriggerState>();
    sim.world().setResource<RulesConfig>(RulesConfig{rules_});   // the same object: systems read it with gameRules(w)
    // map generation (map "generate" / world body "generate"): deterministic, regenerated identically by every
    // client, the server arbiter and replays ("seed": "match" = the match seed). Maps without it are untouched.
    generated_ = Json();
    if (systems_ && map["world"]["bodies"].isArray()) throw std::runtime_error("map world: planets cannot share a match with actor or voxel systems");
    if (map["generate"].isObject() || map["world"]["bodies"].isArray()) {
        Json gm = map;
        std::string err;
        if (!gen::applyGenerate(gm, *rules_, rulesJson, sim.config().seed, int(sim.players().size()), &err)) throw std::runtime_error(err);
        if (!(gm == map)) generated_ = std::move(gm);
    }
    const Json& mapIn = generated_.isObject() ? generated_ : map;
    const auto* policy = findAIController(rules_->aiController);
    aiKind_ = policy ? std::make_shared<const AIControllerKind>(*policy) : nullptr;
    if (aiKind_ && aiKind_->load) aiKind_->load(&sim.world(), rulesJson["ai"], mapIn, *rules_);
    matchMap_ = mapIn;
    setupMap(sim, mapIn);
    // The actual generated spherical Surface is already built by setupMap.
    // Planetary regions are opt-in native ECS state, not Studio preview data.
    terraweave::caverns::registerPlanetCaveMap(sim,
        mapIn[terraweave::caverns::kPlanetCaveMapKey],state(sim).grid.surf);
    {
        auto ts = std::make_shared<TriggerSet>();
        loadTriggers(*rules_, rulesJson, mapIn, *ts);
        createMapZones(sim.world(), *ts);
        triggers_ = ts;
        sim.world().setResource<TriggersConfig>(TriggersConfig{triggers_});
    }
    mechSetup(sim, mapIn);   // agent-mech
    setupRaid(sim, *this, mapIn);   // extraction raids (rules "raid"); nothing without them
    modesSetup(sim, rulesJson, mapIn);   // match modes (Modes.cpp; before the scripts read the victory rules)
    validateInitialVars(mapIn["initialVars"]);
    for (const auto& [key, value] : mapIn["initialVars"].members()) triggerState(sim.world()).vars[key] = value.fx();
    setupGridFields(sim, *this, mapIn);   // grid fields (rules "fields", map "gridFields"); nothing without them
    setupDirectControl(sim, *this, rulesJson);   // directly controlled heroes (rules "topDown"); nothing without the block
    setupProgression(sim, *this, mapIn);   // in-match progression (rules "progression"); nothing without the block
    setupEncounters(sim, *this, rulesJson, mapIn);   // boss encounters (rules "encounters"); nothing without the block
    setupEnvironment(sim, *this, rulesJson, mapIn);   // map environment (rules / map "environment"); nothing without it
    setupDriving(sim, *this, rulesJson);   // vehicles the hero drives (rules "driving"); nothing without the block
    setupCommerce(sim, *this, rulesJson, mapIn);   // premises, businesses, the bank (rules "commerce"); nothing without the block
    setupCareers(sim, rulesJson);   // career ladders (rules "careers"); nothing without the block
    setupPrompts(sim, rulesJson);   // script choice menus (rules "prompts": PromptStore resource); nothing without the key
    setupSensors(sim, *this, rulesJson);   // radar, sonar, jammers, stealth, underwater (SensorRules resource); nothing without them
    setupFieldOps(sim, *this, rulesJson, mapIn);   // repair / reclaim / stockpiles / ambient income ... ; nothing without the blocks
    drivingLoadMap(sim, mapIn, rulesJson["roadTypes"]);   // bridges and tunnels as second levels (map "decks", spline roads)
    const auto* driving = drivingData(sim.world());
    const bool gridVehicles = driving && driving->rules.enabled;
    if (!systems_ || gridVehicles)   // else the race is run by the HostSystems' own vehicles
        drivingLoadRace(sim, rulesJson, mapIn);   // rules "race" + map "race": the map's cars race (docs/races.md)
    setupArsenal(sim, *this, rulesJson);   // the hero's weapon slots, ammo, crates and money (rules "arsenal"); nothing without the block
    setupTraffic(sim, *this, rulesJson, mapIn);   // city traffic (rules "traffic"); nothing without the block
    setupLiquids(sim, mapIn);   // map "liqua": volumetric liquids (engine/fluid, docs/liqua.md); nothing without it
    setupHeat(sim, *this, mapIn);   // map "heat": matter that melts and freezes (engine/world/heat, docs/heat.md); nothing without it
    setupGround(sim, *this, mapIn); // map "ground": snow, mud and sand that keep tracks, soft bodies (engine/world/ground, docs/soft-ground.md)
    // Fledge standard rules and project commands share this host, even without a simulation Lua VM.
    script_ = std::make_unique<ScriptEngine>(*this);
    script_->load(sim, rulesJson, mapIn);
    // PHYSIS auto-installs after module setup. Only maps with a before_damage
    // hook can call back into Lua while applying pure environmental damage.
    auto damageAccess = coreSystemAccess("environmentDamage");
    if (script_->hooks() & ScriptEngine::kHookDamage) damageAccess.include(coreSystemAccess("scripts"));
    sim.world().setResource<physis::TornadoHookAccess>(physis::TornadoHookAccess{std::move(damageAccess)});

    // A shared match: the host's entities join the world of the grid and its systems open the tick, so the grid systems
    // (and the outcome) see what characters or blocks did this tick. They follow the gameplay clock below as well.
    if (systems_) {
        sim.world().setResource<SharedMatch>(SharedMatch{gridVehicles, rules_->damageTypes});
        const bool characters = systems_->hasCharacters();   // units, buildings and characters hit and block each other
        if (characters) {
            setupSharedCharacters(sim, rulesJson);
            sim.addSystem(sharedAccess(*this, "shared.bodies"), sysSharedBodies);
        }
        systems_->setup(sim, rulesJson, mapIn);
        if (characters) sim.addSystem(sharedAccess(*this, "shared.characters"), sysSharedCharacters);
    }
    // System order is part of the rules: changing it changes outcomes (and replays).
    // These systems are Fledge (engine/fledge/game); the match stays there from one to the next.
    const auto run = [&](const char* name, MatchSystem system) { sim.addFledgeSystem(coreSystemAccess(name), [this, system](Simulation& s) { batchedPaths_ += runMatchSystem(s, system); }); };
    run("economy", MatchSystem::Economy);
    run("fields", MatchSystem::Fields);
    run("production", MatchSystem::Production);
    run("construction", MatchSystem::Construction);
    if (rules_->settlers) run("settlers", MatchSystem::Settlers);
    if (rules_->lanes.enabled) run("lanes", MatchSystem::Lanes);
    run("garrison", MatchSystem::Garrison);
    run("waves", MatchSystem::Waves);   // StdRules.cpp
    run("neutrals", MatchSystem::Neutrals);
    if (rules_->dungeon) run("dungeon", MatchSystem::Dungeon); // only for games that use it
    run("orders", MatchSystem::Orders);
    run("mech", MatchSystem::Mech);   // agent-mech
    run("abilities", MatchSystem::Abilities);
    if (rules_->advancedEffects) run("effects", MatchSystem::Effects);
    if (rules_->originals) run("originals", MatchSystem::Originals); // Originals.cpp
    if (rules_->fidelity) run("fidelity", MatchSystem::Fidelity);    // Fidelity.cpp
    run("targeting", MatchSystem::Targeting);
    if (fieldOpsRules(sim.world())) run("fieldops", MatchSystem::Fieldops);   // FieldOps.cpp (games with field operations only)
    // Fractional cadence advances once before either movement/free-fire or
    // targeted weapons can consume it. Legacy slots retain their old update order.
    bool preciseWeapons = false;
    for (const auto& type : rules_->types)
        for (const auto& weapon : type.weapons) preciseWeapons |= weapon.preciseCooldown;
    if (preciseWeapons) run("weapon.cadence", MatchSystem::WeaponCadence);
    run("movement", MatchSystem::Movement);
    if (state(sim).grid.surf) run("transit", MatchSystem::Transit);
    run("weapons", MatchSystem::Weapons);
    run("projectiles", MatchSystem::Projectiles);
    if (encounterConfig(sim.world())) run("encounters", MatchSystem::Encounters);   // Encounters.cpp: bosses, mobs, telegraph strikes
    if (commerceRules(sim.world())) run("commerce", MatchSystem::Commerce);   // Commerce.cpp: days and weeks
    if (raidActive(sim.world())) run("raid", MatchSystem::Raid);   // Raid.cpp: sees raiders at 0 hp
    if (progressionConfig(sim.world())) run("progression", MatchSystem::Progression);   // Progression.cpp: kills at 0 hp -> xp orbs
    if (environmentDef(sim.world())) run("environment", MatchSystem::Environment);   // Environment.cpp (games with an environment only)
    if (systems_ && systems_->hasCharacters()) sim.addSystem(sharedAccess(*this, "shared.damage"), sysSharedDamage);   // SharedMatch.cpp: the last hits of the tick
    run("death", MatchSystem::Death);
    run("capture", MatchSystem::Capture);
    run("creep", MatchSystem::Creep);
    if (gridFieldsData(sim.world())) run("gridfields", MatchSystem::Gridfields);   // GridFields.cpp
    run("vision", MatchSystem::Vision);
    if (const EnvDef* ed = environmentDef(sim.world()); ed && envHasFog(*ed)) run("environment3", MatchSystem::Environment3);   // fog without memory / start reveal (Environment.cpp)
    if (modes_->any) run("modes", MatchSystem::Modes);   // Modes.cpp: match modes decide before victory
    run("victory", MatchSystem::Victory);   // StdRules.cpp
    run("triggers", MatchSystem::Triggers);   // last: sees every event of the tick
    if (!script_->fledgeRules().empty()) {
        run("scripts", MatchSystem::ScriptTick);
        run("scripts.flush", MatchSystem::ScriptFlush);
    } else if (script_->hasUserScripts()) {
        sim.addSystem(coreSystemAccess("scripts"), sysScripts); // after triggers: same events
        // ECS-only E4.3: the tick's Lua state and entity tables land in ScriptStore / ScriptData every tick, so the
        // components are the authority after each tick and the VM's tables are only a cache of them
        sim.addSystem(coreSystemAccess("scripts.flush"), sysScriptsFlush);
    }
    if (modes_->any && modes_->stats) {   // last: every event of the tick
        const bool pointStats = aiKind_ && aiKind_->pointStats;
        sim.addSystem(coreSystemAccess("matchstats"), [pointStats](Simulation& s) { sysMatchStats(s, pointStats); });
    }
    if (trafficData(sim.world())) run("traffic", MatchSystem::Traffic);   // last: keeps the tick's shots / hits / deaths (scripts' too) for its next tick
    sim.world().setResource<MatchOutcome>();
    SystemAccess outcomeAccess = coreSystemAccess("outcome");
    if (systems_) systems_->declareResult(outcomeAccess);
    sim.addSystem(std::move(outcomeAccess), [](Simulation& s) { hostOf(s).freezeOutcome(s); });   // last: the result of the whole tick
    // Gameplay time scale (tutorial windows that freeze or slow the battle): with the trigger
    // variable "gameplay_scale" in [0, 1) the gameplay systems run on that share of the ticks; commands, vision,
    // victory, triggers, scripts and the outcome keep running. Without the variable nothing changes.
    sim.wrapSystems([](const std::string& n, Simulation::SystemFn f) -> Simulation::SystemFn {
        if (n == "vision" || n == "victory" || n == "triggers" || n == "scripts" || n == "scripts.flush" || n == "matchstats" || n == "outcome") return f;
        return [f = std::move(f)](Simulation& s) { if (hostOf(s).gameplayRun_) f(s); };
    });
    sim.insertSystem(0, coreSystemAccess("gameplayClock"), [](Simulation& s) { hostOf(s).gameplayClock(s); });
    runMatchSystem(sim, MatchSystem::Creep);
    runMatchSystem(sim, MatchSystem::Economy); // initial supply/tech counts
    // big maps: build the hierarchical pathing graph now (it is derived data, so this only moves the cost
    // from the first long path of the match to the loading screen)
    MapGrid& g = state(sim).grid;
    g.airSolid = !rules_->movement.airOverRock;   // rock-bound fliers path like walkers (MapGrid passable / findPath)
    if (g.bigMap())
        for (auto& t : rules_->types)
            if (t.speed > Real{} && (!(t.layer & kLayerAir) || g.airSolid)) g.prepareHpa(t.pathLayer);
    // planets: HPA* on bodies above the cell threshold (MapHpaSphere.cpp). NEMI_PLANET_HPA=1 / 0 forces it on / off
    // (testing and benchmarks only: every peer of a match must use the same setting)
    g.sphereHpaMinCells = rules_->movement.planetHpaCells;
    g.flowMaxFields = rules_->movement.flow.maxFields;
    g.blockedGoalNearest = rules_->movement.blockedGoalNearest;
    g.hybridMazeRatio = rules_->movement.hybridMazeRatio;
    g.setPathMode(rules_->movement.pathMode);
    if (g.pathMode != game::MapGrid::kPathGrid && !g.surf)   // navigation meshes are derived data: build them on the loading screen
        for (auto& t : rules_->types)
            if (t.speed > Real{} && (!(t.layer & kLayerAir) || g.airSolid)) g.prepareNavMesh(t.pathLayer);
    g.flowBudgetBytes = size_t(rules_->movement.flow.budgetMB) << 20;
    if (const char* f = std::getenv("NEMI_PLANET_HPA"); f && *f) g.sphereHpaMinCells = *f == '0' ? (1 << 30) : 0;
    if (g.surf)   // planets: bodies above the cell threshold (MapHpaSphere.cpp)
        for (auto& t : rules_->types)
            if (t.speed > Real{} && !(t.layer & kLayerAir)) g.prepareHpaSphere(t.pathLayer);
    registerLiveEdits(sim);   // before native modules: built-in component fields win
    registerPlaytestIntent(sim, *this);   // agent playtest: who is trying to move where (read-only, docs/playtest.md)
    // ECS-only E4.2b: the command phase is the declared system "commands" (player commands reach every GameCore
    // operation, rules commands and module command filters; GameCoreAccess.cpp)
    SystemAccess commandAccess = coreSystemAccess("commands");
    if (systems_ && sim.commandAccess()) commandAccess.include(*sim.commandAccess());   // the host's own input state
    sim.setCommandAccess(std::move(commandAccess));
    setupTransmuteMap(sim, mapIn);
    // Typed modules extend the host declaration with their own command and state writes.
    native_.load(*this, sim, rulesJson, nativeDefinitions_);
    // rules commands handled in C++ ("native": module id) need that module in nativeModules
    for (const auto& d : script_->commands())
        if (!d.native.empty() && !native_.loaded(d.native))
            throw std::runtime_error("commands." + d.id + ".native: module '" + d.native + "' is not listed in rules nativeModules");
}

// Map "liqua" (docs/liqua.md): LIQUA volumes with their emitters, drains and NEREID hand-over. Installed only when
// the map has volumes, so other maps keep their systems, saves and checksums.
namespace { const int kLiquaTwin = compute::computeTwinIndex("fluid.liqua_substep"); }
void GameCore::LiquaGpuDeleter::operator()(fluid::LiquaGpuStepper* p) const { delete p; }
void GameCore::setLiquaCompute() {
    if (compute_.policy)
        compute_.policy->setGpuAvailable(kLiquaTwin, computeDevice_ && fluid::LiquaGpuStepper::supported(*computeDevice_));
}

void GameCore::setupLiquids(Simulation& sim, const Json& map) {
    std::vector<fluid::LiquaVolumeDesc> volumes;
    std::string err;
    if (!fluid::liquaParseSection(map["liqua"], volumes, err)) throw std::runtime_error(err);
    // "zone": {"follow": "camera"} volumes are view-only (the game view runs them around its camera, GameLiquids.h):
    // the authoritative simulation never depends on where a player looks.
    auto viewOnly = [](const fluid::LiquaVolumeDesc& v) { return v.zone && v.zoneCamera; };
    if (std::all_of(volumes.begin(), volumes.end(), viewOnly)) return;
    // Substeps run where the host's compute policy says (CPU or the GPU twin, same result in the deterministic mode).
    fluid::install(sim, [this]() -> fluid::LiquaSubstep {
        if (!compute_.policy && !compute_.profiler) return {};
        // A tick's substeps run as one batch: one GPU frame (state up once, back once) or count CPU steps.
        return [this](Entity volume, fluid::LiquaSolver& s, uint32_t count, const std::function<void(uint32_t)>& before) {
            const auto path = compute_.choose(kLiquaTwin, {uint32_t(s.size()), false, true});
            if (path == compute::ComputePath::Gpu && computeDevice_) {
                if (!liquaGpu_) liquaGpu_.reset(new fluid::LiquaGpuStepper());
                if (liquaGpu_->substeps(*computeDevice_, compute_.profiler, volume.packed(), s, count, before)) return true;
                // refused: stepVolumes restores the volume and steps it on the CPU; a device failure means CPU from
                // now on, a reserve overflow only this time (the stepper reserves more next tick)
                if (!liquaGpu_->retry() && compute_.policy) compute_.policy->setGpuAvailable(kLiquaTwin, false);
                return false;
            }
            compute::ComputeScope scope(compute_.profiler, kLiquaTwin, compute::ComputePath::Cpu);
            for (uint32_t k = 0; k < count; ++k) { before(k); s.step(); }
            return true;
        };
    });
    const bool nereid = std::any_of(volumes.begin(), volumes.end(), [&](const fluid::LiquaVolumeDesc& v) { return v.nereid && !viewOnly(v); });
    if (nereid) {
        const auto ids = sim.persistentEcs().componentIds();
        if (std::find(ids.begin(), ids.end(), "nereid.water_body") == ids.end()) lib::nereid::registerNereidWaterPersistence(sim);
        fluid::installNereidHandover(sim);
    }
    // Particle zones (LiquaZone.h) read the NEREID bodies of the map's authored water ("terrainWaterSource":
    // "nereidWater"): the same surfaces the view draws, so the particles meet the mesh at its level.
    const bool zones = std::any_of(volumes.begin(), volumes.end(), [&](const fluid::LiquaVolumeDesc& v) { return v.zone && !viewOnly(v); });
    const auto flood = std::find_if(volumes.begin(),volumes.end(),[](const auto& v) { return v.flood.has_value(); });
    Entity floodBody = kNullEntity;
    if (zones || flood!=volumes.end()) {
        const auto ids = sim.persistentEcs().componentIds();
        if (std::find(ids.begin(), ids.end(), "nereid.water_body") == ids.end()) lib::nereid::registerNereidWaterPersistence(sim);
        if (zones) fluid::installZones(sim);
        const bool zoneBodies = zones && map.getStr("terrainWaterSource")=="nereidWater";
        if ((zoneBodies || flood!=volumes.end()) && map["nereidWater"]["surfaces"].isArray()) {
            Json root = Json::object();
            root.set("nereidWater", map["nereidWater"]);
            for (const auto& surface : world::parseNereidWaterManifest(root).surfaces) {
                const bool selected = flood!=volumes.end() && surface.id==flood->flood->surfaceId;
                if (!selected && !zoneBodies) continue;
                const auto body = sim.world().create();
                sim.world().add<lib::nereid::WaterBodyComponent>(body, surface.body);
                if (selected && lib::nereid::validWaterBody(surface.body)) floodBody = body;
            }
        }
        if (flood!=volumes.end()) {
            if (!floodBody.valid()) throw std::runtime_error("liqua.flood.surfaceId: missing or disabled NEREID body");
            lib::nereid::registerNereidFloodPersistence(sim);
            fluid::installLiquaFlood(sim);
            lib::nereid::addNereidFloodRoutingSystem(sim,"nereid.route",std::max(1u,(1000u+sim.tickRate()/2)/std::max(1u,sim.tickRate())));
        }
    }
    // Liquid time follows game time: a tick runs `substeps` solver steps of 1/(tickRate * substeps) s. Without an
    // authored "substeps" the count keeps the step near 1/120 s (6 at 20 ticks/s).
    const uint32_t rate = std::max(sim.tickRate(), 1u);
    const Json& authored = map["liqua"]["volumes"];
    for (size_t i = 0; i < volumes.size(); ++i) {
        auto& v = volumes[i];
        if (viewOnly(v)) continue;
        if (authored[i]["substeps"].isNull()) v.substeps = std::clamp((120u + rate / 2) / rate, 1u, 8u);
        v.params.dt = Real::fromRatio(1, int64_t(rate) * int64_t(v.substeps));
        fluid::liquaDefaultLimit(v, map);   // "bounds": "open" without a "limit": the map's extents
        // "terrain": true: the map's ground (heightfield or planet surface) is the volume's static boundary
        if (v.terrain) v.sdf = fluid::liquaHeightSdf(v.params, [&](Real x, Real z) { return groundHeight(sim, Vec3{x, Real{}, z}); });
    }
    for (const auto& v : volumes)
        if (!viewOnly(v) && fluid::liquaSpawn(sim.world(), v, nereid, floodBody).volume == kNullEntity)
            throw std::runtime_error("liqua.volumes " + v.id + ": the solver refuses these parameters");
}

void GameCore::setupMap(Simulation& sim, const Json& map) {
    World& w = sim.world();
    GameState& gs = state(sim);
    MapGrid& g = gs.grid;

    std::vector<MapRegion> authoredRegions;
    // beside HostSystems "world" may be the host's streamed world; the grid is flat there ("size", gridContent)
    const bool planets = map["world"].isObject() && !systems_;
    if (planets) setupWorld(sim, map);
    else {
        int mw = int(map["size"][0].integer(64)), mh = int(map["size"][1].integer(64));
        if (mw < 4 || mh < 4 || mw > kMaxMapSize || mh > kMaxMapSize) throw std::runtime_error("map: size must be 4.." + std::to_string(kMaxMapSize));
        g.init(mw, mh);
        const Json& terrain = map["terrain"];
        const Json& rows = terrain["rows"];
        for (size_t y = 0; y < rows.size() && int(y) < mh; ++y) {
            std::string row = rows[y].str();
            for (size_t x = 0; x < row.size() && int(x) < mw; ++x) {
                size_t i = size_t(g.index(int(x), int(y)));
                int dk = rules_->findDiggable(row[x]);
                if (dk >= 0) { g.flags[i] = 0; g.dig[i] = uint8_t(dk + 1); g.digHp[i] = rules_->diggables[size_t(dk)].hardness; }
                else g.flags[i] = cellFlagsFromChar(row[x]);
            }
        }
        for (auto& r : terrain["rects"].items()) {
            int x0 = int(r["rect"][0].integer()), y0 = int(r["rect"][1].integer());
            int rw = int(r["rect"][2].integer()), rh = int(r["rect"][3].integer());
            std::string t = r.getStr("type", ".");
            char c = t == "water" ? '~' : t == "blocked" ? '#' : t == "nobuild" ? ',' : t == "rock" ? 'R' : t == "ramp" ? '/' : t.size() == 1 ? t[0] : '.';
            for (int y = y0; y < y0 + rh; ++y)
                for (int x = x0; x < x0 + rw; ++x)
                    if (g.inside(x, y)) g.flags[size_t(g.index(x, y))] = cellFlagsFromChar(c);
        }
        const Json& levels = terrain["levels"];
        for (size_t y = 0; y < levels.size() && int(y) < mh; ++y) {
            std::string row = levels[y].str();
            for (size_t x = 0; x < row.size() && int(x) < mw; ++x)
                if (row[x] >= '0' && row[x] <= '9') g.level[size_t(g.index(int(x), int(y)))] = int8_t(row[x] - '0');
        }
        const Json& heights = terrain["heights"];
        for (size_t i = 0; i < heights.size() && i < g.height.size(); ++i) g.height[i] = int16_t(heights[i].integer());
        const Json& corners = terrain["corners"];  // heightfield: (w+1)*(h+1) corner heights, 1/16 units
        if (corners.size() > 0) {
            g.corner.assign(size_t((mw + 1) * (mh + 1)), 0);
            for (size_t i = 0; i < corners.size() && i < g.corner.size(); ++i) g.corner[i] = int16_t(corners[i].integer());
        } else if (terrain.has("cornersFile")) { // big maps: raw int16 LE file, attached by applyCornersFile()
            std::string err;
            if (!decodeCorners(terrain, mw, mh, g.corner, &err)) throw std::runtime_error(err);
        }
        if (rules_->terrain.model == TerrainModel::Flat) std::fill(g.level.begin(), g.level.end(), int8_t(0));
        if (rules_->terrain.heightfield() && g.hasCorners()) {
            const TerrainRules& tr = rules_->terrain;
            g.slopeLimit[0] = MapGrid::slopeUnits(tr.maxSlopeGround);
            g.sandLimit = MapGrid::slopeUnits(tr.maxSlopeSand < Real{} ? tr.maxSlopeGround : tr.maxSlopeSand);
            g.buildLimit = MapGrid::slopeUnits(tr.buildSlope);
            for (size_t k = 0; k < tr.slopeClasses.size() && k < 15; ++k) g.slopeLimit[k + 1] = MapGrid::slopeUnits(tr.slopeClasses[k]);
            g.enableHeightfield(rules_->levelHeight);
        }
    }
    const int mw = g.w, mh = g.h;

    // resource fields
    for (auto& f : map["fields"].items()) {
        int ri = rules_->findResource(f.getStr("resource"));
        if (ri < 0) throw std::runtime_error("map field: unknown resource '" + f.getStr("resource") + "'");
        const ResourceDef& rd = rules_->resources[size_t(ri)];
        auto setCell = [&](int x, int y, Real amt) {
            if (!g.inside(x, y) || amt <= Real{}) return;
            size_t i = size_t(g.index(x, y));
            if (!(g.flags[i] & kCellGround)) return;
            g.fieldRes[i] = int16_t(ri);
            g.fieldAmt[i] = fxMin(rd.fieldCellMax, g.fieldAmt[i] + amt);
        };
        if (f.has("rows")) {
            const Json& fr = f["rows"];
            for (size_t y = 0; y < fr.size(); ++y) {
                std::string row = fr[y].str();
                for (size_t x = 0; x < row.size(); ++x)
                    if (row[x] >= '1' && row[x] <= '9') setCell(int(x), int(y), rd.fieldCellMax * (row[x] - '0') / 9);
            }
        } else {
            Vec3 c = mapPos(sim, f["center"]);
            int r = int(f.getInt("radius", 3));
            Real amt = f.getFx("amount", rd.fieldCellMax);
            if (planets) {   // disc of cells around the centre, across face seams
                const int c0 = g.cellOf(c);
                for (int dy = -r; dy <= r; ++dy)
                    for (int dx = -r; dx <= r; ++dx) {
                        const int d2 = dx * dx + dy * dy, n = g.offsetCell(c0, dx, dy);
                        if (d2 <= r * r && n >= 0) setCell(n % g.w, n / g.w, amt * (r * r + 1 - d2) / (r * r + 1) + amt / 4);
                    }
                continue;
            }
            int cx, cy; g.cellXY(c, cx, cy);
            for (int y = cy - r; y <= cy + r; ++y)
                for (int x = cx - r; x <= cx + r; ++x) {
                    int d2 = (x - cx) * (x - cx) + (y - cy) * (y - cy);
                    if (d2 <= r * r) setCell(x, y, amt * (r * r + 1 - d2) / (r * r + 1) + amt / 4);
                }
        }
    }

    // regions
    if (const Json& rg = map["regions"]; rg.isObject()) {
        std::vector<char> letters;
        const Json& rr = rg["rows"];
        for (size_t y = 0; y < rr.size() && int(y) < mh; ++y) {
            std::string row = rr[y].str();
            for (size_t x = 0; x < row.size() && int(x) < mw; ++x) {
                char c = row[x];
                if (c == '.' || c == ' ') continue;
                auto it = std::find(letters.begin(), letters.end(), c);
                if (it == letters.end()) { letters.push_back(c); it = letters.end() - 1; }
                g.region[size_t(g.index(int(x), int(y)))] = int16_t(it - letters.begin());
            }
        }
        // Map slots follow the first appearance of each painted key. Build topology once during import.
        // GPU-TWIN: exempt — one-time map decoding with ordered edge insertion.
        // SIMD: exempt — adjacent cells update variable-length neighbour lists in encounter order.
        authoredRegions.resize(letters.size());
        for (size_t i = 0; i < letters.size(); ++i) {
            auto& r = authoredRegions[i];
            r.slot = uint16_t(i);
            const std::string key(1, letters[i]);
            r.name = rg["names"].getStr(key, key);
        }
        std::vector<int64_t> sx(letters.size(), 0), sz(letters.size(), 0), cnt(letters.size(), 0);
        for (int y = 0; y < mh; ++y)
            for (int x = 0; x < mw; ++x) {
                int a = g.region[size_t(g.index(x, y))];
                if (a < 0) continue;
                sx[size_t(a)] += x; sz[size_t(a)] += y; cnt[size_t(a)]++;
                for (auto [dx, dy] : {std::pair{1, 0}, std::pair{0, 1}}) {
                    if (!g.inside(x + dx, y + dy)) continue;
                    int b = g.region[size_t(g.index(x + dx, y + dy))];
                    if (b < 0 || b == a) continue;
                    auto& la = authoredRegions[size_t(a)].adjacent;
                    if (std::find(la.begin(), la.end(), uint16_t(b)) == la.end()) { la.push_back(uint16_t(b)); authoredRegions[size_t(b)].adjacent.push_back(uint16_t(a)); }
                }
            }
        for (size_t i = 0; i < letters.size(); ++i) {
            auto& r = authoredRegions[i];
            int64_t c = std::max<int64_t>(1, cnt[size_t(i)]);
            r.center = {Real::fromInt(sx[size_t(i)]) / c + kHalf, Real{}, Real::fromInt(sz[size_t(i)]) / c + kHalf};
            std::sort(r.adjacent.begin(), r.adjacent.end());
        }
    }

    // victory
    gs.victory = map.has("victory") ? loadVictory(map["victory"], rules_->victory) : rules_->victory;
    // a map may switch flow fields on / tune them for itself ("movement": {"flowField": {...}}): big horde maps
    if (const Json& ff = map["movement"]["flowField"]; ff.isObject()) loadFlowFieldRules(ff, rules_->movement.flow, "map movement.flowField");
    if (map["movement"].has("blockedGoals")) {
        const std::string bg = map["movement"].getStr("blockedGoals");
        if (bg != "nearest" && bg != "search") throw std::runtime_error("map movement.blockedGoals: expected 'nearest' or 'search'");
        rules_->movement.blockedGoalNearest = bg == "nearest";
    }
    if (map["movement"].has("pathfinding")) {
        const std::string pf = map["movement"].getStr("pathfinding");
        if (pf != "grid" && pf != "navmesh" && pf != "composite" && pf != "hybrid") throw std::runtime_error("map movement.pathfinding: expected 'grid', 'navmesh' or 'composite' ('hybrid' is its deprecated name)");
        rules_->movement.pathMode = uint8_t(pf == "navmesh" ? 1 : (pf == "composite" || pf == "hybrid") ? 2 : 0);
    }
    if (const Json& hy = map["movement"]["hybrid"]; hy.isObject()) {
        rules_->movement.hybridMazeRatio = fxClamp(hy.getFx("mazeRatio", rules_->movement.hybridMazeRatio), Real::fromRatio(1, 100), Real::fromInt(1));
    }
    if (map["movement"].has("flowField") && !map["movement"]["flowField"].isObject()) throw std::runtime_error("map movement.flowField: expected an object");

    // players
    const size_t np = sim.players().size();
    // Side economies are components on the seat entities (slots 1..N); the neutral side (slot 0) is the World's.
    {
        SideRoster sides;
        w.setResource<NeutralSide>();
        sides.bySlot.push_back(kNullEntity);
        for (size_t p = 1; p <= np; ++p) {
            const Entity seat = sim.playerEntity(uint8_t(p));
            w.add<PlayerEconomy>(seat);
            sides.bySlot.push_back(seat);
        }
        w.setResource<SideRoster>(std::move(sides));
    }
    AIPlayersConfig& ai = w.setResource<AIPlayersConfig>();   // map players[i].ai (immutable; not simulation state)
    ai.bySlot.assign(np + 1, {});
    for (size_t p = 0; p <= np; ++p) {
        auto& e = sideEconomy(w, p);
        const size_t nr = rules_->resources.size();
        e.stock.assign(nr, Real{}); e.cap.assign(nr, Real{}); e.income.assign(nr, Real{});
        e.capProvided.assign(nr, Real{}); e.capUsed.assign(nr, Real{});
        e.typeCount.assign(rules_->types.size(), 0);
        e.typeCountAll.assign(rules_->types.size(), 0);
        e.researched.assign(rules_->techs.size(), 0);
        e.researching.assign(rules_->techs.size(), 0);
        e.typeDisabled.assign(rules_->types.size(), 0);
        for (size_t r = 0; r < nr; ++r) e.stock[r] = rules_->resources[r].start;
        if (p >= 1) {
            const Json& pj = map["players"][p - 1];
            for (auto& [rid, v] : pj["resources"].members()) {
                int ri = rules_->findResource(rid);
                if (ri >= 0) e.stock[size_t(ri)] = v.fx();
            }
            e.faction = pj.getStr("faction", rules_->factions.empty() ? "" : rules_->factions[0].id);
            if (pj.getBool("waves", false)) gs.wavePlayers.push_back(uint8_t(p));
            if (pj.has("ai")) ai.bySlot[p] = parseAIPlayerRules(pj["ai"], "map players[" + std::to_string(p - 1) + "].ai");
        }
        recomputeMods(sim, uint8_t(p));
    }
    {   // fog of war: the map may override the mode of the rules ("fogOfWar": {"mode": "none"})
        FogMode fm = rules_->fog.mode;
        std::string m = map["fogOfWar"].getStr("mode", "");
        if (m == "full") fm = FogMode::Full; else if (m == "explored") fm = FogMode::Explored; else if (m == "none" || m == "off") fm = FogMode::None;
        gs.fogMode = uint8_t(fm);
        assignSides<SideVision>(w, SideVision{std::vector<uint8_t>(size_t(mw * mh), fm == FogMode::None ? 2 : fm == FogMode::Explored ? 1 : 0)});
        clearSides<SideFogMemory>(w);   // FogMemory.cpp
    }
    gs.roadsOnly = map.getBool("roadsOnly", false);
    {
        uint8_t maxTeam = 0;
        for (auto& p : sim.players()) maxTeam = std::max(maxTeam, p.team);
        gs.tickets.assign(size_t(maxTeam) + 1, gs.victory.tickets);
        gs.score.assign(size_t(maxTeam) + 1, Real{});
    }
    assignSides<SideAutoBuilt>(w, SideAutoBuilt{});
    if (rules_->waveClock > Real{}) gs.nextWaveTick = uint32_t((rules_->waveClock * int64_t(sim.tickRate())).toInt());

    // faction start units at player start locations
    for (size_t p = 1; p <= np; ++p) {
        const Json& pj = map["players"][p - 1];
        if (!pj.has("start")) continue;
        Vec3 start = mapPos(sim, pj["start"]);
        int fi = rules_->findFaction(sideEconomy(sim.world(), p).faction);
        if (fi < 0) continue;
        for (auto& st : rules_->factions[size_t(fi)].start) {
            for (int k = 0; k < st.count; ++k) {
                Vec3 off{st.dx + Real::fromRatio(k % 4, 1) * Real::fromRatio(4, 5), Real{}, st.dz + Real::fromInt(k / 4) * Real::fromRatio(4, 5)};
                Vec3 pos = planets ? gs.grid.surf->project(start + gs.grid.surf->fromPlane(start, off)) : start + off;
                const UnitType& t = rules_->types[st.type];
                if (t.structure) pos = snapToFootprint(t, pos);
                spawn(sim, st.type, uint8_t(p), pos);
            }
        }
    }

    // placed entities
    gs.colliders.clear();
    std::vector<std::pair<std::string, Entity>> ids;
    std::vector<Entity> placed;
    // Studio components.Transform: Y rotation -> facing, rest -> AuthoredPose.
    struct MapPose { bool transform = false; Real yaw{}; AuthoredPose pose; bool posed = false; };
    auto mapPose = [](const Json& ej) {
        MapPose out;
        const Json& tf = ej["components"]["Transform"];
        if (!tf.isObject()) return out;
        out.transform = true;
        auto num = [&](const Json& v, const char* what) {
            if (!v.isNumber()) throw std::runtime_error(std::string("map entity Transform: ") + what + " must be numeric");
            return v.fx();
        };
        Real rot[3]{};
        if (tf.has("rotation")) {
            const Json& r = tf["rotation"];
            if (!r.isArray() || r.size() != 3) throw std::runtime_error("map entity Transform: rotation must be [x, y, z] degrees");
            for (size_t i = 0; i < 3; ++i) rot[i] = num(r[i], "rotation");
        } else if (tf.has("yaw")) rot[1] = num(tf["yaw"], "yaw");
        for (const Real& v : rot) if (fxAbs(v) > Real::fromInt(360000)) throw std::runtime_error("map entity Transform: rotation out of range");
        out.yaw = rot[1];
        out.pose.rotX = rot[0]; out.pose.rotZ = rot[2];
        if (tf.has("y")) {
            out.pose.hasY = true; out.pose.y = num(tf["y"], "y");
            if (fxAbs(out.pose.y) > Real::fromInt(1000000)) throw std::runtime_error("map entity Transform: y out of range");
        }
        if (tf.has("scale")) {
            const Json& sc = tf["scale"];
            Real v[3];
            if (sc.isNumber()) v[0] = v[1] = v[2] = sc.fx();
            else if (sc.isArray() && sc.size() == 3) for (size_t i = 0; i < 3; ++i) v[i] = num(sc[i], "scale");
            else throw std::runtime_error("map entity Transform: scale must be a number or [x, y, z]");
            for (const Real& f : v) if (f < Real::fromRatio(1, 1000) || f > Real::fromInt(10000)) throw std::runtime_error("map entity Transform: scale out of range");
            out.pose.scale = {v[0], v[1], v[2]};
        }
        const Real one = Real::fromInt(1);
        out.posed = out.pose.hasY || out.pose.rotX != Real{} || out.pose.rotZ != Real{} ||
                    out.pose.scale.x != one || out.pose.scale.y != one || out.pose.scale.z != one;
        return out;
    };
    bool anyPose = false;
    for (auto& ej : map["entities"].items()) anyPose = anyPose || mapPose(ej).posed;
    if (anyPose) sim.registerPersistentComponent<AuthoredPose>("game.authored_pose", 1);
    // REEL: components.VideoSource puts a video on the entity (played by the client's VideoSystem, docs/video.md).
    bool anyVideo = false;
    for (auto& ej : map["entities"].items()) anyVideo = anyVideo || ej["components"].has(video::kVideoSourceDocumentKey);
    if (anyVideo) {
        sim.registerPersistentComponent<video::VideoSource>(video::kVideoSourceSchema, 2);
        sim.registerPersistentComponent<video::VideoPlayback>(video::kVideoPlaybackSchema, 1);
        sim.registerPersistentComponent<video::VideoFullscreen>(video::kVideoFullscreenSchema, 1);
    }
    // Splat scans: components.SplatScene places a scanned scene on the entity (drawn by the client, docs/splats.md).
    bool anySplat = false;
    for (auto& ej : map["entities"].items()) anySplat = anySplat || ej["components"].has(render::splat::kSplatSceneDocumentKey);
    if (anySplat) sim.registerPersistentComponent<render::splat::SplatScene>(render::splat::kSplatSceneSchema, 1);
    for (auto& ej : map["entities"].items()) {
        int t = rules_->findType(ej.getStr("type"));
        if (t < 0) throw std::runtime_error("map entity: unknown type '" + ej.getStr("type") + "'");
        int owner = int(ej.getInt("owner", 0));
        if (owner == -1) owner = kHostileNeutral;
        if ((owner < 0 || owner > int(np)) && owner != kHostileNeutral) throw std::runtime_error("map entity: owner out of range");
        if (rules_->types[size_t(t)].collider) {   // a static circle, not a unit (Colliders.h)
            const UnitType& ct = rules_->types[size_t(t)];
            gs.colliders.add(mapPos(sim, ej.has("at") ? ej["at"] : ej["pos"]).xz(), ct.radius, ct.layer);
            placed.push_back(kNullEntity);
            continue;
        }
        Entity e = spawn(sim, uint16_t(t), uint8_t(owner), mapPos(sim, ej.has("at") ? ej["at"] : ej["pos"]));
        placed.push_back(e);
        if (ej.has("facing")) {   // degrees, clockwise on screen from north (-z): 0 north, 90 east, 180 south, 270 west
            const Real turns = ej.getFx("facing") / 360;
            w.get<Unit>(e).facing = {fxSinTurns(turns), Real{}, -fxCosTurns(turns)};
        }
        if (const MapPose mp = mapPose(ej); mp.transform) {
            // Transform yaw is counter-clockwise from north, map facing clockwise.
            const Real turns = (Real::fromInt(360) - mp.yaw) / 360;
            w.get<Unit>(e).facing = {fxSinTurns(turns), Real{}, -fxCosTurns(turns)};
            if (mp.posed) w.add<AuthoredPose>(e) = mp.pose;
        }
        if(ej["components"].has("Deformation")){
            const auto& view=rules_->types[w.get<Unit>(e).type].view;
            const bool sprite=view["sprite"].isObject();
            if(!setObjectDeformation(w,e,readDeformation(ej["components"]["Deformation"],sprite),sprite))
                throw std::invalid_argument("Invalid entity deformation");
        }
        if (anyVideo && ej["components"].has(video::kVideoSourceDocumentKey)) {
            try { w.add<video::VideoSource>(e) = video::readVideoSourceDocument(ej["components"][video::kVideoSourceDocumentKey]); }
            catch (const std::exception& ex) { throw std::runtime_error("map entity '" + ej.getStr("type") + "': " + ex.what()); }
            w.add<video::VideoPlayback>(e);
            if (ej["components"].has(video::kVideoFullscreenDocumentKey)) {   // intro / cutscene over the whole screen
                try { w.add<video::VideoFullscreen>(e) = video::readVideoFullscreenDocument(ej["components"][video::kVideoFullscreenDocumentKey]); }
                catch (const std::exception& ex) { throw std::runtime_error("map entity '" + ej.getStr("type") + "': " + ex.what()); }
            }
        }
        if (anySplat && ej["components"].has(render::splat::kSplatSceneDocumentKey)) {
            try { w.add<render::splat::SplatScene>(e) = render::splat::readSplatSceneDocument(ej["components"][render::splat::kSplatSceneDocumentKey]); }
            catch (const std::exception& ex) { throw std::runtime_error("map entity '" + ej.getStr("type") + "': " + ex.what()); }
        }
        if (auto* gg = w.tryGet<Garrison>(e)) gg->count = int(ej.getInt("garrison", 0));
        if (auto* rs = w.tryGet<ResourceStock>(e); rs && ej.has("amount")) rs->amount = ej.getFx("amount");
        if (ej.has("id")) ids.emplace_back(ej.getStr("id"), e);
    }
    RoadGraph& roads = settlerRoads(w).roads;   // ECS-only E5: the SettlerRoads resource
    for (auto& r : map["roads"].items()) {
        Entity a, b;
        for (auto& [id, e] : ids) { if (id == r[0].str()) a = e; if (id == r[1].str()) b = e; }
        if (!a.valid() || !b.valid()) throw std::runtime_error("map road: unknown entity id");
        int ia = roads.nodeOf(a), ib = roads.nodeOf(b);
        if (ia < 0) { roads.nodes.push_back(a); roads.adj.emplace_back(); ia = int(roads.nodes.size() - 1); }
        if (ib < 0) { roads.nodes.push_back(b); roads.adj.emplace_back(); ib = int(roads.nodes.size() - 1); }
        roads.adj[size_t(ia)].push_back(uint16_t(ib));
        roads.adj[size_t(ib)].push_back(uint16_t(ia));
    }
    gs.colliders.build(gs.grid.w, gs.grid.h);
    w.setResource<MapPlacement>(MapPlacement{placed});
    setupRoutes(sim, map, placed);   // map "routes" / "screen" (Routes.cpp)

    // Allocate after the authored units so their references and map links stay stable.
    for (auto& region : authoredRegions) {
        const Entity e = w.create();
        w.add<MapRegion>(e) = std::move(region);
        gs.regions.push_back(e);
    }

    // starting regions: explicit list, else regions containing the player's structures/start
    if (!gs.regions.empty()) {
        auto seed = [&](Vec3 pos, uint8_t owner) {
            const int ri = regionAt(sim, pos);
            if (ri < 0) return;
            auto& region = w.get<MapRegion>(gs.regions[size_t(ri)]);
            if (!region.owner) region.owner = owner;
        };
        for (size_t p = 1; p <= np; ++p) {
            const Json& pj = map["players"][p - 1];
            for (const auto& rn : pj["regions"].items())
                for (Entity e : gs.regions)
                    if (auto& region = w.get<MapRegion>(e); region.name == rn.str()) region.owner = uint8_t(p);
            if (pj.has("start")) seed(mapPos(sim, pj["start"]), uint8_t(p));
        }
        w.each<Unit, Owner, Transform>([&](Entity, Unit& u, Owner& o, Transform& t) {
            if (o.player == 0 || o.player > np || !rules_->types[u.type].structure) return;
            seed(t.pos, o.player);
        });
    }

    // waves
    for (auto& wj : map["waves"].items()) {
        WaveDef wd;
        wd.tick = uint32_t((wj.getFx("time") * int64_t(sim.tickRate())).toInt());
        wd.player = uint8_t(wj.getInt("player", int64_t(np)));
        for (auto& s : wj["spawn"].items()) {
            int t = rules_->findType(s.getStr("type"));
            if (t < 0) throw std::runtime_error("map wave: unknown type '" + s.getStr("type") + "'");
            wd.spawn.push_back({uint16_t(t), int(s.getInt("count", 1))});
        }
        wd.at = mapPos(sim, wj["at"]);
        for (auto& rp : wj["route"].items()) {   // agent-mech: area names or [x, z]
            if (rp.isString()) {
                const Json& a = map["areas"][rp.str()];
                if (!a.isArray()) throw std::runtime_error("map wave route: unknown area '" + rp.str() + "'");
                wd.route.push_back({a[0].fx() + a[2].fx() / 2, Real{}, a[1].fx() + a[3].fx() / 2});
            } else wd.route.push_back(mapPos(sim, rp));
        }
        wd.spread = wj.getFx("spread", wd.spread);
        wd.every = uint32_t((wj.getFx("every") * int64_t(sim.tickRate())).toInt());
        wd.growth = wj.getFx("growth", Real::fromInt(1));
        wd.repeats = int(wj.getInt("repeats", 0));
        if (std::find(gs.wavePlayers.begin(), gs.wavePlayers.end(), wd.player) == gs.wavePlayers.end()) gs.wavePlayers.push_back(wd.player);
        const Entity e = w.create();
        w.add<MapWave>(e) = {uint32_t(gs.waves.size()), std::move(wd)};
        gs.waves.push_back(e);
    }
    setupDungeon(sim, map);
    if (rules_->advancedEffects) setupSkills(sim, map);
    if (rules_->buildingStorage) {
        // starting goods are put into the storehouses (map entities may also set "inventory": {res: n})
        for (size_t p = 1; p < sideEconomySlots(sim.world()); ++p)
            for (size_t r = 0; r < rules_->resources.size(); ++r) {
                if (!isGood(uint16_t(r))) continue;
                Real amt = sideEconomy(sim.world(), p).stock[r];
                sideEconomy(sim.world(), p).stock[r] = Real{};
                if (amt > Real{}) addResource(sim, uint8_t(p), uint16_t(r), amt);
            }
        size_t k = 0;
        for (auto& ej : map["entities"].items()) {
            ++k;
            if (!ej.has("inventory")) continue;
            Entity e = placed[k - 1];
            if (!e.valid()) throw std::runtime_error("map entity: 'inventory' on a collider");
            auto* inv = w.tryGet<Inventory>(e);
            if (!inv) throw std::runtime_error("map entity: 'inventory' on a type without one");
            for (auto& [rid, v] : ej["inventory"].members()) {
                int ri = rules_->findResource(rid);
                if (ri < 0) throw std::runtime_error("map entity inventory: unknown resource '" + rid + "'");
                inv->have[size_t(ri)] += v.fx();
            }
        }
        syncStorehouses(sim);
    }
}

namespace {
// Planets: face coordinates of a footprint whose centre is near p; false if it would cross a face seam.
bool sphereFootprint(const Surface& S, const UnitType& t, Vec3 p, int& body, int& face, int& fx0, int& fy0) {
    body = S.bodyAt(p);
    const BodyDef& b = S.bodies[size_t(body)];
    if (!b.hasSurface()) return false;
    Real a, c;
    S.cubeOf(body).faceFromDir(p - Surface::anchor(body), face, a, c);
    fx0 = int((a - Real::fromInt(t.footprintW) / 2 + kHalf).floorInt());
    fy0 = int((c - Real::fromInt(t.footprintH) / 2 + kHalf).floorInt());
    return fx0 >= 0 && fy0 >= 0 && fx0 + t.footprintW <= b.faceSize && fy0 + t.footprintH <= b.faceSize;
}
} // namespace

void GameCore::footprintAt(const UnitType& t, Vec3 c, int& x0, int& y0, const Surface* S) {
    if (S && Surface::onSphere(c)) {
        int b, f, fx, fy;
        if (!sphereFootprint(*S, t, c, b, f, fx, fy)) { x0 = y0 = -1; return; }
        const int g = S->gridCell(b, f, fx, fy);
        x0 = g % S->W; y0 = g / S->W;   // a footprint inside one face is a plain rect of grid rows
        return;
    }
    // Convert the lower corner to grid units, rounding ties towards the next cell.
    const auto anchor = lib::gameplay::gridPlacement(
        q16((c.x - Real::fromInt(t.footprintW) / 2 + kHalf)),
        q16((c.z - Real::fromInt(t.footprintH) / 2 + kHalf)),
        {kQ16One}, {0, 0, t.footprintW, t.footprintH});
    x0 = int(anchor->x);
    y0 = int(anchor->z);
}

Vec3 GameCore::snapToFootprint(const UnitType& t, Vec3 p, const Surface* S) {
    if (S && Surface::onSphere(p)) {
        int b, f, fx, fy;
        if (!sphereFootprint(*S, t, p, b, f, fx, fy)) return S->project(p);
        return Surface::anchor(b) + S->facePoint(b, f, Real::fromInt(fx) + Real::fromInt(t.footprintW) / 2, Real::fromInt(fy) + Real::fromInt(t.footprintH) / 2);
    }
    int x0, y0;
    footprintAt(t, p, x0, y0);
    return {Real::fromInt(x0) + Real::fromInt(t.footprintW) / 2, Real{}, Real::fromInt(y0) + Real::fromInt(t.footprintH) / 2};
}

Entity GameCore::spawn(Simulation& sim, uint16_t type, uint8_t owner, Vec3 pos, bool underConstruction) {
    World& w = sim.world();
    GameState& gs = state(sim);
    const UnitType& t = rules_->types[type];
    Entity e = w.create();
    const Surface* S = gs.grid.surf.get();
    if (t.structure) {
        pos = snapToFootprint(t, pos, S);
        int x0, y0;
        footprintAt(t, pos, x0, y0, S);
        w.add<Footprint>(e, Footprint{x0, y0, t.footprintW, t.footprintH});
        gs.grid.block(x0, y0, t.footprintW, t.footprintH, +1);
    }
    if (S) pos = (t.layer & kLayerOrbit) ? S->toShell(pos, S->bodies[size_t(S->bodyAt(pos))].shellRadius()) :
        ((t.layer&kLayerNaval)&&!(t.layer&kLayerAir)&&gs.grid.liveSeaRadius(S->bodyAt(pos))>Real{}?placePlanetNaval(*S,gs.grid,pos):S->project(pos));
    else if (gs.grid.hf) pos.y = gs.grid.surfaceHeight(pos.x, pos.z);
    w.add<Transform>(e, Transform{pos, pos, Real{}});
    // NEREID sphere seas (map body "nereid"): naval units get a probe and splash / wake events
    if (S && (t.layer & kLayerNaval) && w.countExisting<lib::nereid::WaterSphereComponent>())
        lib::nereid::attachSphereWaterActor(w, e);
    w.add<Owner>(e, Owner{owner});
    Unit u;
    u.type = type;
    u.hp = underConstruction ? fxMax(t.maxHp / 10, kOne) : t.maxHp;
    if (underConstruction) u.flags |= kUnitUnderConstruction;
    u.energy = t.startEnergy;
    w.add<Unit>(e, u);
    if (t.speed > Real{}) { w.add<Mobile>(e); w.add<Orders>(e); }
    if (!t.weapons.empty()) w.add<Combat>(e, Combat{});
    if (!t.produces.empty() || !t.researches.empty() || t.members > 1) {
        Production p;
        p.charges = t.chargesMax;
        w.add<Production>(e, p);
    }
    if (!t.gathers.empty()) w.add<Cargo>(e);
    if (t.resourceNode >= 0) w.add<ResourceStock>(e, ResourceStock{t.resourceNode, t.resourceAmount, t.resourceAmount < Real{}});
    if (t.garrisonMax > 0 || t.spawnUnit != kNoType) w.add<Garrison>(e);
    if (underConstruction) w.add<Construction>(e);
    if (t.hero) w.add<Hero>(e);
    if (t.members > 1) w.add<Squad>(e);
    if (t.shieldMax > Real{}) w.add<Shield>(e, Shield{t.shieldMax, 0});
    if (t.eats > 0) w.add<Eater>(e);
    if (!t.abilities.empty()) w.add<AbilityState>(e);
    if (t.captureTime > Real{}) w.add<Capture>(e);
    if (t.hasNeeds) { Needs n; n.happiness = t.needs.happyStart; w.add<Needs>(e, n); }
    if (t.portalInterval > Real{}) w.add<PortalState>(e);
    if (t.autoTrainUnit != kNoType) w.add<AutoTrainState>(e);
    if (t.claimRate > Real{}) w.add<ClaimState>(e);
    const size_t nres = rules_->resources.size();
    const bool needsInventory = t.storeCapacity > Real{} || t.recipe.enabled ||
                                (underConstruction && rules_->buildingStorage && upfrontCost(t.cost).size() != t.cost.size());
    if (needsInventory) w.add<Inventory>(e, Inventory{std::vector<Real>(nres), std::vector<Real>(nres), std::vector<Real>(nres)});
    if (t.recipe.enabled) w.add<Workshop>(e);
    if (t.carrierCapacity > Real{}) w.add<Carrier>(e);
    w.add<Buffs>(e);
    w.add<Statuses>(e);
    if (rules_->advancedEffects) {
        if (auto* as = w.tryGet<AbilityState>(e)) {
            for (size_t i = 0; i < t.abilities.size() && i < 8; ++i) {
                as->readyAt[i] = sim.tick() + uint32_t((t.abilities[i].initialCooldown * int64_t(sim.tickRate())).toInt());
                as->charges[i] = uint8_t(std::clamp(t.abilities[i].chargesMax, 0, 255));
            }
            as->init = true;
        }
        EffectCtx ctx; ctx.owner = owner; ctx.caster = e; ctx.sourceType = type;
        for (int16_t st : t.statuses) addStatus(sim, e, st, Real{}, ctx);
    }
    if (owner < sideEconomySlots(w) && !sideEconomy(w, owner).typeCountAll.empty()) sideEconomy(w, owner).typeCountAll[type]++;
    if ((owner == kHostileNeutral || t.wanders) && t.speed > Real{}) w.add<Guard>(e, Guard{pos, t.leash, false, 0});
    if (t.hero && rules_->originals) onHeroSpawn(sim, e, owner);
    if (rules_->fidelity && t.structure) spawnFidelity(sim, e, underConstruction);   // slabs, weathering, traps
    sim.emit({kEvSpawned, owner, e, kNullEntity, type, pos});
    return e;
}

// ================================================================= queries

uint8_t GameCore::teamOf(Simulation& sim, uint8_t player) const { return matchTeam(sim, player); }

uint8_t matchTeam(Simulation& sim, uint8_t player) {
    auto* p = sim.player(player);
    return p ? p->team : 0;
}

bool hostileSides(const World& w, uint8_t a, uint8_t b) {
    if (a == 0 || b == 0) return false;            // passive neutral objects
    if (a == kHostileNeutral && b == kHostileNeutral) return false;
    if (a == kHostileNeutral || b == kHostileNeutral) return true;
    if (a == b) return false;
    const auto* left = playerInfoAt(w, a);
    const auto* right = playerInfoAt(w, b);
    return !left || !right || left->team != right->team;
}

bool GameCore::hostile(Simulation& sim, uint8_t a, uint8_t b) const {
    return hostileSides(sim.world(), a, b);
}

bool meetsRequirements(const World& w, uint8_t player, const std::vector<Requirement>& req) {
    if (player == 0 || player >= sideEconomySlots(w)) return true;
    for (auto& r : req) {
        if (r.tech ? !sideEconomy(w, player).researched[r.index] : sideEconomy(w, player).typeCount[r.index] <= 0) return false;
    }
    return true;
}

bool GameCore::requirementsMet(Simulation& sim, uint8_t player, const std::vector<Requirement>& req) const {
    return meetsRequirements(sim.world(), player, req);
}

bool GameCore::canTrain(Simulation& sim, uint8_t player, uint16_t type) const {
    const UnitType& t = rules_->types[type];
    if (!requirementsMet(sim, player, t.requires_)) return false;
    if (player < sideEconomySlots(sim.world()) && !sideEconomy(sim.world(), player).typeDisabled.empty() && sideEconomy(sim.world(), player).typeDisabled[type]) return false;
    if (t.unique && player < sideEconomySlots(sim.world()) && sideEconomy(sim.world(), player).typeCountAll[type] > 0) return false;
    if (t.hero && rules_->originals && !heroAllowed(sim, player, type)) return false;
    if (t.requiresRegions > 0 && player != 0 && player < sideEconomySlots(sim.world())) {   // Z: factory level from territories held
        const int owned = regionsOwned(sim.world(), player);
        if (owned < t.requiresRegions) return false;
    }
    if (t.factionMask && player != 0 && player < sideEconomySlots(sim.world())) {   // faction-only units
        int fi = rules_->findFaction(sideEconomy(sim.world(), player).faction);
        if (fi < 0 || !(t.factionMask & (1u << fi))) return false;
    }
    return true;
}

bool canPayCost(const World& w, uint8_t player, const std::vector<Amount>& cost, Real supply, int* missing) {
    const Rules& rules = *gameRules(w);
    if (player == 0 || player >= sideEconomySlots(w)) return true;
    const auto& eco = sideEconomy(w, player);
    for (auto& c : cost)
        if (rules.resources[c.res].kind != ResourceKind::Capacity && eco.stock[c.res] < c.value) { if (missing) *missing = c.res; return false; }
    if (supply > Real{} && eco.supplyUsed + supply > eco.supplyCap) { if (missing) *missing = 255; return false; }
    return true;
}

bool GameCore::canAfford(Simulation& sim, uint8_t player, const std::vector<Amount>& cost, Real supply, int* missing) const {
    return canPayCost(sim.world(), player, cost, supply, missing);
}

bool GameCore::canAffordBuildStart(Simulation& sim, uint8_t player, uint16_t type, int* missing) const {
    if (missing) *missing = -1;
    if (type >= rules_->types.size()) return false;
    return rules_->costModel != CostModel::Upfront ||
           canAfford(sim, player, upfrontCost(rules_->types[type].cost), {}, missing);
}

bool GameCore::pay(Simulation& sim, uint8_t player, const std::vector<Amount>& cost, Real supply, bool emitFail) {
    int missing = -1;
    if (!canAfford(sim, player, cost, supply, &missing)) {
        if (emitFail) sim.emit({kEvNotEnough, player, kNullEntity, kNullEntity, missing, {}});
        return false;
    }
    if (player == 0 || player >= sideEconomySlots(sim.world())) return true;
    auto& eco = sideEconomy(sim.world(), player);
    for (auto& c : cost) {
        if (rules_->resources[c.res].kind == ResourceKind::Capacity) continue;
        eco.stock[c.res] -= c.value;
        if (isGood(c.res)) withdrawGoods(sim, player, c.res, c.value); // goods leave the storehouses
    }
    eco.supplyUsed += supply; // reserved until the next economy pass
    return true;
}

void GameCore::refund(Simulation& sim, uint8_t player, const std::vector<Amount>& cost, Real fraction) {
    if (player == 0 || player >= sideEconomySlots(sim.world())) return;
    for (auto& c : cost) if (rules_->resources[c.res].kind != ResourceKind::Capacity) addResource(sim, player, c.res, c.value * fraction);
}

void GameCore::addResource(Simulation& sim, uint8_t player, uint16_t res, Real amount) {
    if (player == 0 || player >= sideEconomySlots(sim.world())) return;
    if (rules_->resources[res].convertTo >= 0) { addResource(sim, player, uint16_t(rules_->resources[res].convertTo), amount * rules_->resources[res].convertRate); return; }
    auto& eco = sideEconomy(sim.world(), player);
    if (isGood(res)) {
        // goods go into storehouses; the stock is their sum
        Real before = Real{};
        sim.world().each<Inventory, Unit, Owner>([&](Entity, Inventory& inv, Unit& u, Owner& o) {
            if (o.player == player && rules_->types[u.type].storeCapacity > Real{}) before += inv.have[res];
        });
        depositGoods(sim, player, res, amount);
        Real after = Real{};
        sim.world().each<Inventory, Unit, Owner>([&](Entity, Inventory& inv, Unit& u, Owner& o) {
            if (o.player == player && rules_->types[u.type].storeCapacity > Real{}) after += inv.have[res];
        });
        eco.stock[res] += after - before;
        return;
    }
    eco.stock[res] += amount;
    const ResourceDef& rd = rules_->resources[res];
    bool capped = rd.kind == ResourceKind::Flow || (rd.kind == ResourceKind::Stock && rd.capped);
    if (capped && eco.cap[res] > Real{}) eco.stock[res] = fxMin(eco.stock[res], eco.cap[res]);
    if (capped && eco.cap[res] == Real{} && rd.capped) eco.stock[res] = fxMin(eco.stock[res], rd.storage);
}

void GameCore::recomputeMods(Simulation& sim, uint8_t player) {
    if (player >= sideEconomySlots(sim.world())) return;
    auto& eco = sideEconomy(sim.world(), player);
    eco.mods.assign(rules_->types.size(), {});
    for (auto& m : eco.mods) for (size_t s = 0; s < size_t(Stat::Count); ++s) { m.add[s] = Real{}; m.mul[s] = kOne; }
    for (size_t k = 0; k < rules_->techs.size(); ++k) {
        for (int lv = 0; lv < int(eco.researched[k]); ++lv) // repeatable techs apply once per level
            for (auto& [target, mod] : rules_->techs[k].effects)
                for (size_t ti = 0; ti < rules_->types.size(); ++ti)
                    if (rules_->matches(target, uint16_t(ti))) {
                        eco.mods[ti].add[size_t(mod.stat)] += mod.add;
                        eco.mods[ti].mul[size_t(mod.stat)] *= mod.mul;
                    }
    }
}

Real GameCore::stat(Simulation& sim, Entity e, Stat s) const {
    World& w = sim.world();
    const Unit& u = w.get<Unit>(e);
    const uint8_t owner = w.get<Owner>(e).player;
    StatSources src;
    src.scriptBase = script_ && script_->hasUserScripts();   // game.set_stat_base overrides
    if (owner < sideEconomySlots(w)) {
        if (!sideEconomy(w, owner).mods.empty()) src.mods = &sideEconomy(w, owner).mods[u.type];
        src.playerStatuses = &sideEconomy(w, owner).statuses;
    }
    return effectiveStat(sim, *rules_, e, s, src,
        [&](Real& add, Real& mul) {
            if (mechOn(sim)) mechStatMod(sim, e, s, add, mul);   // agent-mech states (retreat speed, cargo arrows, veterancy)
            if (rules_->originals) add += playerModsStat(sim, owner, u.type, s, mul);   // forges, morale
            if (s == Stat::Speed) if (const GridFieldsData* gfd = gridFieldsData(w); gfd && gfd->hasSpeed) if (auto* tr = w.tryGet<Transform>(e)) mul *= gridFieldSpeedMul(sim, *this, tr->pos, owner);   // grid fields
            const EncounterConfig* ec = encounterConfig(sim.world());
            if (s == Stat::Speed && ec && ec->rules.speedMods) mul *= encSpeedMul(sim, e);   // boss phase / enrage speed
            if (s == Stat::Damage && ec && ec->rules.damageMods) mul *= encDamageMul(sim, e);   // boss phase / enrage weapon damage
            if (s == Stat::Speed && environmentDef(sim.world())) envSpeed(sim, *this, e, add, mul);   // environment: wind, zones, weather, trample fields
            if (s == Stat::Speed) if (const auto* sm = w.tryGetConst<SpeedModifier>(e)) { add += sm->add; mul *= sm->mul; }   // game code (E4.2)
        },
        [&](Real& v) { if (progressionConfig(sim.world())) progressionModStat(sim, *this, e, s, v); });   // perk pipeline
}

int GameCore::membersAlive(Simulation& sim, Entity e) const { return int(callMatch(sim, MatchCall::MembersAlive, MatchArgs().add(e))); }

int mapLevel(const World& w, Vec3 p) {
    auto* gs = w.resourceConst<GameState>();
    int x, y; gs->grid.cellXY(p, x, y);
    return gs->grid.levelAt(x, y);
}

int GameCore::levelAt(Simulation& sim, Vec3 p) const {
    return mapLevel(sim.world(), p);
}

Real mapHeight(const World& w, Vec3 p) {
    const MapGrid& g = w.resourceConst<GameState>()->grid;
    if (g.surf) return g.surf->heightAt(p);   // above the body radius
    return g.hf ? g.surfaceHeight(p.x, p.z) : Real{};
}

Real GameCore::groundHeight(Simulation& sim, Vec3 p) const {
    return mapHeight(sim.world(), p);
}

int GameCore::regionAt(Simulation& sim, Vec3 p) const {
    return mapRegionAt(*sim.world().resourceConst<GameState>(), p);
}

int mapRegionAt(const GameState& state, Vec3 p) {
    const auto& grid = state.grid;
    int x, y; grid.cellXY(p, x, y);
    return grid.inside(x, y) ? grid.region[size_t(grid.index(x, y))] : -1;
}

void GameCore::setVisionReference(bool on) { visionRef_ = on; }

bool GameCore::isVisible(Simulation& sim, uint8_t player, Vec3 p) const {
    const World& w = sim.world();   // const reads: also called from worker lanes (sysTargeting)
    const auto* gs = w.resourceConst<GameState>();
    if (player == 0 || player >= game::sideCount<game::SideVision>(w)) return true;
    int x, y; gs->grid.cellXY(p, x, y);
    if (!gs->grid.inside(x, y)) return false;
    return game::sideOf<game::SideVision>(w, player).cells[size_t(gs->grid.index(x, y))] == 2;
}

bool GameCore::canPlace(Simulation& sim, uint8_t player, uint16_t type, Vec3 centre, Entity ignore, std::string* why) {
    const UnitType& t = rules_->types[type];
    auto fail = [&](const char* m) { if (why) *why = m; return false; };
    if (!t.structure) return fail("not a structure");
    if (rules_->mech.power && t.mech.needsPower && !mechPowered(sim, player, centre)) return fail("needs a power field");   // agent-mech
    World& w = sim.world();
    GameState& gs = state(sim);
    MapGrid& g = gs.grid;
    centre = snapToFootprint(t, centre, gs.grid.surf.get());
    int x0, y0;
    footprintAt(t, centre, x0, y0, gs.grid.surf.get());
    if (gs.grid.surf && x0 < 0) return fail("crosses a face seam");
    if (t.placeOn != kNoType) {
        // must sit exactly on a free node of the required type
        Entity node;
        w.each<Unit, Transform>([&](Entity e, Unit& u, Transform& tr) {
            if (u.type == t.placeOn && dist2D(tr.pos, centre) < kHalf) node = e;
        });
        if (!node.valid()) return fail("needs a resource spot");
    } else {
        if (!g.areaBuildable(x0, y0, t.footprintW, t.footprintH)) return fail("blocked");
    }
    for (int y = y0; y < y0 + t.footprintH; ++y)
        for (int x = x0; x < x0 + t.footprintW; ++x) {
            if (!g.inside(x, y)) return fail("outside the map");
            size_t i = size_t(g.index(x, y));
            if (t.terrainReq == TerrainReq::Rock && !(g.flags[i] & kCellRock)) return fail("needs rock");
            if (t.terrainReq == TerrainReq::Creep && !g.creep[i]) return fail("needs creep");
        }
    if (player != 0 && player < sideEconomySlots(w)) {
        if (rules_->buildRadius > 0) {
            bool hasBase = false, near = false;
            w.each<Unit, Owner, Transform>([&](Entity, Unit& u, Owner& o, Transform& tr) {
                if (o.player != player) return;
                const UnitType& ut = rules_->types[u.type];
                if (!ut.structure || !ut.extendsBase) return;
                hasBase = true;
                if (dist2D(tr.pos, centre) <= Real::fromInt(rules_->buildRadius) + ut.radius + t.radius) near = true;
            });
            if (hasBase && !near) return fail("too far from base");
        }
        if (t.needsField >= 0 && !inField(sim, player, t.needsField, centre, t)) return fail("needs power field");
        if (rules_->regions.enabled && rules_->regions.buildOnlyOwned && !gs.regions.empty()) {
            int ri = regionAt(sim, centre);
            if (ri < 0 || mapRegion(w, gs, size_t(ri)).owner != player) return fail("region not owned");
        }
        if (rules_->territory.enabled && rules_->territory.buildOnlyOwned)
            for (int y = y0; y < y0 + t.footprintH; ++y)
                for (int x = x0; x < x0 + t.footprintW; ++x)
                    if (g.territory[size_t(g.index(x, y))] != player) return fail("territory not owned");
    }
    bool clear = true;
    w.each<Unit, Transform, Mobile>([&](Entity e, Unit& u, Transform& tr, Mobile&) {
        if (e == ignore || (u.flags & kUnitOffMap) || !(rules_->types[u.type].layer & (kLayerGround | kLayerSandOnly))) return;
        int cx, cy; g.cellXY(tr.pos, cx, cy);
        if (cx >= x0 && cx < x0 + t.footprintW && cy >= y0 && cy < y0 + t.footprintH) {
            // own units step aside (they will be pushed); enemies block
            if (w.get<Owner>(e).player != player) clear = false;
        }
    });
    if (!clear) return fail("units in the way");
    return true;
}

Real GameCore::contactDistance(Simulation& sim, Entity a, Entity b) {
    World& w = sim.world();
    auto* ta = w.tryGet<Transform>(a);
    auto* tb = w.tryGet<Transform>(b);
    if (!ta || !tb) return Real::fromInt(1 << 20);
    const UnitType& A = rules_->types[w.get<Unit>(a).type];
    const UnitType& B = rules_->types[w.get<Unit>(b).type];
    if (rules_->mech.altitude && (A.mech.altMax > Real{} || B.mech.altMax > Real{})) return mechContact3D(sim, a, b);   // agent-mech SP: 3D flight
    if (B.structure && Surface::onSphere(tb->pos)) // planets: footprint as a disc of its half extent
        return fxMax(dist2D(ta->pos, tb->pos) - A.radius - Real::fromInt(std::min(B.footprintW, B.footprintH)) / 2, Real{});
    if (B.structure) {
        auto& f = w.get<Footprint>(b);
        Real px = fxClamp(ta->pos.x, Real::fromInt(f.x), Real::fromInt(f.x + f.w));
        Real pz = fxClamp(ta->pos.z, Real::fromInt(f.y), Real::fromInt(f.y + f.h));
        return fxMax(Vec2{ta->pos.x - px, ta->pos.z - pz}.length() - A.radius, Real{});
    }
    return fxMax(dist2D(ta->pos, tb->pos) - A.radius - B.radius, Real{});
}

Vec3 GameCore::freeSpotNear(Simulation& sim, Entity s, uint8_t layer, const Vec3* toward) {
    World& w = sim.world();
    GameState& gs = state(sim);
    Vec3 c = w.get<Transform>(s).pos;
    if (gs.grid.surf) {   // planets: rings of cells around the structure, across face seams
        const int c0 = gs.grid.cellOf(c);
        int half = 1;
        if (auto* f = w.tryGet<Footprint>(s)) half = (std::max(f->w, f->h) + 1) / 2;
        for (int ring = half; ring < half + 10; ++ring)
            for (int dy = -ring; dy <= ring; ++dy)
                for (int dx = -ring; dx <= ring; ++dx) {
                    if (std::abs(dx) != ring && std::abs(dy) != ring) continue;
                    const int n = gs.grid.offsetCell(c0, dx, dy);
                    if (n < 0 || !gs.grid.passable(n % gs.grid.w, n / gs.grid.w, layer)) continue;
                    const Vec3 cc = gs.grid.centerOf(n);
                    bool occupied = false;
                    gs.hash.query(cc, kOne, [&](Entity o) {
                        if (auto* t = w.tryGet<Transform>(o); t && dist2D(t->pos, cc) < Real::fromRatio(6, 10) && w.has<Mobile>(o)) occupied = true;
                    });
                    if (!occupied) return cc;
                }
        return c;
    }
    bool any = false;
    Vec3 best{};
    Real bestD{};
    int x0, y0; state(sim).grid.cellXY(c, x0, y0);
    int fw = 1, fh = 1;
    if (auto* f = w.tryGet<Footprint>(s)) { x0 = f->x; y0 = f->y; fw = f->w; fh = f->h; }
    for (int ring = 0; ring < 10; ++ring) {
        for (int y = y0 - 1 - ring; y <= y0 + fh + ring; ++y)
            for (int x = x0 - 1 - ring; x <= x0 + fw + ring; ++x) {
                bool edge = x == x0 - 1 - ring || x == x0 + fw + ring || y == y0 - 1 - ring || y == y0 + fh + ring;
                if (!edge || !gs.grid.passable(x, y, layer)) continue;
                bool occupied = false;
                Vec3 cc = gs.grid.cellCenter(x, y);
                gs.hash.query(cc, kOne, [&](Entity o) {
                    if (auto* t = w.tryGet<Transform>(o); t && dist2D(t->pos, cc) < Real::fromRatio(6, 10) && w.has<Mobile>(o)) occupied = true;
                });
                if (occupied) continue;
                if (!toward) return cc;
                // rally point set: the side of the structure facing it (mirrored bases spawn alike)
                const Real d = dist2D(cc, *toward);
                if (!any || d < bestD) { any = true; best = cc; bestD = d; }
            }
        if (any) return best;
        }
    return c;
}

Entity GameCore::placeStructure(Simulation& sim, uint8_t player, uint16_t type, Vec3 centre, Entity builder, bool complete) {
    World& w = sim.world();
    const UnitType& t = rules_->types[type];
    centre = snapToFootprint(t, centre, surface(sim));
    // take over a resource node (refinery on a geyser): remember it, remove the node
    Real inherited{};
    int16_t inheritedRes = -1;
    uint16_t nodeType = kNoType;
    if (t.placeOn != kNoType) {
        Entity node;
        w.each<Unit, Transform>([&](Entity e, Unit& u, Transform& tr) { if (u.type == t.placeOn && dist2D(tr.pos, centre) < kHalf) node = e; });
        if (node.valid() && t.takesOverNode) {
            if (auto* rs = w.tryGet<ResourceStock>(node)) { inherited = rs->amount; inheritedRes = rs->res; }
            nodeType = w.get<Unit>(node).type;
            if (auto* f = w.tryGet<Footprint>(node)) state(sim).grid.block(f->x, f->y, f->w, f->h, -1);
            w.destroy(node);
        }
    }
    Entity s = spawn(sim, type, player, centre, !complete);
    if (inheritedRes >= 0) {
        w.add<ResourceStock>(s, ResourceStock{inheritedRes, inherited, inherited < Real{}});
        w.add<Extractor>(s, Extractor{nodeType, inherited});
    }
    if (!complete) {
        auto& c = w.get<Construction>(s);
        c.builder = builder;
        c.paid = rules_->costModel == CostModel::Upfront ? kOne : Real{};
        if (builder.valid() && w.alive(builder)) {
            BuildMode bm = rules_->types[w.get<Unit>(builder).type].buildMode;
            c.selfBuild = bm != BuildMode::Walk;
        } else c.selfBuild = true;
    }
    sim.emit({complete ? kEvBuildDone : kEvBuildPlaced, player, s, builder, type, centre});
    return s;
}

// ================================================================= commands

static void cancelWeaponWindups(Simulation& sim, Entity e, Combat& combat) {
    auto& w = sim.world();
    for (size_t i = 0; i < 4; ++i) {
        auto& phase = combat.attackTiming[i];
        const Entity target = phase.target;
        if (lib::mechanics::cancelAttackWindup(phase))
            sim.emit({kEvAttackCancelled, w.get<Owner>(e).player, e, target, int64_t(i), w.get<Transform>(e).pos});
    }
}

void GameCore::issue(Simulation& sim, Entity e, const Order& o, bool queue) {
    World& w = sim.world();
    auto* ord = w.tryGet<Orders>(e);
    if (!ord) return;
    if (!queue) {
        ord->queue.clear();
        stopMoving(sim, e);
        if (auto* m = w.tryGet<Mobile>(e)) { m->flowGoalCell = -1; m->flowArrived = -1; }   // leaves its flow crowd
        if (auto* c = w.tryGet<Combat>(e)) { cancelWeaponWindups(sim, e, *c); c->target = kNullEntity; }
        if (auto* u = w.tryGet<Unit>(e)) u->flags &= kKeepFlags(~kUnitHold);
    }
    ord->queue.push_back(o);
}

void GameCore::applyCommand(Simulation& sim, const Command& cmd) {
    if (cmd.type == kSetSeatController) {
        if (cmd.player || cmd.param < 1 || cmd.param > 255 || cmd.args.size() != 2 ||
            cmd.args[0] < 0 || cmd.args[0] > int64_t(SeatController::Computer)) return;
        if (auto* seat = sim.player(uint8_t(cmd.param))) {
            const auto previous = seat->controller;
            seat->controller = SeatController(cmd.args[0]);
            if (!cmd.args[1] && previous == SeatController::Human && seat->controller != previous)
                sim.emit({kEvPlayerLeft, seat->slot, {}, {}, cmd.args[0]});
        }
        return;
    }
    if (cmd.type == kCmdChat) {
        if (!cmd.player || !sim.player(cmd.player)) return;
        std::string text = chatText(cmd);
        if (!text.empty()) {
            SimEvent event{kEvChat, cmd.player};
            auto message = std::make_shared<MatchMessage>();
            message->text = std::move(text);
            event.message = std::move(message);
            sim.emit(event);
        }
        return;
    }
    if (systems_ && (!grid_ || systems_->ownsCommand(cmd))) { systems_->applyCommand(sim, cmd); return; }
    runMatchCommand(sim, cmd);
}

// ================================================================= lane battler helpers

std::vector<Amount> GameCore::autoBuildCost(Simulation& sim, uint8_t player, uint16_t type) const {
    std::vector<Amount> cost = rules_->autoBuildCost.empty() ? rules_->types[type].cost : rules_->autoBuildCost;
    int built = player < game::sideCount<game::SideAutoBuilt>(sim.world()) ? game::sideOf<game::SideAutoBuilt>(sim.world(), player).count : 0;
    for (auto& c : cost) c.value = c.value + c.value * rules_->autoBuildGrowth * built;
    return cost;
}

bool GameCore::findAutoSpot(Simulation& sim, uint8_t player, uint16_t type, Vec3& out) {
    World& w = sim.world();
    // anchor: the player's key structure, else its first structure (lowest entity index)
    Entity anchor;
    bool anchorKey = false;
    w.each<Unit, Owner>([&](Entity e, Unit& u, Owner& o) {
        if (o.player != player || !rules_->types[u.type].structure) return;
        bool k = rules_->types[u.type].key;
        if (!anchor.valid() || (k && !anchorKey) || (k == anchorKey && e.index < anchor.index)) { anchor = e; anchorKey = k; }
    });
    if (!anchor.valid()) return false;
    Vec3 c = w.get<Transform>(anchor).pos;
    const UnitType& t = rules_->types[type];
    // prefer the side of the base facing away from the nearest enemy key/structure (keep the lane clear)
    Vec3 enemy = c;
    Real best = Real::fromInt(1 << 20);
    w.each<Unit, Owner, Transform>([&](Entity, Unit& u, Owner& o, Transform& tr) {
        if (!hostile(sim, player, o.player) || o.player == kHostileNeutral || !rules_->types[u.type].structure) return;
        Real d = dist2D(tr.pos, c);
        if (d < best) { best = d; enemy = tr.pos; }
    });
    Vec2 away = state(sim).grid.surf ? (bodyOf(sim, enemy) == bodyOf(sim, c) ? state(sim).grid.surf->toPlane(c, c - enemy).xz() : Vec2{}) : (c - enemy).xz();
    Real al = away.length();
    if (al > Real{}) away = away / al;
    const int R = std::max(6, rules_->buildRadius > 0 ? rules_->buildRadius : 12);
    Real bestScore = Real::fromInt(1 << 20);
    bool found = false;
    int cx, cy; state(sim).grid.cellXY(c, cx, cy);
    const Surface* S = state(sim).grid.surf.get();
    const int c0 = state(sim).grid.cellOf(c);
    for (int dy = -R; dy <= R; ++dy)
        for (int dx = -R; dx <= R; ++dx) {
            Vec3 p;
            if (S) {
                const int n = S->offset(c0, dx, dy);
                if (n < 0) continue;
                p = snapToFootprint(t, S->cellCenter(n), S);
            } else p = snapToFootprint(t, {Real::fromInt(cx + dx) + kHalf, Real{}, Real::fromInt(cy + dy) + kHalf});
            int x0, y0;
            footprintAt(t, p, x0, y0, S);
            if (x0 < 0 && S) continue;
            // keep a one-cell gap around structures so units can walk between them
            if (!state(sim).grid.areaBuildable(x0 - 1, y0 - 1, t.footprintW + 2, t.footprintH + 2) && t.placeOn == kNoType) continue;
            if (!canPlace(sim, player, type, p)) continue;
            Vec2 d = S ? S->toPlane(c, p - c).xz() : (p - c).xz();
            Real score = d.length() - d.dot(away) / 2;     // close to the core, behind it
            if (rules_->fidelity) { Real fs = spotScoreFidelity(sim, player, type, x0, y0, d, away); if (fs >= Real::fromInt(1 << 19)) continue; score += fs; }
            if (score < bestScore) { bestScore = score; out = p; found = true; }
        }
    return found;
}

uint32_t GameCore::ticksUntilWave(Simulation& sim) const {
    auto* gs = sim.world().resource<GameState>();
    if (rules_->waveClock <= Real{}) return 0;
    return gs->nextWaveTick > sim.tick() ? gs->nextWaveTick - sim.tick() : 0;
}

// ================================================================= hashing / result

bool GameCore::castPlayerAbilityFree(Simulation& sim, uint8_t player, int index, Vec3 point, Entity target) { return callMatch(sim, MatchCall::CastPlayerAbilityFree, MatchArgs().add(int64_t(player)).add(int64_t(index)).add(point).add(target)) != 0; }

int GameCore::result(Simulation& sim) {
    if (!grid_) return systems_->result(sim);
    if (auto* o = sim.world().resource<MatchOutcome>(); o && o->result) return o->result;   // frozen (freezeOutcome)
    return currentResult(sim);
}

int GameCore::currentResult(Simulation& sim) {
    const int grid = liveResult(sim);
    return grid || !systems_ ? grid : systems_->result(sim);
}

const MatchOutcome* GameCore::outcome(Simulation& sim) const {
    auto* o = sim.world().resource<MatchOutcome>();
    return o && o->result ? o : nullptr;
}

std::vector<uint8_t> GameCore::outcomeBlob(Simulation& sim) const {
    const MatchOutcome* o = outcome(sim);
    return o ? o->blob : std::vector<uint8_t>{};
}

void GameCore::freezeOutcome(Simulation& sim) {
    auto* o = sim.world().resource<MatchOutcome>();
    if (!o || o->result) return;
    const int r = currentResult(sim);
    if (!r) return;
    // Count surviving entities once, including noncontiguous and repeated player slots.
    struct Counts { uint32_t units, structures; };
    Counts counts[256]{};
    sim.world().each<Unit, Owner>([&](Entity, Unit& u, Owner& ow) {
        if (u.hp <= Real{}) return;
        auto& c = counts[ow.player];
        ++(rules_->types[u.type].structure ? c.structures : c.units);
    });
    const auto& gs = state(sim);
    const auto& players = sim.players();
    std::vector<OutcomeRow> rows;
    rows.reserve(players.size());
    for (const auto& p : players) {
        const auto& c = counts[p.slot];
        rows.push_back({p.slot, p.team, p.alive, c.units, c.structures,
                        p.team < gs.score.size() ? q16(gs.score[p.team]) : 0});
    }
    const auto tick = sim.tick();
    o->blob.resize(8 + 15 * rows.size());
    if (!nemi_game_fdg_outcome_write(r, tick, {rows.data(), int64_t(rows.size())},
                                     {o->blob.data(), int64_t(o->blob.size())}))
        throw std::logic_error("failed to encode match outcome");
    o->result = r;
    o->tick = tick;
}

int GameCore::liveResult(Simulation& sim) {
    auto* gs = sim.world().resource<GameState>();
    if (gs && gs->winnerTeam < 0 && raidActive(sim.world())) return 0;   // extraction raids end the match themselves
    if (gs && gs->winnerTeam >= 0) return gs->winnerTeam == 0 ? -1 : gs->winnerTeam;
    if (gs && gs->victory.mode == VictoryMode::Survive) return 0; // decided by sysVictory
    int team = 0;
    for (auto& p : sim.players()) {
        if (!p.alive) continue;
        if (gs && std::find(gs->wavePlayers.begin(), gs->wavePlayers.end(), p.slot) != gs->wavePlayers.end()) continue;
        if (team == 0) team = p.team;
        else if (team != p.team) return 0;
    }
    return team == 0 ? -1 : team;
}

void GameCore::hashState(Simulation& sim, Hasher& h) {
    hashArchivedState(sim, h, UINT32_MAX);
}

void GameCore::hashArchivedState(Simulation& sim, Hasher& h, uint32_t layout) {
    if (systems_) {
        h.section("game.hostSystems");
        systems_->hashState(sim, h);
        if (!grid_) return;
    }
    World& w = sim.world();
    GameState& gs = state(sim);
    h.section("game.players");
    for (auto& p : sideEconomies(sim.world())) {
        for (auto& s : p.stock) h.fx(s);
        h.fx(p.supplyUsed); h.fx(p.supplyCap);
        for (auto r : p.researched) h.u32(r);
    }
    h.section("game.regions");
    for (Entity e : gs.regions) {
        const auto* region = w.tryGetConst<MapRegion>(e);
        if (!region) throw std::logic_error("missing map region entity");
        const auto& r = *region;
        h.u32(r.owner);  // pre-E5 archived checksums include only the owner, in map order
        if (layout & kHashRegionsAndZones) {
            h.u32(e.index); h.u32(e.gen); h.u32(r.slot); h.str(r.name); h.v3(r.center);
            h.u32(uint32_t(r.adjacent.size()));
            for (uint16_t n : r.adjacent) h.u32(n);
        }
    }
    if (layout & kHashRegionsAndZones) {
        if (const auto* zones = w.resourceConst<MapZoneIndex>()) {
            h.section("game.zones");
            h.u32(uint32_t(zones->bySlot.size()));
            for (Entity e : zones->bySlot) {
                const auto* zone = w.tryGetConst<MapZone>(e);
                if (!zone) throw std::logic_error("missing map zone entity");
                const auto& b = zone->bounds;
                h.u64(e.packed()); h.u32(zone->slot); h.str(zone->name);
                h.fx(b.x); h.fx(b.z); h.fx(b.w); h.fx(b.h);
            }
        }
    }
    if ((layout & kHashWaves) && !gs.waves.empty()) {
        h.section("game.waves");
        h.u32(uint32_t(gs.waves.size()));
        for (size_t i = 0; i < gs.waves.size(); ++i) {
            const auto& wave = mapWave(w, gs, i);
            h.u64(gs.waves[i].packed());
            h.u32(wave.player); h.u32(wave.tick); h.u32(wave.every);
            h.i32(wave.repeats); h.i32(wave.done); h.fx(wave.spread); h.fx(wave.growth);
            h.v3(wave.at);
            h.u32(uint32_t(wave.spawn.size()));
            for (const auto& [type, count] : wave.spawn) { h.u32(type); h.i32(count); }
            h.u32(uint32_t(wave.route.size()));
            for (const auto& point : wave.route) h.v3(point);
        }
    }
    h.section("game.scores");
    for (auto t : gs.tickets) h.fx(t);
    for (auto t : gs.score) h.fx(t);
    h.section("game.variables");
    for (auto& [k, v] : triggerState(std::as_const(w)).vars) { h.str(k); h.fx(v); }
    if (rules_->fog.memory) {   // fog memory (FogMemory.cpp); absent from the hash of matches without it
        h.section("game.fogMemory");
        for (size_t p = 0; p < sideCount<SideFogMemory>(w); ++p) {
            const auto& mem = sideOf<SideFogMemory>(w, p).records;
            h.u32(uint32_t(mem.size()));
            for (auto& r : mem) { h.u32(r.entity.index); h.u32(r.entity.gen); h.u32(r.tick); h.u32(uint32_t(r.cell)); }
        }
    }
    h.section("game.dungeon");
    if (rules_->dungeon) hashDungeon(sim, h);
    h.section("game.routes");
    hashRoutes(sim, h);   // authored routes / row groups / screen (only on maps / rules that use them)
    h.section("game.settlers");
    if (rules_->settlers) hashSettlers(sim, h);
    h.section("game.effects");
    if (rules_->advancedEffects) hashEffects(sim, h);
    h.section("game.originals");
    if (rules_->originals) hashOriginals(sim, h);
    h.section("game.fidelity");
    if (rules_->fidelity) hashFidelity(sim, h);
    h.section("game.modes");
    if (modes_->any) hashModes(sim, h);   // match modes only (Modes.cpp)
    h.section("game.lanes");
    if (rules_->lanes.enabled) {
        const LaneNetwork& lanes = laneNetwork(std::as_const(w));
        h.u32(lanes.laneSignature); h.u32(uint32_t(lanes.lanes.size()));
        for (auto& l : lanes.lanes) { h.u32(uint32_t(l.points.size())); if (!l.points.empty()) h.v3(l.points[l.points.size() / 2]); }
        w.each<LaneWalker>([&](Entity e, LaneWalker& lw) { h.u64(e.packed()); h.i32(lw.lane); h.u32(lw.pos); h.u32(lw.reverse); });
        for (auto rr : lanes.laneRoundRobin) h.u32(rr);
    }
    h.section("game.triggers");
    hashTriggerEnabled(h, triggerState(std::as_const(w)));
    h.u32(gs.nextWaveTick);
    h.section("game.paths");
    if (rules_->movement.asyncPaths) {   // async unit paths only: every other game keeps its exact checksums
        h.u32(gs.pathSeq);
        w.each<Mobile>([&](Entity e, Mobile& m) { if (m.pathWait) { h.u64(e.packed()); h.u32(m.pathWait); h.u32(m.pathWaitTick); } });
    }
    h.section("game.native");
    if (script_) script_->flush(sim);                         // include any writes made after scripts.flush
    native_.hash(sim, h);
    if (usesGameplayData(w)) {   // gameplay data written by game code (ECS-only E4.2): absent from other games' hash
        h.section("game.gameplayData");
        w.each<SpeedModifier>([&](Entity e, SpeedModifier& m) { h.u64(e.packed()); h.fx(m.add); h.fx(m.mul); });
        w.each<SendGate>([&](Entity e, SendGate& g) { h.u64(e.packed()); h.u32(g.refuseIncoming); h.u32(g.refuseOutgoing); });
        w.each<DamageTaken>([&](Entity e, DamageTaken& d) { h.u64(e.packed()); h.fx(d.mul); });
        w.each<DefeatGuard>([&](Entity e, DefeatGuard& d) { h.u64(e.packed()); h.u32(d.on); });
        w.each<GarrisonGrowthMod>([&](Entity e, GarrisonGrowthMod& g) { h.u64(e.packed()); h.fx(g.rate); h.i32(g.cap); });
        w.each<UpgradeModifier>([&](Entity e, UpgradeModifier& u) {
            h.u64(e.packed()); h.fx(u.cost); h.fx(u.time); h.i32(u.replaceType); h.u32(u.refuse);
        });
    }
    h.section("game.scripts");
    if (const auto* ss = w.resourceConst<ScriptStore>()) ss->hash(w, h);   // includes native command cooldowns
    if (w.count<ScriptData>()) w.each<ScriptData>([&](Entity e, ScriptData& d) { h.u64(e.packed()); h.u64(d.hash); });
    if (w.count<ScriptStats>()) w.each<ScriptStats>([&](Entity e, ScriptStats& d) { h.u64(e.packed()); for (auto& x : d.list) { h.u32(x.stat); h.fx(x.base); } });   // game.data
    h.section("game.terrain");
    if (gs.grid.hf) { // only heightfield games: every other game keeps its exact checksums
        h.u32(uint32_t(rules_->terrain.model)); h.u32(uint32_t(gs.grid.corner.size()));
        for (size_t i = 0; i < gs.grid.corner.size(); i += 13) h.i32(gs.grid.corner[i]);
    }
    h.section("game.surface");
    if (gs.grid.surf) hashWorld(sim, h);   // planet maps only: flat games keep their checksums
    h.section("game.fieldAmounts");
    for (size_t i = 0; i < gs.grid.fieldAmt.size(); i += 7) h.fx(gs.grid.fieldAmt[i]);
    h.section("game.units");
    h.u32(uint32_t(w.count<Unit>()));
    w.each<Unit, Owner, Transform>([&](Entity e, Unit& u, Owner& o, Transform& t) {
        h.section("game.unit", e.packed(), 2);
        h.label("Unit");   // component labels name the diverged component in the time-travel debugger (no hash change)
        h.u64(e.packed()); h.u32(u.type); h.fx(u.hp); h.u32(u.flags); h.label("Owner"); h.u32(o.player); h.label("Transform"); h.v3(t.pos); h.label("Unit"); h.fx(u.energy);
        if (auto* ord = w.tryGet<Orders>(e)) { h.label("Orders"); h.u32(uint32_t(ord->queue.size())); if (!ord->queue.empty()) { h.u32(uint32_t(ord->queue.front().type)); h.u32(ord->queue.front().state); } }
        if (auto* c = w.tryGet<Combat>(e)) {
            h.label("Combat");
            h.u64(c->target.packed()); h.i32(c->slot); h.u64(c->slotTarget.packed());
            const auto& weapons = rules_->types[u.type].weapons;
            for (size_t i = 0; i < weapons.size() && i < 4; ++i)
                if ((layout & kHashCadence) != 0 && (weapons[i].preciseCooldown || weapons[i].hasAttackTiming())) {
                    h.u32(uint32_t(i)); h.fx(c->cooldown[i]);
                    if (weapons[i].hasAttackTiming()) {
                        const auto& phase = c->attackTiming[i];
                        h.u32(uint32_t(phase.phase)); h.u64(phase.target.packed()); h.fx(phase.remaining);
                    }
                }
        }
        if (auto* mb = w.tryGet<Mobile>(e)) { h.label("Mobile"); h.v3(mb->vel); h.u32(mb->yielded); h.u32(mb->yieldUntil); h.u32(mb->pathPos); h.u32(mb->moving); }
        if (auto* g = w.tryGet<Garrison>(e)) { h.label("Garrison"); h.i32(g->count); h.fx(g->growth); h.i32(g->pendingOut); }
        if (auto* p = w.tryGet<Production>(e)) { h.label("Production"); h.u32(uint32_t(p->queue.size())); if (!p->queue.empty()) h.fx(p->queue[0].progress); h.u32(p->ready); h.i32(p->charges); }
        if (auto* r = w.tryGet<ResourceStock>(e)) { h.label("ResourceStock"); h.fx(r->amount); }
        if (auto* c = w.tryGet<Cargo>(e)) { h.label("Cargo"); h.i32(c->res); h.fx(c->amount); }
        if (auto* hr = w.tryGet<Hero>(e)) { h.label("Hero"); h.i32(hr->level); h.fx(hr->xp); }
        if (auto* cp = w.tryGet<Capture>(e)) { h.label("Capture"); h.fx(cp->progress); h.u32(cp->team); }
        if (mechOn(sim)) { h.label("Mechanics"); hashMech(sim, h, e); }
    });
    h.section("game.modifiers");
    if (!rules_->modifierGroups.empty()) {
        h.u32(0x47525031u);
        w.each<Buffs>([&](Entity e, Buffs& buffs) {
            h.u64(e.packed()); h.u32(uint32_t(buffs.list.size())); h.u32(buffs.stunUntil);
            for (const auto& bf : buffs.list) {
                h.u32(uint32_t(bf.stat)); h.fx(bf.add); h.fx(bf.mul);
                h.u32(bf.until); h.u32(bf.sourceType); h.u32(bf.stackingGroup);
            }
        });
    }
    h.section("game.mechanics");
    if (mechOn(sim)) hashMechGlobal(sim, h);
    h.section("game.projectiles");
    h.u32(uint32_t(w.count<Projectile>()));
    w.each<Projectile, Transform>([&](Entity e, Projectile&, Transform& t) { h.u64(e.packed()); h.v3(t.pos); });
    w.each<Projectile>([&](Entity e, Projectile& p) {
        if (!p.program.enabled) return; // Legacy games retain their checksum stream.
        const auto& s = p.program;
        if (const auto* f = projectileFlight(p)) {
            h.u32(f->enabled); h.u32(f->homing); h.u32(f->blockTerrain); h.fx(f->radius);
            h.fx(f->maxDistance); h.fx(f->lifetime); h.u32(f->splitBudget); h.u32(uint32_t(f->modifiers.size()));
            if(q16(f->gravity)||q16(f->verticalSpeed)){h.fx(f->gravity);h.fx(f->verticalSpeed);}
            if(f->arc){h.u32(1);h.fx(f->arcHeight);h.fx(f->arcHeightPerDistance);}
            for (const auto& m : f->modifiers) {
                h.u32(uint32_t(m.kind)); h.fx(m.factor); h.fx(m.radius); h.fx(m.angle); h.fx(m.after); h.u32(m.count); h.u32(m.timed);
            }
        }
        if(p.effList>=0) {
            const auto& d=rules_->payloads[size_t(p.effList)][size_t(p.effIndex)].delivery;
            if(d.arc){h.u32(d.arc);h.fx(d.arcHeight);}
        }
        h.u64(e.packed()); h.u64(p.source.packed()); h.u64(p.target.packed()); h.v3(p.aim);
        h.fx(p.speed); h.fx(p.damage); h.fx(p.splash); h.u32(p.damageType); h.u32(p.owner); h.u32(p.layers);
        h.i32(p.effList); h.i32(p.effIndex); h.i32(p.onHit); h.fx(p.onHitChance); h.u32(p.sourceType);
        h.v3(p.start); h.fx(p.travel); h.fx(p.total); h.fx(p.scale); h.i32(p.weapon);
        if(s.ballistic||q16(s.gravity)||q16(s.verticalSpeed)){h.fx(s.gravity);h.fx(s.verticalSpeed);h.u32(s.ballistic);}
        if(s.origin!=projectile::FlightOrigin::Unknown)h.u32(uint32_t(s.origin));
        h.u32(s.enabled); h.v3(s.direction); h.fx(s.distanceLeft); h.fx(s.lifetimeLeft); h.fx(s.age);
        h.fx(s.radius); h.fx(s.damageScale); h.u32(s.cursor); h.u32(s.consumed); h.u32(s.splitBudget);
        h.u32(uint32_t(s.remaining.size())); for (auto n : s.remaining) h.u32(n);
        h.u32(uint32_t(s.hit.size())); for (auto hit : s.hit) h.u64(hit.packed());
    });
    h.section("game.raid");
    if (raidActive(sim.world())) hashRaid(sim, h);   // extraction raids only
    h.section("game.fields");
    if (gridFieldsData(sim.world())) hashGridFields(sim, h);   // games with grid fields only (per-chunk cached hashes)
    h.section("game.directControl");
    if (directControlRules(sim.world())) hashDirectControl(sim, h);   // games with rules "topDown" only
    h.section("game.progression");
    hashProgression(sim, h);   // games with rules "progression" only
    h.section("game.encounters");
    if (encounterConfig(sim.world())) hashEncounters(sim, h);   // games with rules "encounters" only
    h.section("game.env");
    if (environmentDef(sim.world())) hashEnvironment(sim, h);           // games with an environment only
    h.section("game.driving");
    if (drivingData(sim.world())) hashDriving(sim, h);   // games with rules "driving" only
    h.section("game.commerce");
    hashCommerce(sim, h);   // games with rules "commerce" only
    h.section("game.career");
    hashCareers(sim, h);         // games with rules "careers" only
    h.section("game.prompts");
    hashPrompts(sim, h);      // games with rules "prompts" only
    h.section("game.fieldOps");
    hashFieldOps(sim, h);   // games with field operations only
    h.section("game.arsenal");
    hashArsenal(sim, h, (layout & kHashCadence) != 0);   // games with rules "arsenal" only
    h.section("game.traffic");
    if (trafficData(sim.world())) hashTraffic(sim, h);   // games with rules "traffic" only
}

} // namespace nemi::game

namespace nemi::game {
// "gameplay_scale" in [0, 1): an accumulator (variable "gameplay_scale_acc") lets that share of ticks through, so
// 0 freezes the battle and 0.5 runs it at half speed (a tween 1 -> 0 slows it down on the way).
void GameCore::gameplayClock(Simulation& sim) {
    // rules progression.pauseOnOffer: an open level-up offer holds the battle (commands still reach the offer)
    if (progressionConfig(sim.world()) && progressionPausesGameplay(sim)) { gameplayRun_ = false; return; }
    auto& vars = triggerState(sim.world()).vars;
    auto it = vars.find("gameplay_scale");
    if (it == vars.end() || it->second >= Real::fromInt(1)) { gameplayRun_ = true; return; }
    const Real scale = std::max(Real{}, it->second);
    Real& acc = vars["gameplay_scale_acc"];
    acc += scale;
    gameplayRun_ = acc >= Real::fromInt(1);
    if (gameplayRun_) acc -= Real::fromInt(1);
}
} // namespace nemi::game
