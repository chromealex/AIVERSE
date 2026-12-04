// Presentation-only coalescing of ordered NEREID indexed ranges.
// No reordering, gap filling, new buffers or camera-dependent packet mutation.
#pragma once
#include <cstdint>
#include <cstring>

namespace aiverse::render {
inline bool extendNereidIndexRange(uint32_t first,uint32_t& count,
        uint32_t nextFirst,uint32_t nextCount,uint32_t capacity) {
    if(!count || !nextCount || first%3 || count%3 || nextFirst%3 || nextCount%3 ||
       first>capacity || count>capacity-first || nextFirst!=first+count ||
       nextCount>capacity-nextFirst)return false;
    count+=nextCount;
    return true;
}

// The packet type is deduced from the existing Renderer3D draw item.
// Compare only explicitly consumed material values (not padding in DrawItem).
template<class Packet>
bool sameNereidRangeState(const Packet& a,const Packet& b) {
    const auto same=[](const auto& x,const auto& y) {
        return std::memcmp(&x,&y,sizeof(x))==0;
    };
    if(!a.mesh || !b.mesh || !a.waterBounds.valid || !b.waterBounds.valid ||
       !a.mesh->vb.valid() || !a.mesh->ib.valid() ||
       a.mesh->vb!=b.mesh->vb || a.mesh->ib!=b.mesh->ib ||
       a.mesh->indexCount!=b.mesh->indexCount ||
       a.flags!=b.flags || !a.waterFlow.validForReplay() ||
       !b.waterFlow.validForReplay())return false;
    // LENS snapshots copy Mesh descriptors by value. Compare GPU handles
    // and the full mesh bounds used by the planar-water selection.
    return same(a.mesh->boundsMin,b.mesh->boundsMin) &&
        same(a.mesh->boundsMax,b.mesh->boundsMax) &&
        same(a.model.m,b.model.m) && same(a.color,b.color) &&
        same(a.specular,b.specular) && same(a.emissive,b.emissive) &&
        same(a.waterRipples,b.waterRipples) && same(a.waterWakeShapes,b.waterWakeShapes) &&
        same(a.waterWind,b.waterWind) && same(a.waterHydraulics,b.waterHydraulics) &&
        same(a.waterRapidColor,b.waterRapidColor) &&
        a.waterFlow.texture==b.waterFlow.texture &&
        same(a.waterFlow.rect,b.waterFlow.rect) &&
        a.waterFlow.lifetime==b.waterFlow.lifetime &&
        !a.waterFlow.lifetime.owner_before(b.waterFlow.lifetime) &&
        !b.waterFlow.lifetime.owner_before(a.waterFlow.lifetime);
}
} // namespace aiverse::render
