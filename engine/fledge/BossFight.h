// A whole fight of one hero with a script against one boss, in Fledge (boss_fight.fdg, which says what each number is).
#pragma once
#include "engine/fledge/Encounters.h"
#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

template <class S> struct BossFight {
    BossBook<S> boss; // its attacks and waves are written to
    bool there = false;
    EncounterWords heads; // key, kind of the area, first and number of the statuses, for each attack of the game
    std::span<const S> areas;
    EncounterWords blows, burdens, statuses;
    MobRules<S> helpers;
    std::array<int64_t, 9> words{};
    std::array<S, 8> numbers{};
    uint64_t seed = 0;
};
using BossFightReport = std::array<int64_t, 17>;
template <class S> std::vector<std::string> runBossFight(const BossFight<S>& fight, BossFightReport& out);

} // namespace nemi::fledge
