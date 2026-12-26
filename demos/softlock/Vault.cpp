// GPU-TWIN: exempt — one hero on one small map, driven by the engine's own simulation.
#include "Vault.h"
#include <algorithm>
#include <cmath>

namespace aiverse::softlockdemo {
using namespace game;
namespace {
const std::vector<std::string> kRows{
    "####################",
    "#....#######...#####",
    "#....#######...#...#",
    "#..............#...#",
    "#....#######.......#",
    "#....#######...#...#",
    "##.#########...#...#",
    "##...###############",
    "####################"};
const char* const kRules = R"({
  "ai": {"controller": "scripted"}, "victory": {"mode": "survive", "seconds": 90000}, "fogOfWar": {"mode": "none"},
  "types": {"hero": {"name": "Hero", "hero": true, "health": {"max": 100}, "move": {"speed": 3}, "sight": 8},
            "door": {"name": "Door", "structure": {"footprint": [1, 1]}, "health": {"max": 100, "invulnerable": true}}}})";
const Json& nothing() { static const Json none; return none; }

Json area(Cell c, int w = 1) {
    Json a = Json::array();
    for (int v : {c.x, c.z, w, 1}) a.push(Json::number(int64_t(v)));
    return a;
}
Entity find(const Simulation& sim, const char* type) {
    Entity found;
    sim.world().eachExistingConst<Unit>([&](Entity e, const Unit& u) { if (sim.module().getIf<GameCore>()->rules().types[u.type].id == type) found = e; });
    return found;
}
double variable(const Simulation& sim, const char* name) {
    const auto& vars = triggerState(sim.world()).vars;
    const auto it = vars.find(name);
    return it == vars.end() ? 0 : it->second.toDouble();
}
} // namespace

Json Vault::map() const {
    Json m = Json::parse(R"({"name": "Vault", "players": [{"name": "Explorer", "team": 1}],
      "entities": [{"type": "hero", "owner": 1, "pos": [2.5, 3.5]}, {"type": "door", "owner": 0, "pos": [15.5, 4.5]}],
      "triggers": [
        {"id": "key", "once": true, "event": {"type": "enterArea", "area": "key"}, "actions": [{"type": "setVariable", "name": "key", "value": 1}]},
        {"id": "grille", "once": true, "event": {"type": "enterArea", "area": "trap"}, "actions": [{"type": "spawn", "unit": "door", "player": "neutral", "at": [7.5, 3.5]}]},
        {"id": "vault", "once": true, "event": {"type": "enterArea", "area": "altar"}, "conditions": [{"type": "variable", "name": "key", ">=": 1}],
         "actions": [{"type": "remove", "kind": "structure", "player": "neutral", "area": "doorway"}]},
        {"id": "treasure", "event": {"type": "enterArea", "area": "treasure"}, "actions": [{"type": "victory"}]}]})");
    Json size = Json::array(), rows = Json::array(), terrain = Json::object(), areas = Json::object();
    size.push(Json::number(int64_t(kWidth))); size.push(Json::number(int64_t(kHeight)));
    for (const auto& r : rows_) rows.push(Json::string(r));
    terrain.set("rows", rows);
    areas.set("key", area(key())); areas.set("trap", area(kTrap)); areas.set("altar", area(kAltar));
    areas.set("doorway", area(kVaultDoor)); areas.set("treasure", area({17, 4})); areas.set("lever", area(kLever)); areas.set("grille", area(kGrille));
    m.set("size", size); m.set("terrain", terrain); m.set("areas", areas);
    if (fixed(PatientGrille)) m.find("triggers")->itemsMut()[1].set("conditions", Json::parse(R"([{"type": "variable", "name": "key", ">=": 1}])"));
    if (fixed(Lever)) m.find("triggers")->push(Json::parse(R"({"id": "lever", "event": {"type": "enterArea", "area": "lever"}, "actions": [
        {"type": "setVariable", "name": "lever", "value": 1}, {"type": "remove", "kind": "structure", "player": "neutral", "area": "grille"}]})"));
    return m;
}
void Vault::start() {
    sim_ = std::make_unique<Simulation>(SimConfig{}, std::make_unique<GameCore>());
    sim_->setup(Json::parse(kRules), map());
    hero_ = find(*sim_, "hero");
    trail_.clear();
    walking_ = false;
    next_ = 0;
    clock_ = 0;
    heading_ = 1.57f;
}
void Vault::rebuild() {
    if (rows_.empty()) rows_ = kRows;
    start();
    model_ = softlockModel(*sim_, *sim_->module().getIf<GameCore>(), map());
    result_ = playtest::checkSoftlock(model_.map);
    report_ = softlockReport(model_, result_);
}
void Vault::fix(Fix f, bool on) { fixes_[size_t(f)] = on; rebuild(); }
void Vault::reset() { fixes_ = {}; rows_.clear(); rebuild(); }

bool Vault::edit(Cell c) {
    if (c.x < 1 || c.z < 1 || c.x >= kWidth - 1 || c.z >= kHeight - 1) return false;
    for (Cell used : {Cell{2, 3}, Cell{3, 7}, Cell{13, 1}, kLever, kGrille, kTrap, kAltar, kVaultDoor, Cell{17, 4}}) if (c == used) return false;
    char& cell = rows_[size_t(c.z)][size_t(c.x)];
    cell = cell == '#' ? '.' : '#';
    rebuild();
    return true;
}
std::vector<std::string> Vault::steps() const {
    const Json& way = status() == "stuck" ? report_["findings"][0]["steps"] : status() == "safe" ? report_["solution"] : nothing();
    std::vector<std::string> out;
    for (const auto& s : way.items()) if (s.has("what")) out.push_back(s.getStr("what"));
    return out;
}
std::vector<Cell> Vault::trapped() const {
    std::vector<Cell> out;
    if (!result_.findings.empty()) for (int c : result_.findings[0].area) out.push_back({c % kWidth, c / kWidth});
    return out;
}

void Vault::order(float x, float z) {
    Command c;
    c.type = kCmdMove; c.player = 1; c.units = {hero_};
    c.point = {Real::fromRatio(int(x * 100), 100), Real{}, Real::fromRatio(int(z * 100), 100)};
    sim_->submit(c);
}
void Vault::walk() {
    start();
    way_.clear();
    const Json& way = status() == "stuck" ? report_["findings"][0]["steps"] : status() == "safe" ? report_["solution"] : nothing();
    for (const auto& s : way.items()) if (s.getStr("do") != "start") way_.push_back({int(s["at"][0].toDouble()), int(s["at"][1].toDouble())});
    if (way_.empty()) return;
    if (status() == "stuck") way_.push_back({3, 7});     // locked in, the hero still tries to go back for the key
    walking_ = true;
    idle_ = nudges_ = 0;
    order(float(way_[0].x) + .5f, float(way_[0].z) + .5f);
}
void Vault::update(double seconds) {
    if (!walking_) return;
    const double tick = 1.0 / sim_->tickRate();
    for (clock_ += std::min(seconds, .25); walking_ && clock_ >= tick; clock_ -= tick) {
        const Spot before = hero();
        sim_->step();
        const Spot now = hero();
        const float dx = now.x - before.x, dz = now.z - before.z, moved = std::hypot(dx, dz);
        if (moved > .01f) heading_ = std::atan2(dx, dz);
        if (trail_.empty() || std::hypot(now.x - trail_.back().x, now.z - trail_.back().z) > .4f) trail_.push_back(now);
        idle_ = moved < .001f ? idle_ + 1 : 0;
        const Cell to = way_[next_];
        const float gx = float(to.x) + .5f - now.x, gz = float(to.z) + .5f - now.z, far = std::hypot(gx, gz);
        if (sim_->result()) walking_ = false;
        else if (int(now.x) == to.x && int(now.z) == to.z && idle_ > 2) {
            nudges_ = idle_ = 0;
            if (++next_ == way_.size()) { walking_ = false; break; }
            order(float(way_[next_].x) + .5f, float(way_[next_].z) + .5f);
        } else if (idle_ > 8) {                          // a mover settles a little short of its order: one more step past the point
            if (far > 1.5f || ++nudges_ > 4) { walking_ = false; break; }
            order(now.x + gx + gx / far, now.z + gz + gz / far);
            idle_ = 0;
        }
    }
}
Spot Vault::hero() const {
    const auto p = sim_->world().tryGetConst<Transform>(hero_)->pos;
    return {float(p.x.toDouble()), float(p.z.toDouble())};
}
bool Vault::door(Cell c) const {
    bool found = false;
    static_cast<const Simulation&>(*sim_).world().eachExistingConst<Footprint>([&](Entity, const Footprint& f) { found |= f.x == c.x && f.y == c.z; });
    return found;
}
bool Vault::hasKey() const { return variable(*sim_, "key") >= 1; }
bool Vault::leverPulled() const { return variable(*sim_, "lever") >= 1; }
} // namespace aiverse::softlockdemo
