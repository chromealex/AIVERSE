#pragma once
namespace nemi { class Simulation; class Json; }
namespace nemi::game {
class GameCore;
void setupHeat(Simulation& sim, GameCore& core, const Json& map);     // map section "heat", HeatMap.cpp
}
