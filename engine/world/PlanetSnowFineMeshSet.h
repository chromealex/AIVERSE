#pragma once
// Immutable shared triangle source for the existing terrain owner. The
// native collision consumer need not include the PHYSIS capture adapter.
#include "TerraWeavePlanetSnowMesh.h"
#include "TerraWeavePlanetSnowTrackLattice.h"
#include "../game/Surface.h"
#include <memory>

namespace aiverse::terraweave {
struct PlanetSnowFineMeshSet {
    using Cells=std::map<PlanetTrackKey,std::shared_ptr<const PlanetSnowCellMesh>>;
    std::shared_ptr<const game::Surface> geometry;
    std::map<int,Cells> bodies;
    size_t triangleCount=0;
    const Cells* cells(int body)const noexcept{
        const auto it=bodies.find(body);return it==bodies.end()?nullptr:&it->second;
    }
    const std::shared_ptr<const PlanetSnowCellMesh>* cell(int body,PlanetTrackKey key)const noexcept{
        const auto* c=cells(body);if(!c)return nullptr;
        const auto it=c->find(key);return it==c->end()?nullptr:&it->second;
    }
    bool valid()const noexcept{
        if(!geometry||!geometry->tab||bodies.empty()||!triangleCount||
           triangleCount>planetSnowMeshMaxTriangles)return false;
        size_t count=0,cellsSeen=0;
        for(const auto& [body,entries]:bodies){
            if(body<0||size_t(body)>=geometry->bodies.size()||entries.empty())return false;
            const auto& def=geometry->bodies[size_t(body)];
            const auto n=def.faceSize;
            if(n<2||n>512||!def.hasSurface())return false;
            for(const auto& [key,mesh]:entries){
                if(++cellsSeen>4096||key.face<0||key.face>=6||key.x<0||key.x>=n||key.y<0||key.y>=n||!mesh)return false;
                const auto triangles=planetSnowMeshTriangleCount(mesh->factor,mesh->fineEdges);
                if(!triangles||triangles>triangleCount-count||mesh->indices.size()!=size_t(triangles)*3||
                   mesh->vertices.empty()||mesh->vertices.size()>size_t(mesh->factor+1)*(mesh->factor+1))return false;
                for(const auto& v:mesh->vertices)if(!validPlanetSnowPoint(v.position)||v.depthRaw>planetSnowMeshMaxDepth||
                    v.uRaw>planetSnowMeshOne||v.vRaw>planetSnowMeshOne)return false;
                for(const auto index:mesh->indices)if(index>=mesh->vertices.size())return false;
                count+=triangles;
            }
        }
        return count==triangleCount;
    }
};
inline Vec3 planetSnowVec3(const PlanetSnowPoint& p)noexcept{
    return {Fixed::fromRaw(p[0]),Fixed::fromRaw(p[1]),Fixed::fromRaw(p[2])};
}
inline PlanetSnowPoint planetSnowPoint(Vec3 p)noexcept{return {p.x.raw,p.y.raw,p.z.raw};}
} // namespace aiverse::terraweave
