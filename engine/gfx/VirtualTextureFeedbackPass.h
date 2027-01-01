// A pass that draws which pages of a virtual texture are seen, into its own small picture, and has it read some frames later:
// engine/fledge/page_feedback.fdg. The caller draws with a shader of its own, so no scene, camera or terrain is known here.
#pragma once
#include "engine/gfx/VirtualTextureFeedbackRuntime.h"
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace nemi::gfx {

// A pipeline that fits: one color of RGBA8, no blending, one sample. The caller adds the vertices and the culling.
inline PipelineDesc virtualTextureFeedbackPipelineDesc(ShaderHandle shader, bool depthAttachment = false) {
    PipelineDesc desc;
    desc.shader = shader;
    desc.colorFormat = PixelFormat::RGBA8;
    desc.colorAttachmentCount = 1;
    desc.sampleCount = 1;
    desc.blend = BlendMode::Opaque;
    desc.depthTest = depthAttachment;
    desc.depthWrite = depthAttachment;
    desc.colorWrite = true;
    desc.depthOnly = false;
    desc.label = "VirtualTextureFeedback";
    return desc;
}

// One draw of a renderer's list. `prepare` binds the uniforms of its material, inside the pass.
struct VirtualTextureFeedbackDraw {
    PipelineHandle pipeline;
    BufferHandle vertexBuffer;
    BufferHandle indexBuffer; // none: drawn without indices
    uint32_t count = 0;
    uint32_t first = 0;
    int32_t baseVertex = 0;
    uint32_t instances = 1;
    size_t vertexOffset = 0;
    size_t indexOffset = 0;
    std::function<bool(Device&)> prepare;
};

// Whoever knows what is seen. It is asked before the pass begins.
class VirtualTextureFeedbackDrawSource {
public:
    virtual ~VirtualTextureFeedbackDrawSource() = default;
    virtual bool collectFeedbackDraws(std::vector<VirtualTextureFeedbackDraw>& out) = 0;
};

class VirtualTextureFeedbackPass {
public:
    bool initialize(Device& device, int width, int height, VirtualTextureFeedbackConfig feedback, VirtualTexturePrefetchConfig prefetch,
                    size_t maxDeferredFrames = 8, bool depthAttachment = false);
    // What was seen before is forgotten. After a failure the pass is closed.
    bool resize(int width, int height);

    // In a frame, outside of a pass. The shader writes the numbers of VirtualTextureFeedback.h.
    bool begin();
    bool endAndCapture() { return end(true); }
    // Draws between the two. A callback that gives false or throws ends the pass, and its picture is not read.
    template<class DrawFeedback> bool renderAndCapture(DrawFeedback&& drawFeedback) {
        if (!begin()) return false;
        bool whole = false;
        try {
            whole = std::forward<DrawFeedback>(drawFeedback)(*device_);
        } catch (...) {
            end(false);
            throw;
        }
        return end(whole);
    }
    bool renderDrawsAndCapture(const std::vector<VirtualTextureFeedbackDraw>& draws);
    bool renderVisibleAndCapture(VirtualTextureFeedbackDrawSource& source);

    VirtualTexturePrefetchDispatch submitVisiblePages(VirtualTextureFileStreamer& streamer) { return readback_.submit(streamer); }
    struct FrameResult {
        VirtualTexturePrefetchDispatch visibility;
        size_t stagedGpuPages = 0;
        bool streamingReady = false;
    };
    // Once per frame, outside of a pass: asks for the pages and lets the streamer work.
    FrameResult updateStreaming(VirtualTextureFileStreamer& streamer, size_t maxNewGpuPages = 8,
                                const VirtualTextureFileStreamer::CompletionFn& completion = {});
    bool takeVisibleRegions(std::vector<VirtualTextureVisibleRegion>& out, VirtualTextureFeedbackStats* stats = nullptr) {
        return !active() && readback_.takeVisibleRegions(out, stats);
    }

    bool ready() const;
    bool active() const;
    bool pending() const { return readback_.pending(); }
    bool readyToSubmit() const { return readback_.readyToSubmit(); }
    TextureHandle texture() const;
    bool hasDepthAttachment() const { return depthTexture().valid(); }
    TextureHandle depthTexture() const;
    int width() const;
    int height() const;
    const std::string& lastError() const { return error_; }
    void shutdown();

private:
    bool end(bool whole);
    bool said(bool ok); // takes over the error of the object
    Device* device_ = nullptr;
    VirtualTextureFeedbackRuntime readback_;
    std::string error_;
};

} // namespace nemi::gfx
