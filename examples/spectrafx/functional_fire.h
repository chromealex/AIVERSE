#pragma once
#include "engine/fx/SpectraFunctionalAssetTypes.h"
#include <stdexcept>
namespace nemi::spectra::functional::examples {
inline Definition preset(const std::string& name){
    SceneFunctionalAsset asset;
    if(!makeFunctionalPreset(name,asset))throw std::runtime_error("No functional preset "+name);
    return asset.definition;
}
inline Definition fire(){return preset("fire_tongues");}
inline Definition fireIso(){return preset("fire_fronts");}
inline Definition fireNetwork(){return preset("fire");}
// The parts that a cell has, or all where the place is in no cell, as flames.fdg reads the rows.
inline uint64_t cellCandidates(const SpatialIndex& grid,float3 p){
    const auto* rows=grid.rows.data();
    const float3 q{(p.x-rows[0].x)/rows[1].x,(p.y-rows[0].y)/rows[1].y,(p.z-rows[0].z)/rows[1].z};
    if(!(q.x>=0&&q.x<=1&&q.y>=0&&q.y<=1&&q.z>=0&&q.z<=1))return ~uint64_t(0);
    const auto axis=[](float v){return unsigned(std::clamp(std::floor(v*4),0.f,3.f));};
    const auto v=rows[2+axis(q.x)+4*axis(q.y)+16*axis(q.z)];
    return uint64_t(v.x)|(uint64_t(v.y)<<16u)|(uint64_t(v.z)<<32u)|(uint64_t(v.w)<<48u);
}
}
