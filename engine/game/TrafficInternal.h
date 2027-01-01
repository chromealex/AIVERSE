// Internal functions of the traffic system shared by Traffic*.cpp (ECS-only E3: the former private methods).
#pragma once
#include "Traffic.h"

namespace nemi::game {

TrafficData& trafficDataOf(const World& w);         // the game's traffic data (an empty one without traffic)
void trafficScaleLimits(TrafficData& T, int percent);

void trFindStops(Simulation& sim);
void trSetupCity(Simulation& sim);
void trSetupCommute(TrafficData& T);
void trSetupPopulation(Simulation& sim, const Json& map);
int trSidewalkNear(const TrafficData& T, Vec2 p, int radius, bool mainFirst = false);

} // namespace nemi::game
