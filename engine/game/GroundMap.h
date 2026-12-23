#pragma once
namespace aiverse { class Simulation; class Json; }
namespace aiverse::game {
class GameCore;
void setupGround(Simulation& sim, GameCore& core, const Json& map);   // map section "ground", GroundMap.cpp
}
