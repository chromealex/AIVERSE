#pragma once
#include "engine/data/Json.h"

namespace aiverse::build {
// Any non-null block requires the real module, including malformed data:
// let the full parser report the original error rather than prune it.
inline bool progressionModuleUsed(const Json& rules) {
    return !rules["progression"].isNull();
}
}
