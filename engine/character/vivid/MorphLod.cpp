#include "MorphLodGpuAuthoring.h"
#include "MorphLodSurface.h"
#include "MorphLodTransfer.h"
#include "engine/fledge/Call.h"
#include <cmath>
#include <numeric>
#include <stdexcept>

namespace nemi::vivid {
using namespace fledge::detail;
namespace {
static_assert(sizeof(LodSurfaceSample)==sizeof(MorphSpot));
bool finite(std::span<const render::float3> list) {
    for(const auto& p:list)
        if(!std::isfinite(p.x)||!std::isfinite(p.y)||!std::isfinite(p.z))return false;
    return true;
}
std::vector<LodSurfaceSample> nearest(
        std::span<const render::float3> source,std::span<const std::uint32_t> indices,
        std::span<const render::float3> lod,float maxDistance,
        std::size_t mostSource,std::size_t mostLod,std::size_t mostTriangles) {
    if(source.empty()||source.size()>mostSource||lod.empty()||lod.size()>mostLod||
       indices.empty()||indices.size()%3||indices.size()/3>mostTriangles||
       !std::isfinite(maxDistance)||maxDistance<=0||maxDistance>10)
        throw std::invalid_argument("VIVID LOD surface: invalid mesh/budget/tolerance");
    if(!finite(source)||!finite(lod))
        throw std::invalid_argument("VIVID LOD surface: nonfinite position");
    const ThreadMemory memory;
    if(!nemi_fdg_surface_sound(items(source),items(indices)))
        throw std::invalid_argument("VIVID LOD surface: invalid source index or degenerate triangle");
    std::vector<LodSurfaceSample> out(lod.size());
    if(!nemi_fdg_surface_project(items(source),items(indices),items(lod),maxDistance,items(std::span(out))))
        throw std::invalid_argument("VIVID LOD surface: LOD vertex outside projection tolerance");
    return out;
}
} // namespace

std::vector<LodSurfaceSample> MorphLodSurface::project(
        std::span<const render::float3> source,std::span<const std::uint32_t> sourceIndices,
        std::span<const render::float3> lod,float maxDistance) {
    return nearest(source,sourceIndices,lod,maxDistance,65536,32768,131072);
}

std::vector<LodSurfaceSample> MorphLodSurface::projectAccelerated(
        std::span<const render::float3> source,std::span<const std::uint32_t> sourceIndices,
        std::span<const render::float3> lod,float maxDistance) {
    return nearest(source,sourceIndices,lod,maxDistance,1'000'000,1'000'000,2'000'000);
}

SparseMorphLibrary MorphLodSurface::transfer(
        const SparseMorphLibrary& source,std::span<const std::uint32_t> sourceIndices,
        std::span<const LodSurfaceSample> mapping) {
    if(mapping.empty()||mapping.size()>16'000'000||sourceIndices.size()%3!=0)
        throw std::invalid_argument("VIVID LOD surface: invalid transfer topology");
    for(const auto& sample:mapping) {
        const auto& b=sample.bary;
        if(!finite({&b,1}) || !std::isfinite(sample.distanceSquared) || sample.distanceSquared<0)
            throw std::invalid_argument("VIVID LOD surface: invalid sample");
        if(std::fabs(b.x+b.y+b.z-1)>1.e-3f || b.x< -1.e-4f || b.y< -1.e-4f || b.z< -1.e-4f)
            throw std::invalid_argument("VIVID LOD surface: non-barycentric weights");
    }
    return source.spread(sourceIndices,{reinterpret_cast<const MorphSpot*>(mapping.data()),mapping.size()});
}

std::vector<std::uint32_t> MorphLodTransfer::matchPositions(
        std::span<const render::float3> source,std::span<const render::float3> lod,float tolerance) {
    if(source.empty() || lod.empty() || source.size()>32768 || lod.size()>32768 ||
       !std::isfinite(tolerance) || tolerance<=0 || tolerance>0.01f)
        throw std::invalid_argument("VIVID morph LOD: invalid geometric mapping budget");
    if(!finite(source)||!finite(lod))throw std::invalid_argument("VIVID morph LOD: nonfinite position");
    const ThreadMemory memory;
    const auto found=copied(nemi_fdg_surface_same(items(source),items(lod),tolerance));
    for(const auto id:found) {
        if(std::int32_t(id)==-2)throw std::invalid_argument("VIVID morph LOD: ambiguous vertex correspondence");
        if(id>=source.size())throw std::invalid_argument("VIVID morph LOD: missing geometric source correspondence");
    }
    return found;
}

SparseMorphLibrary MorphLodTransfer::transfer(const SparseMorphLibrary& source,std::span<const std::uint32_t> lodToSource) {
    if(lodToSource.empty()||lodToSource.size()>16'000'000)
        throw std::invalid_argument("VIVID morph LOD: invalid output vertex budget");
    return source.copied(lodToSource);
}

SparseMorphLibrary MorphLodGpuAuthoring::combineMany(const SparseMorphLibrary& full,std::span<const Layer> layers) {
    if(!full.vertices() || layers.size()>8)
        throw std::invalid_argument("VIVID multi LOD: invalid model/layer budget");
    std::vector<const SparseMorphLibrary*> sets{&full};
    std::vector<std::uint32_t> ids(full.vertices());
    std::iota(ids.begin(),ids.end(),0u);
    for(const auto& layer:layers) {
        if(!layer.morphs || layer.modelVertexIds.empty() ||
           layer.morphs->vertices()!=layer.modelVertexIds.size() ||
           layer.morphs->targets()!=full.targets())
            throw std::invalid_argument("VIVID multi LOD: incompatible target layout");
        for(std::size_t t=0;t<full.targets();++t)
            if(layer.morphs->targetName(t)!=full.targetName(t))
                throw std::invalid_argument("VIVID multi LOD: target name/order mismatch");
        for(std::size_t i=0;i<layer.modelVertexIds.size();++i)
            if(layer.modelVertexIds[i]>=full.vertices() ||
               (i && layer.modelVertexIds[i]<=layer.modelVertexIds[i-1]))
                throw std::invalid_argument("VIVID multi LOD: unsorted/out-of-range vertex IDs");
        sets.push_back(layer.morphs);
        ids.insert(ids.end(),layer.modelVertexIds.begin(),layer.modelVertexIds.end());
    }
    return SparseMorphLibrary::merged(sets,ids,full.vertices());
}
} // namespace nemi::vivid
