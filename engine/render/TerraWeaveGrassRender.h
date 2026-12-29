// TerraWeave: bounded grass patch RHI adapter. Thousands of blades become
// one draw per visible patch, not one ECS entity / draw call per blade.
// Works with existing Renderer3D::drawModel and gfx::Device on its owner thread.
#pragma once
#include "engine/world/TerraWeaveGrassCover.h"
#include "engine/world/TerraWeaveGrassSpecies.h"
#include "engine/render/Model.h"
#include "engine/render/Subsurface.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/TerraWeaveVertexWind.h"
#include "engine/render/TerraWeaveSnowVisualPolicy.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::terraweave {

struct GrassRenderOriginCm {
    int64_t x=0,y=0,z=0;
};

struct GrassRenderQuality {
    uint32_t maxBladesPerPatch=1024; // 1..8192, stable bounded samples
    bool crossedBlades=true;         // 2 triangles instead of 1 per blade
    uint32_t maxGpuPatches=128;      // 1..256
    uint32_t maxUploadsPerFrame=2;   // 1..8
    uint32_t bladeSegments=1;       // 1..4; 2+ uses bent tapered ribbons
    uint32_t bladeHeightCm=26;      // 4..150
    uint32_t bladeHalfWidthCm=3;    // 1..12
    uint32_t bladesPerTuft=1;      // 1..32, stable shared centre
    uint32_t tuftRadiusCm=18;      // 1..100
    uint32_t sourceSamples=0;      // 0=own cap; LOD source sampling budget, <=8192
    uint32_t sampleStride=1;      // 1..8; LOD keeps seeded tuft centres
    uint32_t heightVariationPermille=250; // 0..600, symmetric size variation
    bool naturalBlades=false; // seeded pigment, narrow shoulder and varied sweep; no extra geometry
    // Optional meadow: species mix + world-anchored clumps + macro fields
    // (engine/world/TerraWeaveGrassSpecies.h). Empty = legacy generator,
    // byte-identical output. Set bladeSegments to 3..4 for curved blades.
    GrassMeadow meadow{};
};

void validateGrassRenderQuality(const GrassRenderQuality& q); // throws std::invalid_argument

inline bool sameGrassPresentation(const GrassPatch& a,const GrassPatch& b) {
    return a.key==b.key &&
        a.bounds.minX==b.bounds.minX && a.bounds.minZ==b.bounds.minZ &&
        a.bounds.maxX==b.bounds.maxX && a.bounds.maxZ==b.bounds.maxZ &&
        a.maximumBlades==b.maximumBlades &&
        a.coveragePermille==b.coveragePermille &&
        a.environment==b.environment && a.seed==b.seed;
}

using GrassSoilHeight=std::function<int32_t(int64_t,int64_t)>;
using GrassPlacementFilter=std::function<bool(int64_t,int64_t)>;

// Optional host-supplied presentation overlay (2026-11-21). TerraWeave keeps
// owning grass coverage; a host (e.g. engine/world/PhysisNatureGrass.h for
// PHYSIS wildfire) only tells the renderer how each blade LOOKS. Nothing here
// is written back to GrassPatch, Earthworks or any ECS.
struct GrassFireSample {
    uint16_t charPermille=0;   // 0 fresh .. 1000 burned to stubble/ash
    uint16_t firePermille=0;   // flames on this blade right now
};
using GrassFireSampler=std::function<GrassFireSample(int64_t xCm,int64_t zCm)>;
struct GrassPresentationOptions {
    GrassFireSampler fire;     // empty: unchanged legacy appearance
    bool windSway=false;       // root->tip vertex alpha weights + canopyWindGraph
    GrassSoilHeight snowDepth; // physical overlay cm, not an edited soil height
};
// Burning blades glow through a second, emissive primitive. Bloom of that
// emission belongs to PRISMA; actual flames/smoke to SpectraFX.

// The blades are made in Fledge: engine/fledge/grass_patch.fdg, called by engine/render/fledge/GrassPatch.cpp.
// Triangles one meadow blade can take (leaf ribbon + optional crossed head).
uint32_t meadowBladeTriangleBound(uint32_t segments);

// Recommended meadow renderer budgets per device tier. Mobile keeps
// resident patches, blades and segments low. Upper bound of LOD0 triangles
// submitted per frame: grassTriangleBudget(quality).
enum class GrassTier : uint8_t {Mobile=0,Medium=1,High=2};
GrassRenderQuality meadowGrassQuality(GrassTier tier,GrassMeadow meadow);
uint64_t grassTriangleBudget(const GrassRenderQuality& q);

// Pure CPU model generation; bounded indexed opaque ribbons per
// sampled blade. No per-patch alpha textures or unique shader variants. Nothing for a patch without a blade.
// With a meadow every blade gets a species, a world-anchored clump and its own shape and pigment; crossedBlades, bladesPerTuft,
// tuftRadiusCm and heightVariation belong to the species and clumps then, and bladeSegments caps the segments of the species.
std::unique_ptr<render::Model> makeGrassPatchModel(
        const GrassPatch& patch,const GrassSoilHeight& ground,
        GrassRenderQuality quality={}, const GrassPlacementFilter& allows={},
        const GrassPresentationOptions* presentation=nullptr);

// One shared authored density chain for both resident native patches and
// offline export. CPU generation happens only on patch upload/rebuild.
std::unique_ptr<render::Model> makeGrassPatchLodModel(
        const GrassPatch& patch,const GrassSoilHeight& ground,
        GrassRenderQuality quality={},const GrassPlacementFilter& allows={},
        const GrassPresentationOptions* presentation=nullptr);

// Device-owned residency/culling. Caller publishes new patch snapshots after
// one ECS tick and provides a terrain sampler valid on the current owner
// thread only. No worker captures mutable Earthworks or runs gameplay code.
class GrassPatchRenderer {
public:
    explicit GrassPatchRenderer(GrassRenderQuality quality={})
        :quality_(quality) {validateGrassRenderQuality(quality_);}
    size_t residentPatches()const{return resident_.size();}
    const GrassRenderQuality& quality()const{return quality_;}
    // Opt-in before resident publication: only actual retained geometry is
    // eligible for the mixed CPU caster route, never regenerated blades.
    bool setLumaCasterGeometryRetention(bool enabled)noexcept{
        if(!resident_.empty()&&enabled!=retainLumaCasterGeometry_)return false;
        retainLumaCasterGeometry_=enabled;return true;
    }
    uint64_t lumaPresentationRevision()const noexcept{return lumaPresentationRevision_;}
    void setQuality(GrassRenderQuality quality) {
        validateGrassRenderQuality(quality);
        if(quality.maxBladesPerPatch!=quality_.maxBladesPerPatch ||
           quality.crossedBlades!=quality_.crossedBlades ||
           quality.bladesPerTuft!=quality_.bladesPerTuft || quality.tuftRadiusCm!=quality_.tuftRadiusCm ||
           quality.sourceSamples!=quality_.sourceSamples || quality.sampleStride!=quality_.sampleStride || quality.heightVariationPermille!=quality_.heightVariationPermille || quality.naturalBlades!=quality_.naturalBlades ||
           quality.bladeSegments!=quality_.bladeSegments ||
           quality.bladeHeightCm!=quality_.bladeHeightCm ||
           quality.bladeHalfWidthCm!=quality_.bladeHalfWidthCm ||
           quality.meadow!=quality_.meadow)
            for(const auto& [key,entry]:resident_){
                (void)entry;dirty_.insert(key);
            }
        quality_=quality;++lumaPresentationRevision_;
    }

    // Optional presentation overlay (see GrassPresentationOptions). The
    // signature callback returns a cheap appearance hash per patch rectangle
    // (e.g. NaturePresentationFrame::signature); a patch is rebuilt only when
    // its hash changes, still within maxUploadsPerFrame.
    void setPresentation(GrassPresentationOptions options,
                         std::function<uint64_t(const RectCm&)> signature={}) {
        const bool layout=options.windSway!=presentation_.windSway ||
                          bool(options.fire)!=bool(presentation_.fire)||
                          bool(options.snowDepth)!=bool(presentation_.snowDepth);
        presentation_=std::move(options);
        signature_=std::move(signature);
        if(layout)invalidateAll();
        ++lumaPresentationRevision_;
    }
    void clearPresentation(){setPresentation({}, {});}
    // Separate owner slot for TerraWeave's committed snow geometry.
    // Fire/wind overlays remain intact. Dirty bounds are inclusive;
    // nullopt requests full invalidation (activation/restore/grid change).
    void setSnowDepth(GrassSoilHeight depth,const std::optional<std::vector<RectCm>>& dirty){
        const bool changed=bool(depth)!=bool(snowDepth_);
        auto next=dirty_;
        for(const auto& [id,resident]:resident_){
            const auto& b=resident.patch.bounds;
            if(changed||!dirty||std::any_of(dirty->begin(),dirty->end(),[&](const RectCm& r){
                return b.minX<=r.maxX&&b.maxX>=r.minX&&b.minZ<=r.maxZ&&b.maxZ>=r.minZ;
            }))next.insert(id);
        }
        snowDepth_=std::move(depth);dirty_.swap(next);
    }
    // Optional deferred GPU retirement (editor: Editor::retirePreviewModel).
    // Without it replaced models are released immediately, as before.
    void setModelRetirement(std::function<void(std::unique_ptr<render::Model>&)> retire){
        retire_=std::move(retire);
    }
    // Per-frame wind for windSway (world m/s, x/z), animation phase radians
    // and gust 0..1. Bounded tip lean 0.14 m at >= 16 m/s.
    void setWind(float xMetresPerSecond,float zMetresPerSecond,
                 float phaseRadians,float gust=0.0f) {
        const auto finite=[](float v){return std::isfinite(v)?v:0.0f;};
        const float x=finite(xMetresPerSecond),z=finite(zMetresPerSecond);
        const float speed=std::sqrt(x*x+z*z);
        const float lean=0.14f*std::clamp(speed/16.0f,0.0f,1.0f);
        const float k=speed>1e-4f?lean/speed:0.0f;
        wind_={x*k,z*k,finite(phaseRadians),std::clamp(finite(gust),0.0f,1.0f)};
        ++lumaPresentationRevision_;
    }

    // Mark only grass whose footprint intersects disturbed ground.
    // Native ECS rollback/save restore invalidates all retained render
    // geometry without touching authoritative grass coverage.
    void invalidateAll(){
        for(const auto& [id,patch]:resident_){
            (void)patch;
            dirty_.insert(id);
        }
    }

    void notifyTerrainEdited(const EarthworkChange& change){
        if(change.vertices.empty())return;
        for(const auto& [id,resident]:resident_)
            if(resident.patch.bounds.minX<change.dirty.maxX &&
               resident.patch.bounds.maxX>change.dirty.minX &&
               resident.patch.bounds.minZ<change.dirty.maxZ &&
               resident.patch.bounds.maxZ>change.dirty.minZ)
                dirty_.insert(id);
    }

    // Submit at most N new/rebuilt GPU patch meshes. Old models stay resident
    // during upload failure; unused patches retire only once required patches
    // are ready (streamer load-before-unload).
    // Excludes blades (e.g. inside authored water). Applies to patches built
    // afterwards: call invalidateAll() when the filter changes.
    void setPlacementFilter(GrassPlacementFilter filter) {placement_=std::move(filter);}
    size_t update(gfx::Device& device,
                  std::span<const GrassPatch> visible,
                  const GrassSoilHeight& ground) {
        if(!ground || visible.size()>quality_.maxGpuPatches)
            throw std::invalid_argument("TerraWeave grass visible patch budget");
        std::map<uint64_t,GrassPatch> requested;
        checkGrassPatches(visible);
        for(const auto& patch:visible) {
            if(!patch.key || !requested.emplace(patch.key,patch).second)
                throw std::invalid_argument("TerraWeave grass duplicate key");
        }
        size_t uploaded=0;
        for(const auto& [id,patch]:requested) {
            const auto old=resident_.find(id);
            const uint64_t look=signature_?signature_(patch.bounds):0;
            if(old!=resident_.end() &&
               !dirty_.contains(id) &&
               sameGrassPresentation(patch,old->second.patch) &&
               old->second.signature==look)
                continue;
            if(uploaded>=quality_.maxUploadsPerFrame)break;
            auto options=presentation_;
            if(snowDepth_)options.snowDepth=snowDepth_;
            const bool overlay=options.windSway||bool(options.fire)||bool(options.snowDepth);
            // Old GPU models can still be in flight when snow removes
            // blades. Without a retirement queue require actual idle.
            if(snowDepth_&&old!=resident_.end()&&old->second.model&&!retire_&&!device.waitForResourceIdle())break;
            auto candidate=makeGrassPatchLodModel(patch,ground,quality_,placement_,
                                                  overlay?&options:nullptr);
            if(candidate) {
                render::prepareModelUpload(*candidate);
                if(!render::uploadModel(device,*candidate,false,true,retainLumaCasterGeometry_) ||
                   !candidate->vb.valid() || !candidate->ib.valid()) {
                    render::releaseModel(device,*candidate);
                    break; // retain previously published model and retry
                }
            }
            Resident next{patch,std::move(candidate),look};
            if(old!=resident_.end()){
                retire(device,old->second.model);
                old->second=std::move(next);
            } else resident_.emplace(id,std::move(next));
            dirty_.erase(id);
            ++lumaPresentationRevision_;++uploaded;
        }
        bool complete=true;
        for(const auto& [id,patch]:requested) {
            const auto found=resident_.find(id);
            if(found==resident_.end() ||
               dirty_.contains(id) ||
               !sameGrassPresentation(patch,found->second.patch)) {
                complete=false;
                break;
            }
        }
        if(complete)
            for(auto it=resident_.begin();it!=resident_.end();){
                if(!requested.contains(it->first)){
                    retire(device,it->second.model);
                    dirty_.erase(it->first);
                    it=resident_.erase(it);++lumaPresentationRevision_;
                }else ++it;
            }
        return uploaded;
    }

    void draw(render::Renderer3D& renderer,
              GrassRenderOriginCm origin={})const{
        for(const auto& [id,resident]:resident_){
            (void)id;
            if(!resident.model)continue;
            render::ModelDraw draw;
            draw.model=resident.model.get();
            draw.world=render::mat4::translate({
                float(resident.patch.bounds.minX-origin.x)*0.01f,
                float(-origin.y)*0.01f,
                float(resident.patch.bounds.minZ-origin.z)*0.01f
            });
            // Grass is RtSourceClass::Foliage: kept out of the ray tracing TLAS unless
            // Renderer3D::setRayTracingFoliage(true) (dense patches would bloat it).
            draw.flags=render::kDrawStatic|render::kDrawRtFoliage;
            if(!resident.model->materials.front().castShadow)draw.flags|=render::kDrawNoCastShadow;
            if(presentation_.windSway) {
                draw.useVertexParameters=true;
                draw.vertexParameters=wind_;
                draw.maxVertexOffsetMetres=0.25f;
            }
            renderer.drawModel(draw);
        }
    }

    void shutdown(gfx::Device& device){
        for(auto& [id,entry]:resident_) {
            (void)id;
            retire(device,entry.model);
        }
        resident_.clear();
        dirty_.clear();++lumaPresentationRevision_;
    }
private:
    struct Resident {
        GrassPatch patch{};
        std::unique_ptr<render::Model> model;
        uint64_t signature=0;
    };
    GrassRenderQuality quality_;
    bool retainLumaCasterGeometry_=false;
    uint64_t lumaPresentationRevision_=1;
    GrassPlacementFilter placement_;
    GrassPresentationOptions presentation_;
    GrassSoilHeight snowDepth_;
    std::function<uint64_t(const RectCm&)> signature_;
    std::function<void(std::unique_ptr<render::Model>&)> retire_;
    render::float4 wind_{0,0,0,0};
    void retire(gfx::Device& device,std::unique_ptr<render::Model>& model){
        if(!model)return;
        if(retire_)retire_(model);
        else render::releaseModel(device,*model);
    }
    std::map<uint64_t,Resident> resident_;
    std::set<uint64_t> dirty_;
};

} // namespace nemi::terraweave
