// HeroDuel: a minimal direct-control top-down shooter used to test and load-test battle
// networking (rollback with sticky hero input, desync checks, reconnect, hosted battles).
// It is a stand-in shooter, not a game. It speaks the same hero commands as the unit module's directly controlled heroes
// (engine/net/HeroInput.h: net::kCmdHeroInput = kCmdDirectControl with direct_control::Input, net::kCmdHeroAbility =
// kCmdDirectControlAbility): heroes move with the stick, shoot while aiming with fire held, dash with ability 0;
// first team to `killsToWin` kills or the most kills after `ticks` wins. Unit-module battles (templates/
// direct_control_arena, extraction) run through the same server with apps/battle/UnitBattle.h. Map JSON:
//   {"players":[{"team":1},{"team":2}], "heroDuel":{"size":30,"hp":100,"killsToWin":10,"ticks":2400}}
// Loadouts from the hosted start payload set per-slot hp / damage (2 bytes: hp, damage).
// The rules are in Fledge (engine/fledge/hero_duel.fdg); here are the entities.
#pragma once
#include <cstdint>
#include <map>
#include <string>
#include <vector>
#include "engine/fledge/HeroDuel.h"
#include "engine/net/HeroInput.h"
#include "engine/sim/Simulation.h"

namespace nemi::battle {

namespace duel = fledge::duel;

struct Hero {
    duel::Places<Real> at{};
    duel::Facts facts{};
};
struct Bullet {
    duel::Shot<Real> at{};
    duel::ShotFacts facts;
};

class HeroDuelModule final {
public:
    explicit HeroDuelModule(std::map<uint8_t, std::pair<int32_t, int32_t>> loadouts = {}) : loadouts_(std::move(loadouts)) {}
    std::string name() const { return "heroduel"; }

    void setup(Simulation& sim, const Json&, const Json& map) {
        const Json& cfg = map["heroDuel"];
        rules_ = {int32_t(cfg.getInt("size", 30)), int32_t(cfg.getInt("killsToWin", 10)), uint32_t(cfg.getInt("ticks", 2400)), uint32_t(sim.tickRate())};
        const int32_t hp = int32_t(cfg.getInt("hp", 100));
        const auto& ps = sim.players();
        for (size_t i = 0; i < ps.size(); ++i) {
            Hero& h = sim.world().add<Hero>(sim.world().create());
            duel::home<Real>(h.at, i, ps.size(), rules_.size);
            h.at[2] = h.at[0]; h.at[3] = h.at[1];
            h.facts[duel::Slot] = ps[i].slot; h.facts[duel::Team] = ps[i].team;
            h.facts[duel::Hp] = h.facts[duel::MostHp] = hp;
            h.facts[duel::Harm] = 12;
            if (auto it = loadouts_.find(ps[i].slot); it != loadouts_.end()) {
                h.facts[duel::Hp] = h.facts[duel::MostHp] = it->second.first;
                h.facts[duel::Harm] = it->second.second;
            }
        }
        sim.addSystem("heroes", [this](Simulation& s) { step(s); });
    }

    void applyCommand(Simulation& sim, const Command& c) {
        Hero* h = hero(sim, c.player);
        if (!h) return;
        if (c.type == net::kCmdHeroInput) duel::steer(h->facts, c.param);
        else if (c.type == net::kCmdHeroAbility) duel::press<Real>(h->at, h->facts, c.param, rules_);
    }

    void hashState(Simulation& sim, Hasher& hs) {
        sim.world().each<Hero>([&](Entity, Hero& h) {
            const auto& f = h.facts;
            hs.u32(uint32_t(f[duel::Slot])); hs.fx(h.at[0]); hs.fx(h.at[1]);
            for (duel::Fact at : {duel::Hp, duel::Cool, duel::Away, duel::Dash, duel::Kills, duel::Deaths}) hs.i32(f[at]);
            hs.i64(direct_control::pack({f[duel::Way], f[duel::Length], f[duel::AimWay], (f[duel::Buttons] & 1) != 0, (f[duel::Buttons] & 2) != 0}));
        });
        sim.world().each<Bullet>([&](Entity, Bullet& b) {
            hs.u32(uint32_t(b.facts.owner));
            for (const Real& number : b.at) hs.fx(number);
            hs.i32(b.facts.left);
        });
    }

    int result(Simulation& sim) {
        facts_.clear();
        sim.world().each<Hero>([&](Entity, Hero& h) { facts_.push_back(h.facts); });
        return duel::verdict(facts_, rules_, sim.tick());
    }

    // Deterministic per-player outcome for the hosted results report: slot, kills, deaths, hp.
    static std::vector<uint8_t> resultBlob(Simulation& sim) {
        std::vector<uint8_t> b;
        sim.world().each<Hero>([&](Entity, Hero& h) {
            for (duel::Fact at : {duel::Slot, duel::Kills, duel::Deaths, duel::Hp}) b.push_back(uint8_t(h.facts[at]));
        });
        return b;
    }
    static Hero* hero(Simulation& sim, uint8_t slot) {
        Hero* out = nullptr;
        sim.world().each<Hero>([&](Entity, Hero& h) { if (h.facts[duel::Slot] == slot) out = &h; });
        return out;
    }

private:
    // The rules work on rows; these are filled from the entities, in their order, and written back.
    void step(Simulation& sim) {
        World& w = sim.world();
        places_.clear(); facts_.clear(); shots_.clear(); shotFacts_.clear(); flying_.clear();
        w.each<Hero>([&](Entity, Hero& h) { places_.push_back(h.at); facts_.push_back(h.facts); });
        w.each<Bullet>([&](Entity e, Bullet& b) { flying_.push_back(e); shots_.push_back(b.at); shotFacts_.push_back(b.facts); });
        const size_t old = flying_.size();
        shots_.resize(old + facts_.size());
        shotFacts_.resize(old + facts_.size());
        const int fresh = duel::step<Real>(places_, facts_, shots_, shotFacts_, old, rules_, sim.tick());
        // Outcome state freezes once the match is decided, so every client's results report
        // (resultBlob) is identical however far past the result tick it has predicted.
        if (fresh < 0) return;
        size_t i = 0;
        w.each<Hero>([&](Entity, Hero& h) { h.at = places_[i]; h.facts = facts_[i]; ++i; });
        i = 0;
        w.each<Bullet>([&](Entity, Bullet& b) { b.at = shots_[i]; b.facts = shotFacts_[i]; ++i; });
        for (i = 0; i < old; ++i) {
            const duel::ShotFacts& f = shotFacts_[i];
            if (f.killed >= 0) sim.emit({1, uint8_t(f.killed), kNullEntity, kNullEntity, f.owner, {}});
            if (f.left <= 0) w.destroyLater(flying_[i]);
        }
        for (i = old; i < old + size_t(fresh); ++i) w.add<Bullet>(w.create(), Bullet{shots_[i], shotFacts_[i]});
    }

    std::map<uint8_t, std::pair<int32_t, int32_t>> loadouts_;
    duel::Rules rules_;
    std::vector<duel::Places<Real>> places_;
    std::vector<duel::Facts> facts_;
    std::vector<duel::Shot<Real>> shots_;
    std::vector<duel::ShotFacts> shotFacts_;
    std::vector<Entity> flying_;
};

// Map JSON for n players in two teams.
inline std::string heroDuelMap(int players, int ticks = 2400, int killsToWin = 10) { return duel::map(players, ticks, killsToWin); }

} // namespace nemi::battle
