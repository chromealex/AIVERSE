#pragma once
// How bodies press on snow, in Fledge (snow_loads.fdg), without the solver that finds where they touch it (PhysisSnowBox3D.h).
#include "engine/physis/PhysisSnowContacts.h"
#include <cstdint>
#include <vector>

namespace nemi::physics {

struct SnowBoxContactBatch {
    uint64_t sceneTick=0,completedTick=0;
    uint64_t acceptedLoadMilliN=0,requestedAreaCm2=0,coveredAreaCm2=0;
    std::vector<physis::SnowLoadContact> samples;
};
namespace snow_box_detail {
// Points of one body on its ground: where it is pushed to, and up, how much in N*s, and the place on the snow under it.
struct Points {
    std::vector<Vec3> normals,ups;
    std::vector<float> impulses;
    std::vector<physis::SnowContactSite> sites;
    std::vector<uint64_t> areas;
};
// Adds the loads of one body to the batch. False, and the batch is spoiled, if something is out of bounds.
bool addLoads(const Points& points,uint32_t tickRate,uint64_t footprintAreaCm2,SnowBoxContactBatch& batch);
} // namespace snow_box_detail

} // namespace nemi::physics
