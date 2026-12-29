#pragma once
// Which rooms one sees from a place inside a building, through the doors between them. engine/fledge/room_sight.fdg
#include "engine/toolkit/BuildingStructureGraph.h"
#include <array>
#include <cstddef>
#include <set>
#include <string>

namespace nemi::building {
using namespace lib::systems;
using PortalPoint = std::array<double, 3>;
struct BuildingPortalVisibility {bool conservativeFallback=true;std::set<std::string> visibleRooms;};
// Interior-only portal traversal. Exterior openings, vertical routes,
// damage, balconies, non-orthogonal shells or camera ambiguity can expose
// another path not represented by horizontal room edges: fail open.
BuildingPortalVisibility buildingPortalVisibility(const BuildingStructureGraph&,PortalPoint eye,size_t budget=512);
} // namespace nemi::building
