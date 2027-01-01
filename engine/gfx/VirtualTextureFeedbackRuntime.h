// Reads a picture that names pages of a virtual texture back from the GPU and asks a streamer for those pages: engine/fledge/page_feedback.fdg.
// On the thread of the device only. Nothing waits for the GPU.
#pragma once
#include "engine/gfx/VirtualTextureFeedback.h"
#include "engine/gfx/VirtualTexturePrefetchAdapter.h"
#include <memory>
#include <string>
#include <vector>

namespace nemi::gfx {

class PageFeedback;

class VirtualTextureFeedbackRuntime {
public:
    VirtualTextureFeedbackRuntime();
    ~VirtualTextureFeedbackRuntime();
    VirtualTextureFeedbackRuntime(const VirtualTextureFeedbackRuntime&) = delete;
    VirtualTextureFeedbackRuntime& operator=(const VirtualTextureFeedbackRuntime&) = delete;

    bool initialize(Device& device, VirtualTextureFeedbackConfig feedback, VirtualTexturePrefetchConfig prefetch, size_t maxDeferredFrames = 8);
    // Of a linear RGBA8 target without blending, outside of a pass. One at a time.
    bool capture(TextureHandle target, TextureReadbackDesc subresource = {});
    // Once per frame. What a frame may not ask for comes in the next ones, maxDeferredFrames at most, unless there is a newer picture.
    VirtualTexturePrefetchDispatch submit(VirtualTextureFileStreamer& stream);
    // For pages that are drawn and not read from files. Not together with `submit`.
    bool takeVisibleRegions(std::vector<VirtualTextureVisibleRegion>& out, VirtualTextureFeedbackStats* stats = nullptr);

    bool pending() const;
    bool readyToSubmit() const;
    VirtualTextureFeedbackStats lastFeedbackStats() const;
    VirtualTexturePrefetchStats lastPrefetchStats() const { return planner_.stats(); }
    const std::string& lastError() const;
    void shutdown();

private:
    friend class VirtualTextureFeedbackPass;
    bool open(Device& device, int width, int height, bool depth, const VirtualTextureFeedbackConfig& feedback,
              const VirtualTexturePrefetchConfig& prefetch, size_t frames);
    std::unique_ptr<PageFeedback> object_; // while it is open
    VirtualTexturePrefetchPlanner planner_;
    std::string error_;
};

} // namespace nemi::gfx
