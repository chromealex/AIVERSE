// Nemi Studio — CPU terrain preview adapter for the current MapDoc document schema.
// No ImGui, GPU APIs, or genre-specific rendering calls. Not a replacement for
// the engine's full terrain/detail/water/planet renderer.
#pragma once
#include "apps/editor/core/MapDoc.h"
#include "apps/editor/fledge/Ground.h"
#include "apps/editor/core/TerraWeavePlanetCavernsDoc.h"
#include "engine/render/Renderer3D.h"
#include "engine/world/TerraWeaveCavernsArchive.h"
#include "engine/world/TerraWeaveCavernsSurfaceCut.h"
#include "apps/studio-native/StudioPlanetCavernsRim.h"
#include <string>
#include <limits>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace nemi::studio {
struct TerrainPreviewStats {
    int step = 0;
    size_t quads = 0;
    size_t triangles=0,cutEntrances=0,rejectedEntrances=0;
    bool handled=false; // valid heightfield, including an intentionally empty cut
    std::string cutDiagnostic;
};

inline int terrainDetailScale(const editor::MapData& d) {
    const int k=d.detailScale;
    return k>0 && k<=8 && d.w>0 && d.h>0 && d.w<INT32_MAX/k && d.h<INT32_MAX/k &&
        (uint64_t(d.w)*k+1)*(uint64_t(d.h)*k+1)==d.detail.size() ? k : 0;
}

inline fledge::GroundOfMap terrainPreviewGround(const editor::MapData& d, float levelHeight, bool baseGrid=false) {
    return {d.w,d.h,d.corners,d.heights,d.levels,levelHeight,baseGrid ? 0 : terrainDetailScale(d),d.detail};
}

inline float terrainPreviewCorner(const editor::MapData& d, int x, int z, float levelHeight = 1.5f) {
    return fledge::groundCorner(terrainPreviewGround(d,levelHeight,true),x,z);
}

inline float terrainPreviewHeight(const editor::MapData& d, float x, float z, float levelHeight = 1.5f, bool baseGrid=false) {
    return fledge::groundHeight(terrainPreviewGround(d,levelHeight,baseGrid),x,z);
}

inline float terrainMeshHeight(const editor::MapData& d, float x, float z, float levelHeight = 1.5f, bool baseGrid=false) {
    return fledge::drawnGroundHeight(terrainPreviewGround(d,levelHeight,baseGrid),x,z);
}

inline uint32_t terrainPreviewColor(char kind) { return fledge::groundColour(kind); }

inline void addPlanetChartTriangles(render::MeshBuilder& out,std::span<const world::Triangle> triangles){
    std::vector<float> numbers;
    numbers.reserve(triangles.size()*9);
    for(const auto& t:triangles)for(const auto& v:{t.a,t.b,t.c})
        numbers.insert(numbers.end(),{float(v.x.toDouble()),float(v.y.toDouble()),float(v.z.toDouble())});
    fledge::addGroundTriangles(out,numbers);
}
// The chart inspector draws the actual coarse spherical triangles in
// local tangent coordinates. Leave the surface intact until the planetary
// volume/collar preview has a matching native seam certificate.
inline TerrainPreviewStats buildPlanetChartPreview(const editor::MapData& map,
        render::MeshBuilder& out,uint64_t revision){
    TerrainPreviewStats stats;stats.handled=true;
    try{
        const auto region=editor::planet_caves::read(map);
        const auto patch=editor::planet_caves::captureLocalSurface(map,region.anchor,revision);
        addPlanetChartTriangles(out,patch.chartTriangles);
        stats.triangles=patch.chartTriangles.size();
        stats.quads=stats.triangles/2;
        stats.rejectedEntrances=region.volume.entrances.size();
        if(stats.rejectedEntrances)stats.cutDiagnostic="Planet chart solid until matching collar is ready";
    }catch(const std::exception& e){
        out.clear();stats.cutDiagnostic=e.what();
    }
    return stats;
}
inline size_t buildPlanetChartCutPreview(const terraweave::caverns::CaveSurfaceGroupPlan& plan,
        render::MeshBuilder& out){
    if(plan.patches.size()!=1||plan.rims.empty())
        throw std::invalid_argument("Caverns chart cut preview group");
    const auto& triangles=plan.patches.begin()->second.collision;
    addPlanetChartTriangles(out,triangles);
    return triangles.size();
}
inline TerrainPreviewStats buildTerrainPreview(const editor::MapData& d,
                                               render::MeshBuilder& out,
                                               float levelHeight = 1.5f, bool baseGrid=false) {
    namespace cave=terraweave::caverns;
    TerrainPreviewStats stats;
    if(d.extra.getStr("terrainPresentation","legacy")=="entities")return stats;
    if (d.planet() || d.w <= 0 || d.h <= 0 || d.w > 200000 || d.h > 200000) return stats;
    const int detail=baseGrid ? 0 : terrainDetailScale(d);
    const int scale=std::max(1,detail);
    const int width=d.w*scale, height=d.h*scale;
    const int step=std::max(1,(std::max(width,height)+255)/256);
    stats.step=step;stats.handled=true;
    const int nx=(width+step-1)/step,nz=(height+step-1)/step;
    std::vector<float> heights; // of the corners of all squares, each asked once
    if(!detail)heights=fledge::groundCorners(terrainPreviewGround(d,levelHeight,true),step);
    else {
        heights.reserve(size_t(nx+1)*size_t(nz+1));
        for(int iz=0;iz<=nz;++iz)for(int ix=0;ix<=nx;++ix)
            heights.push_back(d.detail[size_t(std::min(height,iz*step))*(width+1)+std::min(width,ix*step)]/16.f);
    }
    const fledge::GroundSquares squares{d.w,d.h,scale,step,heights};
    fledge::GroundHoles holes;
    if(!d.extra["terraweaveCaverns"].isNull()){
        try{
            const auto snapshot=cave::caveSnapshotFromJson(d.extra["terraweaveCaverns"]);
            std::vector<int64_t> shafts,filled;
            for(const auto& e:snapshot.entrances)shafts.insert(shafts.end(),{e.xCm,e.zCm,e.surfaceYcm,e.caveYcm,int64_t(e.radiusCm)});
            for(const auto& ball:snapshot.stamps)if(ball.mode==cave::CaveStampMode::Fill)
                filled.insert(filled.end(),{ball.center.x,ball.center.y,ball.center.z,int64_t(ball.radiusCm)});
            holes=fledge::groundHoles(squares,shafts,filled);
            stats.rejectedEntrances=size_t(holes.refused);
            stats.cutEntrances=snapshot.entrances.size()-stats.rejectedEntrances;
            if(*holes.why)stats.cutDiagnostic=holes.why; // the whole ground, with an explicit diagnostic
            else if(holes.refused)stats.cutDiagnostic="Some shafts are outside the terrain, do not reach its heightfield, or may be sealed by Fill";
        }catch(const std::exception& e){
            stats.cutDiagnostic=e.what();
        }
    }
    const size_t before=out.indices().size();
    fledge::addGround(out,squares,d.cells,holes);
    stats.quads=size_t(nx)*nz;stats.triangles=(out.indices().size()-before)/3;
    return stats;
}
} // namespace nemi::studio
