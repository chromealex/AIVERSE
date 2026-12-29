#pragma once
// Units of a running match for a filter and for the objects of its map, in Fledge (play_commands.fdg).
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

struct PlayUnits { // a place in each list for one unit
    std::vector<int32_t> kind, player;
    std::vector<double> x, z;
    void add(int type, int of, double atX, double atZ) { kind.push_back(type); player.push_back(of); x.push_back(atX); z.push_back(atZ); }
};
struct PlayKinds { // what the rules say of each kind
    std::vector<std::string> names, tagNames;
    std::vector<int64_t> tags;
    std::vector<int32_t> buildings;
};

std::vector<int32_t> matchingUnits(std::string_view filter, const PlayUnits& units, const PlayKinds& kinds);
// For each object of the map the place of its unit, or -1.
enum class UnitOrder { Nearest, OfMap, OfPlanet };
std::vector<int32_t> unitsOfMap(UnitOrder order, const PlayUnits& objects, const PlayUnits& units);

} // namespace nemi::fledge
