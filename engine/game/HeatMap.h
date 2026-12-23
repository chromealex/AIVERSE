#pragma once
namespace aiverse { class Simulation; class Json; }
namespace aiverse::game {
class GameCore;
void setupHeat(Simulation& sim, GameCore& core, const Json& map);     // map section "heat", HeatMap.cpp
}
