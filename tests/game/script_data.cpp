#include "engine/game/GameCore.h"
#include "engine/game/GridFields.h"
#include "engine/core/ApiVersion.h"
#include "engine/game/Script.h"
#include "engine/game/ScriptInternal.h"
#include "tests/AlwaysCheck.h"
#include <cstdio>
#include <type_traits>

using namespace nemi;

namespace {
static_assert(!std::is_polymorphic_v<game::ScriptEngine>);
static_assert(std::is_same_v<decltype(game::hostOf(std::declval<Simulation&>())), game::GameCore&>);
std::unique_ptr<Simulation> match(bool cow) {
    const std::string project = std::string(NEMI_TEMPLATES_DIR) + "/skirmish";
    Json rules = Json::parseFile(project + "/rules.json");
    rules.set("scripts", Json::parse(R"(["scripts/test.lua"])"));
    Json sources = Json::object();
    sources.set("scripts/test.lua", Json::string(R"(
        function direct_veto(player, arg)
            return player ~= 1 or arg ~= "blocked"
        end
        function pending()
            state.changes = (state.changes or 0) + 1
            game.data(game.units{owner = 1}[1]).stale = state.changes
        end
        function later(h)
            game.data(h).timer = true
        end
        function on_tick(t)
            local slots = game.players()
            assert(slots[1] == 1 and slots[2] == 2)
            for _, p in ipairs(slots) do
                local info = game.player(p)
                assert(info.slot == p and info.alive == game.player_alive(p) and info.team == game.team(p))
            end
            assert(game.player(257) == nil and not game.player_alive(257))
            assert(game.player(-255) == nil and not game.player_alive(0))
            assert(game.player(255) == nil and game.player(4294967297) == nil)
            local h = game.units{owner = 1}[1]
            assert(game.has_data(h, "count") == (t > 0))
            if t == 0 then game.after(0, "later", h) end
            if t == 3 then
                game.clear_data(h)
                assert(not game.has_data(h, "count"))
            end
            local d = game.data(h)
            d.count = (d.count or 0) + 1
            d.flag = false
            assert(game.has_data(h, "flag") and game.count{has = "flag"} == 1)
            state.steps = (state.steps or 0) + 1
        end
    )"));
    rules.set("$scriptSources", sources);
    auto s = std::make_unique<Simulation>(SimConfig{}, std::make_unique<game::GameCore>());
    s->setup(rules, Json::parseFile(project + "/maps/valley.json"));
    auto& core = game::hostOf(*s);
    NEMI_TEST_CHECK(&core.state(*s) == s->world().resource<game::GameState>());
    auto* vm = core.scripts();
    NEMI_TEST_CHECK(vm && vm->hasSimulationVm() && vm->hasFunction("direct_veto"));
    NEMI_TEST_CHECK(!vm->allowNamed(*s, "direct_veto", 1, "blocked"));
    NEMI_TEST_CHECK(vm->allowNamed(*s, "direct_veto", 2, "blocked"));
    NEMI_TEST_CHECK(vm->allowNamed(*s, "absent_veto", 1, "blocked"));
    s->world().enableCowSnapshots(cow);
    unsigned publications = 0;
    for (size_t i = 0; i < s->systemCount(); ++i) {
        if (s->systemName(i) != "scripts.flush") continue;
        ++publications;
        NEMI_TEST_CHECK(i > 0 && s->systemName(i - 1) == "scripts");
    }
    NEMI_TEST_CHECK(publications == 1);
    s->addSystem(SystemAccess::named("test.scriptReader").read<game::ScriptData, PlayerInfo>()
                 .readResource<PlayerRoster, game::ScriptStore>(), [](Simulation& sim) {
        const World& world = sim.world();
        NEMI_TEST_CHECK(game::script::blobHasKey(world.resourceConst<game::ScriptStore>()->state, "steps"));
        const PlayerInfo* first = game::playerInfoAt(world, 1);
        NEMI_TEST_CHECK(first && first->slot == 1 && first == world.tryGetConst<PlayerInfo>(sim.playerEntity(1)));
        NEMI_TEST_CHECK(!game::playerInfoAt(world, 257) && !game::playerInfoAt(world, -255));
        NEMI_TEST_CHECK(world.countExisting<game::ScriptData>() == 1);
        world.eachExistingConst<game::ScriptData>([&](Entity e, const game::ScriptData&) {
            NEMI_TEST_CHECK(game::hasScriptDataKey(world, e, "count"));
            NEMI_TEST_CHECK(game::hasScriptDataKey(world, e, "flag"));
            NEMI_TEST_CHECK(!game::hasScriptDataKey(world, e, "missing"));
            NEMI_TEST_CHECK(game::hasScriptDataKey(world, e, "timer") == (sim.tick() == 1 || sim.tick() == 2));
        });
    });
    s->setAccessAudit(true);
    return s;
}

uint64_t published(Simulation& s) {
    NEMI_TEST_CHECK(s.world().count<game::ScriptData>() == 1);
    const auto& d = s.world().pool<game::ScriptData>().dataAt(0);
    NEMI_TEST_CHECK(!d.blob.empty());
    Hasher h;
    h.bytes(d.blob.data(), d.blob.size());
    NEMI_TEST_CHECK(d.hash == h.value());
    return d.hash;
}

void playerReads() {
    World world;
    NEMI_TEST_CHECK(!game::playerInfoAt(world, 1) && world.poolCount() == 0);
    const Entity seat = world.create();
    world.setResource<PlayerRoster>().bySlot.push_back(seat);
    NEMI_TEST_CHECK(!game::playerInfoAt(world, 1) && world.poolCount() == 0);
    auto& p = world.add<PlayerInfo>(seat);
    p.slot = 1;
    p.team = 7;
    p.alive = false;
    const auto* found = game::playerInfoAt(world, 1);
    NEMI_TEST_CHECK(found && found->team == 7 && !found->alive);
    NEMI_TEST_CHECK(!game::playerInfoAt(world, 0) && !game::playerInfoAt(world, 2));
    NEMI_TEST_CHECK(!game::playerInfoAt(world, 255) && !game::playerInfoAt(world, INT64_MAX));
    world.destroyLater(seat);
    world.flush();
    const Entity replacement = world.create();
    NEMI_TEST_CHECK(replacement.index == seat.index);
    world.add<PlayerInfo>(replacement).slot = 1;
    NEMI_TEST_CHECK(!game::playerInfoAt(world, 1));
}

void sameTick(bool cow) {
    auto s = match(cow);
    s->step();
    auto* scripts = s->module().as<game::GameCore>().scripts();
    auto invoke = [&] { scripts->callAction(*s, "pending", Json::object(), 1, kNullEntity, {}, ""); };
    invoke();
    SimSnapshot snap;
    s->saveState(snap);
    const auto once = s->serialize();
    invoke();
    const auto twice = s->serialize();
    NEMI_TEST_CHECK(!once.empty() && !twice.empty() && once != twice);
    s->loadState(snap);
    invoke();
    NEMI_TEST_CHECK(s->serialize() == twice);
    s->loadState(snap);
    invoke();
    auto bad = once;
    bad.back() ^= 1;
    NEMI_TEST_CHECK(!s->deserialize(bad) && s->serialize() == twice);
    s->loadState(snap);
    invoke();
    s->loadState(snap);  // discard a dirty table before any observation
    NEMI_TEST_CHECK(s->serialize() == once && scripts->errorCount() == 0);
}

void replay(bool cow) {
    auto a = match(cow);
    a->step();
    World scratch;
    const auto old = scratch.create();
    NEMI_TEST_CHECK(!game::hasScriptDataKey(scratch, old, "count") && scratch.poolCount() == 0);
    scratch.destroyLater(old);
    scratch.flush();
    const auto next = scratch.create();
    NEMI_TEST_CHECK(old.index == next.index);
    scratch.add<game::ScriptData>(next, a->world().pool<game::ScriptData>().dataAt(0));
    NEMI_TEST_CHECK(!game::hasScriptDataKey(scratch, old, "count"));
    NEMI_TEST_CHECK(game::hasScriptDataKey(scratch, next, "count"));
    NEMI_TEST_CHECK(!game::hasScriptDataKey(scratch, next, nullptr));
    const auto first = published(*a); // No checksum, snapshot, save or view read yet.
    SimSnapshot snap;
    a->saveState(snap);
    const auto bytes = a->serialize();
    NEMI_TEST_CHECK(!bytes.empty());
    std::vector<uint64_t> checks;
    for (int i = 1; i <= 8; ++i) {
        a->step();
        const auto value = published(*a);
        if (i == 1) NEMI_TEST_CHECK(value != first);
        if (i == 3) NEMI_TEST_CHECK(value == first); // cleared and re-created
        checks.push_back(a->checksum());
    }
    const auto finalBytes = a->serialize();
    a->loadState(snap);
    NEMI_TEST_CHECK(published(*a) == first);
    auto b = match(cow);
    b->step();
    b->step();
    // Force real, unobserved VM changes outside the tick, even with scripts.flush enabled.
    auto* scripts = b->module().as<game::GameCore>().scripts();
    scripts->callAction(*b, "pending", Json::object(), 1, kNullEntity, {}, "");
    NEMI_TEST_CHECK(scripts->errorCount() == 0);
    std::string error;
    NEMI_TEST_CHECK(b->deserialize(bytes, &error));
    NEMI_TEST_CHECK(published(*b) == first);
    auto rejected = match(cow);
    rejected->step();
    std::string corrupt = bytes;
    corrupt.back() ^= 1;
    NEMI_TEST_CHECK(!rejected->deserialize(corrupt, &error));
    for (auto expected : checks) {
        rejected->step();
        NEMI_TEST_CHECK(rejected->checksum() == expected);
        a->step();
        b->step();
        NEMI_TEST_CHECK(published(*a) == published(*b));
        NEMI_TEST_CHECK(a->checksum() == expected && b->checksum() == expected);
    }
    for (auto* s : {a.get(), b.get(), rejected.get()}) {
        NEMI_TEST_CHECK(s->serialize() == finalBytes);
        NEMI_TEST_CHECK(s->module().as<game::GameCore>().scripts()->errorCount() == 0);
        NEMI_TEST_CHECK(s->accessViolations().empty());
    }
}
std::unique_ptr<Simulation> scheduledMatch(bool cow) {
    auto rules = Json::parse(R"({"victory":{"mode":"survive","seconds":600},"movement":{"avoidance":"none"},
        "types":{"pawn":{"move":{"speed":1,"radius":1}}},"scripts":["scripts/schedule.lua"]})");
    Json sources = Json::object();
    sources.set("scripts/schedule.lua", Json::string(R"(
        function fire(n)
            state.order = state.order * 10 + n
            if n == 1 then game.after(0, "fire", 3) end
        end
        function on_start()
            state.order = 0
            state.entries = 0
            state.exits = 0
            state.h = game.units{owner = 1}[1]
            game.after(0, "fire", 1)
            game.after(0, "fire", 2)
        end
        on_area("square", "enter", function(e)
            assert(e.unit == state.h)
            state.entries = state.entries + 1
        end)
        on_area("square", "leave", function(e)
            assert(e.unit == state.h)
            state.exits = state.exits + 1
        end)
        function on_tick(t)
            if t == 1 then assert(state.order == 12) end
            if t == 2 then assert(state.order == 123) end
            if t == 4 then assert(game.set_position(state.h, 4, 4)) end
            if t == 9 then assert(game.set_position(state.h, 1, 1)) end
            if t == 11 then assert(state.entries == 2 and state.exits == 1) end
        end
    )"));
    rules.set("$scriptSources", sources);
    auto map = Json::parse(R"({"size":[8,8],"players":[{},{}],"areas":{"square":[0,0,3,3]},
        "entities":[{"type":"pawn","owner":1,"pos":[1,1]},{"type":"pawn","owner":2,"pos":[6,6]}]})");
    auto s = std::make_unique<Simulation>(SimConfig{}, std::make_unique<game::GameCore>());
    s->setup(rules, map);
    s->world().enableCowSnapshots(cow);
    s->setAccessAudit(true);
    return s;
}

void scheduleReplay(bool cow) {
    auto live = scheduledMatch(cow);
    live->step();
    const auto seat = live->playerEntity(1);
    const World& world = live->world();
    NEMI_TEST_CHECK(world.countExisting<game::ScriptTimers>() == 1);
    NEMI_TEST_CHECK(world.countExisting<game::ScriptAreaMembership>() == 1);
    const auto* timers = world.tryGetConst<game::ScriptTimers>(seat);
    const auto* areas = world.tryGetConst<game::ScriptAreaMembership>(seat);
    NEMI_TEST_CHECK(timers && timers->nextSeq == 2 && timers->pending.size() == 2);
    NEMI_TEST_CHECK(areas && areas->inside.size() == 4 && areas->inside[0].size() == 1);
    NEMI_TEST_CHECK(areas->inside[0] == areas->inside[1]);
    SimSnapshot snap;
    live->saveState(snap);
    const auto bytes = live->serialize();
    NEMI_TEST_CHECK(!bytes.empty());

    std::vector<uint64_t> expected;
    for (int i = 1; i < 12; ++i) {
        live->step();
        expected.push_back(live->checksum());
    }
    const auto finalBytes = live->serialize();
    NEMI_TEST_CHECK(!finalBytes.empty());
    live->loadState(snap);
    auto disk = scheduledMatch(cow);
    std::string error;
    NEMI_TEST_CHECK(disk->deserialize(bytes, &error));
    for (auto hash : expected) {
        live->step();
        disk->step();
        NEMI_TEST_CHECK(live->checksum() == hash && disk->checksum() == hash);
    }
    for (auto* s : {live.get(), disk.get()}) {
        NEMI_TEST_CHECK(s->serialize() == finalBytes);
        NEMI_TEST_CHECK(s->module().as<game::GameCore>().scripts()->errorCount() == 0);
        NEMI_TEST_CHECK(s->accessViolations().empty());
    }

    // Valid checksum but impossible order or handler shape. Reject without changing the running match.
    live->loadState(snap);
    auto& queue = live->world().get<game::ScriptTimers>(seat).pending;
    std::swap(queue[0], queue[1]);
    const auto reversed = live->serialize();
    NEMI_TEST_CHECK(!reversed.empty() && !disk->deserialize(reversed, &error));
    NEMI_TEST_CHECK(disk->serialize() == finalBytes);
    live->loadState(snap);
    live->world().get<game::ScriptAreaMembership>(seat).inside.pop_back();
    const auto missing = live->serialize();
    NEMI_TEST_CHECK(!missing.empty() && !disk->deserialize(missing, &error));
    NEMI_TEST_CHECK(disk->serialize() == finalBytes);
}

void queryBindings() {
    const auto api = game::scriptApiReference();
    NEMI_TEST_CHECK(api.getStr("apiVersion") == kApiVersionString);
    unsigned found = 0;
    for (const auto& query : api["queries"].items())
        if (query.getStr("signature") == "game.api_version()") ++found;
    NEMI_TEST_CHECK(found == 1);
    // No GameCore pointer in either VM. Exercise the public query paths independently
    // of the engine-owned simulation VM and compare the serialized match afterwards.
    const auto rules = Json::parse(R"({"types":{"pawn":{"move":{"speed":1}}},
        "resources":{"gold":{"kind":"stock","start":17}},
        "statuses":{"slow":{"duration":1}},
        "commands":{"check":{"cooldown":2}},
        "playerAbilities":[{"id":"test","cooldown":3,"cost":{"gold":5}}]})");
    const auto map = Json::parse(R"({"size":[8,8],"players":[{"team":2},{"team":2},{"team":3}],
        "areas":{"square":[0,0,3,3]},
        "entities":[{"type":"pawn","owner":1,"pos":[1,1]},{"type":"pawn","owner":3,"pos":[6,6]}]})");
    Simulation sim(SimConfig{}, std::make_unique<game::GameCore>());
    sim.setup(rules, map);
    const World& world = sim.world();
    NEMI_TEST_CHECK(!game::hostileSides(world, 1, 2) && game::hostileSides(world, 1, 3));
    NEMI_TEST_CHECK(!game::hostileSides(world, 0, 255) && !game::hostileSides(world, 255, 255));
    NEMI_TEST_CHECK(game::hostileSides(world, 255, 1) && game::hostileSides(world, 1, 255));
    NEMI_TEST_CHECK(game::scriptCommandIndex(game::scriptCommands(world), "check") == 0);
    NEMI_TEST_CHECK(!game::abilityAvailable(world, 0, 0, 0) && !game::abilityAvailable(world, 0, 1, -1));
    NEMI_TEST_CHECK(game::abilityDefinition(world, 1, 0).id == "test");
    for (Entity seat : world.resourceConst<PlayerRoster>()->bySlot)
        sim.world().add<game::ScriptCooldowns>(seat).ready.resize(1);
    auto& ready = sim.world().get<game::ScriptCooldowns>(sim.playerEntity(1)).ready;
    ready[0] = sim.tickRate() * 2;
    NEMI_TEST_CHECK(game::scriptCommandCooldown(world, 0, sim.tickRate(), 1, 0) == Real::fromInt(2));
    NEMI_TEST_CHECK(game::scriptCommandCooldown(world, ready[0], sim.tickRate(), 1, 0) == Real{});
    const auto bytes = sim.serialize();
    NEMI_TEST_CHECK(!bytes.empty());
    for (auto mode : {game::script::Mode::View, game::script::Mode::Sim}) {
        game::script::Vm vm;
        vm.sim = &sim;
        NEMI_TEST_CHECK(vm.open(mode, 16u << 20));
        game::script::openGameApi(vm);
        const int base = lua_gettop(vm.L);
        NEMI_TEST_CHECK(luaL_dostring(vm.L, "return game.api_version()") == LUA_OK);
        NEMI_TEST_CHECK(lua_gettop(vm.L) == base + 1 && lua_type(vm.L, -1) == LUA_TSTRING);
        NEMI_TEST_CHECK(std::string(lua_tostring(vm.L, -1)) == kApiVersionString);
        lua_pop(vm.L, 1);
        NEMI_TEST_CHECK(luaL_dostring(vm.L, R"lua(
            assert(next == nil and nemi_sorted_pairs == nil and pairs == sorted_pairs)
            local t = {[true]=1,[false]=2,[-2]=3,[10]=4,[3]=5,x=6,a=7}
            local keys = {}
            for k,v in pairs(t) do
                assert(t[k] == v)
                keys[#keys+1] = tostring(k)
            end
            assert(table.count(t) == 7 and table.concat(keys,",") == "false,true,-2,3,10,a,x")
            assert(not pcall(pairs, {[{}]=1}))
            assert(tostring(fx(-1,2)) == "-0.5")
        )lua") == LUA_OK);
        if (mode == game::script::Mode::Sim) {
            NEMI_TEST_CHECK(luaL_dostring(vm.L, R"lua(
                assert(tonumber("ffffffffffffffff",16) == -1 and tonumber(" -zZ\t",36) == -1295)
                assert(tonumber("1\0",2) == nil and tonumber("+1",10) == nil)
                assert(tonumber("1",4294967298) == nil and tonumber("1",0) == nil)
            )lua") == LUA_OK);
        }
        const char* queries = R"(
            assert(game.tick() == 0 and game.tick_rate() > 0 and game.time() ~= nil and game.seed() ~= nil)
            assert(#game.players() == 3 and game.player(1).alive and game.player_alive(1))
            assert(game.team(1) == 2 and not game.hostile(1,2) and game.hostile(1,3))
            assert(game.hostile(255,1) and not game.hostile(0,255) and not game.hostile(255,255))
            assert(not pcall(game.hostile, 257, 3) and not pcall(game.team, 257))
            assert(game.resources(1).gold == game.resource(1, "gold"))
            local h = game.units{owner=1, type="pawn", area="square"}[1]
            assert(h and game.count{x=1,z=1,radius=2} == 1 and game.nearest(1,1) == h)
            assert(game.unit(h).owner == game.owner(h) and game.alive(h))
            assert(game.type_of(h) == "pawn" and game.type_info("pawn").id == game.types()[1])
            local hp, cap = game.hp(h)
            assert(hp == game.unit(h).hp and cap == game.stat(h, "maxHp"))
            assert(not game.has_status(h, "slow") and not game.has_data(h, "none"))
            assert(type(game.data(h)) == "table" and game.pos(h) ~= nil)
            assert(game.map_size() == 8 and game.passable(1,1) and not game.passable(-1,-1))
            assert(game.level(1,1) == 0 and game.height(1,1) ~= nil and game.area("square").x ~= nil)
            assert(game.var("missing") ~= nil and #game.orders(h) == 0 and game.idle(h))
            assert(game.current_order(h) == nil and game.target(h) == nil and game.order_target(h) == nil)
            game.facing(h) game.velocity(h) game.energy(h) game.path(h) game.log("queries")
            assert(game.commands()[1].id == "check" and game.command_cooldown(1,"check") == fx(2))
            assert(game.player_abilities(1)[1].id == "test")
            game.modes()
            assert(game.screen() == nil and game.on_screen(1,1))
            assert(not game.can_send(h,h) and game.route_length(h,h) == nil)
            game.territory_count(1) game.territory_at(1,1) game.frontier(1)
            assert(game.traffic_light(1,1) == nil and game.traffic_kind(h) == nil)
            assert(#game.traffic_incidents() == 0 and game.traffic_clock() == nil)
            assert(game.traffic_gang() == nil and game.traffic_citizen(h) == nil)
        )";
        const int result = luaL_dostring(vm.L, queries);
        if (result != LUA_OK) std::fprintf(stderr, "query error: %s\n", lua_tostring(vm.L, -1));
        NEMI_TEST_CHECK(result == LUA_OK && !vm.module);
        NEMI_TEST_CHECK(sim.serialize() == bytes);
    }
    std::puts("queries: shared public API version, simulation and view VM without a module pointer, equal archives passed");
}

void seatlessSchedule() {
    Json rules = Json::parse(R"({"types":{"pawn":{"move":{"speed":1}}},"scripts":["scripts/no_players.lua"]})");
    Json src = Json::object();
    src.set("scripts/no_players.lua", Json::string(R"(
        function done() state.fired = true end
        function on_start() game.after(0, "done") end
        function on_tick(t) if t == 1 then assert(state.fired) end end
    )"));
    rules.set("$scriptSources", src);
    Simulation s(SimConfig{}, std::make_unique<game::GameCore>());
    s.setup(rules, Json::parse(R"({"size":[8,8],"players":[]})"));
    s.setAccessAudit(true);
    s.step();
    NEMI_TEST_CHECK(!s.playerEntity(1).valid());
    const auto* timers = s.world().resourceConst<game::ScriptTimers>();
    NEMI_TEST_CHECK(timers && timers->pending.size() == 1);
    const auto bytes = s.serialize();
    s.step();
    const auto expected = s.checksum();
    NEMI_TEST_CHECK(!bytes.empty() && s.deserialize(bytes));
    s.step();
    NEMI_TEST_CHECK(s.checksum() == expected && s.accessViolations().empty());
    NEMI_TEST_CHECK(s.module().as<game::GameCore>().scripts()->errorCount() == 0);
}
struct ExportedHandler {
    static void setup(game::GameCore&, Simulation&, game::NativeState&, const Json&) {}
    static void openLua(lua_State* L) {
        lua_pushcfunction(L, [](lua_State* state) -> int { lua_pushboolean(state, 1); return 1; });
        lua_setglobal(L, "native_check");
    }
};

void simulationVmAdmission() {
    const auto base = Json::parse(R"({"types":{"pawn":{"health":{"max":40}}},
        "victory":{"mode":"survive","seconds":600},
        "triggers":[{"id":"grant","event":"start","actions":[{"type":"setVariable","name":"grant","value":7}]}]})");
    const auto level = Json::parse(R"({"size":[8,8],"players":[{"team":1},{"team":2}],
        "entities":[{"type":"pawn","owner":1,"pos":[1,1]},{"type":"pawn","owner":2,"pos":[6,6]}]})");
    const auto all = (1u << unsigned(game::StdFn::Count)) - 1;
    for (bool view : {false, true}) {
        Json rules = base, map = level;
        if (view) {
            map.set("viewScripts", Json::parse(R"(["scripts/view.lua"])"));
            std::string error;
            NEMI_TEST_CHECK(game::embedScripts(rules, map, [](const std::string& path, std::string& source) {
                source = "error('view must not run in simulation')";
                return path == "scripts/view.lua";
            }, &error));
            NEMI_TEST_CHECK(rules["$scriptSources"].has("scripts/view.lua"));
        }
        Simulation sim(SimConfig{}, std::make_unique<game::GameCore>());
        sim.setup(rules, map);
        auto* scripts = game::hostOf(sim).scripts();
        NEMI_TEST_CHECK(scripts && !scripts->hasSimulationVm() && scripts->ownStandard() == all);
        NEMI_TEST_CHECK(!scripts->hasUserScripts() && !scripts->hasFunction("on_tick"));
        const auto initial = sim.serialize();
        sim.step();
        NEMI_TEST_CHECK(game::triggerState(sim.world()).vars.at("grant") == Real::fromInt(7));
        const auto first = sim.checksum();
        NEMI_TEST_CHECK(!initial.empty() && sim.deserialize(initial));
        sim.step();
        NEMI_TEST_CHECK(sim.checksum() == first && !scripts->hasSimulationVm() && !scripts->errorCount());
    }
    // A factory can register a handler without shipping any script files.
    Json ext = base;
    ext.set("nativeModules", Json::parse(R"([{"id":"export"}])"));
    std::vector<game::NativeDefinition> defs{{"export", 1, &game::NativeModule::bind<ExportedHandler>}};
    Simulation plugin(SimConfig{}, std::make_unique<game::GameCore>(std::move(defs)));
    plugin.setup(ext, level);
    auto* registered = game::hostOf(plugin).scripts();
    NEMI_TEST_CHECK(registered->hasSimulationVm() && registered->hasFunction("native_check"));
    NEMI_TEST_CHECK(registered->callCondition(plugin, "native_check", Json::object(), 1, kNullEntity, {}));

    // A standard override can be embedded even without a top-level scripts list.
    Json rules = base;
    Json sources = Json::object();
    sources.set("scripts/std/triggers.lua", Json::string("function std.triggers(t) print('override') end"));
    rules.set("$scriptSources", sources);
    Simulation custom(SimConfig{}, std::make_unique<game::GameCore>());
    custom.setup(rules, level);
    auto* vm = game::hostOf(custom).scripts();
    NEMI_TEST_CHECK(vm && vm->hasSimulationVm() && !vm->hasUserScripts());
    NEMI_TEST_CHECK(vm->ownStandard() == (all & ~(1u << unsigned(game::StdFn::Triggers))));
    vm->callStd(custom, game::StdFn::Triggers);
    NEMI_TEST_CHECK(!vm->errorCount() && !vm->log().empty() && vm->log().back().text == "override");

    Json bad = base;
    bad.set("triggers", Json::parse(R"([{"id":"broken","event":"start","actions":[{"type":"script","fn":"absent"}]}])"));
    Simulation missing(SimConfig{}, std::make_unique<game::GameCore>());
    missing.setup(bad, level);
    auto* diagnostics = game::hostOf(missing).scripts();
    NEMI_TEST_CHECK(diagnostics && !diagnostics->hasSimulationVm() && diagnostics->errorCount() == 1);
    NEMI_TEST_CHECK(!diagnostics->log().empty() && diagnostics->log().back().error);
    NEMI_TEST_CHECK(diagnostics->log().back().text == "trigger 'broken': script function 'absent' is not defined");
}

void directRegistrations() {
    const auto base = Json::parse(R"({"types":{"pawn":{"health":{"max":40},"inventory":2}},
        "victory":{"mode":"survive","seconds":600}})");
    const auto level = Json::parse(R"({"size":[8,8],"players":[{"team":1},{"team":2}],
        "entities":[{"type":"pawn","owner":1,"pos":[1,1]},{"type":"pawn","owner":2,"pos":[6,6]}]})");
    int reads = 0;
    auto read = [&](const std::string&, std::string&) { ++reads; return false; };
    auto reject = [&](const char* gameJson, const char* mapJson) {
        auto rules = Json::parse(gameJson);
        std::string error;
        NEMI_TEST_CHECK(!game::embedScripts(rules, Json::parse(mapJson), read, &error));
        NEMI_TEST_CHECK(!error.empty() && !reads && !rules.has("$scriptSources"));
    };
    const char* direct = R"({"fledgeRules":["extraction"]})";
    const char* scripts = R"({"scripts":["scripts/raid.lua"]})";
    reject(direct, scripts);
    reject(scripts, direct);
    reject(direct, direct);
    const char* scripted = R"({"fledgeRules":["scripted"]})";
    reject(direct, scripted);
    reject(scripted, direct);
    const char* bench = R"({"fledgeRules":["bench"]})";
    reject(bench, scripted);
    reject(direct, bench);
    const char* lab = R"({"fledgeRules":["lab"]})";
    reject(lab, scripted);
    reject(bench, lab);
    reject(lab, scripts);
    reject(R"({"fledgeRules":["perk_arena","perk_arena"]})", "{}");
    reject(R"({"fledgeRules":"boss_arena"})", "{}");
    reject(R"({"fledgeRules":[]})", "{}");
    reject(direct, R"({"wizardData":["scripts/wizard/meta_config.json"]})");

    auto setup = [&](const char* common, const char* local) {
        Json rules = base, map = level;
        if (common) rules.set("fledgeRules", Json::parse(common));
        if (local) map.set("fledgeRules", Json::parse(local));
        if (common && local) rules.set("triggers", Json::parse(R"([{"id":"grant","event":"start","actions":[
            {"type":"script","fn":"on_burning_hits","perk":"test_trigger","level":4}]}])"));
        std::string error;
        NEMI_TEST_CHECK(game::embedScripts(rules, map, read, &error));
        NEMI_TEST_CHECK(!reads && error.empty() && !rules.has("$scriptSources"));
        auto sim = std::make_unique<Simulation>(SimConfig{}, std::make_unique<game::GameCore>());
        sim->setup(rules, map);
        auto* engine = game::hostOf(*sim).scripts();
        NEMI_TEST_CHECK(engine && engine->hasUserScripts() && !engine->hasSimulationVm());
        NEMI_TEST_CHECK(!engine->fledgeRules().empty() && !engine->errorCount());
        NEMI_TEST_CHECK(!engine->hasFunction("not_registered"));
        return sim;
    };
    auto both = setup(R"(["boss_arena"])", R"(["perk_arena"])");
    auto* combined = game::hostOf(*both).scripts();
    NEMI_TEST_CHECK(combined->hasFunction("on_burning_hits") && combined->hasFunction("progression_can_offer"));
    NEMI_TEST_CHECK(!combined->hasFunction("raid_can_extract"));
    const auto* store = both->world().resourceConst<game::ScriptStore>();
    NEMI_TEST_CHECK(store && store->disabled.size() == 10 && game::script::blobHasKey(store->state, "burning"));

    const auto initialBurning = store->state;
    const auto entries = combined->log().size();
    combined->callAction(*both, "on_burning_hits", Json::parse(R"({"perk":"burning_hits","level":7})"),
                         2, kNullEntity, {}, "progression");
    both->settle();
    NEMI_TEST_CHECK(combined->log().size() == entries + 1);
    const auto& line = combined->log().back();
    NEMI_TEST_CHECK(!line.error && line.tick == both->tick() && line.text == "player 2 took burning_hits at level 7");
    NEMI_TEST_CHECK(both->world().resourceConst<game::ScriptStore>()->state != initialBurning);
    NEMI_TEST_CHECK(!combined->hasSimulationVm() && !combined->errorCount());

    // The trigger path passes a borrowed JSON address through the match callback.
    both->step();
    NEMI_TEST_CHECK(combined->log().size() == entries + 2 && !combined->errorCount());
    NEMI_TEST_CHECK(combined->log().back().text.ends_with(" took test_trigger at level 4"));

    // Independent canonical encoding of the two assignments in raid.lua's start callback.
    Json lua = base;
    lua.set("scripts", Json::parse(R"(["scripts/start.lua"])"));
    Json source = Json::object();
    source.set("scripts/start.lua", Json::string("function on_start() state.freed=0 state.extracted={} end"));
    lua.set("$scriptSources", source);
    Simulation reference(SimConfig{}, std::make_unique<game::GameCore>());
    reference.setup(lua, level);
    reference.step();
    NEMI_TEST_CHECK(game::hostOf(reference).scripts()->hasSimulationVm());
    const auto state = reference.world().resourceConst<game::ScriptStore>()->state;
    NEMI_TEST_CHECK(game::script::blobHasKey(state, "freed") && game::script::blobHasKey(state, "extracted"));

    const char* raid = R"(["extraction"])";
    auto live = setup(nullptr, raid);
    auto* engine = game::hostOf(*live).scripts();
    NEMI_TEST_CHECK(engine->hasFunction("on_robot_freed") && engine->hasFunction("raid_can_extract"));
    NEMI_TEST_CHECK(!engine->hasFunction("on_burning_hits"));
    const auto before = live->serialize();
    NEMI_TEST_CHECK(!before.empty() && !live->world().resourceConst<game::ScriptStore>()->started);
    live->step();
    const auto* first = live->world().resourceConst<game::ScriptStore>();
    NEMI_TEST_CHECK(first && first->started && first->state == state);
    const auto bytes = live->serialize();
    const auto hash = live->checksum();
    NEMI_TEST_CHECK(!bytes.empty() && live->deserialize(before));
    NEMI_TEST_CHECK(!live->world().resourceConst<game::ScriptStore>()->started);
    live->step();
    NEMI_TEST_CHECK(live->checksum() == hash && live->serialize() == bytes);

    auto fresh = setup(raid, nullptr);
    NEMI_TEST_CHECK(fresh->deserialize(bytes) && fresh->checksum() == hash);
    NEMI_TEST_CHECK(fresh->world().resourceConst<game::ScriptStore>()->state == state);
    live->step();
    fresh->step();
    NEMI_TEST_CHECK(fresh->serialize() == live->serialize());
    // With no explicit raid definitions, inventory-bearing units are the raiders.
    auto* restored = game::hostOf(*fresh).scripts();
    NEMI_TEST_CHECK(restored->allowNamed(*fresh, "raid_can_extract", 1, "other"));
    NEMI_TEST_CHECK(!restored->allowNamed(*fresh, "raid_can_extract", 1, "lz"));
    fresh->settle();
    NEMI_TEST_CHECK(!fresh->events().empty());
    const auto& refusal = fresh->events().back();
    NEMI_TEST_CHECK(refusal.type == game::kEvMessage && refusal.player == 1);
    NEMI_TEST_CHECK(game::triggerState(fresh->world()).messages.at(size_t(refusal.value)) == "Bring something back!");
    for (auto* sim : {live.get(), fresh.get()}) {
        auto* handler = game::hostOf(*sim).scripts();
        NEMI_TEST_CHECK(!handler->errorCount() && !handler->hasSimulationVm());
        NEMI_TEST_CHECK(handler->hasFunction("raid_can_extract"));
    }
}

// Exercise the same wire commands through the original Lua sandbox and
// the mixed host. Both must validate selection and pay only in the host.
void scriptedCommands(bool compiled) {
    auto rules = Json::parse(R"({
        "victory":{"mode":"survive","seconds":600},
        "types":{"footman":{"health":{"max":40},"move":{"speed":1}}},
        "resources":{"gold":{"kind":"stock","start":50}},
        "commands":{
            "rally_cry":{"targets":["footman"],"cost":{"gold":7},"cooldown":30},
            "muster":{"targets":["footman"],"cost":{"gold":3},"cooldown":5,
                      "args":[{"name":"where","type":"point"}]}}})");
    const auto map = Json::parse(R"({"size":[12,12],"players":[{"team":1},{"team":2}],
        "entities":[{"type":"footman","owner":1,"pos":[1,1]},{"type":"footman","owner":2,"pos":[9,9]}]})");
    if (compiled) rules.set("fledgeRules", Json::parse(R"(["scripted"])"));
    else rules.set("scripts", Json::parse(R"(["scripts/orders.lua"])"));
    std::string error;
    NEMI_TEST_CHECK(game::embedScripts(rules, map, [](const std::string& path, std::string& text) {
        text = R"lua(
            function on_command(player, id, args)
                assert(player == 1 and #args.units == 1)
                if id == "rally_cry" then
                    game.buff(args.units[1], "damage", fx("0.25"), 1, 10)
                elseif id == "muster" then
                    game.order(args.units, "move", args.where.x, args.where.z)
                end
            end
        )lua";
        return path == "scripts/orders.lua";
    }, &error));
    auto make = [&] {
        auto sim = std::make_unique<Simulation>(SimConfig{}, std::make_unique<game::GameCore>());
        sim->setup(rules, map);
        auto* scripts = game::hostOf(*sim).scripts();
        NEMI_TEST_CHECK(scripts && scripts->hasSimulationVm() == !compiled && scripts->hasFunction("on_command"));
        NEMI_TEST_CHECK(scripts->hasFunction("chain_heal") == compiled);
        return sim;
    };
    auto live = make();
    auto* scripts = game::hostOf(*live).scripts();
    const int rally = scripts->findCommand("rally_cry"), muster = scripts->findCommand("muster");
    NEMI_TEST_CHECK(rally >= 0 && muster >= 0 && rally != muster);
    Entity own = kNullEntity, other = kNullEntity;
    live->world().each<game::Unit, Owner>([&](Entity e, game::Unit&, Owner& owner) {
        (owner.player == 1 ? own : other) = e;
    });
    NEMI_TEST_CHECK(own.valid() && other.valid());
    const int64_t x = 4 * 65536 + 16384, z = 7 * 65536 + 32768;
    auto send = [&](Simulation& sim, uint32_t seq, int which, std::vector<Entity> units, std::vector<int64_t> args) {
        Command c;
        c.tick = sim.tick(); c.seq = seq; c.type = game::kCmdScript; c.player = 1; c.param = which;
        c.units = std::move(units);
        c.args = std::move(args);
        sim.inject(c);
    };
    send(*live, 1, rally, {other}, {});
    send(*live, 2, muster, {own}, {x});
    live->step();
    NEMI_TEST_CHECK(game::sideEconomy(live->world(), 1).stock.at(0) == Real::fromInt(50));
    NEMI_TEST_CHECK(scripts->commandCooldown(*live, 1, rally) == Real{});
    send(*live, 3, rally, {other, own, own}, {});
    send(*live, 4, rally, {own}, {});
    send(*live, 5, muster, {other, own, own}, {x, z});
    live->step();
    auto check = [&](Simulation& sim) {
        auto* host = game::hostOf(sim).scripts();
        const World& w = sim.world();
        NEMI_TEST_CHECK(!host->errorCount() && host->hasSimulationVm() == !compiled);
        NEMI_TEST_CHECK(game::sideEconomy(w, 1).stock.at(0) == Real::fromInt(40));
        const auto* buffs = w.tryGetConst<game::Buffs>(own);
        NEMI_TEST_CHECK(buffs && buffs->list.size() == 1 && buffs->list[0].stat == game::Stat::Damage);
        NEMI_TEST_CHECK(buffs->list[0].add == Real::fromRatio(1, 4) && buffs->list[0].until == 1 + 10 * sim.tickRate());
        const auto* enemyBuffs = w.tryGetConst<game::Buffs>(other);
        NEMI_TEST_CHECK(!enemyBuffs || enemyBuffs->list.empty());
        const auto* orders = w.tryGetConst<game::Orders>(own);
        NEMI_TEST_CHECK(orders && orders->queue.size() == 1 && orders->queue[0].type == game::OrderType::Move);
        NEMI_TEST_CHECK(orders->queue[0].point.x == Real::fromRatio(17, 4));
        NEMI_TEST_CHECK(orders->queue[0].point.z == Real::fromRatio(15, 2));
        const auto* enemyOrders = w.tryGetConst<game::Orders>(other);
        NEMI_TEST_CHECK(!enemyOrders || enemyOrders->queue.empty());
        const auto* row = w.tryGetConst<game::ScriptCooldowns>(sim.playerEntity(1));
        NEMI_TEST_CHECK(row && row->ready.at(rally) == 1 + 30 * sim.tickRate());
        NEMI_TEST_CHECK(row->ready.at(muster) == 1 + 5 * sim.tickRate());
    };
    check(*live);
    const auto saved = live->serialize();
    auto disk = make();
    NEMI_TEST_CHECK(!saved.empty() && disk->deserialize(saved, &error));
    check(*disk);
    for (auto* sim : {live.get(), disk.get()}) {
        send(*sim, 6, rally, {own}, {});
        send(*sim, 7, muster, {own}, {z, x});
        sim->step();
        check(*sim);
    }
    NEMI_TEST_CHECK(live->checksum() == disk->checksum() && live->serialize() == disk->serialize());
}

// bench.lua mode 6 with two existing units and no extra spawns. Seed the
// second entity first to exercise non-sorted ScriptData pool order as well.
void benchData(bool cow) {
    auto make = [&](bool compiled) {
        auto rules = Json::parse(R"({"types":{"dummy":{"health":{"max":100},"move":{"speed":2}}},
            "victory":{"mode":"survive","seconds":600},
            "triggers":[{"id":"data","event":"start","actions":[{"type":"setVariable","name":"bench_mode","value":6}]}]})");
        auto map = Json::parse(R"({"size":[12,12],"players":[{"team":1},{"team":2}],
            "entities":[{"type":"dummy","owner":1,"pos":[2,3]},{"type":"dummy","owner":2,"pos":[8,9]}]})");
        if (compiled) map.set("fledgeRules", Json::parse(R"(["bench"])"));
        else rules.set("scripts", Json::parse(R"(["scripts/bench.lua"])"));
        std::string error;
        NEMI_TEST_CHECK(game::embedScripts(rules, map, [](const std::string& path, std::string& text) {
            text = R"lua(
                on("start", function()
                    state.mode = fx.int(game.var("bench_mode"))
                    state.u = {}
                    state.sum = fx(0)
                end)
                on("tick", function(tick)
                    if state.mode == 6 then
                        for _, h in ipairs(game.units{kind = "unit"}) do
                            local x, z = game.pos(h)
                            local d = game.data(h)
                            d.x, d.z, d.hp = x, z, game.hp(h)
                        end
                    end
                end)
            )lua";
            return path == "scripts/bench.lua";
        }, &error));
        auto sim = std::make_unique<Simulation>(SimConfig{}, std::make_unique<game::GameCore>());
        sim->setup(rules, map);
        auto* scripts = game::hostOf(*sim).scripts();
        NEMI_TEST_CHECK(scripts && scripts->hasSimulationVm() == !compiled && scripts->hasUserScripts());
        sim->world().enableCowSnapshots(cow);
        if (cow) sim->setAccessAudit(true);
        return sim;
    };
    auto lua = make(false);
    auto live = make(true);
    Entity seeded = kNullEntity;
    lua->world().each<game::Unit, Owner>([&](Entity e, game::Unit&, Owner& o) {
        if (o.player == 2) seeded = e;
    });
    NEMI_TEST_CHECK(seeded.valid());
    game::ScriptData external;
    {
        game::script::Vm vm;
        NEMI_TEST_CHECK(vm.open(game::script::Mode::Sim, 16u << 20));
        NEMI_TEST_CHECK(luaL_dostring(vm.L, "return {extra='from host'}") == LUA_OK);
        std::string where;
        NEMI_TEST_CHECK(game::script::serialize(vm.L, -1, external.blob, where));
        Hasher h;
        h.bytes(external.blob.data(), external.blob.size());
        external.hash = h.value();
    }
    for (auto* sim : {lua.get(), live.get()}) {
        sim->world().add<game::ScriptData>(seeded, external);
        sim->step();
    }
    auto compare = [&](Simulation& actual) {
        const World& source = lua->world();
        const World& world = actual.world();
        NEMI_TEST_CHECK(source.countExisting<game::ScriptData>() == 2 && world.countExisting<game::ScriptData>() == 2);
        source.eachExistingConst<game::ScriptData>([&](Entity e, const game::ScriptData& expected) {
            const auto* row = world.tryGetConst<game::ScriptData>(e);
            NEMI_TEST_CHECK(row && row->blob == expected.blob && row->hash == expected.hash);
            Hasher h;
            h.bytes(row->blob.data(), row->blob.size());
            NEMI_TEST_CHECK(h.value() == row->hash);
            for (const char* key : {"x", "z", "hp"}) NEMI_TEST_CHECK(game::hasScriptDataKey(world, e, key));
            NEMI_TEST_CHECK(game::hasScriptDataKey(world, e, "extra") == (e == seeded));
        });
        NEMI_TEST_CHECK(source.resourceConst<game::ScriptStore>()->state == world.resourceConst<game::ScriptStore>()->state);
        NEMI_TEST_CHECK(!game::hostOf(*lua).scripts()->errorCount() && !game::hostOf(actual).scripts()->errorCount());
        NEMI_TEST_CHECK(actual.checksum() == lua->checksum());
    };
    compare(*live);
    SimSnapshot snap;
    live->saveState(snap);
    const auto saved = live->serialize();
    NEMI_TEST_CHECK(!saved.empty());
    const auto first = live->world().get<game::ScriptData>(seeded).blob;
    auto damage = [&](Simulation& sim) {
        sim.world().get<game::Unit>(seeded).hp = Real::fromRatio(111, 2);
        sim.step();
    };
    damage(*lua);
    damage(*live);
    compare(*live);
    NEMI_TEST_CHECK(live->world().get<game::ScriptData>(seeded).blob != first);
    live->loadState(snap);
    auto disk = make(true);
    NEMI_TEST_CHECK(disk->deserialize(saved));
    for (auto* sim : {live.get(), disk.get()}) {
        NEMI_TEST_CHECK(sim->world().get<game::ScriptData>(seeded).blob == first);
        damage(*sim);
        compare(*sim);
    }
    NEMI_TEST_CHECK(live->serialize() == disk->serialize());
    for (auto* sim : {lua.get(), live.get(), disk.get()}) {
        for (const auto& issue : sim->accessViolations()) std::fprintf(stderr, "%s: %s\n", issue.system.c_str(), issue.typeName().c_str());
        NEMI_TEST_CHECK(sim->accessViolations().empty());
    }
}

// The single-ally case of abilities.lua. C++ owns the queue across short
// Fledge loans, including those that settle before the scripts phase.
void labSessions(bool compiled) {
    auto rules = Json::parse(R"({"types":{"scout":{"health":{"max":100},"move":{"speed":2}},
        "tree":{"health":{"max":10}}},"fields":{"fuel":{"type":"int","min":0,"max":100}},
        "playerAbilities":[{"id":"test_mend","target":"none","effects":[{"type":"script","fn":"chain_heal",
            "affects":"self","amount":7,"jumpRadius":2,"jumps":1}]}],
        "victory":{"mode":"survive","seconds":600}})");
    const auto map = Json::parse(R"({"size":[12,12],"players":[{"team":1},{"team":2}],
        "entities":[{"type":"scout","owner":1,"pos":[3,3]},{"type":"scout","owner":2,"pos":[9,9]}]})");
    if (compiled) rules.set("fledgeRules", Json::parse(R"(["lab"])"));
    else rules.set("scripts", Json::parse(R"(["scripts/lab.lua"])"));
    std::string error;
    NEMI_TEST_CHECK(game::embedScripts(rules, map, [](const std::string& path, std::string& text) {
        text = R"lua(
            on_field_threshold("fuel", 1, function(e) end, "fall")
            function chain_heal(ctx)
                assert(ctx.owner == 1 and ctx.targets[1] == ctx.caster)
                local x, z = game.pos(ctx.caster)
                local near = game.units{owner=ctx.owner, kind="unit", x=x, z=z, radius=fx(ctx.args.jumpRadius)}
                assert(#near == 1)
                game.heal(near[1], fx(ctx.args.amount))
            end
        )lua";
        return path == "scripts/lab.lua";
    }, &error));
    Simulation sim(SimConfig{}, std::make_unique<game::GameCore>());
    sim.setup(rules, map);
    auto& core = game::hostOf(sim);
    auto* scripts = core.scripts();
    NEMI_TEST_CHECK(scripts && scripts->hasSimulationVm() == !compiled && scripts->hasFunction("chain_heal"));
    auto oneHook = [&] {
        const auto* data = game::gridFieldsData(sim.world());
        NEMI_TEST_CHECK(data && data->hooks.size() == 1);
        const int fuel = game::gridFieldFind(*data, "fuel");
        const auto& hook = data->hooks.front();
        NEMI_TEST_CHECK(fuel >= 0 && hook.field == fuel && hook.value == 1 && hook.fall);
        NEMI_TEST_CHECK(data->hooksOf.at(fuel).size() == 1 && data->hooksOf.at(fuel).front() == 0);
    };
    sim.step();
    oneHook();
    Entity caster = kNullEntity;
    sim.world().each<game::Unit, Owner>([&](Entity e, game::Unit& u, Owner& owner) {
        if (owner.player == 1) { caster = e; u.hp = Real::fromInt(29); }
    });
    NEMI_TEST_CHECK(caster.valid());
    game::EffectCtx ctx;
    ctx.owner = 1;
    ctx.caster = caster;
    auto args = Json::parse(R"({"amount":13,"jumpRadius":2,"jumps":1})");
    scripts->queueEffect("chain_heal", &args, ctx, {caster});
    // Lua borrows immutable rules. The mixed host snapshots the JSON when queued.
    if (compiled) args.set("amount", Json::number(int64_t(71)));
    for (int i = 0; i < 3; ++i) {
        Command c;
        c.type = game::kCmdStop; c.player = 1; c.tick = sim.tick(); c.units = {caster};
        core.applyCommand(sim, c);
        sim.settle();
        oneHook();
        NEMI_TEST_CHECK(sim.world().get<game::Unit>(caster).hp == Real::fromInt(29));
    }
    for (int i = 0; i < 2; ++i) {
        sim.step();
        oneHook();
        NEMI_TEST_CHECK(sim.world().get<game::Unit>(caster).hp == Real::fromInt(42));
        NEMI_TEST_CHECK(!scripts->errorCount());
    }
    // Real payload dispatch borrows the rules' JSON and leaves the match before the script phase.
    ctx.target = caster;
    ctx.point = sim.world().get<Transform>(caster).pos;
    core.applyPayload(sim, core.playerAbilityFor(sim, 1, 0).payload, ctx);
    sim.settle();
    NEMI_TEST_CHECK(sim.world().get<game::Unit>(caster).hp == Real::fromInt(42));
    for (int i = 0; i < 2; ++i) {
        sim.step();
        oneHook();
        NEMI_TEST_CHECK(sim.world().get<game::Unit>(caster).hp == Real::fromInt(49));
        NEMI_TEST_CHECK(!scripts->errorCount());
    }
}

void scriptSourceQueries() {
    Json rules = Json::parse(R"({"scripts":["scripts/root.lua","scripts/root.lua"]})");
    const auto map = Json::parse(R"({"viewScripts":["scripts/view.lua"]})");
    std::vector<std::string> files;
    auto read = [&](const std::string& path, std::string& text) {
        files.push_back(path);
        if (path == "scripts/root.lua") text = "require 'lib.one'; require('shared')";
        else if (path == "scripts/view.lua") text = "require 'shared'; require 'unlisted'";
        else if (path == "scripts/lib/one.lua") text = "require 'root'";
        else if (path == "scripts/shared.lua") text = "--[[1.5]]\nreturn 1";
        else return false;
        // A provider can enter the simulation's syntax checker between reads.
        return game::checkScriptSyntax(path, text).empty();
    };
    std::string error;
    for (bool inRules : {true, false}) {
        Json direct = Json::object(), level = Json::object();
        (inRules ? direct : level).set("fledgeRules", Json::parse(R"(["lab"])"));
        std::string diagnostic;
        NEMI_TEST_CHECK(game::embedScripts(direct, level, read, &diagnostic));
        NEMI_TEST_CHECK(diagnostic.empty() && files.empty() && !direct.has("$scriptSources"));

        Json input = rules, scene = map;
        if (inRules) input.set("wizardData", Json::parse(R"(["scripts/wizard/meta_config.json"])"));
        else scene.set("wizardData", Json::parse(R"(["scripts/wizard/tutorial_steps.json"])"));
        std::string why;
        NEMI_TEST_CHECK(!game::embedScripts(input, scene, read, &why));
        NEMI_TEST_CHECK(why.find("wizardData requires standalone Fledge headless") != std::string::npos);
        NEMI_TEST_CHECK(files.empty() && !input.has("$scriptSources"));
    }
    NEMI_TEST_CHECK(game::embedScripts(rules, map, read, &error) && error.empty());
    const std::vector<std::string> expected{"scripts/root.lua", "scripts/view.lua",
        "scripts/lib/one.lua", "scripts/shared.lua", "scripts/unlisted.lua"};
    NEMI_TEST_CHECK(files == expected);
    NEMI_TEST_CHECK(rules["$scriptSources"]["scripts/shared.lua"].str() == "--[[1.5]]\nreturn 1");
    NEMI_TEST_CHECK(!rules["$scriptSources"].has("scripts/unlisted.lua"));
    const std::string literal = "--[=[0.1\n]=]\nreturn 0x1p-2";
    NEMI_TEST_CHECK(game::checkScriptSyntax("rule", literal) ==
        "rule:3: float literal 0x1p-2 - use fx(\"0x1p-2\") or an integer");
    NEMI_TEST_CHECK(game::checkScriptSyntax("view", literal, false).empty());
    const std::string binary("a\0b", 3);
    const auto embedded = game::script::findFloatLiteral(binary + "\nreturn .25");
    NEMI_TEST_CHECK(embedded == "line 2: float literal .25 - use fx(\".25\") or an integer");
}

} // namespace

int main() {
    simulationVmAdmission();
    directRegistrations();
    scriptedCommands(false);
    scriptedCommands(true);
    benchData(false);
    benchData(true);
    labSessions(false);
    labSessions(true);
    scriptSourceQueries();
    queryBindings();
    auto paused = match(false);
    game::triggerState(paused->world()).vars["gameplay_scale"] = Real{};
    paused->step();
    const auto before = paused->world().resourceConst<game::ScriptStore>()->state;
    const auto first = published(*paused);
    paused->checksum();
    NEMI_TEST_CHECK(before == paused->world().resourceConst<game::ScriptStore>()->state);
    paused->step();
    NEMI_TEST_CHECK(before != paused->world().resourceConst<game::ScriptStore>()->state);
    NEMI_TEST_CHECK(first != published(*paused) && paused->accessViolations().empty());
    std::puts("scripts.flush: global and entity writes during gameplay pause passed");
    playerReads();
    std::puts("players: const seat lookup, defeated player, invalid slots and recycled handles passed");
    sameTick(false);
    sameTick(true);
    std::puts("same-tick rollback: cached, dirty and rejected-load callbacks passed");
    replay(false);
    replay(true);
    scheduleReplay(false);
    scheduleReplay(true);
    seatlessSchedule();
    std::puts("schedule: equal-tick FIFO, nested timer, area transitions, seatless, rollback and archive checks passed");
    std::puts("script_data: native/Lua key parity, recycled handles, tick visibility, access audit, deep/COW rollback and save continuation passed");
}
