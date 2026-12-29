// How a tree or shrub falls: the settings of its body. The work is in Fledge: engine/fledge/fallen_tree.fdg.
#pragma once
#include "engine/world/TerraWeaveRootEvents.h"
#include "engine/world/fledge/LandMoves.h"

namespace nemi::terraweave {

struct FallenPlantBodySpec {
    uint32_t heightCm=800;       // configure per species/model
    uint32_t radiusCm=24;
    uint32_t modelScalePermille=1000;
    uint32_t initialTiltMilliDegrees=12000;
    float density=650.0f;        // Box3D density is host presentation/physics
    float angularSpeed=0.9f;     // radians/sec along fall axis
    float friction=0.8f;
};

inline void validateFallenPlantBodySpec(const FallenPlantBodySpec& s){
    if(!fledge::goodFalling(s))
        throw std::invalid_argument("TerraWeave invalid fallen-plant physics");
}

} // namespace nemi::terraweave
