#pragma once
#include "engine/core/Fixed.h"
#include "engine/world/TerraWeaveCavernsVolumeSnapshot.h"
#include <string>
namespace nemi::terraweave::caverns {
struct CavePlanetAnchor {
    std::string bodyId;
    int32_t face=0;
    Real a{},b{};
    int32_t halfExtentCm=800;
};
struct CavePlanetRegionResource {
    uint32_t version=1;
    CavePlanetAnchor anchor;
};
bool caveShapesInChart(const std::vector<Entrance>& entrances,const std::vector<CaveSphereStamp>& stamps,int64_t halfCm);
inline void validateCavePlanetBounds(const CavePlanetAnchor& anchor,const CaveVolumeSnapshot& snapshot){
    const int64_t cap=anchor.halfExtentCm;
    if(anchor.bodyId.empty()||anchor.bodyId.size()>128||anchor.face<0||anchor.face>=6||
       anchor.a<Real{}||anchor.b<Real{}||cap<1||cap>100000||
       snapshot.settings.minYcm< -cap||snapshot.settings.maxYcm>cap)
        throw std::invalid_argument("Caverns planetary chart/vertical recipe extent");
    if(!caveShapesInChart(snapshot.entrances,snapshot.stamps,cap))
        throw std::invalid_argument("Caverns planetary stamp or entrance exceeds chart");
}
} // namespace nemi::terraweave::caverns
