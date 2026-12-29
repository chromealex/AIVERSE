// LumaWeave screen-space direct-light + denoiser runtime (Metal, Vulkan).
// The kernels are engine/compute/shaders/luma_direct.fdg and luma_denoise.fdg.
// Clusters and candidate indices share one storage buffer (four buffer bindings).
// Explicit HDR DEPTH input only; no implicit G-buffer or legacy light ownership.
// One command buffer orders direct compute -> denoise compute -> (optional)
// composition. GPU readback fence acknowledges the batch on a later frame.
// The immediate encodedOutput(serial) may ONLY be read by an encoder appended
// to that SAME command buffer. Outside this case use confirmedOutput().
// The code is Fledge: engine/fledge/luma_screen.fdg, called by LumaScreen.cpp.
// Mutations/resizing/destruction are refused while a batch is in flight.
#pragma once
#include "LumaWeaveGpuPacket.h"
#include "LumaWeaveShadowGpuUpload.h"
#include "LumaWeaveShadowDiagnostics.h"
#include "GiGpuBvh.h"
#include "GiGpuBvhValidator.h"
#include "LumaWeavePagedGeometryUpload.h"
#include "GiGpuCasterRefitMetal.h"
#include "LumaWeaveTextureRetirement.h"
#include "../gfx/Gfx.h"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>

namespace nemi::render {

struct LumaScreenSettings {
    uint32_t maxPixels=16384;
    uint32_t maxSamples=4;
    uint64_t maxCandidateEvaluations=24000000;
    float maxHistoryWeight=.86f;
    float normalAgreement=.90f;
    float depthThreshold=.007f;
    float spatialDepthTolerance=.004f;
    float historyColorClamp=2.0f;
    float cameraCutMetres=2.0f;
    // Accepts the Exact estimator (dispatch samples = 0): full candidate
    // evaluation, per-candidate shadow rays, passthrough "denoise".
    bool exact=false;
};

class LumaWeaveScreenMetal {
public:
    static constexpr uint32_t kMarker=0x4c534d46u; // "LSMF"
    static constexpr uint32_t kAbsolutePixelCap=3840u*2160u; // Exact runs at view resolution

    struct SurfaceInputs {
        gfx::TextureHandle material{};      // RGB baseColor, A metallic
        gfx::TextureHandle normalRoughness{}; // signed world normal, roughness
        gfx::TextureHandle depth{};         // same view, independent receiver depth
        bool any() const {return material.valid()||normalRoughness.valid()||depth.valid();}
        bool complete() const {return material.valid()&&normalRoughness.valid()&&depth.valid();}
    };
    struct Submission {
        bool encoded=false,fenceQueued=false;
        uint64_t serial=0;
        uint64_t sourceRevision=0,geometryRevision=0;
        uint32_t width=0,height=0,samples=0;
        uint64_t maximumShadowRays=0;
        uint64_t maximumCandidateEvaluations=0;
        bool materialShaded=false; // true = already BRDF reflected, no albedo multiply
        bool gpuCasterStatusGated=false,gpuCasterStatusReadbackQueued=false;
        bool virtualShadows=false; // hybrid kernel encoded, not a measured hit count
        bool shadowCountersQueued=false;
    };
    struct Completion {
        bool completed=false,success=false;
        uint64_t serial=0;
        bool gpuCasterStatusGated=false,gpuCasterStatusKnown=false;
        uint32_t gpuCasterStatus=0; // meaningful only when Known; success requires exact complete
    };

    LumaWeaveScreenMetal();
    LumaWeaveScreenMetal(const LumaWeaveScreenMetal&)=delete;
    LumaWeaveScreenMetal& operator=(const LumaWeaveScreenMetal&)=delete;
    ~LumaWeaveScreenMetal();

    bool initialize(gfx::Device& dev,LumaScreenSettings settings={});

    // The host must have proven graphics GPU idle before destroying ACTIVE
    // resources. Resized resources are separately quarantined until a real
    // completion fence or explicit drainAfterGpuIdle().
    bool shutdown();

    size_t pendingRetiredTextures() const { return retiredTextures_.pendingCount(); }
    size_t unfencedRetiredTextures() const { return retiredTextures_.unfencedCount(); }
    // Only the backend's contiguous submitted/completed GPU timeline counts.
    // The compute completion marker is insufficient for HDR draw sampling.
    size_t collectRetiredTextures();
    // Call only after full graphics device/queue idle (not after a compute
    // marker). The GPU callback state must already have been polled.
    bool drainRetiredAfterGpuIdle();

    bool ready() const;
    bool pbrAvailable() const;
    // Exact estimator shadow rays at 1 (every pixel, default) or 2 (one pixel per 2x2 block, rotating
    // with the frame seed). At 2 every light is still shaded per pixel; only the visibility of the
    // shadow-casting lights is shared, as a luminance-weighted ratio filtered by eye-distance agreement,
    // and pixels with no agreeing neighbour trace their own rays. About a quarter of the shadow rays.
    void setExactShadowDownsample(uint32_t factor);
    uint32_t exactShadowDownsample() const;
    bool confirmedShaded() const;
    // An invalidated in-flight batch must not become confirmed when its
    // GPU fence arrives. Keep its ownership/fence, discard only history.
    void invalidateHistory()noexcept;
    bool busy() const;
    uint64_t sourceRevision() const;
    uint64_t clusterGeneration() const{return sourcePacket_.clusterGeneration;}
    uint64_t geometryRevision() const;
    bool pagedGeometryActive()const noexcept;
    bool ownsDevice(const gfx::Device& dev)const noexcept{return dev_==&dev;}
    bool gpuCasterGeometrySupported()const;
    bool gpuCasterSourcesSupported(bool overrides,bool deformed)const;
    bool gpuCasterGeometryActive()const noexcept;
    bool alphaGeometryActive()const noexcept;
    bool reliefGeometryActive()const noexcept;
    bool terrainReliefGeometryActive()const noexcept;
    bool geometryCurrentForScene(uint64_t sceneToken)const;
    const LumaWeavePagedGeometryUpload::Stats& pagedGeometryUploadStats()const noexcept{return pagedGeometry_.stats();}
    size_t sourceCount() const{return sourcePacket_.lights.size();}
    // The bounded cluster grid encloses every source's reach: nothing outside it is lit.
    bool gridBounds(float3& mn,float3& mx) const;
    // Most candidates / shadow casters one receiver can evaluate: the worst
    // cluster when the grid is bounded (encloses every source), else all.
    size_t worstCandidates() const;
    size_t worstShadowCasters() const;
    uint32_t width() const;
    uint32_t height() const;
    const LumaScreenSettings& settings() const{return settings_;}

    // No buffer release/reallocation while an old GPU command can read it.
    // Same-submission immutable transport. A previous compute may still
    // be pending: the upload owner retains separate fenced buffers.
    void revokeVirtualShadowPacket(){
        vsmShadowUpload_.revoke();
        if(dev_)vsmShadowUpload_.collect(*dev_);
    }
    void setVirtualShadowDiagnostics(bool enabled){vsmDiagnostics_=enabled;}
    const LumaVsmCounterReport& virtualShadowCounters()const{return vsmCounters_.latest();}
    uint64_t droppedVirtualShadowCounterReadbacks()const{return vsmCounters_.dropped();}
    bool stageVirtualShadowPacket(const LumaVsmGpuPacket& packet);
    LumaVsmGpuBinding virtualShadowBinding()const;
    bool setSources(const LumaGpuInputPacket& packet);
    bool setGeometry(const GiGpuBvh& bvh,uint64_t revision,
                     size_t maxTriangles=GiGpuBvh::kMaxTriangles);

    // The producer owns the only two paged slots and the actual kernels.
    // Source resources are borrowed from the current real ModelDraw barrier;
    // the host freezes them until the same submission finishes. No readback
    // of vertex/index data or acceptance of a caller-forged encoded receipt.
    bool setGpuCasterGeometry(std::span<const GiGpuBvhTri> prefix,
            std::span<const GiGpuVertexCasterRange> ranges,uint64_t revision,uint64_t sceneToken,
            size_t maxTriangles=GiGpuBvh::kMaxPagedTriangles,
            std::span<const GiGpuClusterCasterBatch> clusters={},
            std::span<const GiGpuDeformedCasterBatch> deformed={},const LumaGpuAlphaFixedTail* alpha=nullptr);
    // Explicit ALR2 fixed CPU prefix + ordinary GPU-owned geometry.
    // The encoder never attaches relief to unknown GPU-generated vertices.
    // All borrowed receipt/material data remains synchronous.
    bool setGpuReliefCasterGeometry(std::span<const GiGpuBvhTri> prefix,
            std::span<const GiCpuAlphaTriangle> prefixCoverage,
            std::span<const std::shared_ptr<const GiCpuAlphaImage>> images,
            std::span<const LumaGpuReliefBinding> bindings,
            std::span<const GiGpuVertexCasterRange> ranges,uint64_t revision,uint64_t sceneToken,
            size_t maxTriangles=GiGpuBvh::kMaxPagedTriangles,
            std::span<const GiGpuClusterCasterBatch> clusters={},
            std::span<const GiGpuDeformedCasterBatch> deformed={});
    // ALR3 native candidates are built once from the exact selected
    // terrain owner and scene roster, within this same checked barrier.
    bool setTerrainReliefGeometry(const LumaGpuTerrainReliefNativePacket& terrain,
            uint64_t revision,uint64_t sceneToken,size_t maxTriangles=GiGpuBvh::kMaxPagedTriangles,
            std::span<const GiGpuVertexCasterRange> ranges={},
            std::span<const GiGpuClusterCasterBatch> clusters={},
            std::span<const GiGpuDeformedCasterBatch> deformed={});
    // Explicit same-view CPU-authored alpha geometry. The host certifies
    // completeness/lifetime at the checked view barrier; no ordinary fallback.
    bool setAlphaGeometry(const GiCpuAlphaVisibility& snapshot,uint64_t revision,uint64_t sceneToken);
    // Explicit sorted CPU ALR2 only. Build from the current borrowed
    // receipts in this very call, not from a previously staged packet.
    // Share the existing alpha same-view stamp and no-history policy.
    bool setReliefGeometry(const GiCpuAlphaVisibility& snapshot,
            std::span<const LumaGpuReliefBinding> bindings,uint64_t revision,uint64_t sceneToken);

    bool resize(uint32_t w,uint32_t h);

    // Active Metal frame AFTER HDR scene pass has ended, BEFORE PostFx resolves.
    // Actual scene depth must be shader-readable, and matrices must use the
    // renderer's clip-depth and origin conventions (Metal zero-to-one NDC).
    Submission dispatch(gfx::TextureHandle sceneDepth,
                        uint32_t sceneWidth,uint32_t sceneHeight,
                        const mat4& inverseVP,const mat4& currentVP,
                        float3 eye,uint32_t samples,uint32_t frameSeed,
                        SurfaceInputs surface,
                        gfx::TextureHandle objectVelocity={},uint64_t checkedSceneToken=0);

    // No other command may modify the scene's render targets between the
    // compute kernel and this callback's command-buffer fence.
    // Same-current-frame compositing ONLY: called immediately after dispatch
    // by the PostProcess wrapper, before ending/submitting the command buffer.
    // GPU encoder order guarantees visibility even before the fence callback.
    gfx::TextureHandle encodedOutput(uint64_t serial) const;

    // This prior result is safe only for the exact prior camera/source revision.
    // Callers cannot blindly draw it on new frames of moving geometry.
    gfx::TextureHandle confirmedOutput() const;
    // Query only: no graphics borrow until confirmedOutput() is requested for a draw.
    bool canReuseConfirmedFor(const mat4& vp,float3 camera) const;

    // Required only when asynchronous RHI readback rejected an encoded batch.
    // The host MUST have a genuine independent GPU completion fence.
    bool confirmExternalCompletion(uint64_t serial,bool success);

    Completion poll();

private:
    struct State;
    bool setMixedGeometry(std::span<const GiGpuBvhTri> prefix,
            std::span<const GiGpuVertexCasterRange> ranges,uint64_t revision,uint64_t sceneToken,
            size_t maxTriangles,std::span<const GiGpuClusterCasterBatch> clusters,
            std::span<const GiGpuDeformedCasterBatch> deformed,const LumaGpuAlphaFixedTail* alpha,
            std::span<const GiCpuAlphaTriangle> prefixCoverage,
            std::span<const std::shared_ptr<const GiCpuAlphaImage>> images,
            std::span<const LumaGpuReliefBinding> bindings,
            const LumaGpuTerrainReliefNativePacket* terrain=nullptr);
    gfx::TextureHandle drawn(int32_t texture)const;

    gfx::Device* dev_=nullptr;
    std::unique_ptr<State> state_;
    LumaWeavePagedGeometryUpload pagedGeometry_;
    LumaGpuInputPacket sourcePacket_;
    LumaVsmGpuUpload vsmShadowUpload_;
    LumaVsmCounterReadbacks vsmCounters_;
    bool vsmDiagnostics_=false;
    LumaScreenSettings settings_{};
    LumaWeaveTextureRetirement retiredTextures_;
    mutable LumaWeaveGraphicsUseGate graphicsReaders_;
};

} // namespace nemi::render
