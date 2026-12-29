// Opt-in RHI clipmap geometry and bounded, fence-safe atlas owner.
// No backend-specific API calls, no ownership of terrain or the graphics device.
// GeometryClipmapGpuRenderer.cpp holds what callers share; variants, choices and lists of blocks are engine/fledge/land_passes.fdg.
#pragma once
#include "engine/render/GeometryClipmapMaskedCoverage.h"
#include "engine/render/GeometryClipmapBakedMorph.h"
#include "engine/render/GeometryClipmapHeightRhi.h"
#include "engine/render/GeometryClipmapLocalLighting.h"
#include "engine/render/LandProgram.h"
#include "engine/render/MacroTileModel.h"
#include "engine/render/TerrainControlDisplacement.h"
#include "engine/render/TerrainControlMacroGrains.h"
#include <cassert>
#include <memory>
#include <string>
#include <unordered_map>

namespace nemi::render {

enum class GeometryClipmapGpuPass { Colour, DepthOnly, VirtualFeedback, MaterialReceiver, SurfaceReceiver, SpotShadow, MirrorColour, StaticColour, LocalLightsColour, ReceiverColour };
struct GeometryClipmapAuxiliaryPasses {
    bool spotCaster=false;
    bool planarMirror=false;
    constexpr bool any()const noexcept{return spotCaster||planarMirror;}
};
inline constexpr bool geometryClipmapIsDepth(GeometryClipmapGpuPass pass) {
    return pass==GeometryClipmapGpuPass::DepthOnly||pass==GeometryClipmapGpuPass::SpotShadow;
}
inline constexpr bool geometryClipmapIsAuxiliary(GeometryClipmapGpuPass pass) {
    return pass==GeometryClipmapGpuPass::SpotShadow||pass==GeometryClipmapGpuPass::MirrorColour||
        pass==GeometryClipmapGpuPass::StaticColour||pass==GeometryClipmapGpuPass::LocalLightsColour||
        pass==GeometryClipmapGpuPass::ReceiverColour;
}
inline constexpr bool geometryClipmapMirrorFormat(gfx::PixelFormat f) {
    return f==gfx::PixelFormat::RGBA8||f==gfx::PixelFormat::RGBA16F;
}
inline constexpr bool geometryClipmapIsReceiver(GeometryClipmapGpuPass pass) {
    return pass==GeometryClipmapGpuPass::MaterialReceiver||pass==GeometryClipmapGpuPass::SurfaceReceiver;
}
inline bool geometryClipmapReceiverRouteStable(const TerrainControlPbrLease& material) {
    // Auto with a VT lease can switch to direct on a late pin refusal;
    // don't independently choose different routes for the two receivers.
    if(!material||!material->assets)return false;
    const auto mode=material->assets->textureMode;
    return material->virtualTexture?mode==TerrainControlTextureMode::Virtual:
        mode==TerrainControlTextureMode::Direct||mode==TerrainControlTextureMode::Auto;
}
struct GeometryClipmapGpuStats {
    uint64_t immutableBufferBytes=0, atlasBytes=0, uploadBytes=0;
    uint64_t uploadRectangles=0, drawCalls=0, triangles=0, deferred=0;
    uint32_t residentAtlases=0;
    uint64_t blockTests=0,blocksOmitted=0;
    uint64_t transitionBytes=0,transitionUploads=0,transitionDraws=0;
    uint64_t pbrDraws=0,virtualDraws=0,feedbackDraws=0,farControlDraws=0;
    uint64_t displacementUploads=0,displacementDraws=0,macroAppearanceDraws=0;
    uint64_t residualReferenceUploads=0;
    uint64_t macroReplayBinds=0,macroGrainDraws=0,macroGrainReplayBinds=0;
    uint64_t materialReceiverDraws=0,surfaceReceiverDraws=0;
    uint64_t macroReceiverColourDraws=0,macroMaterialReceiverDraws=0,macroSurfaceReceiverDraws=0;
    uint64_t spotShadowDraws=0,mirrorDraws=0,staticColourDraws=0,localLightDraws=0,receiverColourDraws=0;
    uint64_t bakedMorphUploads=0,bakedMorphDraws=0;
};

// A capture can retain this immutable token but cannot edit the backing atlas.
// The same owner must execute every draw that uses the token, so every read
// is associated with the actual current GPU submission fence.
struct GeometryClipmapGpuView {
    GeometryClipmapHeightWindow window;
    uint64_t observerId=0;
    GeometryClipmapDisplacementLease displacement;
    // The extra R32F slice in the SAME pinned atlas contains the original
    // finest-lattice heights before CPU displacement, not a second mesh.
    bool residualReference=false;
    GeometryClipmapBakedMorphLease bakedMorph; // exact uploaded R32F heights, masked route only
};
using GeometryClipmapGpuLease=std::shared_ptr<const GeometryClipmapGpuView>;

// Immutable, submission-local grain publication. Only the actual prepared
// view/material and projection may use this U6 in the main and tile passes.
class GeometryClipmapGpuRenderer;
struct GeometryClipmapMacroGrainView {
    const GeometryClipmapGpuRenderer* owner=nullptr;
    GeometryClipmapGpuLease geometry;
    TerrainControlPbrLease material;
    std::array<float,16> projection{};
    float3 towardCamera{};
    bool orthographic=false;
    TerrainControlMacroGrainGpuUniforms uniforms{};
    TerrainMacroReliefLease relief; // optional exact asset publication
    TerrainDisplacementResidualLease residual; // exact displaced-base proof
    gfx::PixelFormat sampleColorFormat=gfx::PixelFormat::RGBA16F;
    uint64_t fence=0;
};
using GeometryClipmapMacroGrainLease=std::shared_ptr<const GeometryClipmapMacroGrainView>;

// Captured ONLY after an actual main opaque indexed draw. These are
// borrowed buffer identities and exact U0, not another geometry selection.
struct GeometryClipmapReplayDraw {
    gfx::PipelineHandle pipeline{};
    gfx::BufferHandle vertex{},index{};
    GeometryClipmapDrawUniforms uniforms{};
    uint32_t firstIndex=0,indexCount=0;
    bool transition=false,virtualColor=false,far=false,appearance=false,grains=false;
};
using GeometryClipmapDrawRecorder=std::function<void(const GeometryClipmapReplayDraw&)>;

class GeometryClipmapGpuRenderer final {
public:
    explicit GeometryClipmapGpuRenderer(GeometryClipmapSettings settings={},uint32_t capacity=6);
    GeometryClipmapGpuRenderer(const GeometryClipmapGpuRenderer&)=delete;
    GeometryClipmapGpuRenderer& operator=(const GeometryClipmapGpuRenderer&)=delete;
    // GPU handles never implicitly outlive their Device or a capture callback.
    // The host must successfully shut down on the graphics owner thread.
    ~GeometryClipmapGpuRenderer() {assert(!device_ && "GeometryClipmap explicit shutdown required");}

    const GeometryClipmapSettings& settings() const noexcept {return settings_;}
    const GeometryClipmapGpuStats& stats() const noexcept {return stats_;}
    bool initialized() const noexcept {return ready_;}
    gfx::PixelFormat colourFormat() const noexcept {return colourFormat_;}
    const void* sourceIdentity()const noexcept{return sourceIdentity_;}
    bool ownsHeightSource(const GeometryClipmapHeightPages& pages)const noexcept{return source_==&pages;}
    const GeometryClipmapBlockTemplates* blockTemplates()const noexcept{return ready_?blockTemplates_.get():nullptr;}
    bool owns(const GeometryClipmapGpuLease& view) const noexcept;

    // Inside a recording frame but before any render pass. Failed partial
    // initialization retains its allocations until safe explicit shutdown.
    // No implicit retry, GPU idle wait or backend-specific resource escape.
    bool initialize(gfx::Device& d,gfx::PixelFormat format=gfx::PixelFormat::RGBA8);

    // One world cache per renderer/config; pass the same world source on all
    // calls. A new source or rollback must change its presentation epoch.
    // Exact already-published snapshots may be shared even while in flight.
    // Dirty uploads only mutate slots with no capture leases AND completed GPU
    // use. At capacity, return no lease rather than stall or reuse live memory.
    GeometryClipmapGpuLease prepare(gfx::Device& d,GeometryClipmapHeightPages& pages,
            uint64_t observerId,const GeometryClipmapPlan& plan,
            size_t maxTexels=kGeometryClipmapMaxHeightTexels,
            const GeometryClipmapDisplacementLease& displacement={},
            std::optional<GeometryClipmapBakedMorphSettings> bakedMorph={});

    // Preflight material resources and all requested color variants BEFORE
    // registering callbacks/suppressing fallback. Source revision is checked
    // at this barrier; a captured immutable frame may replay its old lease.
    bool preparePbr(const GeometryClipmapGpuLease& view,const TerrainControlPbrLease& material,
                    GeometryClipmapRenderOriginCm origin,bool transition=false);

    // Prewarm exact receiver permutations before the host may suppress any
    // fallback tiles. RGBA16F signed surface data, same vertex/atlas owner.
    bool prepareReceivers(const GeometryClipmapGpuLease& view,const TerrainControlPbrLease& material,
            GeometryClipmapRenderOriginCm origin,uint8_t mask,bool transition=false);

    // Strict Luma receiver group: all three ordinary HDR passes, same
    // material route and geometry, no analytic fragment depth.
    bool prepareCheckedReceivers(const GeometryClipmapGpuLease& view,const TerrainControlPbrLease& material,
            GeometryClipmapRenderOriginCm origin,bool transition=false);

    // Explicit selected masked MACRO receiver group. Direct near terrain
    // on an undisplaced base only; no residual/VT or far-control inference.
    bool prepareCheckedMacroReceivers(const GeometryClipmapGpuLease& view,
            const TerrainControlPbrLease& material,GeometryClipmapRenderOriginCm origin,
            const GeometryClipmapMacroGrainLease& grain,bool transition=false);

    // Optional auxiliary preflight, using the existing depth and colour
    // pipelines. The checked raster contract is available on Metal/Vulkan.
    // A mirror is only supported when its target matches the main colour
    // format, with a generation-stable ordinary PBR material route.
    bool prepareAuxiliary(const GeometryClipmapGpuLease& view,const TerrainControlPbrLease& material,
            GeometryClipmapRenderOriginCm origin,GeometryClipmapAuxiliaryPasses passes,
            bool transition=false);
    bool prepareStaticTemporal(const GeometryClipmapGpuLease& view,const TerrainControlPbrLease& material,
            GeometryClipmapRenderOriginCm origin,bool transition=false);
    bool prepareLocalLighting(const GeometryClipmapGpuLease& view,const TerrainControlPbrLease& material,
            GeometryClipmapRenderOriginCm origin,bool transition=false);

    // Prepare the exact same geometry and a linear RGBA8 feedback variant
    // outside a pass. Never compile/allocate inside the feedback callback.
    bool prepareVirtualFeedback(const GeometryClipmapGpuLease& view,
            const TerrainControlPbrLease& material,GeometryClipmapRenderOriginCm origin,
            bool transition=false);

    // Borrowed lease pins the atlas and its immutable window across captures.
    // The caller supplies the pass-specific matrix in the same rebased
    // coordinate system and matching target format/sample count (currently 1).
    // No allocations of the graphics card, uploads or waits inside the draw callback.
    // Returns whether everything was encoded, not that the graphics card drew it.
    bool draw(gfx::Device& d,const GeometryClipmapGpuLease& view,
            const std::array<float,16>& vp,GeometryClipmapRenderOriginCm origin,
            GeometryClipmapGpuPass pass=GeometryClipmapGpuPass::Colour,
            float morphCells=2.f,std::array<float,3> colour={0.28f,0.36f,0.19f},
            const TerrainControlPbrLease& material={},const std::function<void()>& bindSunFrame={},
            const TerrainControlFeedbackSelection* feedbackSelection=nullptr,
            const GeometryClipmapDrawRecorder& record={},const GeometryClipmapMacroGrainLease& grain={},
            const GeometryClipmapLocalLighting* localLighting=nullptr);

    // Validate the immutable range selection before scene submission. The
    // planner/host is responsible for matching this mask to its suppressed
    // terrain cells and the canonical sample snapshot. Not a public wire ABI.
    bool ownsMasked(const GeometryClipmapGpuLease& view,
                    const GeometryClipmapMaskedPlan& mask)const;

    // Upgrade the actual selected mask, not the caller's requested width.
    // The original immutable view remains pinned during preparation; it
    // must not be overwritten even if another observer is still using it.
    // No parent-bearing selected block or zero effective morph needs no
    // extra upload. Explicit positive morph cannot replace displacement.
    // source_ has the same owner-thread lifetime contract as prepare().
    GeometryClipmapGpuLease prepareSelectedBakedMorph(const GeometryClipmapGpuLease& base,
            const GeometryClipmapMaskedPlan& mask,size_t maxTexels=kGeometryClipmapMaxHeightTexels);

    // Called at the same owner-thread pre-pass barrier as prepare().
    // Transition meshes are immutable snapshots. A bounded slot owns a
    // CPU mask lease and its GPU allocation, so captured callbacks and
    // GPU-in-flight work cannot be overwritten. No allocations in draws.
    // The mask must not be modified after publication.
    bool prepareMasked(const GeometryClipmapGpuLease& view,
                       const std::shared_ptr<const GeometryClipmapMaskedPlan>& mask);

    // Same immutable VB/IB and atlas as the full path, no new uploads.
    // Masked spatial morph is pinned at tile boundaries; transition meshes
    // currently use unmorphed lattice heights.
    bool drawMasked(gfx::Device& d,const GeometryClipmapGpuLease& view,
            const GeometryClipmapMaskedPlan& mask,
            const std::array<float,16>& vp,GeometryClipmapRenderOriginCm origin,
            GeometryClipmapGpuPass pass=GeometryClipmapGpuPass::Colour,
            std::array<float,3> colour={0.28f,0.36f,0.19f},
            const TerrainControlPbrLease& material={},const std::function<void()>& bindSunFrame={},
            const TerrainControlFeedbackSelection* feedbackSelection=nullptr,
            const GeometryClipmapDrawRecorder& record={},const GeometryClipmapMacroGrainLease& grain={},
            const GeometryClipmapLocalLighting* localLighting=nullptr);

    // Optional native MACRO replay admission. Prepare BOTH original color
    // routes that can be selected in Auto, before any scratch encoder.
    // Failure leaves the ordinary terrain draw unchanged and unrepresented
    // custom opaque geometry still blocks composition.
    bool prepareMacroReplay(const GeometryClipmapGpuLease& view,
            const TerrainControlPbrLease& material,GeometryClipmapRenderOriginCm origin,
            bool transition=false,gfx::PixelFormat sampleFormat=gfx::PixelFormat::RGBA16F);

    // Prepare all phases before opening any main/scratch encoder. The
    // ordinary PBR/replay routes were prewarmed by the caller and remain
    // available on any optional grain failure. No new geometry resources.
    GeometryClipmapMacroGrainLease prepareMacroGrains(const GeometryClipmapGpuLease& view,
            const TerrainControlPbrLease& material,GeometryClipmapRenderOriginCm origin,
            const std::array<float,16>& vp,float3 towardCamera,bool orthographic,
            bool transition=false,gfx::PixelFormat sampleFormat=gfx::PixelFormat::RGBA16F);

    // CPU ray-only diagnostic admission; no shader/depth parity claim.
    // The host retains the exact prepared view/material and freezes both
    // authoritative maps until the synchronous diagnostic is complete.
    bool macroRaySourceCurrent(const gfx::Device& d,const GeometryClipmapGpuLease& view,
            const TerrainControlPbrLease& material,const GeometryClipmapMacroGrainLease& grain)const;

    // Only the canonical replay helper issues indexed draws. Bind the exact
    // captured main-pass resource/variant and U0; never recull or choose a
    // different VT route. Ordinary sources retain 6c1 metadata; grain
    // sources use phase-specific variants and the original immutable U6.
    bool bindMacroReplay(gfx::Device& d,const GeometryClipmapGpuLease& view,
            const std::shared_ptr<const GeometryClipmapMaskedPlan>& mask,
            const TerrainControlPbrLease& material,const GeometryClipmapReplayDraw& draw,
            const macro::TileModelUniforms& tile,bool nativeCentre,
            const std::function<bool()>& bindSunFrame,const GeometryClipmapMacroGrainLease& grain={},
            gfx::PixelFormat sampleFormat=gfx::PixelFormat::RGBA16F);

    // Between frames. A nonblocking release is possible once all recorded
    // use is completed. Explicit allowIdle is for host shutdown only.
    // A surviving capture lease always blocks destruction, even after idle.
    bool shutdown(gfx::Device& d,bool allowIdle=false);
private:
    struct Look;   // a variant of the shaders, LandWear of land_passes.fdg
    struct Request;
    struct Variant {
        gfx::ShaderHandle shader{};
        gfx::PipelineHandle pipeline{};
        bool ready=false;
        LandTexts texts;
    };
    struct Slot {
        gfx::TextureHandle texture{};
        std::optional<GeometryClipmapHeightWindow> window;
        GeometryClipmapGpuLease view;
        uint64_t fence=0,observerId=0;
        size_t bytes=0;
        bool referenceStorage=false;
    };
    struct TransitionSlot {
        gfx::BufferHandle vertex{},index{};
        std::shared_ptr<const GeometryClipmapMaskedPlan> mask;
        uint64_t fence=0;
        size_t bytes=0;
    };
    bool make(const Look& look);
    bool prepareLook(const Look& look);
    bool prepareBoth(Look look,bool transition);
    bool ready(const Look& look)const;
    bool grainsReady(Look look)const;
    gfx::PipelineHandle pipeline(const Look& look)const;
    bool frameReady(const GeometryClipmapGpuLease& view)const;
    bool materialReady(const GeometryClipmapGpuLease& view,const TerrainControlPbrLease& material,GeometryClipmapRenderOriginCm origin)const;
    bool grainMatches(const gfx::Device& d,const GeometryClipmapGpuLease& view,
            const TerrainControlPbrLease& material,const std::array<float,16>& vp,
            const GeometryClipmapMacroGrainLease& grain)const;
    bool drawWith(gfx::Device& d,const Request& r);
    Slot* slotOf(const GeometryClipmapGpuLease& view);
    void used(uint64_t fence){lastFence_=std::max(lastFence_,fence);}
    void releaseTransitionSlot(gfx::Device& d,TransitionSlot& slot);
    bool usable(const gfx::Device& d)const {
        return ready_&&device_==&d&&d.gpuHealthy()&&d.gpuSubmissionFence()!=0;
    }
    GeometryClipmapGpuLease defer(){++stats_.deferred;return {};}
    GeometryClipmapSettings settings_;
    std::unique_ptr<GeometryClipmapBlockTemplates> blockTemplates_;
    gfx::Device* device_=nullptr;
    GeometryClipmapHeightPages* source_=nullptr;
    const void* sourceIdentity_=nullptr;
    std::shared_ptr<gfx::GpuAllocationBudget> budget_;
    gfx::PixelFormat colourFormat_=gfx::PixelFormat::RGBA8;
    gfx::BufferHandle vertex_{};
    std::array<gfx::BufferHandle,5> index_{};
    std::array<uint32_t,5> counts_{};
    std::vector<Slot> slots_;
    std::vector<TransitionSlot> transitionSlots_;
    std::unordered_map<int,Variant> variants_; // by number() of land_passes.fdg
    size_t meshCharge_=0;
    uint64_t lastFence_=0;
    bool ready_=false;
    GeometryClipmapGpuStats stats_{};
};

} // namespace nemi::render
