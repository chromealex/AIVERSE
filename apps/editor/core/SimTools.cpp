// See SimTools.h.
#include "SimTools.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iterator>
#include "engine/game/Tiles.h"
#include "engine/game/Script.h"
#include "engine/game/Progression.h"
#include "engine/mechanics/world/RegionOwnershipDiagnostics.h"
#include <stdexcept>
#include "apps/editor/fledge/EditorOps.h"
#include "apps/editor/fledge/PlayCommands.h"

namespace nemi::editor {

using namespace nemi::game;

namespace {
Json play(const char* name, const Json& params) { return fledge::editorStep("play_commands", name, params)["result"]; }

// Names from play_commands.fdg; those of the events begin at 1.
struct Names {
    std::vector<std::string> events{""}, orders;
    std::string commands, help;
};
const Names& names() {
    static const Names made = [] {
        const Json from = play("names", Json::object());
        Names n;
        for (auto& x : from["events"].items()) n.events.push_back(x.str());
        for (auto& x : from["orders"].items()) n.orders.push_back(x.str());
        n.commands = from.getStr("commands");
        n.help = from.getStr("help");
        return n;
    }();
    return made;
}

Vec3 readPoint(const Json& p) {
    if (p["at"].isArray()) return {toFixed(p["at"][0].toDouble(0)), Real{}, toFixed(p["at"][1].toDouble(0))};
    return {toFixed(p["x"].toDouble(0)), Real{}, toFixed(p["z"].toDouble(0))};
}
} // namespace

Json mapForSim(Json map, const std::string& gameDir) {
    auto read = [&gameDir](const std::string& p, std::string& out) {
        std::ifstream f(gameDir + "/" + p, std::ios::binary);
        if (!f) return false;
        out.assign(std::istreambuf_iterator<char>(f), {});
        return true;
    };
    std::string err;
    if (!game::applyTilesToMap(map, read, &err)) throw std::runtime_error(err);
    return map;
}

Real toFixed(double v) { return fromQ16(int64_t(std::llround(v * double(kQ16One)))); }

// Events after kEvFortified (raids, progression, boss encounters, ...) use their Lua on() names (Script.cpp).
const char* simEventName(uint16_t type) {
    if (type < names().events.size()) return names().events[type].c_str();
    const char* n = script::simEventName(type);
    return n ? n : "";
}
int simEventByName(const std::string& name) {
    const auto& own = names().events;
    if (const auto at = std::find(own.begin() + 1, own.end(), name); at != own.end()) return int(at - own.begin());
    const int t = script::simEventType(name);
    return t >= int(own.size()) ? t : -1;
}
std::string simEventNames() {
    std::string s;
    for (uint32_t t = 1; t <= uint32_t(kEvAttackReleased); ++t)   // kEvAttackReleased: last GameEvent
        if (const std::string n = simEventName(uint16_t(t)); !n.empty()) s += (t > 1 ? ", " : "") + n;
    return s;
}
const char* orderName(OrderType t) { return size_t(t) < names().orders.size() ? names().orders[size_t(t)].c_str() : "?"; }

// ---------------------------------------------------------------- references
namespace {
struct Units {
    fledge::PlayUnits of;
    std::vector<Entity> entities;
    void add(World& w, Entity e, int type) {
        const auto* owner = w.tryGet<Owner>(e);
        const Vec3 pos = w.get<Transform>(e).pos;
        entities.push_back(e);
        of.add(type, owner ? owner->player : -1, pos.x.toDouble(), pos.z.toDouble());
    }
};

fledge::PlayKinds kindsOf(const Rules& rules) {
    fledge::PlayKinds k;
    k.tagNames = rules.tagNames;
    for (auto& t : rules.types) {
        k.names.push_back(t.id);
        k.tags.push_back(int64_t(t.tags));
        k.buildings.push_back(t.structure);
    }
    return k;
}
} // namespace

void SimRefs::resolve(const Json& ref, std::vector<Entity>& out) const {
    if (ref.isArray()) { for (auto& r : ref.items()) resolve(r, out); return; }
    if (ref.isNumber()) { out.push_back(Entity::fromPacked(uint64_t(ref.integer()))); return; }
    if (ref.isString()) {
        auto it = ids.find(ref.str());
        if (const auto group = groups.find(ref.str()); it == ids.end() && group != groups.end()) {
            out.insert(out.end(), group->second.begin(), group->second.end());
            return;
        }
        if (it == ids.end()) throw std::runtime_error("unknown object id '" + ref.str() + "'");
        out.push_back(it->second);
        return;
    }
    if (ref.isObject()) {
        Units live;
        sim.world().each<Unit>([&](Entity e, Unit& u) { if (u.hp > Real{}) live.add(sim.world(), e, int(u.type)); });
        for (const int i : fledge::matchingUnits(ref.dump(), live.of, kindsOf(mod.rules()))) out.push_back(live.entities[size_t(i)]);
        return;
    }
    throw std::runtime_error("object reference must be an id number, a name or a filter object");
}

Entity SimRefs::one(const Json& ref) const {
    std::vector<Entity> v;
    resolve(ref, v);
    return v.empty() ? kNullEntity : v.front();
}

Json SimRefs::refJson(Entity e) const {
    for (auto& [k, v] : ids) if (v == e) return Json::string(k);
    return Json::number(int64_t(e.packed()));
}

std::map<std::string, Entity> mapEntityIds(Simulation& sim, GameCore& mod, const Json& map) {
    std::map<std::string, Entity> out;
    Units live;
    fledge::PlayUnits objects;
    std::vector<std::string> ids;
    sim.world().each<Unit, Owner, Transform>([&](Entity e, Unit& u, Owner&, Transform&) { live.add(sim.world(), e, int(u.type)); });
    for (auto& object : map["entities"].items()) {
        if (!object.has("id")) continue;
        ids.push_back(object.getStr("id"));
        const Json& pos = object["pos"];
        objects.add(mod.rules().findType(object.getStr("type")), uint8_t(object.getInt("owner", 0)), pos[0].toDouble(), pos[1].toDouble());
    }
    const auto found = fledge::unitsOfMap(fledge::UnitOrder::Nearest, objects, live.of);
    for (size_t i = 0; i < ids.size(); ++i) if (found[i] >= 0) out[ids[i]] = live.entities[size_t(found[i])];
    return out;
}

// ---------------------------------------------------------------- commands
std::string withSimNames(std::string text) {
    const auto put = [&text](std::string_view name, const std::string& words) {
        if (const size_t at = text.find(name); at != std::string::npos) text.replace(at, name.size(), words);
    };
    put("{commands}", names().commands);
    put("{command help}", names().help);
    put("{events}", simEventNames());
    return text;
}

namespace {
// What play_commands.fdg wants to know of the match for an order.
Json knownFor(const SimRefs& refs, const Json& p, const Command& c) {
    const Rules& R = refs.mod.rules();
    Json out = Json::object();
    const auto place = [&](const char* key, const auto& find) { if (p.has(key)) out.set(key, Json::number(int64_t(find(p.getStr(key))))); };
    place("type", [&](const std::string& id) { return R.findType(id); });
    place("tech", [&](const std::string& id) { return R.findTech(id); });
    place("player_ability", [&](const std::string& id) { return R.findPlayerAbility(id); });
    place("resource", [&](const std::string& id) { return R.findResource(id); });
    place("room", [&](const std::string& id) { return R.findRoom(id); });
    place("ability", [&](const std::string& id) {
        World& w = refs.sim.world();
        const auto unit = std::find_if(c.units.begin(), c.units.end(), [&](Entity e) { return w.alive(e) && w.has<Unit>(e); });
        if (unit == c.units.end()) return -1;
        const auto& own = R.types[w.get<Unit>(*unit).type].abilities;
        const auto at = std::find_if(own.begin(), own.end(), [&](const auto& a) { return a.id == id; });
        return at == own.end() ? -1 : int(at - own.begin());
    });
    if (c.type == kCmdProgression && game::progressionConfig(refs.sim.world()))
        if (const auto* offered = game::progressionProgress(refs.sim, c.player)) out.set("revision", Json::number(int64_t(offered->offer.revision)));
    game::ScriptEngine* scripts = c.type == kCmdScript ? refs.mod.scripts() : nullptr;
    const int at = scripts ? scripts->findCommand(p.getStr("id")) : -1;
    if (at < 0) return out;
    static const char* const kinds[] = {"int", "enum", "bool", "point", "object", "object"};
    Json args = Json::array(), script = Json::object();
    for (auto& d : scripts->commands()[size_t(at)].args) {
        Json one = Json::object(), values = Json::array();
        one.set("name", Json::string(d.name));
        one.set("kind", Json::string(kinds[size_t(d.kind)]));
        one.set("def", Json::number(d.def));
        for (auto& v : d.values) values.push(Json::string(v));
        one.set("values", values);
        if (d.kind == game::ScriptArgDef::Unit || d.kind == game::ScriptArgDef::Entity)
            if (const Entity e = refs.one(p["args"][d.name]); e.valid()) one.set("object", Json::number(int64_t(e.packed())));
        args.push(one);
    }
    script.set("at", Json::number(int64_t(at)));
    script.set("args", args);
    out.set("script", script);
    return out;
}

Vec3 fineVec(const Json& pair) { return {fromQ16(pair[0].integer()), Real{}, fromQ16(pair[1].integer())}; }
} // namespace

Command commandFromJson(const SimRefs& refs, const Json& p, uint8_t defPlayer) {
    World& w = refs.sim.world();
    Command c;
    c.type = uint16_t(play("kind", p).integer());
    c.player = uint8_t(p["player"].integer(defPlayer));
    if (p.has("units")) refs.resolve(p["units"], c.units);
    if (p.has("target")) {
        c.target = refs.one(p["target"]);
        if (!c.target.valid()) throw std::runtime_error("target matches no live object");
        if (w.alive(c.target) && !w.has<Transform>(c.target)) throw std::runtime_error("target is not an object of the map");
    }
    c.point = readPoint(p);
    if (p.has("y")) c.point.y = toFixed(p["y"].toDouble(0));   // altitude for 3D flyers
    if (!p.has("at") && !p.has("x") && c.target.valid() && w.alive(c.target)) c.point = w.get<Transform>(c.target).pos;
    if ((c.type == kCmdDirectControl || c.type == kCmdDirectControlAbility) && c.units.empty() && game::directControlRules(w))
        if (const Entity hero = game::directControlHeroOf(refs.sim, c.player); hero.valid()) c.units = {hero};   // ability ids are those of its type
    Json asked = Json::object();
    asked.set("p", p);
    asked.set("found", knownFor(refs, p, c));
    const Json made = play("order", asked);
    c.param = made["param"].integer();
    for (auto& x : made["args"].items()) c.args.push_back(x.integer());
    if (made.getBool("queue")) c.flags |= kCmdQueue;
    if (made.getBool("at")) c.flags |= kCmdAtPoint;   // train: warp in at `point` (type warpIn)
    if (made.getBool("alone")) c.units.clear();       // the simulation takes the hero of the player
    if (const Json& stick = made["stick"]; stick.isObject()) {
        direct_control::Input in;
        const Vec3 move = fineVec(stick["move"]), aim = fineVec(stick["aim"]);
        if (move.x != Real{} || move.z != Real{}) {
            in.moveAngle = game::directControlAngleOf(move);
            in.moveMag = int32_t(std::min<int64_t>(direct_control::kMagMax, (move.length() * 1000).toInt()));
        }
        in.aim = aim.x != Real{} || aim.z != Real{};
        if (in.aim) in.aimAngle = game::directControlAngleOf(aim);
        in.fire = stick.getBool("fire");
        c.param = direct_control::pack(in);
    }
    if (const Json& button = made["button"]; button.isObject()) {
        direct_control::Ability ab;
        ab.index = int(button["index"].integer());
        ab.phase = direct_control::Phase(button["phase"].integer());
        const Vec3 dir = fineVec(button["dir"]);
        ab.hasAngle = dir.x != Real{} || dir.z != Real{};
        if (ab.hasAngle) ab.angle = game::directControlAngleOf(dir);
        ab.distance = int32_t(button["distance"].integer());
        ab.hasPoint = button.getBool("point");
        c.param = direct_control::abilityParam(ab);
    }
    return c;
}

// ---------------------------------------------------------------- state
Json entityJson(const SimRefs& refs, Entity e) {
    World& w = refs.sim.world();
    const Rules& R = refs.mod.rules();
    Json j = Json::object();
    j.set("id", refs.refJson(e));
    if (!w.alive(e) || !w.has<Unit>(e) || w.get<Unit>(e).hp <= Real{}) { j.set("alive", Json::fromBool(false)); return j; }
    const Unit& u = w.get<Unit>(e);
    j.set("alive", Json::fromBool(true));
    j.set("type", Json::string(R.types[u.type].id));
    if (w.has<Owner>(e)) j.set("owner", Json::number(int64_t(w.get<Owner>(e).player == kHostileNeutral ? -1 : w.get<Owner>(e).player)));
    const Vec3 pos = w.get<Transform>(e).pos;
    j.set("x", Json::number(pos.x.toDouble(), 2));
    j.set("z", Json::number(pos.z.toDouble(), 2));
    j.set("hp", Json::number(u.hp.toDouble(), 1));
    j.set("maxHp", Json::number(refs.mod.stat(refs.sim, e, Stat::MaxHp).toDouble(), 1));
    if (R.types[u.type].maxEnergy > Real{}) j.set("energy", Json::number(u.energy.toDouble(), 1));
    if (u.flags & kUnitUnderConstruction) j.set("underConstruction", Json::fromBool(true));
    if (u.flags & kUnitHold) j.set("hold", Json::fromBool(true));
    if (auto* od = w.tryGet<Orders>(e); od && !od->queue.empty()) {
        Json q = Json::array();
        for (auto& o : od->queue) q.push(Json::string(orderName(o.type)));
        j.set("orders", q);
    }
    if (auto* st = w.tryGet<Statuses>(e); st && !st->list.empty()) {
        Json s = Json::array();
        for (auto& si : st->list) s.push(Json::string(si.def < R.statuses.size() ? R.statuses[si.def].id : "?"));
        j.set("statuses", s);
    }
    if (auto* g = w.tryGet<Garrison>(e)) j.set("garrison", Json::number(int64_t(g->count)));
    if (auto* c = w.tryGet<Cargo>(e); c && c->res >= 0 && c->amount > Real{}) {
        Json cj = Json::object();
        cj.set(R.resources[size_t(c->res)].id, Json::number(c->amount.toDouble(), 1));
        j.set("carrying", cj);
    }
    if (auto* h = w.tryGet<Hero>(e)) j.set("level", Json::number(int64_t(h->level)));
    if (auto* v = w.tryGet<Veteran>(e); v && v->level > 1) j.set("rank", Json::number(int64_t(v->level)));
    if (auto* sh = w.tryGet<Shield>(e)) j.set("shield", Json::number(sh->value.toDouble(), 1));
    if (auto* b = w.tryGet<Belt>(e)) {
        static const char* n[] = {"?", "e", "s", "w", "n"};
        j.set("dir", Json::string(n[b->dir % 5]));
        const MechState& ms = refs.sim.world().resource<GameState>()->mech;
        int x, y; refs.sim.world().resource<GameState>()->grid.cellXY(w.get<Transform>(e).pos, x, y);
        const auto& gg = refs.sim.world().resource<GameState>()->grid;
        if (gg.inside(x, y) && size_t(gg.index(x, y)) < ms.beltRes.size() && ms.beltRes[size_t(gg.index(x, y))] >= 0) {
            Json it = Json::object();
            it.set(R.resources[size_t(ms.beltRes[size_t(gg.index(x, y))])].id, Json::number(ms.beltAmt[size_t(gg.index(x, y))].toDouble(), 1));
            j.set("carries", it);
        }
    }
    if (auto* cr = w.tryGet<Crafter>(e)) {
        Json in = Json::object(), out = Json::object();
        for (size_t k = 0; k < cr->in.size() && k < R.resources.size(); ++k) if (cr->in[k] > Real{}) in.set(R.resources[k].id, Json::number(cr->in[k].toDouble(), 1));
        for (size_t k = 0; k < cr->out.size() && k < R.resources.size(); ++k) if (cr->out[k] > Real{}) out.set(R.resources[k].id, Json::number(cr->out[k].toDouble(), 1));
        j.set("input", in); j.set("output", out);
    }
    if (auto* mo = w.tryGet<Morale>(e); mo && mo->init) {
        static const char* n[] = {"steady", "wavering", "routing"};
        if (R.mech.morale) { j.set("morale", Json::number(mo->value.toDouble(), 1)); j.set("moraleState", Json::string(n[mo->state % 3])); }
        if (R.mech.fatigue) j.set("fatigue", Json::number(mo->fatigue.toDouble(), 1));
        if (R.mech.supply) j.set("supplied", Json::fromBool(!mo->outOfSupply));
    }
    if (auto* tp = w.tryGet<Transport>(e); tp && !tp->cargo.empty()) {
        Json c = Json::array();
        for (Entity p : tp->cargo) c.push(refs.refJson(p));
        j.set("cargo", c);
    }
    if (auto* st = w.tryGet<Stance>(e)) { static const char* n[] = {"aggressive", "defensive", "hold", "passive"}; j.set("stance", Json::string(n[st->mode & 3])); }
    if (auto* rs = w.tryGet<ResourceStock>(e); rs && !rs->infinite) j.set("amount", Json::number(rs->amount.toDouble(), 0));
    return j;
}


// ---------------------------------------------------------------- play-test tools (any editor host)
Json playUnitsJson(const SimRefs& refs, const Json& p) {
    const Rules& R = refs.mod.rules();
    const int wantType = p.has("type") ? R.findType(p.getStr("type")) : -1;
    if (p.has("type") && wantType < 0) throw std::runtime_error("unknown type '" + p.getStr("type") + "'");
    if (p.has("owner") && !p["owner"].isNumber()) throw std::runtime_error("owner must be an integer player slot");
    const int64_t limit = std::clamp<int64_t>(p["limit"].integer(200), 1, 2000);
    Json arr = Json::array();
    int64_t total = 0;
    refs.sim.world().each<Unit, Owner>([&](Entity e, Unit& u, Owner& o) {
        if (p.has("owner") && o.player != p["owner"].integer()) return;
        if (wantType >= 0 && u.type != wantType) return;
        if (++total > limit) return;
        Json j = entityJson(refs, e);
        j.set("id", Json::number(int64_t(e.packed())));
        for (auto& [name, pe] : refs.ids) if (pe == e) j.set("name", Json::string(name));
        arr.push(j);
    });
    Json r = Json::object();
    r.set("units", arr);
    r.set("total", Json::number(total));
    r.set("tick", Json::number(int64_t(refs.sim.tick())));
    return r;
}

Json playCommandSubmit(const SimRefs& refs, const Json& p, uint8_t defPlayer) {
    Command c = commandFromJson(refs, p, defPlayer);
    refs.sim.submit(c);
    Json r = Json::object();
    r.set("ok", Json::fromBool(true));
    r.set("summary", Json::string("Command " + p.getStr("command") + " from player " + std::to_string(c.player)));
    r.set("player", Json::number(int64_t(c.player)));
    r.set("tick", Json::number(int64_t(refs.sim.tick())));
    r.set("units", Json::number(int64_t(c.units.size())));
    return r;
}

Json regionOwnershipJson(const World* world) {
    Json r = Json::object();
    const auto* d = world ? world->resourceConst<::nemi::world::RegionOwnershipDiagnostics>() : nullptr;
    r.set("available", Json::fromBool(d != nullptr));
    if (!d) {
        r.set("reason", Json::string(world ? "No live region ownership diagnostics" : "No local match is running"));
        return r;
    }
    r.set("trackedEntities", Json::number(int64_t(d->trackedEntities)));
    r.set("scannedCars", Json::number(int64_t(d->scannedCars)));
    r.set("candidateCars", Json::number(int64_t(d->candidateCars)));
    r.set("pendingGroups", Json::number(int64_t(d->pendingGroups)));
    r.set("uncoveredSolo", Json::number(int64_t(d->uncoveredSolo)));
    r.set("uncoveredGroups", Json::number(int64_t(d->uncoveredGroups)));
    r.set("uncoveredLifecycle", Json::number(int64_t(d->uncoveredLifecycle)));
    r.set("journalOverflow", Json::fromBool(d->journalOverflow));
    r.set("soloCandidateMode", Json::fromBool(d->soloCandidateMode));
    return r;
}

} // namespace nemi::editor
