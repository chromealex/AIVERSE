#pragma once
#include "engine/data/Json.h"

namespace nemi::editor {
// Battles of bots on a simulated link, for apps/editor/fledge/battle_ops.fdg; the numbers of `p` are in their bounds.
Json simulateBattles(const Json& p);
}
