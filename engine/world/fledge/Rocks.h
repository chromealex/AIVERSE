#pragma once
// Where rocks lie, written in Fledge: rocks.fdg. engine/world/TerraWeaveRocks.h checks the settings and is what other code uses.
#include <cstdint>
#include <functional>
#include <optional>
#include <vector>

namespace nemi::terraweave {
struct RectCm;
struct RockInstance;
struct RockScatterSettings;
} // namespace nemi::terraweave

namespace nemi::fledge {
uint32_t rockKind(int64_t cellX, int64_t cellZ, uint64_t seed, uint32_t kinds);
std::vector<terraweave::RockInstance> scatteredRocks(const terraweave::RectCm& bounds, const terraweave::RockScatterSettings& settings,
    const std::function<std::optional<int32_t>(int64_t, int64_t)>& height, const std::function<bool(const terraweave::RockInstance&)>& accept);
} // namespace nemi::fledge
