#pragma once
// CPU-only transition shaft wall, not a second surface renderer.
// Top ring uses terrain height callback; authored triangle planes may differ
// and require seam validation against CutSurface before publication.
#include "engine/world/TerraWeaveCavernsEntrances.h"
#include <functional>
#include <vector>
namespace nemi::terraweave::caverns {
struct ShaftVertexCm {
    double x=0,y=0,z=0;
};
struct ShaftSurface {
    uint64_t entranceId=0;
    std::vector<ShaftVertexCm> vertices;
    std::vector<uint32_t> indices;
};
// The wall down from the ground: engine/fledge/cave_show.fdg.
ShaftSurface makeEntranceShaftSurface(const Entrance& entrance,const std::function<double(int64_t,int64_t)>& heightAt,
                                      uint32_t sides=16,uint32_t verticalSections=8);
} // namespace nemi::terraweave::caverns
