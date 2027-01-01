#pragma once
// The object behind RenderTargetSet and the feedback of virtual textures: engine/fledge/feedback_object.fdg. For those headers only.
#include "engine/gfx/VirtualTextureFeedback.h"
#include <memory>
#include <string>
#include <vector>

namespace nemi::gfx {

class PageFeedback {
public:
    explicit PageFeedback(Device& device);
    ~PageFeedback();
    PageFeedback(const PageFeedback&) = delete;
    PageFeedback& operator=(const PageFeedback&) = delete;

    bool call(int op, int64_t a = 0, int64_t b = 0);
    // Limits that both sides have have to be the same. Without a size: only the reading.
    bool open(int width, int height, bool depth, const VirtualTextureFeedbackConfig& seen, const VirtualTexturePrefetchConfig& ask, size_t frames);
    // Pictures of the GPU arrive between frames; this looks whether one has.
    void arrive();

    int64_t* row = nullptr; // numbers of a call
    std::string error;      // of the last call, or of the picture that came
    std::vector<VirtualTextureVisibleRegion> regions; // of TAKE and WANTS

    bool canDraw() const { return seen_[0]; }
    bool active() const { return seen_[1]; }
    bool pending() const { return seen_[2]; }
    bool fresh() const { return seen_[3]; }
    int width() const { return int(seen_[4]); }
    int height() const { return int(seen_[5]); }
    TextureHandle depth() const { return {uint32_t(seen_[6])}; }
    TextureHandle color(int i) const { return {i < 0 || i > 3 ? 0u : uint32_t(seen_[7 + i])}; }
    TextureHandle sampled(int i) const { return {i < 0 || i > 3 ? 0u : uint32_t(seen_[11 + i])}; }
    VirtualTextureFeedbackStats stats() const {
        const auto at = [this](int i) { return size_t(seen_[15 + i]); };
        return {at(0), at(1), at(2), at(3), at(4), at(5)};
    }

private:
    struct Self;
    std::unique_ptr<Self> self_;
    const int64_t* seen_ = nullptr;
};

} // namespace nemi::gfx
