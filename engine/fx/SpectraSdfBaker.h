// Reuse the model loader / mesh extraction already used by SpectraFX.
#pragma once
#include "engine/bake/MeshDistanceGrid.h"
#include "engine/fx/FxModelMesh.h"
#include "engine/fx/SpectraStaticSdfVolume.h"
#include "engine/data/Json.h"
namespace nemi::fx {
static_assert(bake::kMeshDistanceMaxDimension==kStaticSdfMaxDimension,
              "Baker and runtime lattice limits must agree");
inline bool bakeStaticSdf(const FxMesh& mesh,uint32_t dimension,const render::mat4& transform,
        StaticSdfVolume& out,std::string& error,bake::MeshDistanceQueryStats* stats=nullptr){
    bake::MeshDistanceGrid grid;
    if(!bake::bakeMeshDistanceGrid(mesh.pos,mesh.idx,dimension,transform,grid,error,stats))return false;
    StaticSdfVolume next;
    next.origin=grid.origin;next.spacing=grid.spacing;next.dimension=grid.dimension;
    next.samples=std::move(grid.samples);
    if(!next.valid()){error="baked lattice exceeds SpectraFX format";return false;}
    out=std::move(next);error.clear();return true;
}
inline bool bakeStaticSdfModel(const std::string& path,const render::FileReader& reader,
        uint32_t dimension,const render::mat4& transform,StaticSdfVolume& out,std::string& error,
        bake::MeshDistanceQueryStats* stats=nullptr){
    FxMesh mesh;
    if(!meshFromModelFile(path,reader,mesh)){error="model mesh unavailable";return false;}
    return bakeStaticSdf(mesh,dimension,transform,out,error,stats);
}
// Null for one that is disabled, not valid or too large for JSON.
Json staticSdfToJson(const StaticSdfVolume& sdf);
}
