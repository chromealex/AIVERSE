// PHYSIS weather from map data: the "physis.weather" object (2026-12-23).
// Shared by the runtime installer (PhysisProjectConfig.h) and the editor/MCP
// validator, so both accept exactly the same documents.
//
//   "weather": {
//     "air": "water",                 // water, methane, acid, dust, none
//     // optional, else the preset of that air (Earth, Titan, Venus, Mars):
//     "gravity": 9.81, "airDensity": 1.2, "viscosity": 18, "soundSpeed": 340,
//     "dropMillimetres": 2, "dropDensity": 1000, "dropSkin": 73,
//     "downpourMmPerHour": 40, "rainFloorMeters": -1000000, "dustWind": 14,
//     "naturalFog": true,
//     "banks": [{
//       "id": "front", "kind": "Thunderstorm",   // Fog, Dust, Thunderstorm, DustFront
//       "center": [400, 0, 300],                 // or [x, z]
//       "drift": [4, 0, 1],                      // m/s
//       "radiusMeters": 2500, "heightMeters": 9000, "strength": 1,
//       "startSeconds": 0, "durationSeconds": 900, "rampSeconds": 60,   // or *Tick(s)
//       "cloudBaseMeters": 900, "strikesPerMinute": 8, "igniteChance": 0.1
//     }]
//   }
#pragma once
#include "PhysisLightning.h"
#include "PhysisTornadoAssets.h"
#include <optional>

namespace nemi::physis {

struct AuthoredWeather {
    WeatherAir air{};
    std::vector<std::pair<std::string, WeatherBank>> banks; // sorted by id
};

// Absent = nullopt. Throws std::invalid_argument on malformed data, before
// anything is installed.
std::optional<AuthoredWeather> parseWeather(const Json& physisBlock, std::uint32_t ticksPerSecond = 20);

} // namespace nemi::physis
