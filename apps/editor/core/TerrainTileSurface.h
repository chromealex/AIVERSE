#pragma once
#include "engine/render/Model.h"
#include "apps/editor/core/MapDoc.h"
#include "apps/editor/fledge/Ground.h"
#include <algorithm>
#include <limits>

namespace nemi::editor {
inline bool isTerrainTile(const DocEntity& entity) {
    return entity.type.rfind("TerraTerrain",0)==0 || entity.extra["components"].has("TerraTerrain");
}

// Highest submitted terrain triangle at each half-metre lattice point.
class TerrainTileSurface {
    int surfaceGridW_,surfaceGridH_;
    std::vector<float> surfaceGrid_;
public:
    TerrainTileSurface(int width,int height)
        :surfaceGridW_(std::clamp(width,0,4096)*2+1),surfaceGridH_(std::clamp(height,0,4096)*2+1) {
        surfaceGridW_=std::min(surfaceGridW_,8192);
        surfaceGridH_=std::min(surfaceGridH_,8192);
        surfaceGrid_.assign(size_t(surfaceGridW_)*surfaceGridH_,-std::numeric_limits<float>::infinity());
    }
    void add(const render::Model& m,const render::mat4& world,const std::vector<render::mat4>& pose={}) {
        if(m.bindWorld.size()!=m.nodes.size())return;
        std::vector<float> triangles;
        for(size_t n=0;n<m.nodes.size();++n){
            const auto& node=m.nodes[n];
            if(node.mesh<0||size_t(node.mesh)>=m.meshes.size())continue;
            const render::mat4 xf=world*(pose.size()==m.nodes.size()?pose[n]:m.bindWorld[n]);
            for(const auto& prim:m.meshes[size_t(node.mesh)].primitives){
                if(prim.firstIndex>m.indices.size()||prim.indexCount>m.indices.size()-prim.firstIndex)continue;
                for(size_t t=0;t+2<prim.indexCount;t+=3){
                    render::float3 v[3];bool ok=true;
                    for(int k=0;k<3;++k){const uint32_t idx=m.indices[prim.firstIndex+t+size_t(k)];if(idx>=m.vertices.size()){ok=false;break;}v[k]=xf.transformPoint(m.vertices[idx].pos);}
                    if(!ok)continue;
                    for(const auto& p:v){triangles.push_back(p.x);triangles.push_back(p.y);triangles.push_back(p.z);}
                }
            }
        }
        fledge::coverTop(surfaceGrid_,surfaceGridW_,surfaceGridH_,triangles);
    }
    float sample(float x,float z,float legacy) const {
        return fledge::topHeight(surfaceGrid_,surfaceGridW_,surfaceGridH_,x,z,legacy);
    }
};
}
