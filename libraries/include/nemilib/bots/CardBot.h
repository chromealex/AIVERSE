#pragma once
// A bot for card games that only sees what its seat sees: engine/fledge/CardGame.h.
#include "engine/fledge/CardGame.h"
#include "engine/gameplay/Configuration.h"
namespace nemi::lib::bots {
inline CardBotConfig cardBotConfig(const gameplay::GameplaySettings& s) {
    CardBotConfig c;
    c.nodeBudget = uint32_t(s.cardGame.botNodeBudget);
    c.depth = uint32_t(s.cardGame.botDepth);
    return c;
}
}
