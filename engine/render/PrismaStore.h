#pragma once
// The pictures that PRISMA draws into and what waits for the card: engine/fledge/post_store.fdg.
#include "../gfx/Gfx.h"
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::render {

struct PrismaTarget {
    gfx::TextureHandle tex;
    int w = 0, h = 0;
    gfx::PixelFormat format = gfx::PixelFormat::RGBA8;
};

class PrismaStore {
public:
    using Size = int64_t;   // number of a size of the scene, 0: none
    void start(gfx::Device& device) { device_ = &device; }
    bool empty() const { return rows_[0] == 0; }

    Size size(int w, int h);             // becomes the one that was used last
    uint64_t uses() const { return uint64_t(rows_[2]); }   // how often one was asked for: once a frame and more
    Size known(int w, int h);            // 0 if it is not in use
    int retireOthers(const std::vector<int>& sizes);   // all but those of views: widths and heights
    PrismaTarget target(Size, int role, int w, int h, gfx::PixelFormat, bool smooth = true, const char* label = "postfx target");
    gfx::TextureHandle depth(Size, int w, int h, bool scratch = false);
    bool giveStorage(Size, PrismaTarget& scene);        // a scene for kernels, once for each target; false: it stays as it is
    bool prepareOtherScene(int w, int h, gfx::PixelFormat now, gfx::PixelFormat other);
    void dropOtherScenes();
    void wait(gfx::TextureHandle&);      // goes when the card has done all work until now
    void collect(uint64_t doneFence);
    void releaseWaiting();               // the card is idle
    void releaseAll();
    struct Waiting {
        int64_t sizes, retiredSizes, fenced, unfenced, graphWaits, graphLives, graphUnknown, graphLiveBytes, graphWaitingBytes, bytes, things;
    };
    Waiting waiting() const;
    void memory(std::vector<int64_t>& views, std::vector<int64_t>& owned, std::vector<int64_t>& viewOut, std::span<int64_t> out) const;

    // Rows with place for what one call may add.
    std::span<int64_t> rows();
    gfx::Device* device() const { return device_; }

private:
    gfx::Device* device_ = nullptr;
    std::vector<int64_t> rows_ = std::vector<int64_t>(4);
};

} // namespace nemi::render
