// Skill primitives for garrisons and player-level skills:
// garrison kill/add/convert/panic, temporary capture, swap, transform, level change, equalise,
// links and production redirects; group effects (send back, clone, formation, convert); player
// effects (resources, statuses, equalise, steal skill, cooldowns); player skill casting with
// loadouts, levels, activation delay, auto skills; smart targeting shared by autocast and the AI.
#include "Internal.h"
#include "engine/game/fledge/MatchSession.h"
#include <algorithm>
#include <cstdio>

namespace nemi::game {
using namespace detail;

namespace {
uint32_t ticksOf(Real s, uint32_t rate) { return s <= Real{} ? 0 : uint32_t((s * int64_t(rate)).toInt()); }
} // namespace

namespace detail {
// (defined in Effects.cpp)
void changeUnitType(GameCore& m, Simulation& sim, Entity e, uint16_t type);
} // namespace detail

// ================================================================= garrisons / structures

// ================================================================= groups in transit

// ================================================================= players

// ================================================================= player skills

const PlayerAbilityDef& abilityDefinition(const World& w, uint8_t player, int index) {
    const Rules& rules = *gameRules(w);
    const PlayerAbilityDef& base = rules.playerAbilities[size_t(index)];
    int level = player < game::sideCount<game::SideAbilities>(w) ? game::sideOf<game::SideAbilities>(w, player).list[size_t(index)].level : 1;
    if (level >= 2 && !base.levels.empty()) return base.levels[size_t(std::min<int>(level - 2, int(base.levels.size()) - 1))];
    return base;
}

const PlayerAbilityDef& GameCore::playerAbilityFor(Simulation& sim, uint8_t player, int index) const {
    return abilityDefinition(sim.world(), player, index);
}

void GameCore::setupSkills(Simulation& sim, const Json& map) {
    if (rules_->playerAbilities.empty()) return;
    for (size_t p = 1; p < sideEconomySlots(sim.world()) && p < game::sideCount<game::SideAbilities>(sim.world()); ++p) {
        const Json& lo = map["players"][p - 1]["loadout"];
        auto& st = game::sideOf<game::SideAbilities>(sim.world(), p).list;
        if (lo.isArray()) {
            for (auto& s : st) s.owned = false;
            int slots = 0, slots0 = 0;
            for (auto& item : lo.items()) {
                ++slots0;
                std::string id = item.isString() ? item.str() : item.getStr("id");
                int k = rules_->findPlayerAbility(id);
                if (k < 0) throw std::runtime_error("map player " + std::to_string(p) + " loadout: unknown player ability '" + id + "'");
                if (rules_->loadoutSlots > 0 && ++slots > rules_->loadoutSlots) throw std::runtime_error("map player " + std::to_string(p) + " loadout: more than " + std::to_string(rules_->loadoutSlots) + " skills");
                st[size_t(k)].owned = true;
                st[size_t(k)].slot = int8_t(std::clamp<int64_t>(item.isObject() ? item.getInt("slot", slots0 - 1) : slots0 - 1, -1, 31));
                st[size_t(k)].level = uint8_t(std::clamp<int64_t>(item.isObject() ? item.getInt("level", 1) : 1, 1, 1 + int64_t(rules_->playerAbilities[size_t(k)].levels.size())));
            }
        }
        for (size_t k = 0; k < st.size(); ++k) {
            const PlayerAbilityDef& a = playerAbilityFor(sim, uint8_t(p), int(k));
            st[k].readyAt = ticksOf(a.initialCooldown, sim.tickRate());
            st[k].nextAuto = ticksOf(a.autoEvery, sim.tickRate());
            if (st[k].owned && a.passive && a.status >= 0) {
                EffectCtx ctx; ctx.owner = uint8_t(p);
                addPlayerStatus(sim, uint8_t(p), a.status, Real{}, ctx);
            }
        }
    }
}

bool GameCore::castPlayerAbility(Simulation& sim, uint8_t player, int idx, Vec3 point, Entity target) { return callMatch(sim, MatchCall::CastPlayerAbility, MatchArgs().add(int64_t(player)).add(int64_t(idx)).add(point).add(target)) != 0; }

// ================================================================= smart targeting

} // namespace nemi::game

namespace nemi::game {
using namespace detail;

} // namespace nemi::game
