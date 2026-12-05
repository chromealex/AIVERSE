// NEREID stage 9: opt-in water surface GPU residency for any native scene.
// Presentation only: caller explicitly owns the Device and releases before
// device teardown. Never called from deterministic ECS simulation.
#pragma once
#include "NereidWaterRenderer.h"
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>
#include <cstddef>

namespace aiverse::render {

struct NereidSurfaceKey {
    uint64_t sourceRevision=0; // host increments after body/geometry edits or rollback
    lib::nereid::WaterSurfaceLod lod=lib::nereid::WaterSurfaceLod::Medium;
    float uvScale=0, foamWidth=0, oceanPatchRadius=0;
    uint32_t maxVertices=0;
    uint8_t rippleTileGrid=1,discGeomorphStep=0;
    double patchX=0,patchZ=0; // relevant for infinite ocean only
    double originX=0,originZ=0; // local vertex basis, retained with GPU mesh
    double originY=0;
    lib::nereid::WaterSurfaceStyle style{};
    lib::nereid::WaterRiverGradeComponent grade{};
    bool useGrade=false;
    bool infinite=false;
    // Infinite ocean ring policy (patchX/Z is then the ring centre).
    bool oceanRings=false,oceanFollowCamera=false;
    float oceanInnerCell=0;
    uint16_t oceanInnerCells=0;
};

// Center a camera-relative ocean patch on a stable lattice: moving the
// camera within a cell does not re-upload an identical water mesh.
inline float nereidPatchAnchor(float camera,float radius) {
    if(!std::isfinite(camera) || !std::isfinite(radius) || radius<=0)
        return std::numeric_limits<float>::quiet_NaN();
    const double step=double(radius); // patch is 2*radius wide
    const double snapped=std::floor(double(camera)/step)*step;
    if(snapped < -double(std::numeric_limits<float>::max()) ||
       snapped > double(std::numeric_limits<float>::max()))
        return std::numeric_limits<float>::quiet_NaN();
    return float(snapped);
}

inline double nereidPatchAnchor64(double camera,double radius) {
    if(!std::isfinite(camera) || !std::isfinite(radius) || radius<=0)
        return std::numeric_limits<double>::quiet_NaN();
    return std::floor(camera/radius)*radius;
}
// Snapped ocean key coordinate: the legacy cell anchor, or the ring centre.
inline double nereidOceanPatch64(double camera,
        const lib::nereid::WaterSurfaceMeshOptions& opts) {
    if(!opts.oceanRings)return nereidPatchAnchor64(camera,double(opts.oceanPatchRadius));
    const double step=lib::nereid::oceanRingSnapStep(opts);
    if(!std::isfinite(camera) || !std::isfinite(step) || step<=0)
        return std::numeric_limits<double>::quiet_NaN();
    return lib::nereid::oceanRingCentre(camera,step);
}
// Mesh centre for a snapped key coordinate. The legacy patch is centred on
// its cell (anchor + r/2): the camera is inside [anchor, anchor+r), so at
// least r/2 of water remains in every direction. Centring the patch on the
// anchor itself (before 2026-11-22) let the far edge reach the camera just
// before the next cell switch.
inline double nereidOceanMeshCentre64(double patch,
        const lib::nereid::WaterSurfaceMeshOptions& opts) {
    return opts.oceanRings?patch:patch+0.5*double(opts.oceanPatchRadius);
}
inline double nereidOceanHalfExtent(const lib::nereid::WaterSurfaceMeshOptions& opts) {
    return opts.oceanRings?lib::nereid::oceanRingExtent(opts):double(opts.oceanPatchRadius);
}

// A flat camera-follow ring mesh is independent of the actual observer.
// Canonicalize both the upload key and CPU generator inputs; preserve Y.
inline lib::nereid::WaterSurfaceMeshOptions nereidOceanTemplateOptions(
        lib::nereid::WaterSurfaceMeshOptions opts,bool infinite){
    opts.oceanFollowCamera=opts.oceanFollowCamera&&infinite&&opts.oceanRings&&!opts.useGrade;
    if(opts.oceanFollowCamera){
        opts.preciseCamera=true;
        opts.cameraX=opts.cameraZ=0.f;
        opts.cameraX64=opts.cameraZ64=opts.originX=opts.originZ=0.0;
    }
    return opts;
}
inline NereidSurfaceKey makeNereidSurfaceKey(uint64_t revision,bool infinite,
        lib::nereid::WaterSurfaceMeshOptions opts,
        lib::nereid::WaterSurfaceStyle style={}) {
    opts=nereidOceanTemplateOptions(opts,infinite);
    NereidSurfaceKey key;
    key.sourceRevision=revision;
    key.grade=opts.grade;key.useGrade=opts.useGrade;
    key.originX=opts.originX;
    key.originZ=opts.originZ;
    key.originY=opts.originY;
    key.infinite=infinite;
    key.lod=opts.lod;
    key.uvScale=opts.uvScale;
    key.foamWidth=opts.foamWidth;
    key.maxVertices=opts.maxVertices;
    key.rippleTileGrid=opts.rippleTileGrid;
    key.discGeomorphStep=opts.discGeomorphStep;
    key.style=style;
    if(infinite) {
        key.oceanPatchRadius=opts.oceanPatchRadius;
        key.oceanRings=opts.oceanRings;
        key.oceanFollowCamera=opts.oceanFollowCamera;
        if(opts.oceanRings) {
            key.oceanInnerCell=float(lib::nereid::oceanRingInnerCell(opts));
            key.oceanInnerCells=opts.oceanInnerCells;
        }
        key.patchX=nereidOceanPatch64(
            opts.preciseCamera?opts.cameraX64:double(opts.cameraX),opts);
        key.patchZ=nereidOceanPatch64(
            opts.preciseCamera?opts.cameraZ64:double(opts.cameraZ),opts);
    }
    return key;
}

inline bool sameNereidSurfaceKey(const NereidSurfaceKey& a,
                                const NereidSurfaceKey& b) {
    const auto& x=a.style;const auto& y=b.style;
    return a.useGrade==b.useGrade && (!a.useGrade||lib::nereid::sameWaterRiverGrade(a.grade,b.grade)) && a.sourceRevision==b.sourceRevision &&
        a.infinite==b.infinite && a.lod==b.lod &&
        a.uvScale==b.uvScale && a.foamWidth==b.foamWidth &&
        a.maxVertices==b.maxVertices &&
        a.rippleTileGrid==b.rippleTileGrid && a.discGeomorphStep==b.discGeomorphStep &&
        a.oceanPatchRadius==b.oceanPatchRadius &&
        a.oceanRings==b.oceanRings && a.oceanFollowCamera==b.oceanFollowCamera && a.oceanInnerCell==b.oceanInnerCell &&
        a.oceanInnerCells==b.oceanInnerCells &&
        a.patchX==b.patchX && a.patchZ==b.patchZ &&
        a.originX==b.originX && a.originZ==b.originZ &&
        a.originY==b.originY &&
        x.deepR==y.deepR && x.deepG==y.deepG && x.deepB==y.deepB &&
        x.foamR==y.foamR && x.foamG==y.foamG && x.foamB==y.foamB &&
        x.foamStrength==y.foamStrength &&
        x.refractionStrength==y.refractionStrength &&
        x.absorption==y.absorption &&
        x.shoreFoamDepth==y.shoreFoamDepth &&
        x.depthTint==y.depthTint &&
        x.underwaterDistortion==y.underwaterDistortion &&
        x.underwaterScattering==y.underwaterScattering &&
        x.turbidity==y.turbidity && x.siltR==y.siltR && x.siltG==y.siltG && x.siltB==y.siltB &&
        x.rapidFoamStrength==y.rapidFoamStrength &&
        x.rapidFlowThreshold==y.rapidFlowThreshold &&
        x.rapidNoiseScale==y.rapidNoiseScale &&
         x.rapidFoamR==y.rapidFoamR &&
         x.rapidFoamG==y.rapidFoamG &&
         x.rapidFoamB==y.rapidFoamB &&
         x.rapidDetail==y.rapidDetail &&
        x.opacity==y.opacity &&
        x.specular==y.specular;
}

// These fields are baked into the uploaded per-vertex colour.
inline bool sameNereidWaterVertexStyle(
        const lib::nereid::WaterSurfaceStyle& a,
        const lib::nereid::WaterSurfaceStyle& b) {
    return a.deepR==b.deepR && a.deepG==b.deepG && a.deepB==b.deepB &&
           a.foamR==b.foamR && a.foamG==b.foamG && a.foamB==b.foamB &&
           a.foamStrength==b.foamStrength;
}
// Preserve full-key equality for external users while making upload
// identity ignore draw-only style (optics, whitewater palette and quality).
inline bool sameNereidSurfaceUploadKey(const NereidSurfaceKey& a,
                                      const NereidSurfaceKey& b) {
    if(!sameNereidWaterVertexStyle(a.style,b.style))return false;
    auto meshKey=a;
    meshKey.style=b.style;
    return sameNereidSurfaceKey(meshKey,b);
}

enum class NereidSurfaceUpdate { Unchanged, Uploaded, Failed };

struct NereidPreparedSurface {
    lib::nereid::WaterSurfaceMesh cpu;
    NereidSurfaceKey key{};
    // Exact bytes of the vertex/index arrays uploaded by MeshBuilder.
    // Driver allocation/stride overhead and temporary staging are excluded.
    size_t bufferBytes=0;
};
inline size_t nereidMeshBufferBytes(const lib::nereid::WaterSurfaceMesh& mesh) {
    if(mesh.vertices.size()>SIZE_MAX/sizeof(MeshVertex) ||
       mesh.indices.size()>SIZE_MAX/sizeof(uint32_t))return SIZE_MAX;
    const size_t vb=mesh.vertices.size()*sizeof(MeshVertex);
    const size_t ib=mesh.indices.size()*sizeof(uint32_t);
    return vb>SIZE_MAX-ib?SIZE_MAX:vb+ib;
}

// Bounds are derived from exact uploaded indices, including grade offsets.
inline NereidRangeBounds nereidIndexedRangeBounds(
        const lib::nereid::WaterSurfaceMesh& mesh,
        const lib::nereid::WaterTileRange& tile) {
    NereidRangeBounds result;
    if(!tile.indexCount || size_t(tile.firstIndex)>mesh.indices.size() ||
       size_t(tile.indexCount)>mesh.indices.size()-size_t(tile.firstIndex))return result;
    for(size_t i=tile.firstIndex;i<size_t(tile.firstIndex)+tile.indexCount;++i) {
        const auto index=mesh.indices[i];
        if(index>=mesh.vertices.size())return {};
        const auto& v=mesh.vertices[index];
        const float3 p{v.x,v.y,v.z};
        if(!std::isfinite(p.x)||!std::isfinite(p.y)||!std::isfinite(p.z))return {};
        if(!result.valid){result.lo=result.hi=p;result.valid=true;}
        else {result.lo=min3(result.lo,p);result.hi=max3(result.hi,p);}
    }
    return result;
}

class NereidSurfaceResident final {
public:
    NereidSurfaceResident()=default;
    NereidSurfaceResident(const NereidSurfaceResident&)=delete;
    NereidSurfaceResident& operator=(const NereidSurfaceResident&)=delete;
    NereidSurfaceResident(NereidSurfaceResident&&)=delete;
    NereidSurfaceResident& operator=(NereidSurfaceResident&&)=delete;

    bool needsUpdate(const lib::nereid::WaterBodyComponent& body,
            const lib::nereid::WaterGeometryComponent* geometry,
            uint64_t sourceRevision,
            lib::nereid::WaterSurfaceMeshOptions opts={},
            lib::nereid::WaterSurfaceStyle style={}) const {
        if(!body.enabled)return false;
        const bool infinite=(!geometry || !geometry->enabled) &&
            body.footprint==lib::nereid::WaterFootprint::Infinite;
        const auto key=makeNereidSurfaceKey(sourceRevision,infinite,opts,style);
        return !resident_ || !sameNereidSurfaceUploadKey(key,key_);
    }
    // Pure CPU work, safe outside the render/device update phase as long as
    // the copied body/geometry input remains immutable during preparation.
    static std::optional<NereidPreparedSurface> prepare(
            const lib::nereid::WaterBodyComponent& body,
            const lib::nereid::WaterGeometryComponent* geometry,
            uint64_t sourceRevision,
            lib::nereid::WaterSurfaceMeshOptions opts={},
            lib::nereid::WaterSurfaceStyle style={}) {
        if(!body.enabled || !validNereidWaterStyle(style))return std::nullopt;
        const bool infinite=(!geometry || !geometry->enabled) &&
            body.footprint==lib::nereid::WaterFootprint::Infinite;
        opts=nereidOceanTemplateOptions(opts,infinite);
        NereidPreparedSurface out;
        out.key=makeNereidSurfaceKey(sourceRevision,infinite,opts,style);
        if(infinite) {
            opts.preciseCamera=true;
            opts.cameraX64=nereidOceanMeshCentre64(out.key.patchX,opts);
            opts.cameraZ64=nereidOceanMeshCentre64(out.key.patchZ,opts);
        }
        out.cpu=lib::nereid::buildWaterSurfaceMesh(body,geometry,opts);
        if(out.cpu.empty())return std::nullopt;
        out.bufferBytes=nereidMeshBufferBytes(out.cpu);
        if(out.bufferBytes==SIZE_MAX)return std::nullopt;
        return out;
    }

    NereidSurfaceUpdate uploadPrepared(gfx::Device& device,
                                      const NereidPreparedSurface& prepared) {
        if(prepared.cpu.empty() || !validNereidWaterStyle(prepared.key.style))
            return NereidSurfaceUpdate::Failed;
        if(resident_ && sameNereidSurfaceUploadKey(prepared.key,key_))
            return NereidSurfaceUpdate::Unchanged;
        Mesh replacement=uploadNereidWaterSurface(device,prepared.cpu,
                                                   prepared.key.style);
        if(!replacement.vb.valid() || !replacement.ib.valid() ||
           replacement.indexCount==0) {
            releaseNereidWaterSurface(device,replacement);
            return NereidSurfaceUpdate::Failed;
        }
        releaseNereidWaterSurface(device,mesh_);
        mesh_=replacement;
        tiles_=prepared.cpu.tiles;
        rangeBounds_.clear();
        if(prepared.key.infinite&&prepared.key.oceanRings){
            rangeBounds_.reserve(tiles_.size());
            for(const auto& tile:tiles_)rangeBounds_.push_back(nereidIndexedRangeBounds(prepared.cpu,tile));
        }
        key_=prepared.key;
        gpuDiscStep_=0;
        resident_=true;
        return NereidSurfaceUpdate::Uploaded;
    }

    // The device must remain valid until release(). Same device required for
    // successive updates; call release(oldDevice) before device recreation.
    NereidSurfaceUpdate update(gfx::Device& device,
            const lib::nereid::WaterBodyComponent& body,
            const lib::nereid::WaterGeometryComponent* geometry,
            uint64_t sourceRevision,
            lib::nereid::WaterSurfaceMeshOptions opts={},
            lib::nereid::WaterSurfaceStyle style={}) {
        auto prepared=prepare(body,geometry,sourceRevision,opts,style);
        return prepared?uploadPrepared(device,*prepared):NereidSurfaceUpdate::Failed;
    }

    // Optics and rapid material changes do not touch the resident VB/IB.
    // Reject baked vertex tint changes (which must still reupload).
    bool setDrawStyle(lib::nereid::WaterSurfaceStyle style) {
        if(!resident_ || !validNereidWaterStyle(style) ||
           !sameNereidWaterVertexStyle(key_.style,style))return false;
        key_.style=style;
        return true;
    }

    // Only the scene's admitted ungraded, centered, complete Near Disc
    // path calls this. The immutable upload key always describes the VB.
    uint8_t gpuDiscStep()const{return gpuDiscStep_;}
    bool setGpuDiscStep(uint8_t step){
        if(step>lib::nereid::kDiscGeomorphSteps)return false;
        if(step&&(!resident_||key_.infinite||key_.useGrade||
            key_.lod!=lib::nereid::WaterSurfaceLod::Near||key_.discGeomorphStep||
            mesh_.indexCount!=3072||!tiles_.empty()))return false;
        const bool changed=gpuDiscStep_!=step;gpuDiscStep_=step;return changed;
    }
    const std::vector<lib::nereid::WaterTileRange>& tiles()const{return tiles_;}
    void drawTile(Renderer3D& renderer,const mat4& transform,
                  const lib::nereid::WaterTileRange& tile,
                  const std::array<float4,16>& ripples={},
                  const std::array<float4,16>& wakeShapes={},
                  float4 wind={},float4 hydraulics={},NereidFlowBinding flow={},NereidRippleSelectionQuery rippleSelection={})const {
        if(resident_ && tile.indexCount>0) {
            NereidRangeBounds bounds;
            if(rangeBounds_.size()==tiles_.size()&&!rangeBounds_.empty()){
                const auto it=std::lower_bound(tiles_.begin(),tiles_.end(),tile.firstIndex,
                    [](const auto& a,uint32_t first){return a.firstIndex<first;});
                if(it!=tiles_.end()&&it->firstIndex==tile.firstIndex&&it->indexCount==tile.indexCount)
                    bounds=rangeBounds_[size_t(it-tiles_.begin())];
            }
            drawNereidWaterSurface(renderer,mesh_,key_.style,transform,
                                   ripples,tile.firstIndex,tile.indexCount,
                                   wakeShapes,wind,hydraulics,std::move(flow),bounds,std::move(rippleSelection));
        }
    }
    void draw(Renderer3D& renderer,const mat4& transform=mat4::identity(),
              const std::array<float4,16>& ripples={},
              const std::array<float4,16>& wakeShapes={},
              float4 wind={},float4 hydraulics={},NereidFlowBinding flow={}) const {
        if(resident_)drawNereidWaterSurface(renderer,mesh_,key_.style,
                                          transform,ripples,0,0,wakeShapes,
                                          wind,hydraulics,std::move(flow),{},{},lib::nereid::discGpuMorphFactor(gpuDiscStep_));
    }
    void release(gfx::Device& device) {
        releaseNereidWaterSurface(device,mesh_);
        tiles_.clear();
        rangeBounds_.clear();
        resident_=false;
        gpuDiscStep_=0;
        key_={};
    }
    bool resident() const {return resident_;}
    uint32_t indexCount() const {return resident_?mesh_.indexCount:0;}
    const NereidSurfaceKey& key() const {return key_;}

private:
    Mesh mesh_{};
    std::vector<lib::nereid::WaterTileRange> tiles_;
    std::vector<NereidRangeBounds> rangeBounds_;
    NereidSurfaceKey key_{};
    bool resident_=false;
    uint8_t gpuDiscStep_=0;
};

} // namespace aiverse::render
