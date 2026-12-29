#pragma once
// What is wrong with the objects and players of a map, in Fledge (map_check.fdg).
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

struct MapFinding {
    bool error;
    int object; // -1: none
    std::string text;
};

// One row for each object. The texts belong to the caller.
struct CheckedObjects {
    enum Kind : int32_t { kUnknown = -1, kStructure = 1, kNaval = 2, kAir = 4, kFixed = 8 }; // kFixed: never moves, but is no building
    std::vector<float> x, z;
    std::vector<int32_t> owner, kind, wide, tall; // `wide` and `tall` in cells, for buildings
    std::vector<std::string_view> ids, types;
};
struct CheckedGround {
    std::span<const char> cells;
    int wide = 0, tall = 0;
    bool planet = false, roadsOnly = false;
};
struct CheckedPlayers {
    enum Flag : int32_t { kWaves = 1, kStart = 2, kFaction = 4 }; // kFaction: the rules have it
    std::vector<std::string_view> names, factions;
    std::vector<int32_t> flags;
    bool scripted = false;
};

std::vector<MapFinding> checkMapObjects(const CheckedObjects& objects, const CheckedGround& ground, int players);
std::vector<MapFinding> checkMapPlayers(const CheckedPlayers& players, const CheckedObjects& objects);
std::vector<MapFinding> overlappingBuildings(const CheckedObjects& objects);

} // namespace nemi::fledge
