// Everything that a network of roads is drawn from, without a GPU: triangles by material, paint, verges, puddles, the heights
// for wheels, models beside the roads. Fledge makes it (engine/fledge/road_model.fdg), RoadView uploads it.
#pragma once
#include "RoadNet.h"
#include "engine/fledge/RoadModel.h"

namespace nemi::roads {

struct RoadModel {
    RoadGeometry geometry;
    fledge::RoadParts parts;
};

struct RoadModelOptions {
    float cellMetres = 4;
    std::function<float(float, float)> heightAt; // world units at a place of the map; empty: flat
    bool single = false;                         // one part for the whole map
    int group = 0;                               // how many parts become one along each side; 0: by size
};

RoadModel buildRoadModel(const RoadNetwork& n, const std::vector<RoadTypeDef>& types, const RoadModelOptions& options);

} // namespace nemi::roads
