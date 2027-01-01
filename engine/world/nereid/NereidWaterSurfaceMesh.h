// NEREID stage 7B: game-independent water presentation geometry.
// Pure CPU geometry; no renderer, GPU or gameplay mutation. All floats here
// are PRESENTATION ONLY and must never feed deterministic ECS/physics.
#pragma once
#include "NereidGeometry.h"
#include "NereidRiverGrade.h"
#include "engine/world/fledge/WaterSheet.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstddef>
#include <cstring>
#include <utility>
#include <vector>

namespace nemi::lib::nereid {

enum class WaterSurfaceLod : uint8_t { Near, Medium, Far };
inline constexpr uint8_t kDiscGeomorphSteps=8;
// Near's 64-segment fan after two complete midpoint subdivisions has
// 1024 triangles and 256 boundary edges, hence 641 unique vertices.
inline constexpr uint32_t kDiscGeomorphMinVertices=641;
struct DiscGeomorphLod {WaterSurfaceLod lod;uint8_t step;};
// Advance from the actual resident key, not an elapsed frame clock.
// Step 0 is exact Near; step 8 has the exact Medium boundary with Near topology.
inline DiscGeomorphLod nextDiscGeomorphLod(
        WaterSurfaceLod resident,uint8_t step,WaterSurfaceLod desired){
    const int32_t next=fledge::nextDiscMorph(int32_t(resident),step,int32_t(desired));
    return {WaterSurfaceLod(next%4),uint8_t(next/4)};
}
// Presentation-only detail policy; Medium preserves the existing look.
enum class WaterRapidDetail : uint8_t { Low=0, Medium=1, High=2 };
// CPU reference of the GPU analytic mapping. The barycentric coefficient of
// the odd corner is reconstructed from the fine fan wedge, so subdivided
// vertices move exactly with their parents, without extra vertex attributes.
inline std::pair<float,float> discGpuMorphPosition(float x,float z,float factor){
    const auto at=fledge::discMorph(x,z,factor);
    return {at.x,at.z};
}
inline float discGpuMorphFactor(uint8_t step){return fledge::discMorphShare(step);}
struct WaterSurfaceMeshOptions {
    WaterSurfaceLod lod=WaterSurfaceLod::Medium;
    float cameraX=0, cameraZ=0;
    // Optional double-precision world anchor; output positions are relative.
    double originX=0, originZ=0;
    double originY=0; // subtract before converting water height to float
    // Opt-in precise camera for far-world ocean patch generation.
    bool preciseCamera=false;
    double cameraX64=0, cameraZ64=0;
    float oceanPatchRadius=256;
    float uvScale=0.05f;
    float foamWidth=3.0f;
    uint32_t maxVertices=65536;
    // Opt-in static tile ranges for large ocean/box surfaces. 1 = legacy.
    uint8_t rippleTileGrid=1; // N x N inner/box tiles, N<=8; rings add four ranges per outer level
    WaterRiverGradeComponent grade{};
    bool useGrade=false;
    // Opt-in nested LOD rings for Infinite oceans over large worlds; false
    // keeps the single camera-cell patch. An inner square of
    // 2*oceanInnerCells cells (oceanInnerCell metres) is surrounded by rings
    // whose cell size doubles until the half extent reaches oceanPatchRadius.
    // Ring seams are stitched (no T-junctions). The centre snaps to
    // oceanInnerCell*oceanInnerCells/2 metres, so the camera always stays
    // within a quarter of the inner square from its centre.
    bool oceanRings=false;
    float oceanInnerCell=0;       // metres; 0 = by lod: Near 2, Medium 4, Far 8
    uint16_t oceanInnerCells=16;  // half width of the inner square in cells; even, 4..64
    uint8_t discGeomorphStep=0; // internal opt-in Near disc presentation key, not authored
    bool oceanFollowCamera=false; // internal centered template residency, host-owned
};
struct WaterSurfaceVertex {
    float x=0,y=0,z=0,u=0,v=0,shore=0;
};
struct WaterTileRange {
    uint32_t firstIndex=0,indexCount=0;
    // World-space material sampling region. All four sectors of an outer
    // ring retain the original whole-ring region, not their geometry AABB.
    // The resident renderer derives the latter from actual indexed vertices.
    double centerX=0,centerZ=0;
    double minX=0,maxX=0,minZ=0,maxZ=0;
    bool materialSampleContinues=false; // reuse preceding contiguous ring sample
};
// Translate material sampling bounds independently of local geometry bounds.
inline WaterTileRange translatedOceanTile(WaterTileRange tile,double x,double z){
    tile.centerX+=x;tile.minX+=x;tile.maxX+=x;
    tile.centerZ+=z;tile.minZ+=z;tile.maxZ+=z;
    return tile;
}
struct WaterSurfaceMesh {
    std::vector<WaterSurfaceVertex> vertices;
    std::vector<uint32_t> indices;
    bool infinite=false;
    std::vector<WaterTileRange> tiles; // optional non-overlapping index partitions
    float normalX=0,normalZ=0;
    bool empty()const{return indices.empty();}
    size_t triangleCount()const{return indices.size()/3;}
};
// Generic material inputs for an RHI renderer. The current fallback bridge
// applies tint/foam/opacity; advanced refraction/caustics are future passes.
struct WaterSurfaceStyle {
    float deepR=0.08f, deepG=0.32f, deepB=0.43f;
    float foamR=0.68f, foamG=0.84f, foamB=0.85f;
    float foamStrength=0.65f;
    float opacity=0.73f;
    float specular=0.95f;
    float refractionStrength=0.f; // opt-in trace-tier opaque-scene refraction
    float absorption=0.f; // optical attenuation per metre, 0..4
    float shoreFoamDepth=0.f; // depth-based shallow foam width in metres, 0..20
    float depthTint=0.f; // deep-water tint contribution, 0..1
    float underwaterDistortion=0.f; // 0..1, compositor only
    float underwaterScattering=0.f; // 0..1, compositor only
    float rapidFoamStrength=0.f; // 0..1, opt-in current-generated whitewater
    float rapidFlowThreshold=3.f; // 0..100 m/s before foam begins
    float rapidNoiseScale=1.f; // 0.1..8 visual breakup frequency
    // Linear RGB for current-driven whitewater, distinct from shoreline foam.
    // Defaults reproduce Stage 38 hard-coded shader colour.
    float rapidFoamR=0.84f, rapidFoamG=0.93f, rapidFoamB=0.94f;
    WaterRapidDetail rapidDetail=WaterRapidDetail::Medium;
    // Suspended silt, 0..1. One authored value drives both views: from above
    // the bed fades sooner and the body turns milky; under water visibility
    // shrinks and the haze takes the silt colour. 0 keeps legacy optics.
    float turbidity=0.f;
    float siltR=0.42f, siltG=0.43f, siltB=0.31f; // linear in-scatter colour
};

// Effective optics after turbidity; renderers and the underwater view read
// this instead of the authored fields so above/below water always agree.
inline WaterSurfaceStyle resolvedWaterOptics(WaterSurfaceStyle s) {
    static_assert(offsetof(WaterSurfaceStyle,refractionStrength)==9*sizeof(float) && offsetof(WaterSurfaceStyle,depthTint)==12*sizeof(float) &&
                  offsetof(WaterSurfaceStyle,underwaterScattering)==14*sizeof(float) && offsetof(WaterSurfaceStyle,turbidity)==22*sizeof(float) &&
                  sizeof(WaterSurfaceStyle)==26*sizeof(float));
    float numbers[26];
    std::memcpy(numbers,&s,sizeof(s));
    fledge::waterOptics(numbers);
    std::memcpy(&s,numbers,sizeof(s));
    return s;
}

// Ocean ring policy shared by the mesh builder, residency keys and the
// renderer's flow-field bounds. Presentation only.
inline double oceanRingInnerCell(const WaterSurfaceMeshOptions& o) {
    if(o.oceanInnerCell>0)return double(o.oceanInnerCell);
    return o.lod==WaterSurfaceLod::Near?2.0:o.lod==WaterSurfaceLod::Medium?4.0:8.0;
}
inline constexpr int kMaxOceanRingLevels=16;
inline bool validOceanRings(const WaterSurfaceMeshOptions& o) {
    return std::isfinite(o.oceanInnerCell) && o.oceanInnerCell>=0 &&
        o.oceanInnerCell<=10000 && o.oceanInnerCells>=4 &&
        o.oceanInnerCells<=64 && o.oceanInnerCells%2==0;
}
// Levels including the inner square: the smallest count whose half extent
// covers oceanPatchRadius (capped at kMaxOceanRingLevels).
inline int oceanRingLevels(const WaterSurfaceMeshOptions& o) {
    return fledge::seaRingLevels(oceanRingInnerCell(o),o.oceanInnerCells,double(o.oceanPatchRadius));
}
inline double oceanRingExtent(const WaterSurfaceMeshOptions& o) {
    return oceanRingInnerCell(o)*double(o.oceanInnerCells)*
        double(uint64_t(1)<<unsigned(oceanRingLevels(o)-1));
}
inline double oceanRingSnapStep(const WaterSurfaceMeshOptions& o) {
    return oceanRingInnerCell(o)*double(o.oceanInnerCells)*0.5;
}
// Nearest multiple of step: |camera-centre| <= step/2. Idempotent for an
// already snapped value, so a key centre can be fed back as the camera.
inline double oceanRingCentre(double camera,double step) { return fledge::seaRingMiddle(camera,step); }

// Stateless visual mesh from one ECS WaterBody and optional footprint.
// Geometry must be static during this call; callers may cache/upload the
// result and rebuild when ECS water geometry, visual LOD or camera patch
// changes. Fluid wave offsets are GPU presentation only.
inline WaterSurfaceMesh buildWaterSurfaceMesh(
        const WaterBodyComponent& body,
        const WaterGeometryComponent* geometry=nullptr,
        WaterSurfaceMeshOptions options={}) {
    WaterSurfaceMesh mesh;
    if(!body.enabled || body.surfaceY<=body.bottomY ||
       !std::isfinite(options.uvScale) ||
       !std::isfinite(options.foamWidth) ||
       !std::isfinite(options.cameraX) ||
       !std::isfinite(options.cameraZ) ||
       !std::isfinite(options.oceanPatchRadius) ||
       !std::isfinite(options.originX) ||
       !std::isfinite(options.originZ) ||
       !std::isfinite(options.originY) ||
       (options.preciseCamera && (!std::isfinite(options.cameraX64) ||
                                  !std::isfinite(options.cameraZ64))) ||
       options.oceanPatchRadius<=0 || options.maxVertices<4 ||
       options.rippleTileGrid<1 || options.rippleTileGrid>8 ||
       options.foamWidth<0)return mesh;
    if(options.discGeomorphStep&&(options.discGeomorphStep>kDiscGeomorphSteps||
        options.lod!=WaterSurfaceLod::Near||body.footprint!=WaterFootprint::Disc||
        (geometry&&geometry->enabled)||options.useGrade||
        options.maxVertices<kDiscGeomorphMinVertices))return {};
    std::vector<double> nodes,slope;
    fledge::SheetKind kind=fledge::SheetKind::Box;
    if(geometry && geometry->enabled) {
        if(!validWaterGeometry(*geometry))return {};
        const bool river=geometry->kind==WaterGeometryKind::RiverSpline;
        kind=river?fledge::SheetKind::River:fledge::SheetKind::Lake;
        for(const auto& p:geometry->points) {
            nodes.push_back(p.x.toDouble());
            nodes.push_back(p.z.toDouble());
            if(river)nodes.push_back(p.halfWidth.toDouble());
        }
    }else{
        if(!validWaterBody(body))return {};
        const double cx=body.center.x.toDouble(),cz=body.center.z.toDouble();
        if(body.footprint==WaterFootprint::Infinite) {
            const double r=options.oceanPatchRadius;
            const double x=options.preciseCamera?options.cameraX64:double(options.cameraX);
            const double z=options.preciseCamera?options.cameraZ64:double(options.cameraZ);
            mesh.infinite=true;
            if(options.oceanRings) {
                if(!validOceanRings(options))return {};
                kind=fledge::SheetKind::Rings;
                nodes={x,z,oceanRingInnerCell(options),double(options.oceanInnerCells),double(oceanRingLevels(options))};
            }else{
                kind=fledge::SheetKind::Sea;
                nodes={x-r,x+r,z-r,z+r};
            }
        }else if(body.footprint==WaterFootprint::Box) {
            const double hx=body.halfExtents.x.toDouble(),hz=body.halfExtents.y.toDouble();
            nodes={cx-hx,cx+hx,cz-hz,cz+hz};
        }else{
            kind=fledge::SheetKind::Disc;
            nodes={cx,cz,body.radius.toDouble()};
        }
    }
    if(options.useGrade) {
        if(!validWaterRiverGrade(options.grade))return {};
        const double riseX=options.grade.risePerMetre.x.toDouble(),riseZ=options.grade.risePerMetre.y.toDouble();
        slope={options.grade.origin.x.toDouble(),options.grade.origin.y.toDouble(),riseX,riseZ};
        mesh.normalX=-float(riseX);mesh.normalZ=-float(riseZ);
    }
    fledge::waterSheet(kind,nodes,{options.originX,options.originZ,float(body.surfaceY.toDouble()-options.originY),
        options.uvScale,options.foamWidth,int32_t(options.lod),int32_t(options.rippleTileGrid),int32_t(options.discGeomorphStep),
        int32_t(std::min(options.maxVertices,uint32_t(INT32_MAX)))},slope,mesh);
    if(mesh.indices.empty())return {};
    return mesh;
}

} // namespace nemi::lib::nereid
