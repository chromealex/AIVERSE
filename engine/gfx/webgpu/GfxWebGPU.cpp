// WebGPU RHI backend (web build), stage W1: device, surface, buffers, textures, screen passes.
// Shaders, pipelines and draws arrive in W2 (shaders come from the offline WGSL pack, docs/webgpu.md).
// Conventions follow the Vulkan backend: clip depth [0,1], top-left viewport origin, immutable pipelines.
#include "engine/gfx/webgpu/WebGPU.h"

#if defined(AIVERSE_WITH_WEBGPU)
#include <webgpu/webgpu_cpp.h>
#include <emscripten/emscripten.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <unordered_map>
#include <vector>

namespace aiverse::gfx {
namespace {

wgpu::TextureFormat toWgpu(PixelFormat f) {
    switch (f) {
    case PixelFormat::RGBA8: return wgpu::TextureFormat::RGBA8Unorm;
    case PixelFormat::RGBA8_sRGB: return wgpu::TextureFormat::RGBA8UnormSrgb;
    case PixelFormat::R8: return wgpu::TextureFormat::R8Unorm;
    case PixelFormat::RG8: return wgpu::TextureFormat::RG8Unorm;
    case PixelFormat::Depth: return wgpu::TextureFormat::Depth24Plus;
    case PixelFormat::RGBA32F: return wgpu::TextureFormat::RGBA32Float;
    case PixelFormat::RGBA16F: return wgpu::TextureFormat::RGBA16Float;
    case PixelFormat::R16F: return wgpu::TextureFormat::R16Float;
    case PixelFormat::RG16F: return wgpu::TextureFormat::RG16Float;
    case PixelFormat::R32F: return wgpu::TextureFormat::R32Float;
    case PixelFormat::RG32F: return wgpu::TextureFormat::RG32Float;
    case PixelFormat::BC1: return wgpu::TextureFormat::BC1RGBAUnorm;
    case PixelFormat::BC1_sRGB: return wgpu::TextureFormat::BC1RGBAUnormSrgb;
    case PixelFormat::BC3: return wgpu::TextureFormat::BC3RGBAUnorm;
    case PixelFormat::BC3_sRGB: return wgpu::TextureFormat::BC3RGBAUnormSrgb;
    case PixelFormat::BC4: return wgpu::TextureFormat::BC4RUnorm;
    case PixelFormat::BC5: return wgpu::TextureFormat::BC5RGUnorm;
    case PixelFormat::BC6H_UFloat: return wgpu::TextureFormat::BC6HRGBUfloat;
    case PixelFormat::BC6H_SFloat: return wgpu::TextureFormat::BC6HRGBFloat;
    case PixelFormat::BC7: return wgpu::TextureFormat::BC7RGBAUnorm;
    case PixelFormat::BC7_sRGB: return wgpu::TextureFormat::BC7RGBAUnormSrgb;
    case PixelFormat::ETC2_RGB8: return wgpu::TextureFormat::ETC2RGB8Unorm;
    case PixelFormat::ETC2_RGB8_sRGB: return wgpu::TextureFormat::ETC2RGB8UnormSrgb;
    case PixelFormat::ETC2_RGBA8: return wgpu::TextureFormat::ETC2RGBA8Unorm;
    case PixelFormat::ETC2_RGBA8_sRGB: return wgpu::TextureFormat::ETC2RGBA8UnormSrgb;
    case PixelFormat::EAC_R11: return wgpu::TextureFormat::EACR11Unorm;
    case PixelFormat::ASTC_4x4: return wgpu::TextureFormat::ASTC4x4Unorm;
    case PixelFormat::ASTC_4x4_sRGB: return wgpu::TextureFormat::ASTC4x4UnormSrgb;
    case PixelFormat::ASTC_6x6: return wgpu::TextureFormat::ASTC6x6Unorm;
    case PixelFormat::ASTC_6x6_sRGB: return wgpu::TextureFormat::ASTC6x6UnormSrgb;
    }
    return wgpu::TextureFormat::Undefined;
}

bool isBc(PixelFormat f) {
    switch (f) {
    case PixelFormat::BC1: case PixelFormat::BC1_sRGB: case PixelFormat::BC3: case PixelFormat::BC3_sRGB:
    case PixelFormat::BC4: case PixelFormat::BC5: case PixelFormat::BC6H_UFloat: case PixelFormat::BC6H_SFloat:
    case PixelFormat::BC7: case PixelFormat::BC7_sRGB: return true;
    default: return false;
    }
}
bool isEtc(PixelFormat f) {
    return f == PixelFormat::ETC2_RGB8 || f == PixelFormat::ETC2_RGB8_sRGB || f == PixelFormat::ETC2_RGBA8 ||
           f == PixelFormat::ETC2_RGBA8_sRGB || f == PixelFormat::EAC_R11;
}
bool isAstc(PixelFormat f) {
    return f == PixelFormat::ASTC_4x4 || f == PixelFormat::ASTC_4x4_sRGB || f == PixelFormat::ASTC_6x6 ||
           f == PixelFormat::ASTC_6x6_sRGB;
}

std::string viewString(wgpu::StringView s) {
    return s.data ? std::string(s.data, s.length == WGPU_STRLEN ? std::strlen(s.data) : s.length) : std::string();
}

struct WBuffer { wgpu::Buffer buffer; BufferType type; Usage usage; size_t size = 0; };
struct WTexture { wgpu::Texture texture; wgpu::TextureView view; TextureDesc desc; };

class WebGPUDevice final : public Device {
public:
    WebGPUDevice(wgpu::Instance instance, wgpu::Adapter adapter, wgpu::Device device, std::string canvas)
        : instance_(std::move(instance)), adapter_(std::move(adapter)), device_(std::move(device)),
          canvas_(std::move(canvas)) {
        queue_ = device_.GetQueue();
        info_.backend = Backend::WebGPU;
        info_.clipDepthZeroToOne = true;
        info_.renderTargetFlipY = false;
        wgpu::AdapterInfo ai;
        adapter_.GetInfo(&ai);
        const std::string vendor = viewString(ai.vendor), arch = viewString(ai.architecture),
                          desc = viewString(ai.description);
        info_.name = "WebGPU " + (desc.empty() ? vendor + (arch.empty() ? "" : " " + arch) : desc);
        bc_ = device_.HasFeature(wgpu::FeatureName::TextureCompressionBC);
        etc_ = device_.HasFeature(wgpu::FeatureName::TextureCompressionETC2);
        astc_ = device_.HasFeature(wgpu::FeatureName::TextureCompressionASTC);
        timestamps_ = device_.HasFeature(wgpu::FeatureName::TimestampQuery);
        device_.GetLimits(&limits_);
        wgpu::EmscriptenSurfaceSourceCanvasHTMLSelector src;
        src.selector = canvas_.c_str();
        wgpu::SurfaceDescriptor sd;
        sd.nextInChain = &src;
        surface_ = instance_.CreateSurface(&sd);
        wgpu::SurfaceCapabilities caps;
        surface_.GetCapabilities(adapter_, &caps);
        surfaceFormat_ = caps.formatCount ? caps.formats[0] : wgpu::TextureFormat::BGRA8Unorm;
        std::fprintf(stderr, "[gfx] %s (surface %s, bc=%d etc2=%d astc=%d timestamps=%d)\n", info_.name.c_str(),
                     surfaceFormat_ == wgpu::TextureFormat::BGRA8Unorm ? "bgra8unorm" : "rgba8unorm",
                     int(bc_), int(etc_), int(astc_), int(timestamps_));
    }

    void markLost() { lost_ = true; }
    bool lost() const { return lost_; }

    const DeviceInfo& info() const override { return info_; }
    const std::string& lastError() const override { return error_; }
    bool supports(PixelFormat f) const override {
        if (isBc(f)) return bc_;
        if (isEtc(f)) return etc_;
        if (isAstc(f)) return astc_;
        return toWgpu(f) != wgpu::TextureFormat::Undefined;
    }

    // ---- buffers ----
    BufferHandle createBuffer(const BufferDesc& d) override {
        WBuffer b;
        b.type = d.type;
        b.usage = d.usage;
        b.size = std::max<size_t>(4, (d.size + 3) & ~size_t(3));
        b.buffer = makeBuffer(d.type, b.size, d.label);
        if (!b.buffer) { error_ = "WebGPU: buffer creation failed"; return {}; }
        if (d.data && d.size) write(b.buffer, 0, d.data, d.size);
        const uint32_t id = next_++;
        buffers_.emplace(id, std::move(b));
        return BufferHandle{id};
    }
    void updateBuffer(BufferHandle h, const void* data, size_t size, size_t offset) override {
        auto it = buffers_.find(h.id);
        if (it == buffers_.end() || !data || !size) return;
        WBuffer& b = it->second;
        if (offset + size > b.size) {
            if (b.usage != Usage::Dynamic) return;
            // Grow: a new buffer keeps the old prefix (copied on the GPU, in queue order).
            const size_t grown = std::max(((offset + size) + 3) & ~size_t(3), b.size * 2);
            wgpu::Buffer bigger = makeBuffer(b.type, grown, nullptr);
            wgpu::CommandEncoder enc = device_.CreateCommandEncoder();
            enc.CopyBufferToBuffer(b.buffer, 0, bigger, 0, b.size);
            wgpu::CommandBuffer cmd = enc.Finish();
            queue_.Submit(1, &cmd);
            b.buffer = bigger;
            b.size = grown;
        }
        write(b.buffer, offset, data, size);
    }
    void destroyBuffer(BufferHandle h) override {
        auto it = buffers_.find(h.id);
        if (it == buffers_.end()) return;
        it->second.buffer.Destroy();
        buffers_.erase(it);
    }
    bool bufferInfo(BufferHandle h, BufferInfo& out) const override {
        auto it = buffers_.find(h.id);
        if (it == buffers_.end()) return false;
        out.logicalBytes = it->second.size;
        out.computeStorageBindable = true;
        return true;
    }

    // ---- textures ----
    TextureHandle createTexture(const TextureDesc& d) override {
        if (d.dimension != TextureDimension::Texture2D || d.width <= 0 || d.height <= 0 || !supports(d.format)) {
            error_ = "WebGPU: unsupported texture";
            return {};
        }
        const bool depth = d.format == PixelFormat::Depth;
        const bool compressed = isCompressedTextureFormat(d.format);
        int mips = 1;
        if (compressed && d.levelCount > 0) mips = d.levelCount;
        else if (d.mipLevels > 0) mips = d.mipLevels;
        wgpu::TextureDescriptor td;
        td.size = {uint32_t(d.width), uint32_t(d.height), 1};
        td.format = toWgpu(d.format);
        td.mipLevelCount = uint32_t(mips);
        td.sampleCount = uint32_t(std::max(1, d.sampleCount));
        td.usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst | wgpu::TextureUsage::CopySrc;
        if (d.renderTarget || depth) td.usage |= wgpu::TextureUsage::RenderAttachment;
        if (d.storage) td.usage |= wgpu::TextureUsage::StorageBinding;
        if (d.label) td.label = d.label;
        WTexture t;
        t.texture = device_.CreateTexture(&td);
        if (!t.texture) { error_ = "WebGPU: texture creation failed"; return {}; }
        t.view = t.texture.CreateView();
        t.desc = d;
        t.desc.data = nullptr; t.desc.levelData = nullptr; t.desc.levelSize = nullptr; t.desc.label = nullptr;
        if (compressed && d.levelData && d.levelSize) {
            for (int level = 0; level < mips; ++level)
                uploadCompressed(t.texture, d.format, level, std::max(1, d.width >> level), std::max(1, d.height >> level),
                                 d.levelData[level], d.levelSize[level]);
        } else if (d.data && !depth) {
            const int px = uncompressedTexturePixelBytes(d.format);
            uploadRegion(t.texture, 0, 0, 0, d.width, d.height, d.data, d.width * px, px);
        }
        const uint32_t id = next_++;
        textures_.emplace(id, std::move(t));
        return TextureHandle{id};
    }
    void updateTexture(TextureHandle h, int x, int y, int w, int h2, const void* pixels, int rowPitchBytes) override {
        auto it = textures_.find(h.id);
        if (it == textures_.end() || !pixels || w <= 0 || h2 <= 0) return;
        const PixelFormat f = it->second.desc.format;
        if (isCompressedTextureFormat(f) || f == PixelFormat::Depth) return;
        const int px = uncompressedTexturePixelBytes(f);
        uploadRegion(it->second.texture, 0, x, y, w, h2, pixels, rowPitchBytes > 0 ? rowPitchBytes : w * px, px);
    }
    void destroyTexture(TextureHandle h) override {
        auto it = textures_.find(h.id);
        if (it == textures_.end()) return;
        it->second.texture.Destroy();
        textures_.erase(it);
    }
    bool textureInfo(TextureHandle h, TextureInfo& out) const override {
        auto it = textures_.find(h.id);
        if (it == textures_.end()) return false;
        out.width = it->second.desc.width;
        out.height = it->second.desc.height;
        out.format = it->second.desc.format;
        out.sampleCount = std::max(1, it->second.desc.sampleCount);
        return true;
    }

    // ---- shaders and pipelines (W2) ----
    ShaderHandle createShader(const ShaderDesc&) override {
        error_ = "WebGPU: shaders are not implemented yet (stage W2)";
        return {};
    }
    void destroyShader(ShaderHandle) override {}
    PipelineHandle createPipeline(const PipelineDesc&) override {
        error_ = "WebGPU: pipelines are not implemented yet (stage W2)";
        return {};
    }
    void destroyPipeline(PipelineHandle) override {}

    // ---- frame ----
    void beginFrame(int w, int h) override {
        fbW_ = w; fbH_ = h;
        if (lost_ || w <= 0 || h <= 0) return;
        if (w != configuredW_ || h != configuredH_) configure(w, h);
        wgpu::SurfaceTexture st;
        surface_.GetCurrentTexture(&st);
        if (st.status != wgpu::SurfaceGetCurrentTextureStatus::SuccessOptimal &&
            st.status != wgpu::SurfaceGetCurrentTextureStatus::SuccessSuboptimal) {
            frameView_ = nullptr;
            configuredW_ = 0;  // reconfigure next frame
            return;
        }
        frameTexture_ = st.texture;
        frameView_ = st.texture.CreateView();
        encoder_ = device_.CreateCommandEncoder();
        ++frameSerial_;
    }
    void beginPass(const PassDesc& d) override {
        if (!encoder_ || pass_) return;
        if (d.colorTarget.valid() || d.depthTarget.valid()) return;  // offscreen passes: W2
        wgpu::RenderPassColorAttachment color;
        color.view = frameView_;
        color.loadOp = d.clearColorEnabled ? wgpu::LoadOp::Clear : wgpu::LoadOp::Load;
        color.storeOp = wgpu::StoreOp::Store;
        color.clearValue = {d.clearColor[0], d.clearColor[1], d.clearColor[2], d.clearColor[3]};
        wgpu::RenderPassDepthStencilAttachment depth;
        depth.view = depthView_;
        depth.depthLoadOp = d.clearDepthEnabled ? wgpu::LoadOp::Clear : wgpu::LoadOp::Load;
        depth.depthStoreOp = wgpu::StoreOp::Store;
        depth.depthClearValue = d.clearDepth;
        wgpu::RenderPassDescriptor rp;
        rp.colorAttachmentCount = 1;
        rp.colorAttachments = &color;
        rp.depthStencilAttachment = &depth;
        pass_ = encoder_.BeginRenderPass(&rp);
    }
    void endPass() override {
        if (!pass_) return;
        pass_.End();
        pass_ = nullptr;
    }
    void endFrame() override {
        if (pass_) endPass();
        wgpu::Buffer readback;
        uint32_t rowBytes = 0;
        CaptureFn capture;
        if (encoder_ && pendingCapture_ && frameTexture_) {
            capture = std::move(pendingCapture_);
            pendingCapture_ = nullptr;
            rowBytes = (uint32_t(configuredW_) * 4 + 255) & ~255u;  // copies need 256-byte rows
            wgpu::BufferDescriptor bd;
            bd.size = uint64_t(rowBytes) * uint32_t(configuredH_);
            bd.usage = wgpu::BufferUsage::CopyDst | wgpu::BufferUsage::MapRead;
            readback = device_.CreateBuffer(&bd);
            wgpu::TexelCopyTextureInfo src;
            src.texture = frameTexture_;
            wgpu::TexelCopyBufferInfo dst;
            dst.buffer = readback;
            dst.layout.bytesPerRow = rowBytes;
            dst.layout.rowsPerImage = uint32_t(configuredH_);
            const wgpu::Extent3D size{uint32_t(configuredW_), uint32_t(configuredH_), 1};
            encoder_.CopyTextureToBuffer(&src, &dst, &size);
        }
        if (encoder_) {
            wgpu::CommandBuffer cmd = encoder_.Finish();
            queue_.Submit(1, &cmd);
            encoder_ = nullptr;
            completed_ = frameSerial_;
        }
        if (readback) mapCapture(readback, rowBytes, configuredW_, configuredH_, std::move(capture));
        frameView_ = nullptr;  // the browser presents the canvas texture when the task returns
        frameTexture_ = nullptr;
    }
    // Screen readback of the next presented frame (screenshots, MARKUP, smoke tests): copied before
    // presentation, mapped asynchronously; the callback gets top-down RGBA8.
    void captureNextFrame(CaptureFn fn) override { pendingCapture_ = std::move(fn); }
    uint64_t frameSerial() const override { return frameSerial_; }
    uint64_t completedFrameSerial() const override { return completed_; }
    bool gpuHealthy() const override { return !lost_; }

    void setViewport(const Rect& r) override {
        if (pass_ && r.w > 0 && r.h > 0) pass_.SetViewport(float(r.x), float(r.y), float(r.w), float(r.h), 0.f, 1.f);
    }
    void setScissor(const Rect& r) override {
        if (!pass_) return;
        if (r.w <= 0) pass_.SetScissorRect(0, 0, uint32_t(std::max(fbW_, 1)), uint32_t(std::max(fbH_, 1)));
        else pass_.SetScissorRect(uint32_t(std::max(r.x, 0)), uint32_t(std::max(r.y, 0)), uint32_t(r.w), uint32_t(r.h));
    }
    void setPipeline(PipelineHandle) override {}
    void setVertexBuffer(BufferHandle, size_t) override {}
    void setIndexBuffer(BufferHandle, size_t) override {}
    void setTexture(int, TextureHandle) override {}
    void setUniforms(int, const void*, size_t) override {}
    void draw(uint32_t, uint32_t) override {}
    void drawIndexed(uint32_t, uint32_t, int32_t, uint32_t) override {}

private:
    wgpu::Buffer makeBuffer(BufferType type, size_t size, const char* label) {
        wgpu::BufferDescriptor bd;
        bd.size = size;
        bd.usage = wgpu::BufferUsage::CopyDst | wgpu::BufferUsage::CopySrc;
        switch (type) {
        case BufferType::Vertex: bd.usage |= wgpu::BufferUsage::Vertex | wgpu::BufferUsage::Storage; break;
        case BufferType::Index: bd.usage |= wgpu::BufferUsage::Index | wgpu::BufferUsage::Storage; break;
        case BufferType::Storage: bd.usage |= wgpu::BufferUsage::Storage | wgpu::BufferUsage::Vertex; break;
        case BufferType::Indirect: bd.usage |= wgpu::BufferUsage::Indirect | wgpu::BufferUsage::Storage; break;
        }
        if (label) bd.label = label;
        return device_.CreateBuffer(&bd);
    }
    void write(const wgpu::Buffer& b, size_t offset, const void* data, size_t size) {
        // WriteBuffer needs 4-byte aligned offset and size.
        const size_t start = offset & ~size_t(3), end = (offset + size + 3) & ~size_t(3);
        if (start == offset && end == offset + size) { queue_.WriteBuffer(b, offset, data, size); return; }
        std::vector<uint8_t> tmp(end - start, 0);
        std::memcpy(tmp.data() + (offset - start), data, size);
        queue_.WriteBuffer(b, start, tmp.data(), tmp.size());
    }
    void uploadRegion(const wgpu::Texture& t, int level, int x, int y, int w, int h, const void* data, int rowBytes, int px) {
        wgpu::TexelCopyTextureInfo dst;
        dst.texture = t;
        dst.mipLevel = uint32_t(level);
        dst.origin = {uint32_t(x), uint32_t(y), 0};
        wgpu::TexelCopyBufferLayout layout;
        layout.bytesPerRow = uint32_t(rowBytes);
        layout.rowsPerImage = uint32_t(h);
        const wgpu::Extent3D size{uint32_t(w), uint32_t(h), 1};
        queue_.WriteTexture(&dst, data, size_t(rowBytes) * (h - 1) + size_t(w) * px, &layout, &size);
    }
    void uploadCompressed(const wgpu::Texture& t, PixelFormat f, int level, int w, int h, const void* data, size_t bytes) {
        const int block = compressedTextureBlockSize(f), blockBytes = compressedTextureBlockBytes(f);
        const int bw = (w + block - 1) / block, bh = (h + block - 1) / block;
        wgpu::TexelCopyTextureInfo dst;
        dst.texture = t;
        dst.mipLevel = uint32_t(level);
        wgpu::TexelCopyBufferLayout layout;
        layout.bytesPerRow = uint32_t(bw * blockBytes);
        layout.rowsPerImage = uint32_t(bh);
        // Copy extent of a compressed level is rounded up to whole blocks (mip tail).
        const wgpu::Extent3D size{uint32_t(bw * block), uint32_t(bh * block), 1};
        queue_.WriteTexture(&dst, data, bytes, &layout, &size);
    }
    void mapCapture(wgpu::Buffer buffer, uint32_t rowBytes, int w, int h, CaptureFn fn) {
        const bool bgra = surfaceFormat_ == wgpu::TextureFormat::BGRA8Unorm;
        buffer.MapAsync(wgpu::MapMode::Read, 0, buffer.GetSize(), wgpu::CallbackMode::AllowSpontaneous,
            [buffer, rowBytes, w, h, bgra, fn = std::move(fn)](wgpu::MapAsyncStatus status, wgpu::StringView msg) mutable {
                std::vector<uint8_t> rgba;
                if (status != wgpu::MapAsyncStatus::Success)
                    std::fprintf(stderr, "[gfx] WebGPU frame capture failed (%d): %s\n", int(status), viewString(msg).c_str());
                if (status == wgpu::MapAsyncStatus::Success) {
                    const auto* src = static_cast<const uint8_t*>(buffer.GetConstMappedRange(0, buffer.GetSize()));
                    rgba.resize(size_t(w) * h * 4);
                    for (int y = 0; y < h; ++y)
                        for (int x = 0; x < w; ++x) {
                            const uint8_t* p = src + size_t(y) * rowBytes + size_t(x) * 4;
                            uint8_t* q = rgba.data() + (size_t(y) * w + x) * 4;
                            q[0] = bgra ? p[2] : p[0]; q[1] = p[1]; q[2] = bgra ? p[0] : p[2]; q[3] = p[3];
                        }
                    buffer.Unmap();
                }
                buffer.Destroy();
                if (fn) fn(rgba.empty() ? 0 : w, rgba.empty() ? 0 : h, std::move(rgba));
            });
    }
    void configure(int w, int h) {
        wgpu::SurfaceConfiguration cfg;
        cfg.device = device_;
        cfg.format = surfaceFormat_;
        cfg.usage = wgpu::TextureUsage::RenderAttachment | wgpu::TextureUsage::CopySrc;
        cfg.width = uint32_t(w);
        cfg.height = uint32_t(h);
        cfg.alphaMode = wgpu::CompositeAlphaMode::Opaque;
        cfg.presentMode = wgpu::PresentMode::Fifo;
        surface_.Configure(&cfg);
        wgpu::TextureDescriptor td;
        td.size = {uint32_t(w), uint32_t(h), 1};
        td.format = wgpu::TextureFormat::Depth24Plus;
        td.usage = wgpu::TextureUsage::RenderAttachment;
        td.label = "aiverse screen depth";
        if (depth_) depth_.Destroy();
        depth_ = device_.CreateTexture(&td);
        depthView_ = depth_.CreateView();
        configuredW_ = w; configuredH_ = h;
    }

    wgpu::Instance instance_;
    wgpu::Adapter adapter_;
    wgpu::Device device_;
    wgpu::Queue queue_;
    wgpu::Surface surface_;
    wgpu::TextureFormat surfaceFormat_ = wgpu::TextureFormat::BGRA8Unorm;
    wgpu::Texture depth_;
    wgpu::TextureView depthView_, frameView_;
    wgpu::Texture frameTexture_;
    CaptureFn pendingCapture_;
    wgpu::CommandEncoder encoder_;
    wgpu::RenderPassEncoder pass_;
    wgpu::Limits limits_;
    std::string canvas_;
    DeviceInfo info_;
    std::string error_;
    uint32_t next_ = 1;
    std::unordered_map<uint32_t, WBuffer> buffers_;
    std::unordered_map<uint32_t, WTexture> textures_;
    int configuredW_ = 0, configuredH_ = 0;
    uint64_t frameSerial_ = 0, completed_ = 0;
    bool bc_ = false, etc_ = false, astc_ = false, timestamps_ = false, lost_ = false;
};

// Request state lives until the device callback finishes (browser promises resolve later).
struct Pending {
    wgpu::Instance instance;
    wgpu::Adapter adapter;
    std::string canvas;
    WebGPUDeviceReady ready;
    WebGPUDevice* created = nullptr;
};
WebGPUDevice* g_live = nullptr;  // for the loss callback; one device per page

void requestDevice(std::shared_ptr<Pending> p) {
    wgpu::Limits supported;
    p->adapter.GetLimits(&supported);
    // Ask for the adapter's binding limits (the engine's compute layouts use up to 10 storage buffers).
    wgpu::Limits required;
    required.maxStorageBuffersPerShaderStage = supported.maxStorageBuffersPerShaderStage;
    required.maxStorageTexturesPerShaderStage = supported.maxStorageTexturesPerShaderStage;
    required.maxSampledTexturesPerShaderStage = supported.maxSampledTexturesPerShaderStage;
    required.maxSamplersPerShaderStage = supported.maxSamplersPerShaderStage;
    required.maxBindGroups = supported.maxBindGroups;
    required.maxComputeWorkgroupStorageSize = supported.maxComputeWorkgroupStorageSize;
    required.maxComputeInvocationsPerWorkgroup = supported.maxComputeInvocationsPerWorkgroup;
    required.maxComputeWorkgroupSizeX = supported.maxComputeWorkgroupSizeX;
    required.maxBufferSize = supported.maxBufferSize;
    required.maxStorageBufferBindingSize = supported.maxStorageBufferBindingSize;
    required.maxTextureDimension2D = supported.maxTextureDimension2D;
    std::vector<wgpu::FeatureName> features;
    for (auto f : {wgpu::FeatureName::TextureCompressionBC, wgpu::FeatureName::TextureCompressionETC2,
                   wgpu::FeatureName::TextureCompressionASTC, wgpu::FeatureName::TimestampQuery,
                   wgpu::FeatureName::Float32Filterable, wgpu::FeatureName::RG11B10UfloatRenderable,
                   wgpu::FeatureName::IndirectFirstInstance, wgpu::FeatureName::DepthClipControl})
        if (p->adapter.HasFeature(f)) features.push_back(f);
    wgpu::DeviceDescriptor dd;
    dd.label = "aiverse";
    dd.requiredLimits = &required;
    dd.requiredFeatureCount = features.size();
    dd.requiredFeatures = features.data();
    dd.SetDeviceLostCallback(wgpu::CallbackMode::AllowSpontaneous,
        [](const wgpu::Device&, wgpu::DeviceLostReason reason, wgpu::StringView msg) {
            if (reason == wgpu::DeviceLostReason::Destroyed) return;
            std::fprintf(stderr, "[gfx] WebGPU device lost: %s\n", viewString(msg).c_str());
            if (g_live) g_live->markLost();
        });
    dd.SetUncapturedErrorCallback([](const wgpu::Device&, wgpu::ErrorType type, wgpu::StringView msg) {
        std::fprintf(stderr, "[gfx] WebGPU error %d: %s\n", int(type), viewString(msg).c_str());
    });
    p->adapter.RequestDevice(&dd, wgpu::CallbackMode::AllowSpontaneous,
        [p](wgpu::RequestDeviceStatus status, wgpu::Device device, wgpu::StringView msg) {
            if (status != wgpu::RequestDeviceStatus::Success || !device) {
                p->ready(nullptr, "WebGPU device request failed: " + viewString(msg));
                return;
            }
            auto dev = std::make_unique<WebGPUDevice>(p->instance, p->adapter, std::move(device), p->canvas);
            g_live = dev.get();
            p->ready(std::move(dev), {});
        });
}

} // namespace

bool requestWebGPUDevice(const char* canvasSelector, WebGPUDeviceReady ready) {
    if (!EM_ASM_INT({ return (typeof navigator !== 'undefined' && navigator.gpu) ? 1 : 0; })) return false;
    auto p = std::make_shared<Pending>();
    wgpu::InstanceDescriptor id;
    // One instance per page for the page's lifetime: emdawnwebgpu cancels pending callbacks
    // (map, device lost) when the instance that issued them goes away.
    static wgpu::Instance instance = wgpu::CreateInstance(&id);
    p->instance = instance;
    if (!p->instance) return false;
    p->canvas = canvasSelector ? canvasSelector : "#canvas";
    p->ready = std::move(ready);
    wgpu::RequestAdapterOptions opts;
    opts.powerPreference = wgpu::PowerPreference::HighPerformance;
    p->instance.RequestAdapter(&opts, wgpu::CallbackMode::AllowSpontaneous,
        [p](wgpu::RequestAdapterStatus status, wgpu::Adapter adapter, wgpu::StringView msg) {
            if (status != wgpu::RequestAdapterStatus::Success || !adapter) {
                p->ready(nullptr, "no WebGPU adapter: " + viewString(msg));
                return;
            }
            p->adapter = std::move(adapter);
            requestDevice(p);
        });
    return true;
}

bool webGPUDeviceLost(const Device& device) {
    if (device.info().backend != Backend::WebGPU) return false;
    return static_cast<const WebGPUDevice&>(device).lost();
}

} // namespace aiverse::gfx

#else  // !AIVERSE_WITH_WEBGPU

namespace aiverse::gfx {
bool requestWebGPUDevice(const char*, WebGPUDeviceReady) { return false; }
bool webGPUDeviceLost(const Device&) { return false; }
} // namespace aiverse::gfx

#endif
