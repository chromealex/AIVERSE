#pragma once
#include "engine/core/Hash.h"
#include "engine/data/Json.h"
#include "engine/fledge/BenchRules.h"
namespace nemi::bench {
// Recipe hash of the baked light cache (.avgic): everything that changes baked light, nothing that
// is presentation only (engine/fledge/bench_inputs.fdg, light_recipe).
inline uint64_t lightCacheKey(const Json& config) {
    Hasher keyHash;keyHash.str(fledge::benchLightRecipe(config.dump(-1)));return keyHash.value();
}
}
