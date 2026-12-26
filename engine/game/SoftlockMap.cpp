// GameCore map -> softlock model, report and frames (SoftlockMap.h, docs/softlock-check.md).
// GPU-TWIN: exempt — an on-demand authoring check that reads a map once; no per-tick work.
#include "SoftlockMap.h"
#include <algorithm>
#include <cmath>
#include <map>
#include <set>
#include <stdexcept>
#include "GameCore.h"
#include "MapZone.h"
#include "engine/playtest/Playtest.h"

namespace aiverse::game {
namespace {
using playtest::SoftlockAction;
using playtest::SoftlockCmp;
using playtest::SoftlockNeed;
using When = SoftlockAction::When;

SoftlockCmp cmpOf(TrigCmp c) {
    switch (c) {
        case TrigCmp::Ge: return SoftlockCmp::Ge; case TrigCmp::Gt: return SoftlockCmp::Gt; case TrigCmp::Le: return SoftlockCmp::Le;
        case TrigCmp::Lt: return SoftlockCmp::Lt; case TrigCmp::Eq: return SoftlockCmp::Eq; case TrigCmp::Ne: return SoftlockCmp::Ne;
    }
    return SoftlockCmp::Ge;
}
SoftlockCmp opposite(SoftlockCmp c) {
    switch (c) {
        case SoftlockCmp::Ge: return SoftlockCmp::Lt; case SoftlockCmp::Gt: return SoftlockCmp::Le; case SoftlockCmp::Le: return SoftlockCmp::Gt;
        case SoftlockCmp::Lt: return SoftlockCmp::Ge; case SoftlockCmp::Eq: return SoftlockCmp::Ne; case SoftlockCmp::Ne: return SoftlockCmp::Eq;
    }
    return c;
}
std::string cmpText(SoftlockCmp c) {
    static const char* const names[] = {">=", ">", "<=", "<", "==", "!="};
    return names[size_t(c)];
}
bool whole(Real v) { return Real::fromInt(int(v.floorInt())) == v; }

class Builder {
public:
    Builder(Simulation& sim, GameCore& core, const Json& map, const SoftlockMapOptions& o) : sim_(sim), core_(core), json_(map), o_(o), w_(static_cast<const Simulation&>(sim).world()), grid_(core.state(sim).grid) {}

    SoftlockModel build() {
        choosePlayer();
        collectStructures();
        m_.map.cells = grid_.w * grid_.h;
        convertTriggers();
        convertBlock();
        finishGrid();
        checkCoverage();
        return std::move(m_);
    }

private:
    struct Solid { int x, y, w, h; uint16_t type; uint8_t owner; Vec3 pos; std::set<int> opens; };   // a structure on the grid

    const Rules& rules() const { return core_.rules(); }
    void miss(const std::string& s) { if (std::find(m_.notModelled.begin(), m_.notModelled.end(), s) == m_.notModelled.end()) m_.notModelled.push_back(s); }
    void assume(const std::string& s) { if (std::find(m_.assumptions.begin(), m_.assumptions.end(), s) == m_.assumptions.end()) m_.assumptions.push_back(s); }

    int cellAt(Vec3 p) const { return grid_.cellOf(p); }

    // ------------------------------------------------------------------ who explores
    void choosePlayer() {
        if (o_.player < 0 || (o_.player && !sim_.player(uint8_t(o_.player)))) throw std::runtime_error("player: no such slot");
        int wanted = -1;
        if (!o_.unit.empty() && (wanted = rules().findType(o_.unit)) < 0) throw std::runtime_error("unit: unknown type '" + o_.unit + "'");
        std::map<uint8_t, std::pair<int, Vec3>> first;      // slot -> its explorer
        w_.eachExistingConst<Unit>([&](Entity e, const Unit& u) {
            const auto* own = w_.tryGetConst<Owner>(e);
            const auto* at = w_.tryGetConst<Transform>(e);
            const auto& t = rules().types[u.type];
            if (!own || !at || own->player == 0 || own->player == kHostileNeutral || t.structure || t.speed <= Real{}) return;
            movable_[own->player].push_back(u.type);
            if (wanted >= 0 && int(u.type) != wanted) return;
            auto it = first.find(own->player);
            if (it == first.end()) first[own->player] = {int(u.type), at->pos};
            else if (t.hero && !rules().types[size_t(it->second.first)].hero) it->second = {int(u.type), at->pos};
        });
        slot_ = o_.player;
        if (!slot_) for (auto& p : sim_.players()) if (first.count(p.slot)) { slot_ = p.slot; break; }
        if (!slot_ && !sim_.players().empty()) slot_ = (*sim_.players().begin()).slot;
        if (!slot_) throw std::runtime_error("the map has no players");
        m_.player = slot_;
        Vec3 pos{};
        bool placed = false;
        if (auto it = first.find(uint8_t(slot_)); it != first.end()) {
            type_ = it->second.first; pos = it->second.second; placed = true;
            m_.unit = rules().types[size_t(type_)].id;
            layer_ = rules().types[size_t(type_)].pathLayer;
            armed_ = !rules().types[size_t(type_)].weapons.empty();
        } else if (wanted >= 0) throw std::runtime_error("unit: player " + std::to_string(slot_) + " has no '" + o_.unit + "' on the map");
        if (!placed) w_.eachExistingConst<Unit>([&](Entity e, const Unit&) {
            const auto* own = w_.tryGetConst<Owner>(e);
            const auto* at = w_.tryGetConst<Transform>(e);
            if (!placed && own && at && own->player == slot_) { pos = at->pos; placed = true; }
        });
        if (!placed) if (const Json& s = json_["players"][size_t(slot_ - 1)]["start"]; s.isArray() && s.size() >= 2) { pos = {s[0].fx(), Real{}, s[1].fx()}; placed = true; }
        if (!placed) throw std::runtime_error("player " + std::to_string(slot_) + " has no object and no start point on the map");
        startPos_ = pos;
        if (type_ < 0) assume("Player " + std::to_string(slot_) + " starts without a movable object: ground movement from its start point is checked.");
        else if (movable_[uint8_t(slot_)].size() > 1) assume("The player's objects move together, as one '" + m_.unit + "'.");
    }

    bool friendlyGate(uint16_t type, uint8_t owner) const {
        const auto g = rules().types[type].mech.gate;
        return g && (owner == slot_ || (g & 2 && owner && owner != kHostileNeutral && sim_.allied(owner, uint8_t(slot_))));
    }
    void collectStructures() {
        w_.eachExistingConst<Footprint>([&](Entity e, const Footprint& f) {
            const auto* u = w_.tryGetConst<Unit>(e);
            const auto* own = w_.tryGetConst<Owner>(e);
            const auto* at = w_.tryGetConst<Transform>(e);
            if (!u || !at) return;
            solids_.push_back({f.x, f.y, f.w, f.h, u->type, own ? own->player : uint8_t(0), at->pos, {}});
        });
    }

    // ------------------------------------------------------------------ triggers
    std::vector<uint8_t> players(const TrigPlayer& p, uint8_t triggering) {
        if (p.rel == 4) return {uint8_t(p.slot)};
        if (p.rel == 5) return {kHostileNeutral};
        if (p.rel == 0) return triggering ? std::vector<uint8_t>{triggering} : std::vector<uint8_t>{};
        std::vector<uint8_t> out;
        for (auto& i : sim_.players()) if (matches(p, i.slot, triggering)) out.push_back(i.slot);
        return out;
    }
    bool matches(const TrigPlayer& p, uint8_t slot, uint8_t triggering) {
        switch (p.rel) {
            case 0: return triggering == 0 || slot == triggering;
            case 1: return slot != 0;
            case 2: return triggering != 0 && core_.hostile(sim_, triggering, slot);
            case 3: return slot == triggering || (slot && slot != kHostileNeutral && triggering && triggering != kHostileNeutral && sim_.allied(slot, triggering));
            case 4: return slot == uint8_t(p.slot);
            case 5: return slot == kHostileNeutral;
        }
        return false;
    }
    std::vector<int> cellsOf(const TrigArea& a) const {
        std::vector<int> out;
        if (grid_.sphere()) {
            for (int c = 0; c < grid_.w * grid_.h; ++c) if (a.contains(grid_.centerOf(c))) out.push_back(c);
            return out;
        }
        const int x0 = std::max(0, int(a.x.floorInt())), y0 = std::max(0, int(a.z.floorInt()));
        const int x1 = std::min(grid_.w - 1, int((a.x + a.w).floorInt())), y1 = std::min(grid_.h - 1, int((a.z + a.h).floorInt()));
        for (int y = y0; y <= y1; ++y) for (int x = x0; x <= x1; ++x) if (a.contains(grid_.cellCenter(x, y))) out.push_back(grid_.index(x, y));
        if (out.empty()) if (int c = cellAt({a.x + a.w / 2, Real{}, a.z + a.h / 2}); c >= 0) out.push_back(c);
        return out;
    }
    int var(const std::string& name, Real initial = {}, bool stock = false) {
        auto [it, fresh] = vars_.emplace(name, int(m_.map.vars.size()));
        if (fresh) m_.map.vars.push_back({name, int64_t(initial.floorInt()), stock});
        return it->second;
    }
    int variable(const std::string& name) {
        const auto& v = triggerState(w_).vars;
        const auto it = v.find(name);
        return var(name, it == v.end() ? Real{} : it->second);
    }
    int stock(int16_t res) {
        assume("Only what triggers give or take changes the stock of " + rules().resources[size_t(res)].id + "; gathering and trading are not counted.");
        const auto& economy = sideEconomy(w_, size_t(slot_));
        return var("resource " + rules().resources[size_t(res)].id, size_t(res) < economy.stock.size() ? economy.stock[size_t(res)] : Real{}, true);
    }
    int triggerSwitch(size_t i) { return var("trigger " + set_->defs[i].id, set_->defs[i].enabled ? Real::fromInt(1) : Real{}); }

    // Conditions to needs. False: the check cannot decide this condition.
    bool convert(const TrigCondition& c, uint8_t triggering, SoftlockAction& a, bool& chance, bool& never) {
        const auto constant = [&](bool holds) { if (holds == c.negate) never = true; return true; };
        const auto need = [&](int v) {
            SoftlockCmp op = cmpOf(c.cmp);
            a.needs.push_back({v, c.negate ? opposite(op) : op, int64_t(c.value.floorInt())});
            return true;
        };
        switch (c.kind) {
            case TrigCondition::Variable: return whole(c.value) && need(variable(c.name));
            case TrigCondition::Resource: {
                const auto who = players(c.player, triggering);
                return whole(c.value) && who == std::vector<uint8_t>{uint8_t(slot_)} && need(stock(c.index));
            }
            case TrigCondition::Random: chance = true; return true;
            case TrigCondition::Time: assume("Conditions on match time are taken as met: the player can wait."); return true;
            case TrigCondition::Alive: {
                const auto who = players(c.player, triggering);
                return who == std::vector<uint8_t>{uint8_t(slot_)} && constant(true);
            }
            case TrigCondition::Count: {   // the player's own party, which the check moves as a whole
                if (c.negate || !matches(c.player, uint8_t(slot_), triggering) || c.filter.structures) return false;
                int64_t n = 0;
                for (uint16_t t : movable_[uint8_t(slot_)]) n += c.filter.matches(rules(), t);
                return (c.cmp == TrigCmp::Ge || c.cmp == TrigCmp::Gt) && (c.cmp == TrigCmp::Ge ? Real::fromInt(int(n)) >= c.value : Real::fromInt(int(n)) > c.value);
            }
            default: return false;
        }
    }
    static const char* eventName(TrigEvent e) {
        static const char* const names[] = {"start", "time", "every", "enterArea", "leaveArea", "unitDied", "built", "trained", "researched", "captured",
                                            "resource", "variable", "wave", "regionClaimed", "playerDefeated", "ability", "levelUp"};
        return names[size_t(e)];
    }
    // Structures an action's filter hits now, or that another trigger may put there later.
    template <class F> void eachTarget(const TrigAction& a, uint8_t triggering, F&& f) {
        const auto who = players(a.player, triggering);
        const auto hit = [&](uint16_t type, uint8_t owner, Vec3 pos) {
            return a.filter.matches(rules(), type) && std::find(who.begin(), who.end(), owner) != who.end() && (a.area < 0 || set_->areas[size_t(a.area)].contains(pos));
        };
        for (size_t i = 0; i < solids_.size(); ++i) if (hit(solids_[i].type, solids_[i].owner, solids_[i].pos)) f(int(i));
    }
    // What the trigger does; true when any of it can change where the player gets.
    bool effects(size_t index, const TriggerDef& d, uint8_t triggering, SoftlockAction& a, std::string& problem) {
        bool matters = false;
        for (size_t k = 0; k < d.actions.size(); ++k) {
            const auto& x = d.actions[k];
            const auto who = players(x.player, triggering);
            const bool me = std::find(who.begin(), who.end(), uint8_t(slot_)) != who.end();
            const auto change = [&](int v, bool add, Real value) { a.effects.push_back({v, add, int64_t(value.floorInt())}); if (!whole(value)) problem = "uses fractional amounts"; matters = true; };
            switch (x.kind) {
                case TrigAction::SetVariable: change(variable(x.name), false, x.amount); break;
                case TrigAction::AddVariable: change(variable(x.name), true, x.amount); break;
                case TrigAction::Give: if (me) change(stock(x.index), true, x.amount); break;
                case TrigAction::Take: if (me) change(stock(x.index), true, -x.amount); break;
                case TrigAction::SetResource: if (me) change(stock(x.index), false, x.amount); break;
                case TrigAction::EnableTrigger: case TrigAction::DisableTrigger:
                    if (int t = set_->findTrigger(x.name); t >= 0) change(triggerSwitch(size_t(t)), false, x.kind == TrigAction::EnableTrigger ? Real::fromInt(1) : Real{});
                    break;
                case TrigAction::Kill: case TrigAction::Remove:
                    if (x.triggeringUnit) { if (triggering == slot_) { a.lose = true; matters = true; } break; }
                    eachTarget(x, triggering, [&](int s) { opened_[int(index)].insert(s); matters = true; });
                    if (me && type_ >= 0 && x.area < 0 && x.filter.matches(rules(), uint16_t(type_))) { a.lose = true; matters = true; }
                    break;
                case TrigAction::Spawn:
                    if (x.type != kNoType && rules().types[x.type].structure && rules().types[x.type].footprintW > 0) {
                        if (auto it = spawned_.find({index, k}); it != spawned_.end()) { closed_[int(index)].insert(it->second); matters = true; }
                        else problem = "puts a structure where the player stands";
                    }
                    break;
                case TrigAction::Victory: if (!who.empty() && (who[0] == slot_ || sim_.allied(who[0], uint8_t(slot_)))) { a.goal = true; matters = true; } else if (!who.empty()) { a.lose = true; matters = true; } break;
                case TrigAction::Defeat: if (me) { a.lose = true; matters = true; } break;
                case TrigAction::EndMission: (x.op == "victory" ? a.goal : a.lose) = true; matters = true; break;
                case TrigAction::Script: problem = "calls the script function '" + x.name + "'"; matters = true; break;
                case TrigAction::SetOwner:
                    for (auto& s : solids_) if (rules().types[s.type].mech.gate && x.filter.matches(rules(), s.type) && (x.area < 0 || set_->areas[size_t(x.area)].contains(s.pos))) { problem = "changes the owner of a gate"; matters = true; }
                    break;
                case TrigAction::Damage:
                    eachTarget(x, triggering, [&](int) { problem = "damages structures that block the way"; matters = true; });
                    break;
                default: break;      // messages, camera, buffs, orders: no effect on where the player can go
            }
        }
        return matters;
    }
    void convertTriggers() {
        set_ = &core_.triggers();
        const auto& defs = set_->defs;
        std::set<std::string> switched;
        for (auto& d : defs) for (auto& a : d.actions) if (a.kind == TrigAction::EnableTrigger || a.kind == TrigAction::DisableTrigger) switched.insert(a.name);
        // structures that triggers build are gates that start open
        for (size_t i = 0; i < defs.size(); ++i) for (size_t k = 0; k < defs[i].actions.size(); ++k) {
            const auto& a = defs[i].actions[k];
            if (a.kind != TrigAction::Spawn || a.type == kNoType || (!a.hasAt && a.area < 0) || grid_.sphere()) continue;
            const auto& t = rules().types[a.type];
            if (!t.structure || t.footprintW <= 0) continue;
            Vec3 at = a.at;
            if (!a.hasAt) { const auto& r = set_->areas[size_t(a.area)]; at = {r.x + r.w / 2, Real{}, r.z + r.h / 2}; }
            const auto who = players(a.player, uint8_t(slot_));
            int x = 0, y = 0;
            GameCore::footprintAt(t, at, x, y);
            spawned_[{i, k}] = int(solids_.size());
            solids_.push_back({x, y, t.footprintW, t.footprintH, a.type, who.empty() ? uint8_t(0) : who[0], at, {}});
        }
        for (size_t i = 0; i < defs.size(); ++i) {
            const auto& d = defs[i];
            if (!d.enabled && !switched.count(d.id)) continue;
            const bool global = d.event == TrigEvent::Start || d.event == TrigEvent::Time || d.event == TrigEvent::Every || d.event == TrigEvent::Variable;
            const uint8_t triggering = global && !d.forEachPlayer ? uint8_t(0) : uint8_t(slot_);
            SoftlockAction a;
            a.name = d.id;
            a.once = d.once;
            std::string problem;
            opened_.erase(int(i)); closed_.erase(int(i));
            if (!effects(i, d, triggering, a, problem)) continue;
            bool chance = false, never = false, mine = true;
            for (auto& c : d.conditions) if (!convert(c, triggering, a, chance, never) && problem.empty()) problem = "has a condition the check cannot decide";
            if (switched.count(d.id)) a.needs.push_back({triggerSwitch(i), SoftlockCmp::Ge, 1});
            std::vector<std::pair<int, std::vector<int>>> places;    // one action per place (unitDied: per victim)
            switch (d.event) {
                case TrigEvent::Start: a.when = When::Start; break;
                case TrigEvent::Time: a.once = true; break;                              // can happen at any moment
                case TrigEvent::Every: break;
                case TrigEvent::EnterArea: case TrigEvent::LeaveArea: {
                    mine = matches(d.player, uint8_t(slot_), uint8_t(slot_));
                    if (mine && type_ >= 0) { const auto& own = movable_[uint8_t(slot_)]; mine = std::any_of(own.begin(), own.end(), [&](uint16_t t) { return d.filter.matches(rules(), t); }); }
                    a.cells = cellsOf(set_->areas[size_t(d.area)]);
                    if (d.event == TrigEvent::EnterArea && !chance) a.when = When::Enter;
                    break;
                }
                case TrigEvent::Variable:
                    a.when = When::Rise; a.rise = {variable(d.name), cmpOf(d.cmp), int64_t(d.value.floorInt())};
                    if (!whole(d.value) && problem.empty()) problem = "compares with a fraction";
                    break;
                case TrigEvent::Resource:
                    mine = matches(d.player, uint8_t(slot_), uint8_t(slot_));
                    if (mine) { a.when = When::Rise; a.rise = {stock(d.index), cmpOf(d.cmp), int64_t(d.value.floorInt())}; }
                    break;
                case TrigEvent::UnitDied: {
                    w_.eachExistingConst<Unit>([&](Entity e, const Unit& u) {
                        const auto* own = w_.tryGetConst<Owner>(e);
                        const auto* at = w_.tryGetConst<Transform>(e);
                        const auto& t = rules().types[u.type];
                        if (!own || !at || t.invulnerable || !d.filter.matches(rules(), u.type) || !matches(d.player, own->player, own->player)) return;
                        if (!core_.hostile(sim_, uint8_t(slot_), own->player)) return;
                        if (d.area >= 0 && !set_->areas[size_t(d.area)].contains(at->pos)) return;
                        std::vector<int> near;
                        const int c = cellAt(at->pos);
                        for (int dy = -2; dy <= 2; ++dy) for (int dx = -2; dx <= 2; ++dx) if (int n = grid_.offsetCell(c, dx, dy); n >= 0) near.push_back(n);
                        std::sort(near.begin(), near.end());
                        near.erase(std::unique(near.begin(), near.end()), near.end());
                        places.push_back({int(places.size()), std::move(near)});
                    });
                    if (places.empty() || !armed_) { if (problem.empty()) problem = armed_ ? "waits for the death of an object that is not on the map yet" : "waits for a kill, and the player has no weapon"; break; }
                    assume("The player wins every fight that a trigger waits for.");
                    break;
                }
                default: if (problem.empty()) problem = std::string("waits for the event '") + eventName(d.event) + "'"; break;
            }
            if (!mine || never) continue;
            if (!problem.empty()) { miss("Trigger '" + d.id + "' " + problem + "."); opened_.erase(int(i)); continue; }
            const auto put = [&](const SoftlockAction& act) {
                const int id = int(m_.map.actions.size());
                m_.map.actions.push_back(act);
                for (int s : opened_[int(i)]) solids_[size_t(s)].opens.insert(id);
                for (int s : closed_[int(i)]) closers_[s].insert(id);
            };
            if (places.empty()) { put(a); continue; }
            const bool single = d.once;
            const int fired = single && places.size() > 1 ? var("fired " + d.id) : -1;
            for (auto& [n, cells] : places) {
                SoftlockAction b = a;
                b.cells = cells;
                b.once = true;
                if (fired >= 0) { b.needs.push_back({fired, SoftlockCmp::Lt, 1}); b.effects.push_back({fired, false, 1}); }
                if (places.size() > 1) b.name += " #" + std::to_string(n + 1);
                put(b);
            }
        }
    }

    // ------------------------------------------------------------------ map block "softlock"
    [[noreturn]] static void fail(const std::string& path, const std::string& what) { throw std::runtime_error("softlock" + path + ": " + what); }
    static void keys(const Json& j, const std::string& path, std::initializer_list<const char*> allowed) {
        if (!j.isObject()) fail(path, "expected an object");
        for (auto& [k, v] : j.members()) if (std::none_of(allowed.begin(), allowed.end(), [&](const char* a) { return k == a; })) fail(path, "unknown key '" + k + "'");
    }
    std::vector<int> place(const Json& j, const std::string& path) const {    // "area name", [x, z] or [x, z, w, h]
        if (j.isString()) {
            const int i = set_->findArea(j.str());
            if (i < 0) fail(path, "unknown area '" + j.str() + "'");
            return cellsOf(set_->areas[size_t(i)]);
        }
        if (!j.isArray() || (j.size() != 2 && j.size() != 4)) fail(path, "expected an area name, [x, z] or [x, z, width, height]");
        for (auto& n : j.items()) if (!n.isNumber()) fail(path, "expected numbers");
        if (j.size() == 4) return cellsOf({j[0].fx(), j[1].fx(), j[2].fx(), j[3].fx()});
        const int c = cellAt({j[0].fx(), Real{}, j[1].fx()});
        if (c < 0) fail(path, "outside the map");
        return {c};
    }
    void amounts(const Json& j, const std::string& path, const std::function<void(int, int64_t)>& f) {
        if (j.isNull()) return;
        if (!j.isObject()) fail(path, "expected {\"name\": count}");
        for (auto& [k, v] : j.members()) {
            if (!v.isNumber() || v.toDouble() != std::floor(v.toDouble()) || v.toDouble() < 0 || v.toDouble() > 1000) fail(path + "." + k, "expected a whole number 0..1000");
            f(variable(k), v.integer());
        }
    }
    std::vector<int> gateList(const Json& j, const std::string& path) const {
        std::vector<int> out;
        if (j.isNull()) return out;
        const auto one = [&](const Json& n) {
            auto it = gateIds_.find(n.str(""));
            if (it == gateIds_.end()) fail(path, "unknown gate '" + n.str("") + "'");
            out.push_back(it->second);
        };
        if (j.isArray()) for (auto& n : j.items()) one(n); else one(j);
        return out;
    }
    void convertBlock() {
        const Json& b = json_["softlock"];
        if (b.isNull()) return;
        keys(b, "", {"start", "goals", "gates", "links", "actions", "comment"});
        for (const char* k : {"goals", "gates", "links", "actions"}) if (!b[k].isNull() && !b[k].isArray()) fail(std::string(".") + k, "expected an array");
        if (b.has("start")) { blockStart_ = place(b["start"], ".start"); }
        for (size_t i = 0; i < b["gates"].size(); ++i) {
            const Json& g = b["gates"][i];
            const std::string at = ".gates[" + std::to_string(i) + "]";
            keys(g, at, {"id", "area", "open"});
            if (g.getStr("id").empty() || gateIds_.count(g.getStr("id"))) fail(at + ".id", "expected a new name");
            gateIds_[g.getStr("id")] = int(m_.map.gates.size());
            m_.map.gates.push_back({g.getStr("id"), place(g["area"], at + ".area"), g.getBool("open")});
        }
        for (size_t i = 0; i < b["goals"].size(); ++i) {
            const Json& g = b["goals"][i];
            const std::string at = ".goals[" + std::to_string(i) + "]";
            SoftlockAction a;
            a.goal = true;
            if (g.isObject()) {
                keys(g, at, {"id", "area", "needs"});
                a.name = g.getStr("id", "goal " + std::to_string(i + 1));
                a.cells = place(g["area"], at + ".area");
                amounts(g["needs"], at + ".needs", [&](int v, int64_t n) { a.needs.push_back({v, SoftlockCmp::Ge, n}); });
            } else { a.name = g.isString() ? g.str() : "goal " + std::to_string(i + 1); a.cells = place(g, at); }
            m_.map.actions.push_back(a);
        }
        for (size_t i = 0; i < b["links"].size(); ++i) {
            const Json& l = b["links"][i];
            const std::string at = ".links[" + std::to_string(i) + "]";
            keys(l, at, {"id", "from", "to", "needs", "twoWay"});
            playtest::SoftlockLink k;
            k.name = l.getStr("id", "link " + std::to_string(i + 1));
            const auto from = place(l["from"], at + ".from"), to = place(l["to"], at + ".to");
            amounts(l["needs"], at + ".needs", [&](int v, int64_t n) { k.needs.push_back({v, SoftlockCmp::Ge, n}); });
            links_.push_back({k, from, to, l.getBool("twoWay"), at});
        }
        for (size_t i = 0; i < b["actions"].size(); ++i) {
            const Json& x = b["actions"][i];
            const std::string at = ".actions[" + std::to_string(i) + "]";
            keys(x, at, {"id", "area", "needs", "gives", "takes", "sets", "opens", "closes", "once", "onEnter", "goal", "lose", "puzzle"});
            SoftlockAction a;
            a.name = x.getStr("id", "action " + std::to_string(i + 1));
            if (x.has("area")) a.cells = place(x["area"], at + ".area");
            amounts(x["needs"], at + ".needs", [&](int v, int64_t n) { a.needs.push_back({v, SoftlockCmp::Ge, n}); });
            amounts(x["takes"], at + ".takes", [&](int v, int64_t n) { a.needs.push_back({v, SoftlockCmp::Ge, n}); a.effects.push_back({v, true, -n}); });
            amounts(x["gives"], at + ".gives", [&](int v, int64_t n) { a.effects.push_back({v, true, n}); });
            amounts(x["sets"], at + ".sets", [&](int v, int64_t n) { a.effects.push_back({v, false, n}); });
            a.opens = gateList(x["opens"], at + ".opens");
            a.closes = gateList(x["closes"], at + ".closes");
            a.once = x.getBool("once", true);
            a.goal = x.getBool("goal");
            a.lose = x.getBool("lose");
            if (x.getBool("onEnter")) { if (a.cells.empty()) fail(at + ".onEnter", "needs an area"); a.when = When::Enter; }
            if (x.has("puzzle")) {
                std::string why;
                const int solved = o_.puzzle ? o_.puzzle(x["puzzle"], why) : -1;
                a.possible = solved != 0;
                if (solved < 0) miss("Puzzle '" + a.name + "' " + (why.empty() ? "was not checked here" : why) + "; it is taken as solvable.");
            }
            m_.map.actions.push_back(a);
        }
    }

    // ------------------------------------------------------------------ grid with every gate open
    void finishGrid() {
        const auto cellsOfSolid = [&](const Solid& s) {
            std::vector<int> out;
            for (int y = s.y; y < s.y + s.h; ++y) for (int x = s.x; x < s.x + s.w; ++x) if (grid_.inside(x, y)) out.push_back(grid_.index(x, y));
            return out;
        };
        const auto unblock = [&](const Solid& s) { for (int c : cellsOfSolid(s)) if (auto& n = grid_.blocked[size_t(c)]; n > 0) --n; };   // an open gate blocks nothing
        std::set<int> temporary;
        for (auto& [key, s] : spawned_) temporary.insert(s);
        // structures that the same triggers open and close are one gate
        std::map<std::tuple<std::set<int>, std::set<int>, bool>, int> groups;
        for (size_t i = 0; i < solids_.size(); ++i) {
            auto& s = solids_[i];
            const auto close = closers_.find(int(i));
            const bool later = temporary.count(int(i)) != 0;
            const auto& type = rules().types[s.type];
            if (!later) {
                const bool breakable = o_.destroyWalls && armed_ && !type.invulnerable && core_.hostile(sim_, uint8_t(slot_), s.owner);
                if (friendlyGate(s.type, s.owner) || (breakable && s.opens.empty())) {
                    if (breakable) assume("Destructible enemy structures do not block an armed player.");
                    unblock(s);
                    continue;
                }
                if (s.opens.empty()) continue;       // a wall for good
                unblock(s);
            } else if (close == closers_.end()) continue;
            const std::set<int> closing = close == closers_.end() ? std::set<int>{} : close->second;
            auto [it, fresh] = groups.emplace(std::make_tuple(s.opens, closing, later), int(m_.map.gates.size()));
            if (fresh) {
                const std::string name = type.name.empty() ? type.id : type.name;
                m_.map.gates.push_back({name, {}, later});
                for (int a : s.opens) m_.map.actions[size_t(a)].opens.push_back(it->second);
                for (int a : closing) m_.map.actions[size_t(a)].closes.push_back(it->second);
            }
            auto cells = cellsOfSolid(s);
            auto& all = m_.map.gates[size_t(it->second)].cells;
            all.insert(all.end(), cells.begin(), cells.end());
        }
        m_.map.walkable.resize(size_t(m_.map.cells));
        for (int c = 0; c < m_.map.cells; ++c) m_.map.walkable[size_t(c)] = grid_.passable(c % grid_.w, c / grid_.w, layer_);
        const auto g = std::make_shared<const MapGrid>(grid_);
        const uint8_t layer = layer_;
        m_.map.steps = [g, layer](int c, std::vector<playtest::SoftlockStep>& out) {
            for (int dy = -1; dy <= 1; ++dy) for (int dx = -1; dx <= 1; ++dx) {
                if (!dx && !dy) continue;
                const int n = g->offsetCell(c, dx, dy);
                if (n < 0 || !g->canMoveCells(c, n, layer)) continue;
                if (dx && dy) out.push_back({n, g->offsetCell(c, dx, 0), g->offsetCell(c, 0, dy)}); else out.push_back({n, -1, -1});
            }
        };
        if (!grid_.sphere()) { m_.width = grid_.w; m_.height = grid_.h; }
        m_.position = [g](int c) { return g->centerOf(c); };
        // start: where the object stands, or the nearest free cell
        std::vector<int> from = blockStart_;
        if (from.empty()) from.push_back(cellAt(startPos_));
        for (int c : from) if (c >= 0 && m_.map.walkable[size_t(c)]) { m_.map.starts = {c}; break; }
        if (m_.map.starts.empty()) for (int r = 1; r <= 12 && m_.map.starts.empty(); ++r)
            for (int dy = -r; dy <= r && m_.map.starts.empty(); ++dy) for (int dx = -r; dx <= r; ++dx) {
                if (std::max(std::abs(dx), std::abs(dy)) != r || from[0] < 0) continue;
                if (int n = g->offsetCell(from[0], dx, dy); n >= 0 && m_.map.walkable[size_t(n)]) { m_.map.starts = {n}; break; }
            }
        if (m_.map.starts.empty()) throw std::runtime_error("no walkable ground at the start of player " + std::to_string(slot_));
        for (auto& l : links_) {
            const auto land = [&](const std::vector<int>& cells) { for (int c : cells) if (m_.map.walkable[size_t(c)]) return c; fail(l.at, "no walkable cell at its end"); };
            auto a = l.link;
            a.from = l.from; a.to = land(l.to);
            m_.map.links.push_back(a);
            if (l.twoWay) { a.from = l.to; a.to = land(l.from); a.name += " (back)"; m_.map.links.push_back(a); }
        }
        for (auto& a : m_.map.actions) if (!a.cells.empty() && std::none_of(a.cells.begin(), a.cells.end(), [&](int c) { return m_.map.walkable[size_t(c)]; }))
            miss("'" + a.name + "' lies on ground the player can never stand on.");
    }
    void checkCoverage() {
        const Json& block = json_["softlock"];
        const bool goal = std::any_of(m_.map.actions.begin(), m_.map.actions.end(), [](auto& a) { return a.goal; });
        if (!goal && block.isNull()) assume("The map names no goal the check can see: it proves that the player can always get back to the start.");
        std::vector<uint8_t> seen(size_t(m_.map.cells), 0);
        std::vector<int> stack = m_.map.starts;
        std::map<int, std::vector<int>> jumps;
        for (auto& l : m_.map.links) for (int c : l.from) jumps[c].push_back(l.to);
        for (int c : stack) seen[size_t(c)] = 1;
        std::vector<playtest::SoftlockStep> steps;
        while (!stack.empty()) {
            const int c = stack.back(); stack.pop_back();
            steps.clear();
            m_.map.steps(c, steps);
            for (auto& s : steps) if (!seen[size_t(s.cell)]) { seen[size_t(s.cell)] = 1; stack.push_back(s.cell); }
            if (auto it = jumps.find(c); it != jumps.end()) for (int n : it->second) if (!seen[size_t(n)]) { seen[size_t(n)] = 1; stack.push_back(n); }
        }
        for (size_t c = 0; c < seen.size(); ++c) m_.unreachable += m_.map.walkable[c] && !seen[c];
    }

    Simulation& sim_;
    GameCore& core_;
    const Json& json_;
    const SoftlockMapOptions& o_;
    const World& w_;
    MapGrid grid_;                   // a copy: gates are opened on it
    SoftlockModel m_;
    const TriggerSet* set_ = nullptr;
    int slot_ = 0, type_ = -1;
    uint8_t layer_ = kLayerGround;
    bool armed_ = false;
    Vec3 startPos_{};
    std::map<uint8_t, std::vector<uint16_t>> movable_;
    std::vector<Solid> solids_;
    std::map<std::pair<size_t, size_t>, int> spawned_;      // (trigger, action) -> the structure it builds
    std::map<int, std::set<int>> opened_, closed_, closers_;
    std::map<std::string, int> vars_, gateIds_;
    std::vector<int> blockStart_;
    struct LinkDraft { playtest::SoftlockLink link; std::vector<int> from, to; bool twoWay; std::string at; };
    std::vector<LinkDraft> links_;
};

Json point(const SoftlockModel& m, int cell) {
    const Vec3 p = m.position(cell);
    Json j = Json::array();
    j.push(Json::number(p.x.toDouble(), 1));
    if (!m.width) j.push(Json::number(p.y.toDouble(), 1));
    j.push(Json::number(p.z.toDouble(), 1));
    return j;
}
Json steps(const SoftlockModel& m, const std::vector<playtest::SoftlockMove>& way) {
    using Kind = playtest::SoftlockMove::Kind;
    Json out = Json::array();
    for (auto& s : way) {
        Json j = Json::object();
        const char* what = s.kind == Kind::Start ? "start" : s.kind == Kind::Action ? "do" : s.kind == Kind::Enter ? "step into" : s.kind == Kind::Link ? "take" : "leave";
        j.set("do", Json::string(what));
        if (s.index >= 0) j.set("what", Json::string(s.kind == Kind::Link ? m.map.links[size_t(s.index)].name : m.map.actions[size_t(s.index)].name));
        if (s.cell >= 0) j.set("at", point(m, s.cell));
        if (s.arrive >= 0) j.set("to", point(m, s.arrive));
        out.push(j);
    }
    return out;
}
std::string stepText(const Json& s) {
    std::string t = s.getStr("do");
    if (s.has("what")) t += " '" + s.getStr("what") + "'";
    return t;
}
} // namespace

SoftlockModel softlockModel(Simulation& sim, GameCore& core, const Json& map, const SoftlockMapOptions& options) {
    return Builder(sim, core, map, options).build();
}

Json softlockReport(const SoftlockModel& m, const playtest::SoftlockResult& r) {
    using playtest::SoftlockStatus;
    Json j = Json::object();
    const auto strings = [](const std::vector<std::string>& v) { Json a = Json::array(); for (auto& s : v) a.push(Json::string(s)); return a; };
    const auto names = [&](const std::vector<int>& v) { Json a = Json::array(); for (int i : v) a.push(Json::string(m.map.actions[size_t(i)].name)); return a; };
    const bool complete = m.notModelled.empty();
    j.set("ok", Json::fromBool(r.status == SoftlockStatus::Safe && r.impossible.empty()));
    j.set("status", Json::string(playtest::softlockStatusName(r.status)));
    j.set("proof", Json::fromBool(r.status == SoftlockStatus::Safe && complete));
    std::string text;
    switch (r.status) {
        case SoftlockStatus::Safe: text = r.returnOnly ? "The player can always get back to the start." : "The goal can be reached from everywhere the player can get."; break;
        case SoftlockStatus::Stuck: {
            const Json way = steps(m, r.findings[0].way);
            text = std::to_string(r.findings.size()) + (r.findings.size() == 1 ? " way" : " ways") + " to get stuck. The shortest: ";
            for (auto& s : way.items()) { if (s.getStr("do") != "start") text += (text.back() == ' ' ? "" : ", ") + stepText(s); }
            text += "."; break;
        }
        case SoftlockStatus::NoGoal: text = r.returnOnly ? "The player cannot get back to the start." : "The goal cannot be reached at all."; break;
        case SoftlockStatus::BudgetExceeded: text = "Too many situations to check within the budget: no verdict. Raise 'budget'."; break;
        case SoftlockStatus::Invalid: text = r.error; break;
    }
    if (!r.impossible.empty()) text += " " + std::to_string(r.impossible.size()) + (r.impossible.size() == 1 ? " puzzle has" : " puzzles have") + " no solution.";
    if (!complete) text += " Some rules are outside the check (notModelled).";
    j.set("summary", Json::string(text));
    j.set("player", Json::number(int64_t(m.player)));
    if (!m.unit.empty()) j.set("unit", Json::string(m.unit));
    j.set("returnOnly", Json::fromBool(r.returnOnly));
    j.set("states", Json::number(int64_t(r.states)));
    j.set("regions", Json::number(int64_t(r.regions)));
    j.set("sealedCells", Json::number(int64_t(m.unreachable)));
    Json found = Json::array();
    for (auto& f : r.findings) {
        Json x = Json::object();
        x.set("steps", steps(m, f.way));
        Json area = Json::object();
        area.set("cells", Json::number(int64_t(f.area.size())));
        if (m.width && !f.area.empty()) {
            int x0 = m.width, z0 = m.height, x1 = 0, z1 = 0;
            for (int c : f.area) { x0 = std::min(x0, c % m.width); x1 = std::max(x1, c % m.width); z0 = std::min(z0, c / m.width); z1 = std::max(z1, c / m.width); }
            Json rect = Json::array();
            for (int v : {x0, z0, x1 - x0 + 1, z1 - z0 + 1}) rect.push(Json::number(int64_t(v)));
            area.set("rect", rect);
        }
        x.set("area", area);
        Json have = Json::object();
        for (size_t v = 0; v < f.vars.size(); ++v) if (f.vars[v]) have.set(m.map.vars[v].name, Json::number(f.vars[v]));
        x.set("have", have);
        Json shut = Json::array();
        for (int g : f.closedGates) { Json gate = Json::object(); gate.set("gate", Json::string(m.map.gates[size_t(g)].name)); gate.set("at", point(m, m.map.gates[size_t(g)].cells.front())); shut.push(gate); }
        x.set("closedGates", shut);
        Json missing = Json::array();
        for (int a : f.missed) {
            Json one = Json::object();
            one.set("for", Json::string(m.map.actions[size_t(a)].name));
            Json needs = Json::array();
            for (auto& n : m.map.actions[size_t(a)].needs) needs.push(Json::string(m.map.vars[size_t(n.var)].name + " " + cmpText(n.cmp) + " " + std::to_string(n.value)));
            one.set("needs", needs);
            missing.push(one);
        }
        x.set("missing", missing);
        found.push(x);
    }
    j.set("findings", found);
    j.set("solution", steps(m, r.solution));
    j.set("neverUsed", names(r.status == SoftlockStatus::BudgetExceeded ? std::vector<int>{} : r.neverUsed));
    j.set("unsolvablePuzzles", names(r.impossible));
    j.set("notModelled", strings(m.notModelled));
    j.set("assumptions", strings(m.assumptions));
    return j;
}

std::vector<uint8_t> softlockFrame(const SoftlockModel& m, const playtest::SoftlockResult& r, size_t finding, int size) {
    if (!m.width || finding >= r.findings.size()) return {};
    const auto& f = r.findings[finding];
    const int scale = std::clamp(size / std::max(m.width, m.height), 1, 32), w = m.width * scale, h = m.height * scale;
    std::vector<uint8_t> px(size_t(w) * size_t(h) * 4, 255);
    const auto put = [&](int x, int y, uint32_t rgb) {
        if (x < 0 || y < 0 || x >= w || y >= h) return;
        auto* p = &px[(size_t(y) * size_t(w) + size_t(x)) * 4];
        p[0] = uint8_t(rgb >> 16); p[1] = uint8_t(rgb >> 8); p[2] = uint8_t(rgb);
    };
    const auto cell = [&](int c, uint32_t rgb, int inset = 0) {
        for (int y = inset; y < scale - inset; ++y) for (int x = inset; x < scale - inset; ++x) put(c % m.width * scale + x, c / m.width * scale + y, rgb);
    };
    for (int c = 0; c < m.map.cells; ++c) cell(c, m.map.walkable[size_t(c)] ? 0x2f3a35 : 0x6b7075);
    for (auto& g : m.map.gates) if (!g.open) for (int c : g.cells) cell(c, 0xe08a2c);
    for (int c : f.area) cell(c, 0xb3382f);
    for (int g : f.closedGates) for (int c : m.map.gates[size_t(g)].cells) cell(c, 0xe08a2c);
    for (auto& a : m.map.actions) if (a.goal) for (int c : a.cells) cell(c, 0x4fb477, scale > 4 ? scale / 5 : 0);
    int last = -1;
    const auto line = [&](int a, int b) {
        const double ax = (a % m.width + 0.5) * scale, ay = (a / m.width + 0.5) * scale, bx = (b % m.width + 0.5) * scale, by = (b / m.width + 0.5) * scale;
        const int n = int(std::max({std::abs(bx - ax), std::abs(by - ay), 1.0}));
        for (int i = 0; i <= n; ++i) for (int k = -1; k <= 1; ++k) for (int q = -1; q <= 1; ++q) put(int(ax + (bx - ax) * i / n) + k, int(ay + (by - ay) * i / n) + q, 0xffffff);
    };
    const auto dot = [&](int c, uint32_t rgb) {
        const int rad = std::max(3, scale / 3), cx = int((c % m.width + 0.5) * scale), cy = int((c / m.width + 0.5) * scale);
        for (int y = -rad; y <= rad; ++y) for (int x = -rad; x <= rad; ++x) if (x * x + y * y <= rad * rad) put(cx + x, cy + y, rgb);
    };
    for (auto& s : f.way) {
        if (s.cell >= 0) { if (last >= 0) line(last, s.cell); last = s.cell; }
        if (s.arrive >= 0) { line(last, s.arrive); last = s.arrive; }
    }
    for (auto& s : f.way) if (s.cell >= 0) dot(s.cell, s.kind == playtest::SoftlockMove::Kind::Start ? 0x4aa3ff : 0xffd24a);
    if (last >= 0) dot(last, 0xff5a4a);
    return playtest::encodePng(w, h, px);
}

SoftlockRun runSoftlockCheck(Simulation& sim, const Json& map, const SoftlockMapOptions& options, const playtest::SoftlockOptions& search, bool frames) {
    auto* core = sim.module().getIf<GameCore>();
    if (!core) throw std::runtime_error("the check needs a grid map");
    if (core->state(sim).grid.w <= 0) throw std::runtime_error("the map has no grid");
    const auto model = softlockModel(sim, *core, map, options);
    const auto result = playtest::checkSoftlock(model.map, search);
    if (result.status == playtest::SoftlockStatus::Invalid) throw std::runtime_error(result.error);
    SoftlockRun run{softlockReport(model, result), {}};
    if (frames) for (size_t i = 0; i < result.findings.size(); ++i) run.frames.push_back(softlockFrame(model, result, i));
    return run;
}

} // namespace aiverse::game
