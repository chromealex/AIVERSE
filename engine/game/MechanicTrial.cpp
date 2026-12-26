#include "MechanicTrial.h"
#include "GameCore.h"
#include "engine/data/JsonCompose.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <stdexcept>

namespace aiverse::game {
namespace {
constexpr const char* kFoe = "mechanic_trial_foe";
constexpr const char* kAlly = "mechanic_trial_ally";
constexpr int kSize = 40;
Vec3 at(double x, double z) { return {Json::number(x, 3).fx(), Real{}, Json::number(z, 3).fx()}; }
double dist(Vec3 a, Vec3 b) { const double x = (a.x - b.x).toDouble(), z = (a.z - b.z).toDouble(); return std::sqrt(x * x + z * z); }
bool begins(const std::string& s, const char* p) { return s.rfind(p, 0) == 0; }

// A plain body beside the unit under test; armed only where the scene needs blows.
Json body(double hp, double damage) {
    Json t = Json::parse(R"({"name":"Trial","move":{"speed":2.5,"radius":0.4},"sight":12})");
    Json h = Json::object(); h.set("max", Json::number(hp, 1)); t.set("health", std::move(h));
    if (damage > 0) {
        Json w = Json::parse(R"({"id":"blow","range":1.5,"cooldown":1,"targets":["ground","air"]})"), l = Json::array();
        w.set("damage", Json::number(damage, 2)); l.push(std::move(w)); t.set("weapons", std::move(l));
    }
    return t;
}
} // namespace

MechanicStage::MechanicStage(const Json& rulesIn, const playtest::MechanicPart& part, uint64_t seed) : part_(part) {
    Json rules = needsExtends(rulesIn) ? resolveExtends(rulesIn) : rulesIn;
    shows_ = playtest::mechanicSign(part).measure;
    const Json type = rules["types"][part.type];
    if (!type.isObject()) throw std::runtime_error("mechanic trial: unknown type '" + part.type + "'");
    const bool blows = shows_ == "ally.lost" || shows_ == "self.lost";
    const bool helped = part.effect == "strengthen" || (part.effect == "weaken" && part.trigger != "hit");   // seen through the blows of a friend
    const bool fights = part.trigger == "hit" || part.effect == "lifesteal" || (part.effect == "strengthen" && part.target == "self");
    const double hp = std::max(1.0, type["health"]["max"].toDouble(100));
    rules.member("types").set(kFoe, body(4000, blows ? std::max(.5, (begins(shows_, "self") ? hp : 4000) / 60) : 0));
    rules.member("types").set(kAlly, body(4000, helped ? 20 : 0));
    if (!fights) rules.member("types").member(part.type).erase("weapons");         // its own blows would hide what the part does
    for (const char* k : {"triggers", "timedRules", "matchModes", "modes", "scripts", "viewScripts", "encounters"}) rules.erase(k);

    const double reach = type["weapons"].size() ? type["weapons"][size_t(0)]["range"].toDouble(1) : 1;
    const double near = part.trigger == "hit" || fights ? std::clamp(reach * .8, 1.2, 5.0) : part.trigger == "cast" ? std::min(3.0, std::max(1.2, part.range * .6)) : std::clamp(part.radius * .6, 1.0, 4.0);
    const bool needsFoe = begins(shows_, "foe") || blows || fights, needsAlly = begins(shows_, "ally") || helped;
    Json rows = Json::array(), units = Json::array();
    for (int i = 0; i < kSize; ++i) rows.push(Json::string(std::string(kSize, '.')));
    const auto place = [&](const std::string& t, int player, double x, double z) {
        Json u = Json::object(), p = Json::array();
        p.push(Json::number(x, 3)); p.push(Json::number(z, 3));
        u.set("type", Json::string(t)); u.set("player", Json::number(int64_t(player))); u.set("owner", Json::number(int64_t(player))); u.set("pos", std::move(p));
        units.push(std::move(u));
    };
    place(part.type, 1, 20, 20);
    // the hunter of an invisible unit comes from beyond its sight: a target it already holds would stay held
    const double fx = 20 + (part.effect == "invisible" ? 13.5 : near), ax = blows ? fx - 1.2 : 20 - std::clamp(part.radius * .5, 1.0, 3.0), az = blows ? 20 + .4 : 20;
    if (needsFoe) place(kFoe, 2, fx, 20);
    if (needsAlly) place(kAlly, 1, helped ? fx : ax, helped ? 21.2 : az);
    Json map = Json::parse(R"({"size":[40,40],"players":[{"name":"A","team":1},{"name":"B","team":2}],"fogOfWar":{"mode":"none"},"victory":{"mode":"score","seconds":1000000,"keyLoses":false}})");
    Json terrain = Json::object(); terrain.set("rows", std::move(rows)); map.set("terrain", std::move(terrain)); map.set("entities", std::move(units));

    SimConfig config; config.seed = seed;
    sim_ = std::make_unique<Simulation>(config, std::make_unique<GameCore>());
    sim_->setup(rules, map);
    const Rules& r = sim_->module().getIf<GameCore>()->rules();
    const int own = r.findType(part.type), foe = r.findType(kFoe), ally = r.findType(kAlly);
    World& w = sim_->world();
    w.each<Unit, Owner, Transform>([&](Entity e, Unit& u, Owner& o, Transform& t) {
        Body* b = u.type == foe ? &foe_ : u.type == ally ? &ally_ : u.type == own && o.player == 1 && !self_.e.valid() ? &self_ : nullptr;
        if (b) { b->e = e; b->start = b->last = t.pos; }
    });
    if (!self_.e.valid()) throw std::runtime_error("mechanic trial: '" + part.type + "' does not come into a match as a unit");
    if (shows_ == "ally.hp" && ally_.e.valid()) w.get<Unit>(ally_.e).hp = Real::fromInt(1000);
    if (shows_ == "self.hp") { auto& u = w.get<Unit>(self_.e); u.hp = u.hp / 4; }
    for (Body* b : {&self_, &foe_, &ally_}) if (b->e.valid()) b->hp = w.get<Unit>(b->e).hp.toDouble();
    const auto& abilities = r.types[size_t(own)].abilities;
    if (part.trigger == "cast") for (size_t i = 0; i < abilities.size(); ++i) if (abilities[i].id == part.effect) ability_ = int(i);
    if (part.effect == "income") for (size_t i = 0; i < r.resources.size(); ++i) if (r.resources[i].id == part.other) resource_ = int(i);
    const double seconds = std::clamp(std::max({8.0, part.seconds + 4, part.trigger == "pulse" || part.effect == "train" ? part.every * 2 + 3 : 0.0}), 8.0, 60.0);
    ticks_ = uint32_t(std::lround(seconds * sim_->tickRate()));

    const auto patrol = [&](const Body& b, uint8_t player) { order(kCmdPatrol, b.e, kNullEntity, {b.start.x, Real{}, b.start.z + Real::fromInt(3)}, 0, player); };
    if (shows_ == "foe.walked") patrol(foe_, 2);
    if (shows_ == "ally.walked") patrol(ally_, 1);
    if (shows_ == "self.walked") patrol(self_, 1);
    // an order that names the target would follow it unseen, so the hunter of an invisible unit looks for it by itself
    if (blows) order(kCmdAttack, foe_.e, part.effect == "invisible" ? kNullEntity : begins(shows_, "self") ? self_.e : ally_.e, self_.start, 0, 2);
    if (fights) order(kCmdAttack, self_.e, foe_.e, {});
    if (helped) order(kCmdAttack, ally_.e, foe_.e, {});
}

void MechanicStage::order(uint16_t type, Entity unit, Entity target, Vec3 point, int64_t param, uint8_t player) {
    Command c;
    c.type = type; c.units = {unit}; c.target = target; c.point = point; c.param = param; c.player = player; c.tick = sim_->tick();
    if (target.valid()) c.point = sim_->world().get<Transform>(target).pos;
    sim_->inject(c);
}
void MechanicStage::follow(Body& b, uint8_t owner) {
    const World& w = sim_->world();
    if (!b.e.valid() || !w.alive(b.e)) { if (b.e.valid() && b.hp > 0) { b.lost += b.hp; b.hp = 0; } return; }
    const Vec3 p = w.tryGetConst<Transform>(b.e)->pos;
    b.walked += dist(p, b.last); b.last = p;
    b.thrown = std::max(b.thrown, dist(p, b.start));
    const double hp = w.tryGetConst<Unit>(b.e)->hp.toDouble();
    if (hp < b.hp) b.lost += b.hp - hp;
    b.hp = hp;
    if (w.tryGetConst<Owner>(b.e)->player != owner) b.joined = true;
}
void MechanicStage::step() {
    const uint32_t tick = sim_->tick(), rate = sim_->tickRate();
    World& w = sim_->world();
    if (part_.trigger == "cast" && ability_ >= 0 && w.alive(self_.e) && tick >= rate / 2 && (tick - rate / 2) % std::max<uint32_t>(1, uint32_t(part_.every * rate) + 2) == 0) {
        const Entity target = foe_.e.valid() && w.alive(foe_.e) && begins(shows_, "foe") ? foe_.e : kNullEntity;
        const Vec3 here = w.get<Transform>(self_.e).pos;
        order(kCmdAbility, self_.e, target, part_.effect == "blink" ? Vec3{here.x - at(std::min(part_.range, 8.0) * .8, 0).x, here.y, here.z} : here, ability_);
    }
    if (part_.trigger == "death" && tick == rate && w.alive(self_.e)) w.get<Unit>(self_.e).hp = Real{};
    sim_->step();
    follow(self_, 1); follow(foe_, 2); follow(ally_, 1);
    int mine = 0;
    w.each<Unit, Owner>([&](Entity, Unit& u, Owner& o) { mine += o.player == 1 && u.hp > Real{}; });
    mine_ = std::max(mine_, mine);
}
double MechanicStage::measure(const std::string& name) const {
    const size_t dot = name.find('.');
    if (dot != std::string::npos) {
        const Body& b = begins(name, "foe") ? foe_ : begins(name, "ally") ? ally_ : self_;
        const std::string what = name.substr(dot + 1);
        return what == "walked" ? b.walked : what == "thrown" ? b.thrown : what == "hp" ? b.hp : what == "lost" ? b.lost : what == "joined" ? double(b.joined) : throw std::runtime_error("mechanic trial: no measure '" + name + "'");
    }
    World& w = sim_->world();
    if (name == "mine") return mine_;
    if (name == "stock") return resource_ < 0 ? 0 : sideEconomy(w, 1).stock[size_t(resource_)].toDouble();
    throw std::runtime_error("mechanic trial: no measure '" + name + "'");
}

Json mechanicTrial(const Json& rules, const playtest::MechanicPlan& plan, uint64_t seed) {
    static const std::map<std::string, std::string> says = {
        {"walked", "metres walked"}, {"thrown", "metres from its place"}, {"hp", "health at the end"}, {"lost", "health lost"}, {"joined", "changed sides"}, {"mine", "own units at most"}, {"stock", "stock"}};
    Json out = Json::object(), list = Json::array();
    bool passed = true;
    for (size_t i = 0; i < plan.parts.size(); ++i) {
        const auto& p = plan.parts[i];
        auto others = plan.parts;
        others.erase(others.begin() + std::ptrdiff_t(i));
        const auto sign = playtest::mechanicSign(p);
        const auto play = [&](const Json& r) { MechanicStage s(r, p, seed); while (!s.done()) s.step(); return s.measure(sign.measure); };
        const double with = play(plan.rules), without = play(others.empty() ? rules : playtest::planMechanic(rules, others).rules);
        const double margin = std::max(.05, std::abs(without) * .02);
        const bool pass = sign.more ? with > without + margin : with < without - margin;
        passed &= pass;
        Json j = Json::object(), s = Json::array(), c = Json::array();
        for (auto& x : playtest::mechanicSystems(p)) s.push(Json::string(x));
        for (auto& x : playtest::mechanicComponents(p)) c.push(Json::string(x));
        j.set("part", playtest::mechanicPartJson(p)); j.set("systems", std::move(s)); j.set("components", std::move(c));
        j.set("measure", Json::string(sign.measure)); j.set("expected", Json::string(sign.more ? "more" : "less"));
        j.set("with", Json::number(with, 2)); j.set("without", Json::number(without, 2)); j.set("pass", Json::fromBool(pass));
        const size_t dot = sign.measure.find('.');
        char line[240];
        std::snprintf(line, sizeof line, "%s of %s, %s %s: %.1f without, %.1f with", p.effect.c_str(), p.type.c_str(),
            dot == std::string::npos ? "" : sign.measure.substr(0, dot).c_str(), says.at(dot == std::string::npos ? sign.measure : sign.measure.substr(dot + 1)).c_str(), without, with);
        j.set("text", Json::string(line));
        list.push(std::move(j));
    }
    out.set("passed", Json::fromBool(passed)); out.set("parts", std::move(list));
    return out;
}

} // namespace aiverse::game
