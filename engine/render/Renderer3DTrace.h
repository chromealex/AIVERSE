// Opaque scene capture of the forward renderer: the shared colour and depth targets water, refraction and screen-space
// reflections read, the height field, and the settings of the traced effects.
#pragma once
#include "NereidCapturePolicy.h"
#include "NereidWaveLodPolicy.h"
#include "RenderSettings.h"
#include "SceneCaptureCachePolicy.h"
#include "../gfx/Gfx.h"
#include <cstdint>
#include <vector>

namespace aiverse::render {
class Renderer3D;

class SceneCapturePass {
public:
    struct SceneTarget { int w = 0, h = 0; bool hdr = false; gfx::TextureHandle color, depth; uint64_t lastUse = 0; };
    void setScreenReflections(float maxDistance, float thickness, int steps);
    // trace tier (Renderer3DTrace.cpp)
    bool init(Renderer3D& r);
    void shutdown(Renderer3D& r);
    bool begin(Renderer3D& r, int w, int h);   // SSR: opens the opaque pass into the scene targets
    void end(Renderer3D& r, const gfx::PassDesc& mainPass, int w, int h,bool nativeTransfer=false);
    void bindTextures(Renderer3D& r, int colorSlot, int depthSlot);   // after the capture: the scene targets, else placeholders
    void bindTraceTextures(Renderer3D& r);                                // lit pipeline: tex3 height, tex4/tex5 scene
    bool ssrThisFrame() const { return ssrThisFrame_; }
    void setSsrThisFrame(bool value) { ssrThisFrame_ = value; }
    uint32_t ssrFrameSeed() const { return ssrFrameSeed_; }
    void setSsrFrameSeed(uint32_t value) { ssrFrameSeed_ = value; }

private:
    friend class Renderer3D;   // the frame schedule and the public API

    // trace tier
    bool traceWanted_ = true;
    bool ssrThisFrame_ = false;
    float ssrDistance_ = 48.f, ssrThickness_ = 0.6f;   // screen-space reflection ray (setScreenReflections)
    int ssrSteps_ = 32;
    float ssrFrameDistance_ = 48.f, ssrFrameThickness_ = 0.6f;   // this frame (PRISMA effect or the above)
    int ssrFrameSteps_ = 32;
    uint32_t ssrFrameSeed_ = 0;   // per-frame SSR ray-offset seed (temporal colour resolve only)
    HeightField heightField_;
    std::vector<SceneTarget> sceneTargets_;   // keyed by size and HDR, shared by sequential views
    uint64_t sceneCaptureCacheBudget_=kSceneCaptureCacheBudget;
    NereidWaveLodDecision captureDecision_{};
    NereidCaptureTransferStats captureTransferStats_{};
    bool captureTransferDisabled_=false,captureDemandDisabled_=false;
    gfx::TextureHandle sceneColor_, sceneDepth_;   // this frame's capture
    bool customCaptureDemand_ = false, customCaptureTaken_ = false;   // requestOpaqueCapture / opaqueCaptureColor
    gfx::TextureHandle dummyDepth_, dummyHeight_;
    uint64_t traceFrame_ = 0;
    gfx::ShaderHandle blitShader_;
    gfx::PipelineHandle blitPipe_;
    gfx::BufferHandle blitVB_;
};

} // namespace aiverse::render
