// The WebGPU device of the web build (docs/webgpu.md) as a gfx::Device for C++. All of its work is Fledge code (web/calls.fdg); here are
// only the arguments, the checks of descriptions that all backends share, the text of the shaders, the callbacks of the user and the
// waiting of tools and tests, until their callers move too.
#include "engine/gfx/webgpu/WebGPU.h"

#if defined(NEMI_WITH_WEBGPU)
#include <emscripten/emscripten.h>

#include "engine/gfx/GpuPreference.h"
#include "engine/gfx/fledge/Commands.h"
#include "engine/gfx/vulkan/VkGlslText.h"
#include "engine/gfx/webgpu/fledge/generated/nemi_webgpu_fdg.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <unordered_map>

EM_JS_DEPS(nemi_webgpu_pack, "$stringToNewUTF8,$UTF8ToString");

namespace nemi::gfx {
namespace {

constexpr const char* kWgslPackPath = "/shaders.wgslpack";   // preloaded into index.data (CMake NEMI_WEBGPU_PACK)
constexpr double kBlockingWaitMs = 600000.0;   // readBuffer / waitForSubmittedGpuWork (ASYNCIFY tools and tests only)

fl_str text(const char* s) { return {s, int64_t(std::strlen(s))}; }
fl_str text(const std::string& s) { return {s.data(), int64_t(s.size())}; }
std::string text(fl_str s) { return {s.ptr, size_t(s.len)}; }

std::string preloadedPack() {
    std::ifstream f(kWgslPackPath, std::ios::binary);
    std::stringstream all;
    if (f) all << f.rdbuf();
    return all.str();
}
// The pack lies beside the wasm, which need not be beside the page: Module.locateFile knows where, as for the wasm.
std::string packUrl() {
    char* located = static_cast<char*>(EM_ASM_PTR({
        var f = UTF8ToString($0);
        return stringToNewUTF8(Module["locateFile"] ? Module["locateFile"](f, "") : f);
    }, kWebGPUPackUrl));
    const std::string url = located ? located : kWebGPUPackUrl;
    std::free(located);
    return url;
}

class WebGPUDevice;
WebGPUDevice* g_live = nullptr;   // for callbacks that come later; one device per page

class WebGPUDevice final : public Device {
public:
    WebGPUDevice(const char* canvas, WebGPUDeviceReady ready, WebGPUAdapterFilter filter)
        : ready_(std::move(ready)), filter_(std::move(filter)) {
        nemi_webgpu_fdg_on_error([](void*, const char* json) { std::fprintf(stderr, "[gfx] WebGPU: %s\n", json); }, nullptr);
        info_.backend = Backend::WebGPU;
        info_.clipDepthZeroToOne = false;   // the depth of OpenGL: translateGlsl changes it, as on Vulkan
        info_.renderTargetFlipY = false;
        const std::string pack = preloadedPack(), url = pack.empty() ? packUrl() : std::string();
        const char* power = gpuPreference() == GpuPreference::LowPower ? "low-power"
                          : gpuPreference() == GpuPreference::System ? "" : "high-performance";
        call_ = nemi_webgpu_fdg_open({say, this}, {log, this}, {fault, this}, {name, this}, {allow, this}, {settled, this}, {final, this},
                                     {miss, this}, {room, this}, {tell, this}, seen_.data(), text(canvas), text(power), text(url), text(pack));
        nemi_webgpu_fdg_keep();
    }
    ~WebGPUDevice() override {
        if (g_live == this) g_live = nullptr;
        if (call_.fn) op(WebGpuOp_CLOSE);
    }
    bool lost() const { return seen_[Lost] != 0; }
    bool wantsWebGL2() const { return seen_[Missed] && !record_; }

    // ---- what it is
    const DeviceInfo& info() const override { return info_; }
    const std::string& lastError() const override { play(); return error_; }
    bool supports(PixelFormat f) const override { return op(WebGpuOp_SUPPORTS, int(f)) != 0; }
    // 2D arrays only in the desktop tier: the default tier keeps the shaders of WebGL 2 that its pack was recorded with.
    bool supportsTextureDimension(TextureDimension d) const override {
        return d == TextureDimension::Texture2D || d == TextureDimension::Texture3D ||
               (d == TextureDimension::Texture2DArray && facts_[2] > 16);
    }
    bool supportsTextureViews() const override { return true; }
    bool supportsRenderTargetPasses() const override { return true; }
    bool supportsPersistentDepthAtlas() const override { return true; }
    // As GLES reports it, though a block may be larger: the renderer writes its instance count into its shaders from this number, and
    // with it the keys of every recorded pack.
    size_t maxUniformBytes() const override { return 4096; }
    int hardwareFragmentSamplerLimit() const override { return int(facts_[0]); }
    int maxFragmentTextureSlots() const override { return int(facts_[2]); }
    uint64_t frameSerial() const override { return uint64_t(seen_[Serial]); }
    // The queue orders writes after earlier submits, so a ring range retired at a submitted frame may be written again.
    // gpuCompletedFence is what the GPU has really finished.
    uint64_t completedFrameSerial() const override { return uint64_t(seen_[Submitted]); }
    uint64_t gpuSubmissionFence() const override { return seen_[Frame] && !lost() ? uint64_t(seen_[Serial]) : 0; }
    uint64_t gpuCompletedFence() const override { return uint64_t(seen_[Done]); }
    bool gpuHealthy() const override { return !lost(); }

    // ---- buffers
    BufferHandle createBuffer(const BufferDesc& d) override {
        Row row(int(d.type), d.size, d.usage == Usage::Dynamic, d.data, d.label);
        return {id(op(WebGpuOp_CREATE_BUFFER, 0, 0, row.data()))};
    }
    void updateBuffer(BufferHandle h, const void* data, size_t size, size_t offset) override {
        Row row(data, size);
        op(WebGpuOp_UPDATE_BUFFER, h.id, int64_t(offset), row.data());
    }
    void destroyBuffer(BufferHandle h) override { op(WebGpuOp_DESTROY_BUFFER, h.id); }
    bool bufferInfo(BufferHandle h, BufferInfo& out) const override {
        const int64_t size = op(WebGpuOp_BUFFER_SIZE, h.id);
        if (!size) return false;
        out.logicalBytes = size_t(size);
        out.computeStorageBindable = true;
        return true;
    }
    bool supportsStorageBufferCopy() const override { return true; }
    bool copyStorageBufferChecked(BufferHandle from, BufferHandle to, size_t bytes, size_t fromAt, size_t toAt) override {
        Row row(from.id, to.id, bytes, fromAt, toAt);
        return op(WebGpuOp_COPY_STORAGE, 0, 0, row.data()) != 0;
    }
    bool updateStorageBufferChecked(BufferHandle h, const void* data, size_t size, size_t offset) override {
        Row row(data, size);
        return op(WebGpuOp_UPDATE_STORAGE, h.id, int64_t(offset), row.data()) != 0;
    }

    // ---- textures
    TextureHandle createTexture(const TextureDesc& d) override {
        levels_.resize(size_t(std::max(0, d.levelCount)) * 2);   // as 8-byte values
        const bool levels = d.levelCount > 0 && d.levelData && d.levelSize;
        for (int i = 0; levels && i < d.levelCount; ++i) {
            levels_[size_t(i)] = Row<1>::cell(d.levelData[i]);
            levels_[size_t(d.levelCount + i)] = int64_t(d.levelSize[i]);
        }
        Row row(d.width, d.height, int(d.format), d.filter == Filter::Linear, d.repeat, d.renderTarget, d.compare, d.mipmaps, d.data,
                d.levelCount, levels ? levels_.data() : nullptr, levels ? levels_.data() + d.levelCount : nullptr, d.storage,
                int(d.dimension), d.depth, d.arrayLayers, d.mipLevels, d.sampleCount, d.label);
        return {id(op(WebGpuOp_CREATE_TEXTURE, 0, 0, row.data()))};
    }
    void destroyTexture(TextureHandle h) override { op(WebGpuOp_DESTROY_TEXTURE, h.id); }
    void updateTexture(TextureHandle h, int x, int y, int w, int height, const void* pixels, int rowPitch) override {
        Row row(x, y, w, height, rowPitch, pixels);
        op(WebGpuOp_UPDATE_TEXTURE, h.id, 0, row.data());
    }
    bool updateTextureRegion(TextureHandle h, const TextureUploadDesc& u) override {
        Row row(u.mipLevel, u.arrayLayer, u.x, u.y, u.z, u.width, u.height, u.depth, u.rowPitchBytes, u.slicePitchBytes, u.data);
        return op(WebGpuOp_UPDATE_REGION, h.id, 0, row.data()) != 0;
    }
    bool textureInfo(TextureHandle h, TextureInfo& out) const override {
        Row<9> t;
        if (!op(WebGpuOp_TEXTURE_INFO, h.id, 0, t.data())) return false;
        out.width = int(t[0]);
        out.height = int(t[1]);
        out.format = PixelFormat(t[2]);
        out.sampleCount = int(t[3]);
        return true;
    }
    TextureViewHandle createTextureView(TextureHandle h, const TextureViewDesc& v) override {
        Row<9> t;
        if (!op(WebGpuOp_TEXTURE_INFO, h.id, 0, t.data()) || t[3] > 1) {
            error_ = "WebGPU texture view: invalid or multisampled parent";
            return {};
        }
        TextureDesc parent;
        parent.width = int(t[0]);
        parent.height = int(t[1]);
        parent.format = PixelFormat(t[2]);
        parent.sampleCount = 1;
        parent.depth = int(t[4]);
        parent.arrayLayers = int(t[5]);
        parent.mipLevels = int(t[6]);
        parent.dimension = TextureDimension(t[7]);
        parent.storage = t[8] != 0;
        if (!validateTextureViewDesc(parent, v) || !supportsTextureDimension(v.dimension)) {
            error_ = "WebGPU texture view: unsupported range";
            return {};
        }
        Row row(int(v.dimension), v.baseMipLevel, v.mipLevelCount, v.baseArrayLayer, v.arrayLayerCount);
        return {id(op(WebGpuOp_CREATE_VIEW, h.id, 0, row.data()))};
    }
    void destroyTextureView(TextureViewHandle h) override { op(WebGpuOp_DESTROY_VIEW, h.id); }
    SamplerHandle createSampler(const SamplerDesc& s) override {
        const auto border = SamplerAddressMode::ClampToBorder;
        if (!validateSamplerDesc(s) || s.lodBias != 0.0f || s.addressU == border || s.addressV == border || s.addressW == border) {
            error_ = "WebGPU sampler: no LOD bias and no border colour";
            return {};
        }
        Row row(s.minFilter == Filter::Linear, s.magFilter == Filter::Linear, int(s.mipFilter), int(s.addressU), int(s.addressV),
                int(s.addressW), s.minLod, s.maxLod, s.maxAnisotropy, s.compare, int(s.comparison));
        return {id(op(WebGpuOp_CREATE_SAMPLER, 0, 0, row.data()))};
    }
    void destroySampler(SamplerHandle h) override { op(WebGpuOp_DESTROY_SAMPLER, h.id); }
    bool bindTextureView(int slot, TextureViewHandle view, SamplerHandle sampler) override {
        return op(WebGpuOp_BIND_VIEW, slot, pair(view.id, sampler.id)) != 0;
    }

    // ---- shaders and pipelines
    void setGlslPrelude(const std::string& defines) override { prelude_ = defines; }
    ShaderHandle createShader(const ShaderDesc& d) override {
        if (!d.glslVertex || !d.glslFragment) { error_ = "WebGPU: shader has no GLSL source"; return {}; }
        const uint32_t h = id(op(WebGpuOp_CREATE_SHADER, d.linearTarget));
        shaders_[h] = {prelude_ + d.glslVertex, prelude_ + d.glslFragment};
        if (op(WebGpuOp_USABLE_SHADER, h)) return {h};
        destroyShader({h});
        return {};
    }
    void destroyShader(ShaderHandle h) override {
        op(WebGpuOp_DESTROY_SHADER, h.id);
        shaders_.erase(h.id);
    }
    PipelineHandle createPipeline(const PipelineDesc& d) override {
        Row<18 + 3 * 8> row;
        size_t at = 0;
        for (int64_t v : {int64_t(d.shader.id), int64_t(d.stride), int64_t(d.primitive == Primitive::Lines), int64_t(d.indexType),
                          int64_t(d.cull), int64_t(d.blend), int64_t(d.depthTest), int64_t(d.depthWrite), int64_t(d.depthEqualOnly),
                          int64_t(d.depthAlwaysWrite), int64_t(d.colorWrite), int64_t(d.depthOnly)})
            row.put(at, v);
        row.put(at, d.depthBiasConstant);
        row.put(at, d.depthBiasSlope);
        row.put(at, std::max(1, d.sampleCount));
        row.put(at, int(d.colorFormat));
        row.put(at, d.vertexPerInstance);
        const int count = std::min(d.attrCount, 8);
        row.put(at, count);
        for (int i = 0; i < count; ++i) {
            row.put(at, d.attrs[i].location);
            row.put(at, int(d.attrs[i].format));
            row.put(at, d.attrs[i].offset);
        }
        return {id(op(WebGpuOp_CREATE_PIPELINE, 0, 0, row.data()))};
    }
    void destroyPipeline(PipelineHandle h) override { op(WebGpuOp_DESTROY_PIPELINE, h.id); }

    // ---- compute
    // Twins that read their results at once need ASYNCIFY; without it (the game) the page cannot wait and they stay on the CPU.
    // Compute whose results stay on the GPU or are read later works in every build.
    bool supportsCompute() const override { return !lost() && (emscripten_has_asyncify() || computeOptIn_); }
    bool supportsResidentCompute() const override { return !lost(); }
    bool supportsStorageUniformCompute(uint32_t slots) const override { return !lost() && slots >= 9 && int64_t(slots) - 1 <= facts_[1]; }
    bool supportsBufferPushConstantCompute(uint32_t buffers) const override { return !lost() && int64_t(buffers) + 1 <= facts_[1]; }
    bool supportsStorageTexture(PixelFormat f, TextureDimension d) const override {
        return d == TextureDimension::Texture2D && (f == PixelFormat::RGBA8 || f == PixelFormat::RGBA16F || f == PixelFormat::RGBA32F ||
                                                    f == PixelFormat::R32F || f == PixelFormat::RG32F);
    }
    ComputeHandle createCompute(const ComputeDesc& d) override {
        if (!d.glsl) { error_ = "WebGPU: compute needs the Vulkan GLSL body"; return {}; }
        if (d.vulkanLayout == VulkanComputeLayout::TextureResourcesRayQuery || d.textureTableCapacity) {
            error_ = "WebGPU: no ray queries or bindless texture tables";
            return {};
        }
        std::string source = d.glsl;
        if (d.vulkanLayout == VulkanComputeLayout::TextureResources) {   // the same text as the Vulkan backend compiles
            const bool sized = source.find("local_size_x") != std::string::npos;
            source.insert(0, sized ? "#version 450\n#define NEMI_VULKAN 1\n"
                                   : "#version 450\n#define NEMI_VULKAN 1\n"
                                     "layout(local_size_x = 64, local_size_y = 1, local_size_z = 1) in;\n");
        }
        Row row(int(d.vulkanLayout), d.localSizeX, d.localSizeY, vk::glslTextHash(source), source.c_str(), d.label);
        return {id(op(WebGpuOp_CREATE_COMPUTE, 0, 0, row.data()))};
    }
    void destroyCompute(ComputeHandle h) override { op(WebGpuOp_DESTROY_COMPUTE, h.id); }
    bool beginCompute(ComputeHandle h) override { return op(WebGpuOp_BEGIN_COMPUTE, h.id) != 0; }
    void setComputeBuffer(int slot, BufferHandle h) override { op(WebGpuOp_COMPUTE_BUFFER, slot, h.id); }
    bool supportsComputeGeometryRead() const override { return supportsResidentCompute(); }
    bool computeGeometryReadable(BufferHandle h) const override { return op(WebGpuOp_BUFFER_SIZE, h.id) != 0; }
    bool computeVertexStreamReadable(BufferHandle h) const override { return kind(h) == BufferType::Storage; }
    bool computeIndexStreamReadable(BufferHandle h) const override {
        const BufferType t = kind(h);
        return t == BufferType::Index || t == BufferType::Storage;
    }
    bool bindComputeGeometryRead(int slot, BufferHandle h, bool) override { return op(WebGpuOp_COMPUTE_BUFFER, slot, h.id) != 0; }
    void setComputeTexture(int slot, TextureHandle h) override { op(WebGpuOp_COMPUTE_TEXTURE, slot, h.id); }
    bool bindComputeStorageTexture(int slot, TextureHandle h) override { return op(WebGpuOp_COMPUTE_IMAGE, slot, h.id) != 0; }
    void setComputeUniforms(const void* data, size_t size) override { op(WebGpuOp_COMPUTE_UNIFORMS, int64_t(size), 0, given(data)); }
    bool dispatchChecked(uint32_t x, uint32_t y) override { return op(WebGpuOp_DISPATCH, x, y) != 0; }
    void dispatch(uint32_t x, uint32_t y) override { dispatchChecked(x, y); }
    bool computeDispatchSucceeded() const override { return op(WebGpuOp_COMPUTE_DONE) != 0; }
    void endCompute() override { op(WebGpuOp_END_COMPUTE); }

    // ---- what comes back from the GPU
    bool readBufferAsync(BufferHandle h, size_t size, BufferReadFn fn) override { return readBufferRangeAsync(h, 0, size, std::move(fn)); }
    bool readBufferRangeAsync(BufferHandle h, size_t offset, size_t size, BufferReadFn fn) override {
        Row row(offset, size);
        return read([fn = std::move(fn)](int, int, Bytes bytes) { fn(std::move(bytes)); },
                    [&](int64_t ticket) { return op(WebGpuOp_READ_BUFFER, h.id, ticket, row.data()); });
    }
    bool readTextureAsync(TextureHandle h, TextureReadbackDesc what, TextureReadFn fn) override {
        TextureInfo t;
        if (!fn || what.arrayLayer != 0 || !textureInfo(h, t)) return false;
        return readTexture(h, AnyColor, what.mipLevel, {}, [fn = std::move(fn), format = t.format](int w, int hh, Bytes bytes) {
            TextureReadbackResult r;
            if (!bytes.empty()) r = {w, hh, format, std::move(bytes)};
            fn(std::move(r));
        });
    }
    bool readColorTextureAsync(TextureHandle h, ColorReadFn fn) override { return readTexture(h, Rgba8, 0, {}, std::move(fn)); }
    bool readDepthTextureAsync(TextureHandle h, DepthReadFn fn) override { return readTexture(h, DepthTexels, 0, {}, std::move(fn)); }
    bool readTexturePixelAsync(TextureHandle h, int x, int y, PixelReadFn fn) override {
        return readTexture(h, Rgba8, 0, {x, y, 1, 1}, [fn = std::move(fn)](int, int, Bytes bytes) { fn(std::move(bytes)); });
    }
    bool readTextureDepthPixelAsync(TextureHandle h, int x, int y, DepthPixelReadFn fn) override {
        return readTexture(h, DepthTexels, 0, {x, y, 1, 1}, [fn = std::move(fn)](int, int, Bytes bytes) {
            float v = 0;
            if (bytes.size() == 4) std::memcpy(&v, bytes.data(), 4);
            fn(bytes.size() == 4, v);
        });
    }
    // The next frame that can be read: rows from the top, RGBA8.
    void captureNextFrame(CaptureFn fn) override {
        waiting_.erase(captureTicket_);
        captureTicket_ = fn ? nextTicket_++ : 0;
        if (fn) waiting_.emplace(captureTicket_, std::move(fn));
        op(WebGpuOp_CAPTURE, captureTicket_);
    }
    // For tools and tests built with ASYNCIFY: the thread of the page cannot wait otherwise.
    bool readBuffer(BufferHandle h, void* out, size_t size) override {
        if (!emscripten_has_asyncify() || !out || !size) return false;
        bool done = false, ok = false;
        if (!readBufferRangeAsync(h, 0, size, [&](Bytes bytes) {
                ok = bytes.size() >= size;
                if (ok) std::memcpy(out, bytes.data(), size);
                done = true;
            })) return false;
        wait([&] {
            op(WebGpuOp_DELIVER);
            tellAll();
            return done;
        });
        return ok;
    }
    bool waitForSubmittedGpuWork() override {
        if (!emscripten_has_asyncify()) return false;
        op(WebGpuOp_ASK_IDLE);
        const bool done = wait([&] { return seen_[Idle] != 0; });
        if (!done) std::fprintf(stderr, "[gfx] WebGPU: waiting for submitted work failed (%s)\n", lost() ? "device lost" : "timeout");
        return done;
    }

    // ---- times
    bool enableGpuPassTimeline(bool on) override {
        const bool ok = op(WebGpuOp_TIME_PASSES, on) != 0;
        timed_ = on && ok;
        return ok;
    }
    void setGpuPassLabel(const char* label) override {
        if (!timed_) return;
        if (!label || !*label) label = "frame";
        size_t i = 0;
        while (i < labels_.size() && labels_[i] != label && std::strcmp(labels_[i], label) != 0) ++i;
        if (i == labels_.size()) labels_.push_back(label);
        op(WebGpuOp_NAME_PASSES, int64_t(i));
    }
    std::vector<GpuPassFrame> takeGpuPassTimeline() override {
        op(WebGpuOp_DELIVER);
        tellAll();
        std::vector<GpuPassFrame> out;
        for (Row<5 + 3 * 192> t; op(WebGpuOp_TAKE_TIMES, 0, 0, t.data());) {   // see timing.fdg
            GpuPassFrame f;
            f.frame = uint64_t(t[0]);
            f.dropped = uint32_t(t[1]);
            f.encoders = uint32_t(t[2]);
            f.frameMs = double(t[4]) * 1e-6;
            for (size_t i = 0; i < size_t(t[3]); ++i)
                f.passes.push_back({labels_[size_t(t[5 + 3 * i])], double(t[6 + 3 * i]) * 1e-6, double(t[7 + 3 * i]) * 1e-6});
            out.push_back(std::move(f));
        }
        return out;
    }

    // ---- frames
    void beginFrame(int w, int h) override {
        fbW_ = w;
        fbH_ = h;
        op(WebGpuOp_BEGIN_FRAME, w, h);
        tellAll();
    }
    void endFrame() override { op(WebGpuOp_END_FRAME); }

    // ---- drawing
    void beginPass(const PassDesc& d) override {
        Row row(d.colorTarget.id, d.depthTarget.id, d.clearColorEnabled, d.clearDepthEnabled, d.clearColor[0], d.clearColor[1],
                d.clearColor[2], d.clearColor[3], d.clearDepth);
        op(WebGpuOp_BEGIN_PASS, 0, 0, row.data());
    }
    bool beginRenderTargets(const RenderTargetPassDesc& d) override {
        if (!validateRenderTargetPassDesc(d)) { error_ = "WebGPU: invalid or nested render-target pass"; return false; }
        Row<2 + 5 * 11> row;
        size_t at = 0;
        row.put(at, d.colorCount);
        row.put(at, d.clearDepth);
        for (int i = 0; i <= kMaxRenderTargetColors; ++i) {
            const RenderTargetAttachment& a = i < kMaxRenderTargetColors ? d.colors[size_t(i)] : d.depth;
            row.put(at, a.texture.id);
            row.put(at, a.mipLevel);
            row.put(at, a.arrayLayer);
            row.put(at, a.clear);
            for (float c : a.clearColor) row.put(at, c);
            row.put(at, a.resolveTexture.id);
            row.put(at, a.resolveMipLevel);
            row.put(at, a.resolveArrayLayer);
        }
        return op(WebGpuOp_BEGIN_TARGETS, 0, 0, row.data()) != 0;
    }
    void endPass() override { op(WebGpuOp_END_PASS); }
    int64_t* commandList() override { return list_.shared(Commands::kAll); }
    void setViewport(const Rect& r) override { add(Viewport, 0, pair(r.x, r.y), pair(r.w, r.h)); }
    void setScissor(const Rect& r) override { add(Scissor, 0, pair(r.x, r.y), pair(r.w, r.h)); }
    void setPipeline(PipelineHandle h) override { act(Pipeline, h.id); }
    bool setPipelineChecked(PipelineHandle h) override { return op(WebGpuOp_SET_PIPELINE, h.id) != 0; }
    void setVertexBuffer(BufferHandle h, size_t offset) override { add(Vertices, h.id, int64_t(offset)); }
    void setIndexBuffer(BufferHandle h, size_t offset) override { add(Indices, h.id, int64_t(offset)); }
    void setTexture(int slot, TextureHandle h) override { list_.texture(send(), Texture, slot, h.id); }
    void setUniforms(int slot, const void* data, size_t size) override {
        if (!data || !size) return;
        size = std::min(size, size_t(16384));   // UNIFORM_RANGE of state.fdg
        list_.uniforms(send(), Uniforms, slot, data, size);
    }
    void draw(uint32_t count, uint32_t first) override { act(Draw, count, first); }
    void drawIndexed(uint32_t count, uint32_t first, int32_t base, uint32_t instances) override {
        act(DrawIndexed, count, pair(first, instances), base);
    }
    bool drawIndexedChecked(uint32_t count, uint32_t first, int32_t base, uint32_t instances, bool) override {
        return op(WebGpuOp_DRAW_CHECKED, pair(count, instances), pair(first, base)) != 0;
    }
    bool supportsGpuAuthoredIndirectDraw() const override { return !lost() && facts_[3] != 0; }
    bool drawIndexedGpuIndirect(BufferHandle arguments, size_t offset) override {
        return op(WebGpuOp_DRAW_INDIRECT, arguments.id, int64_t(offset)) != 0;
    }

private:
    using Bytes = std::vector<uint8_t>;
    using Reader = std::function<void(int, int, Bytes)>;
    enum Seen { Serial, Submitted, Done, Frame, Lost, Missed, Idle, SeenCount };   // SEEN_* of state.fdg
    enum Texels { AnyColor, Rgba8, DepthTexels };                                  // `texture` of reads.fdg
    struct Read {
        int64_t ticket = 0;
        Reader fn;
        int w = 0, h = 0;
        Bytes bytes;
    };
    struct Source { std::string vertex, fragment; };

    // Commands of `play` in draw.fdg. They go to Fledge together, before any other operation.
    enum Command { Pipeline, Texture, Uniforms, Vertices, Indices, Draw, DrawIndexed, Viewport = 8, Scissor };
    struct Send {
        const WebGPUDevice& to;
        void operator()(int64_t n, void* cells) const { to.call_.fn(to.call_.ctx, WebGpuOp_PLAY, n, 0, cells); }
    };
    Send send() const { return {*this}; }
    void add(Command what, int64_t x, int64_t a = 0, int64_t b = 0) { list_.add(send(), what, x, a, b); }
    void act(Command what, int64_t x, int64_t a = 0, int64_t b = 0) { list_.act(send(), what, x, a, b); }
    void play() const { list_.play(send()); }
    int64_t op(WebGpuOp what, int64_t a = 0, int64_t b = 0, void* p = nullptr) const {
        play();
        return call_.fn(call_.ctx, what, a, b, p);
    }
    static uint32_t id(int64_t v) { return uint32_t(v); }
    BufferType kind(BufferHandle h) const {
        const int64_t t = op(WebGpuOp_BUFFER_KIND, h.id);
        return t < 0 ? BufferType::Vertex : BufferType(t);
    }
    // Lets the browser work until `done`.
    template<class F> bool wait(F done) {
        for (const double end = emscripten_get_now() + kBlockingWaitMs; !lost() && emscripten_get_now() < end;) {
            emscripten_sleep(1);
            if (done()) return true;
        }
        return false;
    }

    // ---- callbacks of the user: they may use the device, so they run when no Fledge code does
    template<class Start> bool read(Reader fn, Start start) {
        const int64_t ticket = nextTicket_++;
        waiting_.emplace(ticket, std::move(fn));
        if (start(ticket)) return true;
        waiting_.erase(ticket);
        return false;
    }
    bool readTexture(TextureHandle h, Texels what, int level, Rect r, Reader fn) {
        return read(std::move(fn), [&](int64_t ticket) {
            Row row(int(what), level, r.x, r.y, r.w, r.h, ticket);
            return op(WebGpuOp_READ_TEXTURE, h.id, 0, row.data());
        });
    }
    void tellAll() {
        while (!come_.empty()) {
            auto list = std::move(come_);
            come_.clear();
            for (Read& r : list) r.fn(r.w, r.h, std::move(r.bytes));
        }
    }

    // ---- what Fledge calls; `me` is the device
    static WebGPUDevice& self(void* me) { return *static_cast<WebGPUDevice*>(me); }
    static void say(void*, fl_str line) { std::fprintf(stderr, "%.*s\n", int(line.len), line.ptr); }
    static void log(void*, fl_str line) { std::printf("%.*s\n", int(line.len), line.ptr); }
    static void fault(void* me, fl_str why) { self(me).error_ = text(why); }
    static void name(void* me, fl_str of) { self(me).info_.name = text(of); }
    static bool allow(void* me, fl_str vendor, fl_str architecture, fl_str description) {
        WebGPUDevice& d = self(me);
        if (!d.filter_) return true;
        const std::string maker = text(vendor), kind = text(architecture), about = text(description);
        const std::string reason = d.filter_(maker, kind, about);
        if (reason.empty()) return true;
        d.refused_ = "WebGPU adapter " + maker + " " + kind + (about.empty() ? "" : " (" + about + ")") + " declined: " + reason +
                     " (force WebGPU with ?gfx=webgpu or game.json graphics.web \"webgpu\")";
        return false;
    }
    // The device works or not: the user hears of it when the Fledge code that says so has returned.
    static void settled(void* me, bool ok, fl_str why) {
        WebGPUDevice& d = self(me);
        d.works_ = ok;
        if (d.refused_.empty()) d.refused_ = text(why);
        emscripten_async_call([](void* p) {
            std::unique_ptr<WebGPUDevice> device(static_cast<WebGPUDevice*>(p));
            const WebGPUDeviceReady ready = std::move(device->ready_);
            const std::string refused = device->refused_;
            if (device->works_) {
                device->start();
                g_live = device.get();
                ready(std::move(device), {});
            } else {
                device.reset();
                ready(nullptr, refused);
            }
        }, me, 0);
    }
    void start() {
        op(WebGpuOp_INFO, 0, 0, facts_.data());
        computeOptIn_ = EM_ASM_INT({ return new URLSearchParams(location.search).get("webgpucompute") === "1" ? 1 : 0; }) != 0;
        record_ = EM_ASM_INT({ return new URLSearchParams(location.search).has("wgslrecord") ? 1 : 0; }) != 0;
    }
    // The keys and texts of a program, as Vulkan compiles it: see `program` of programs.fdg.
    static void final(void* me, int32_t shader, int32_t bytes, bool linear, void* row) {
        WebGPUDevice& d = self(me);
        const Source& s = d.shaders_[uint32_t(shader)];
        d.final_.vertex = vk::translateGlsl(bytes ? vk::scaleUByte4Inputs(s.vertex, uint32_t(bytes)) : s.vertex, true, linear);
        d.final_.fragment = vk::translateGlsl(s.fragment, false, linear);
        auto* out = static_cast<int64_t*>(row);
        out[0] = int64_t(vk::glslTextHash(d.final_.vertex));
        out[1] = int64_t(vk::glslTextHash(d.final_.fragment));
        out[2] = Row<1>::cell(d.final_.vertex.c_str());
        out[3] = Row<1>::cell(d.final_.fragment.c_str());
    }
    // For tools/webgpu/record_misses.mjs: the exact text that this page needs. The browser never compiles GLSL itself.
    static void miss(void*, fl_str first, fl_str second, void* one, void* other) {
        const std::string a = text(first), b = text(second);
        if (!other) {
            EM_ASM({
                Module.nemiWgslMisses = Module.nemiWgslMisses || [];
                var miss = ({ c: UTF8ToString($0), cs: UTF8ToString($1) });
                Module.nemiWgslMisses.push(miss);
                if (typeof globalThis.nemiRecordWgslMiss === 'function') globalThis.nemiRecordWgslMiss(miss);
            }, a.c_str(), static_cast<const char*>(one));
            return;
        }
        EM_ASM({
            Module.nemiWgslMisses = Module.nemiWgslMisses || [];
            var miss = ({ v: UTF8ToString($0), f: UTF8ToString($1), vs: UTF8ToString($2), fs: UTF8ToString($3) });
            Module.nemiWgslMisses.push(miss);
            if (typeof globalThis.nemiRecordWgslMiss === 'function') globalThis.nemiRecordWgslMiss(miss);
        }, a.c_str(), b.c_str(), static_cast<const char*>(one), static_cast<const char*>(other));
    }
    static void* room(void* me, int64_t ticket, int64_t w, int64_t h, int64_t bytes) {
        WebGPUDevice& d = self(me);
        if (ticket == d.captureTicket_) d.captureTicket_ = 0;
        auto found = d.waiting_.extract(ticket);
        if (found.empty()) return nullptr;
        d.come_.push_back({ticket, std::move(found.mapped()), int(w), int(h), Bytes(size_t(bytes))});
        return d.come_.back().bytes.data();
    }
    static void tell(void*) {
        emscripten_async_call([](void*) { if (g_live) g_live->tellAll(); }, nullptr, 0);
    }

    fl_fn_WebGpuOp_long_long_ptr__long call_{};
    std::array<int64_t, SeenCount> seen_{};
    Row<5> facts_;   // WebGpuOp_INFO
    mutable Commands list_;
    DeviceInfo info_;
    std::string error_, prelude_, refused_;
    WebGPUDeviceReady ready_;
    WebGPUAdapterFilter filter_;
    bool works_ = false, record_ = false, computeOptIn_ = false, timed_ = false;
    std::unordered_map<uint32_t, Source> shaders_;   // the browser compiles no GLSL: a program is found by the hash of its text
    Source final_;
    std::vector<int64_t> levels_;
    std::vector<const char*> labels_{"screen", "target", "depth", "blit", "frame"};   // as in timing.fdg
    std::unordered_map<int64_t, Reader> waiting_;
    std::vector<Read> come_;
    int64_t nextTicket_ = 1, captureTicket_ = 0;
};

} // namespace

bool requestWebGPUDevice(const char* canvasSelector, WebGPUDeviceReady ready, WebGPUAdapterFilter adapterFilter) {
    if (!nemi_webgpu_fdg_available()) return false;
    new WebGPUDevice(canvasSelector ? canvasSelector : "#canvas", std::move(ready), std::move(adapterFilter));   // see `settled`
    return true;
}
bool webGPUDeviceLost(const Device& device) {
    return device.info().backend == Backend::WebGPU && static_cast<const WebGPUDevice&>(device).lost();
}
bool webGPUWantsWebGL2(const Device& device) {
    return device.info().backend == Backend::WebGPU && static_cast<const WebGPUDevice&>(device).wantsWebGL2();
}

} // namespace nemi::gfx

#else   // !NEMI_WITH_WEBGPU

namespace nemi::gfx {
bool requestWebGPUDevice(const char*, WebGPUDeviceReady, WebGPUAdapterFilter) { return false; }
bool webGPUDeviceLost(const Device&) { return false; }
bool webGPUWantsWebGL2(const Device&) { return false; }
} // namespace nemi::gfx

#endif
