// NEREID water resources of the forward renderer: the mobile and lite lit programs, the ripple atlas pool, GPU ripple
// selection, culling and feedback, the dual reflection pipeline and the per-view LOD decisions.
#pragma once
#include "NereidCapturePolicy.h"
#include "NereidMobileLite.h"
#include "NereidRippleAtlas.h"
#include "NereidRippleFeedback.h"
#include "NereidRippleGpuCull.h"
#include "NereidRippleGpuSelection.h"
#include "NereidRippleScheduler.h"
#include "NereidWaterGovernor.h"
#include "NereidWaveLodPolicy.h"
#include "Renderer3DItems.h"
#include "../gfx/Gfx.h"
#include <array>
#include <cstdint>
#include <vector>

namespace aiverse::render {
class Renderer3D;

class NereidWaterPass {
public:
    using DrawItem = renderer3d_detail::DrawItem;
    struct NereidCaptureControlStats {
        uint32_t drawn=0, skipped=0, culled=0; // source ranges, not GPU draw count
        uint32_t encodedDraws=0;
        uint64_t encodedTriangles=0;
    };
    struct RippleCullSlot {gfx::BufferHandle rows{};gfx::TextureHandle mask{};uint64_t fence=0;};
    struct RippleFeedbackPending {uint64_t tag=0,epoch=0;RippleFeedbackKey key{};double cpuEncodeMs=0;};
    struct RippleSelectionSlot {gfx::BufferHandle events{},rows{};gfx::TextureHandle source{},selected{};uint64_t fence=0;};
    void prepareAtlas(Renderer3D& r, gfx::PixelFormat targetFormat);
    void retireAtlas(); // release current view binding, not pooled storage
    void destroyAtlasPoolAfterIdle(Renderer3D& r);
    void prepareGpuCull(Renderer3D& r, uint32_t eventCount);
    void prepareGpuSelection(Renderer3D& r);
    void pollFeedback(Renderer3D& r);
    void materializeDeferredPackets(Renderer3D& r, bool preserveGpuRows);
    void materializeDeferredPacket(DrawItem& item);
    bool prepareDualReflectionPipeline(Renderer3D& r, gfx::PixelFormat format);
    void resolveMobilePrograms(Renderer3D& r, gfx::PixelFormat format);
    const bool& rangeCullingEnabled() const { return nereidRangeCullingEnabled_; }
    bool rippleAtlasBinding() const { return rippleAtlasBinding_; }
    // Mobile, lite and ripple atlas siblings of the lit blended program; `mp` is its pipeline.
    void initPrograms(gfx::Device& dev, const gfx::ShaderDesc& ls, gfx::PipelineDesc mp, int diagnosticMode);
    void shutdown(Renderer3D& r);   // the device is idle

private:
    friend class Renderer3D;   // the frame schedule and the public API
    gfx::ShaderHandle mobileBlendShader_;
    gfx::PipelineHandle mobileBlendPipe_;
    // NereidMobileLite.h: exact lite sibling of mobileBlendPipe_ for open-water packets.
    gfx::ShaderHandle mobileLiteShader_;
    gfx::PipelineHandle mobileLitePipe_;
    bool mobileLiteRequested_=false,packLiteRipples_=false,mobileLiteReported_=false;
    uint64_t mobileLiteDraws_=0,mobileLiteFallbackDraws_=0;
    gfx::ShaderHandle nereidDualReflectionShader_;
    gfx::PipelineHandle nereidDualReflectionPipe_;
    bool nereidDualReflectionAttempted_=false,nereidDualReflectionPipelineReady_=false;
    // A tagged NEREID water surface was reflected: the dual pipeline (and its asynchronous HDR
    // variant on Metal) is prepared ahead of the first governor transition, so the transition's
    // first frames do not fall back to the single target while it compiles.
    bool nereidTaggedReflectionSeen_=false,nereidDualReflectionWarm_=false;
    gfx::ShaderHandle rippleAtlasShader_;
    gfx::PipelineHandle rippleAtlasPipe_;
    gfx::TextureHandle rippleAtlasTexture_;
    std::array<gfx::TextureHandle,NereidRippleAtlas::poolSlots> rippleAtlasPool_{};
    std::array<NereidRippleAtlasSlotState,NereidRippleAtlas::poolSlots> rippleAtlasPoolStates_{};
    std::vector<NereidRippleAtlasRange> rippleAtlasRanges_;
    NereidRippleAtlasStats rippleAtlasStats_{};
    bool rippleAtlasRequested_=false,rippleAtlasBinding_=false;
    bool rippleGpuCullRequested_=false,rippleGpuCullShader_=false;
    gfx::ComputeHandle rippleGpuCullKernel_{};
    std::array<RippleCullSlot, NereidRippleAtlas::poolSlots> rippleCullSlots_{};
    gfx::TextureHandle rippleCullMask_{};
    bool rippleSelectionRequested_=false,rippleSelectionShader_=false;
    RippleSchedulerMode rippleSchedulerMode_=RippleSchedulerMode::Auto;
    RippleSchedulerLoad rippleSchedulerLoad_{};
    NereidWaterBudget waterGovernorBudget_{};
    bool rippleSchedulerAccepted_=false,rippleFeedbackEnabled_=false;
    RippleFeedbackHistory rippleFeedback_{};
    std::vector<RippleFeedbackPending> rippleFeedbackPending_;
    gfx::ComputeHandle rippleSelectionKernel_{};
    std::array<RippleSelectionSlot,NereidRippleAtlas::poolSlots> rippleSelectionSlots_{};
    gfx::TextureHandle rippleSelectionTexture_{},rippleSelectionSource_{};
    std::vector<uint8_t> rippleSelectionRows_;
    bool mobileWaveLod_=false,mobileOpticsLod_=false;
    // Deferred GL builds (Device::deferredShaderBuild): the mobile water programs are created without a blocking
    // link at init (issue #329); resolveNereidMobilePrograms checks their status before the first water draw and
    // falls back (no LOD defines, then the ordinary blend pipeline; lite is dropped) if one failed to build.
    bool nereidMobilePending_=false,nereidLitePending_=false;
    gfx::ShaderDesc nereidMobileBaseShader_{};
    gfx::PipelineDesc nereidMobilePipeDesc_{};
    NereidWaveLodDecision waveLodDecision_{},opticsLodDecision_{};
    bool nereidCaptureOnlyDiagnostic_=false;
    bool nereidRangeCullingEnabled_=true;
    bool nereidRangeBatchingEnabled_=true;
    NereidCaptureControlStats nereidCaptureControlStats_{};
    // NEREID: only the selected water plane can sample this frame's planar RTT.
    // Reset every beginScene; secondary elevations use SSR/environment only.
    bool reflectionPlaneValid_ = false;
    float reflectionPlaneY_ = 0.f;
};

} // namespace aiverse::render
