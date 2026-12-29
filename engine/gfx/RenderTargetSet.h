// Pictures to draw into, for a camera, an effect, a shadow map or a G-buffer: the code is engine/fledge/gpu_targets.fdg. The device has to
// live longer, or `shutdown` is called before it goes. Nothing of a simulation belongs here.
#pragma once
#include "engine/gfx/Gfx.h"
#include <array>
#include <memory>
#include <string>

namespace nemi::gfx {

class PageFeedback;

class RenderTargetSet {
public:
    struct Config {
        int width = 0, height = 0;
        TextureDimension dimension = TextureDimension::Texture2D;
        int layers = 1;      // 1 for 2D, 6 for Cube, 6*n for CubeArray
        int mipLevels = 1;   // each is drawn by itself
        int sampleCount = 1; // above 1 every color has a texture with one sample to read from
        int colorCount = 1;  // 0..4; 0 needs depth
        PixelFormat colorFormat = PixelFormat::RGBA8;
        bool perAttachmentFormats = false; // colorFormats and not colorFormat
        std::array<PixelFormat, kMaxRenderTargetColors> colorFormats{PixelFormat::RGBA8, PixelFormat::RGBA8, PixelFormat::RGBA8, PixelFormat::RGBA8};
        bool depth = false;
    };

    RenderTargetSet();
    ~RenderTargetSet();
    RenderTargetSet(const RenderTargetSet&) = delete;
    RenderTargetSet& operator=(const RenderTargetSet&) = delete;

    bool init(Device& device, const Config& config);
    bool begin(int mipLevel = 0, int arrayLayer = 0, bool clearColor = true, bool clearDepth = true, std::array<float, 4> rgba = {0, 0, 0, 0},
               float depthClear = 1.0f);
    void end();
    void shutdown();

    TextureHandle color(int index) const;
    TextureHandle sampledColor(int index) const; // with one sample, after `end`
    TextureHandle depth() const;
    PixelFormat colorFormat(int index) const {
        if (index < 0 || index >= config_.colorCount) return PixelFormat::Depth;
        return config_.perAttachmentFormats ? config_.colorFormats[size_t(index)] : config_.colorFormat;
    }
    const Config& config() const { return config_; }
    const std::string& lastError() const { return error_; }
    bool active() const;

private:
    std::unique_ptr<PageFeedback> object_; // while it is open
    Config config_;
    std::string error_;
};

} // namespace nemi::gfx
