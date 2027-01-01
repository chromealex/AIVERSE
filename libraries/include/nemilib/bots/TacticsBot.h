#pragma once
// A bot for turn tactics that only knows what its team sees: engine/fledge/Tactics.h.
#include "engine/fledge/Tactics.h"
#include "engine/gameplay/Configuration.h"
namespace nemi::lib::bots {
inline TacticsBotConfig tacticsBotConfig(const gameplay::GameplaySettings& s) {
    TacticsBotConfig c;
    c.searchBudget = uint32_t(s.tactics.botSearchBudget);
    return c;
}
}
