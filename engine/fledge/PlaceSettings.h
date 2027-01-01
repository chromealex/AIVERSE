// The settings of a place that its server reads from the scene (place_config.fdg). A fault throws JsonError with the key in it.
#pragma once
#include "engine/data/Json.h"
#include <array>
#include <vector>

namespace nemi::fledge::place {

enum Setting { Relevance, KillY, Box, PerSecond = 5, Burst, PerPlayer, Bodies, Push, Cooldown = 13, Lag, Predicted, Spawns, Movers, Head };
std::vector<float> settings(const Json& scene); // then three numbers for each spawn, four for each mover: how far, how long
std::array<int, 3> delivery(const Json& scene, int tickRate); // snapshots a second, bytes a second, bytes of a snapshot; -1: not said

} // namespace nemi::fledge::place
