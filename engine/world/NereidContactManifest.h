// Fixed-point part of the authored NEREID surface. Shared by native map
// sampling and presentation without pulling graphics types into the motor.
#pragma once
#include "engine/data/Json.h"
#include "engine/world/nereid/NereidRiverGrade.h"
#include "engine/world/nereid/NereidVortices.h"
#include <string>
#include <vector>

namespace nemi::world {
struct NereidContact {
    uint64_t id=0; // 0: the document names none
    lib::nereid::WaterBodyComponent body{};
    lib::nereid::WaterGeometryComponent geometry{};
    bool useGeometry=false;
    lib::nereid::WaterCurrentFieldComponent currentField{};
    bool useCurrentField=false;
    lib::nereid::WaterVortexFieldComponent vortices{};
    bool useVortices=false;
    lib::nereid::WaterRiverGradeComponent grade{};
    bool useGrade=false;
};
// engine/fledge/water_files.fdg; throws JsonError.
// The waters of a map (nereidWater.surfaces) and of its entities with a NereidWater, which are written from where the entity
// stands. Entities can be moved, not turned or scaled.
std::vector<NereidContact> readNereidContacts(const Json& map);
// All of the map that these waters are made of, to see whether they changed.
std::string nereidWaterText(const Json& map);
} // namespace nemi::world
