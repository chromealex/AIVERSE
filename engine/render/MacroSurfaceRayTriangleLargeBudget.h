#pragma once
// Stage 20P3: compact active receiver mapping rows without dropping
// ordinary/grid history or separating a point mapping from its inverse.
#include "MacroSurfaceRayPlanarSchedule.h"
#include <array>
#include <cstddef>

namespace aiverse::render::macro {
inline constexpr uint32_t maxSurfaceRayTriangleLargeFaces=16;
inline constexpr size_t maxSurfaceRayTriangleLargeMappingRows=8;
inline constexpr uint32_t maxSurfaceRayTriangleCompetitorTests=18u*2u*maxSurfaceRayPlanarAdaptiveSites;
inline uint32_t surfaceRayTriangleLargeSiteCap(uint32_t viewCap,uint32_t faces)noexcept{
    if(faces<3||faces>maxSurfaceRayTriangleLargeFaces||!viewCap||viewCap>maxSurfaceRayPlanarAdaptiveSites)return 0;
    return std::min(viewCap,maxSurfaceRayTriangleCompetitorTests/(18u*faces));
}
template<class Row,size_t N>
inline bool compactSurfaceRayTriangleMappings(const std::array<Row,N>& rows,
        std::array<Row,maxSurfaceRayTriangleLargeMappingRows>& out)noexcept{
    out={};std::array<Row,maxSurfaceRayTriangleLargeMappingRows> staged{};
    size_t used=0;
    for(size_t i=0;i<N;++i){
        const auto& row=rows[i];
        if(row.owners[0]==0.f){
            // A legal auxiliary row is consumed together with its owner.
            // Reject orphan nonzero payloads rather than guessing their role.
            for(float word:row.owners)if(word!=0.f)return false;
            for(float word:row.previousProjection)if(word!=0.f)return false;
            continue;
        }
        const bool point=row.owners[2]<0.f&&row.owners[3]<0.f;
        if(used+(point?2u:1u)>staged.size()||(point&&i+1>=N))return false;
        staged[used++]=row;
        if(point){
            const auto& aux=rows[++i];
            for(float word:aux.owners)if(word!=0.f)return false;
            staged[used++]=aux;
        }
    }
    out=staged;return true;
}
} // namespace aiverse::render::macro
