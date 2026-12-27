#pragma once
namespace nemi { class Simulation; class Json; }
namespace nemi::game {
class GameCore;
void setupGround(Simulation& sim, GameCore& core, const Json& map);   // map section "ground", GroundMap.cpp
}
