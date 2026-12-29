// The Metal device (macOS, iOS) as a gfx::Device for C++. All of its work is Fledge code (metal/calls.fdg); here are only the arguments,
// the checks of descriptions that all backends share, the callbacks of the user and the libraries that were compiled before
// (MetalShaderAssets.h), until their callers move too.
#include "engine/gfx/ColorSpace.h"
#include "engine/gfx/Gfx.h"
#include "engine/gfx/GpuPreference.h"
#include "engine/gfx/RayTracing.h"
#include "engine/gfx/fledge/Commands.h"
#include "engine/gfx/metal/MetalIndirectInstances.h"
#include "engine/gfx/metal/MetalIndirectSlots.h"
#include "engine/gfx/metal/MetalOrderedRuns.h"
#include "engine/gfx/metal/MetalShaderAssets.h"
#include "engine/gfx/metal/fledge/generated/nemi_metal_fdg.h"
#include "engine/pulse/PlatformTiming.h"
#include <TargetConditionals.h>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <stdexcept>
#include <unordered_map>

namespace nemi::gfx {
namespace {

using Clock = std::chrono::steady_clock;

#if TARGET_OS_IPHONE
constexpr bool kPhone = true;
#else
constexpr bool kPhone = false;
#endif
#if TARGET_OS_SIMULATOR
constexpr bool kSimulator = true;
#else
constexpr bool kSimulator = false;
#endif

fl_str text(const std::string& s) { return {s.data(), int64_t(s.size())}; }

// A mistake in the Fledge code, such as an index outside its array: the operation gives 0.
void reportErrors() {
    static std::once_flag once;
    std::call_once(once, [] {
        nemi_metal_fdg_on_error([](void*, const char* json) { std::fprintf(stderr, "[gfx] Metal: %s\n", json); }, nullptr);
    });
}
thread_local int liveDevices = 0;

class MetalDevice final : public Device, public MetalIndirectEncoder, public MetalOrderedRuns {
public:
    explicit MetalDevice(void* layer) {
        reportErrors();
        Row row(layer, seen_.data(), int(gpuPreference()), kPhone, kSimulator);
        const std::string color = colorShaderPrefix(true, false), linear = colorShaderPrefix(true, true);
        call_ = nemi_metal_fdg_open({say, this}, {fault, this}, {answer, this}, {room, this}, {library, this}, {options, this},
                                    {prepare, this}, {remember, this}, {failed, this}, {timed, this}, row.data(), text(color), text(linear));
        nemi_metal_fdg_keep();
        if (!call_.fn) throw std::runtime_error("Metal: the backend failed to start");
        ++liveDevices;
        info_.backend = Backend::Metal;
        info_.clipDepthZeroToOne = true;
        info_.renderTargetFlipY = true;
        info_.name = "Metal " + answer_;
        op(MtlOp_INFO, 0, 0, facts_.data());
        const id<MTLDevice> native = (__bridge id<MTLDevice>)reinterpret_cast<void*>(intptr_t(facts_[0]));
        if (!kSimulator) info_.executionKind = native ? GpuExecutionKind::Physical : GpuExecutionKind::Unknown;
        info_.rayTracing = facts_[1] != 0;
        info_.rayTracingHardware = facts_[2] != 0;
        if (info_.rayTracing) {
            info_.rayTracingLimits.maxInstances = uint64_t(1) << 24;
            info_.rayTracingLimits.compaction = true;
            info_.rayTracingLimits.refit = true;
        }
        assets_ = std::make_unique<MetalShaderAssets>(native);
    }
    ~MetalDevice() override {
        op(MtlOp_CLOSE);
        if (--liveDevices == 0) nemi_metal_fdg_thread_end();
    }
    MetalDevice(const MetalDevice&) = delete;
    MetalDevice& operator=(const MetalDevice&) = delete;

    // ---- what it is
    const DeviceInfo& info() const override { return info_; }
    int maxFragmentTextureSlots() const override { return 32; }
    size_t maxUniformBytes() const override { return 32768; }
    uint64_t frameSerial() const override { return uint64_t(seen_[Serial]); }
    uint64_t completedFrameSerial() const override { return uint64_t(op(MtlOp_FENCE)); }
    uint64_t gpuSubmissionFence() const override { return seen_[Recording] && gpuHealthy() ? frameSerial() : 0; }
    uint64_t gpuCompletedFence() const override { return completedFrameSerial(); }
    bool gpuHealthy() const override { return seen_[Healthy] != 0; }
    double gpuFrameMs() const override {
        double ms = 0;
        op(MtlOp_FRAME_TIME, 0, 0, &ms);
        return ms;
    }
    const std::string& lastError() const override { play(); return error_; }
    bool supports(PixelFormat f) const override { return op(MtlOp_SUPPORTS, int(f)) != 0; }
    bool supportsCompute() const override { return true; }
    bool supportsStorageTexture(PixelFormat f, TextureDimension d) const override {
        return op(MtlOp_SUPPORTS_STORAGE, int(f), int(d)) != 0;
    }
    bool supportsGpuComputeIndirect() const override { return true; }
    bool supportsTextureViews() const override { return true; }
    bool supportsTextureDimension(TextureDimension) const override { return true; }
    bool supportsStorageBufferCopy() const override { return true; }
    bool supportsStorageBufferTextureCopy() const override { return gpuHealthy(); }
    bool supportsHdrTextureMipGeneration(PixelFormat f) const override { return f == PixelFormat::RGBA16F && gpuHealthy(); }
    bool canUpdateSharedBuffers() const override { return !seen_[InPass] && !seen_[Computing]; }
    bool supportsOffscreenFrames() const override { return true; }
    bool supportsRenderTargetPasses() const override { return true; }
    bool supportsPersistentDepthAtlas() const override { return true; }
    bool supportsMultiDrawIndirect() const override { return facts_[4] != 0; }
    bool supportsGpuEncodedIcb() const override { return facts_[5] != 0; }
    bool supportsGpuAuthoredIndirectDraw() const override { return true; }
    bool supportsMeshletTables() const override { return facts_[6] != 0; }
    uint64_t meshDrawCount() const override { return uint64_t(op(MtlOp_MESH_DRAWS, 0)); }
    uint64_t meshletTableDrawCount() const override { return uint64_t(op(MtlOp_MESH_DRAWS, 1)); }

    // ---- buffers
    BufferHandle createBuffer(const BufferDesc& d) override {
        Row row(int(d.type), d.size, d.usage == Usage::Dynamic, d.discardOnUpdate, d.snapshotUpdates, d.data);
        return {handle(op(MtlOp_CREATE_BUFFER, 0, 0, row.data()))};
    }
    void updateBuffer(BufferHandle h, const void* data, size_t size, size_t offset) override {
        if (data && size && size <= Commands::kSmall && offset <= INT32_MAX)
            return list_.write(send(), Update, h.id, data, size, int64_t(offset));
        Row row(data, size);
        op(MtlOp_UPDATE_BUFFER, h.id, int64_t(offset), row.data());
    }
    bool updateSharedBufferChecked(BufferHandle h, const void* data, size_t size, size_t offset) override {
        Row row(data, size);
        return op(MtlOp_UPDATE_SHARED, h.id, int64_t(offset), row.data()) != 0;
    }
    bool updateStorageBufferChecked(BufferHandle h, const void* data, size_t size, size_t offset) override {
        if (!data || !size || !between()) return false;
        GpuTransferReservation charge(transientGpuBudget(), size);
        if (!charge) return refused();
        Row row(data, size);
        if (!op(MtlOp_UPDATE_STORAGE, h.id, int64_t(offset), row.data())) return false;
        charge.submitted(gpuSubmissionFence());
        return true;
    }
    bool copyStorageBufferChecked(BufferHandle from, BufferHandle to, size_t bytes, size_t fromAt, size_t toAt) override {
        Row row(from.id, to.id, bytes, fromAt, toAt);
        return op(MtlOp_COPY_STORAGE, 0, 0, row.data()) != 0;
    }
    bool bufferInfo(BufferHandle h, BufferInfo& out) const override {
        Row<3> row;
        if (!op(MtlOp_BUFFER_INFO, h.id, 0, row.data())) return false;
        out = {size_t(row[0]), uint32_t(row[1]), true};
        return true;
    }
    void destroyBuffer(BufferHandle h) override { op(MtlOp_DESTROY_BUFFER, h.id); }
    BufferUpdateStats bufferUpdateStats(BufferHandle h) override {
        Row<9> row;
        BufferUpdateStats out;
        if (!op(MtlOp_BUFFER_STATS, h.id, 0, row.data())) return out;
        out.available = true;
        out.updateCalls = uint64_t(row[0]);
        out.requestedBytes = uint64_t(row[1]);
        out.mappedWriteBytes = uint64_t(row[2]);
        out.preservedBytes = uint64_t(row[3]);
        out.comparedBytes = uint64_t(row[4]);
        out.skippedWriteBytes = uint64_t(row[5]);
        out.allocations = uint64_t(row[6]);
        out.reused = uint64_t(row[7]);
        out.retainedBufferBytes = size_t(row[8]);
        return out;
    }

    // ---- textures
    TextureHandle createTexture(const TextureDesc& d) override {
        if (const auto wrong = validateTextureDesc(d); wrong != TextureDescError::None) {
            error_ = textureDescErrorString(wrong);
            return {};
        }
        const bool blocks = isCompressedTextureFormat(d.format);
        Row row(d.width, d.height, int(d.format), d.filter == Filter::Linear, d.repeat, d.renderTarget, d.compare, d.mipmaps, d.data,
                d.levelCount, d.levelData, sizes(d), d.storage, int(d.dimension), d.depth, d.arrayLayers, d.mipLevels, d.sampleCount,
                blocks ? 0 : uncompressedTexturePixelBytes(d.format), blocks ? compressedTextureBlockSize(d.format) : 0,
                blocks ? compressedTextureBlockBytes(d.format) : 0, maxTextureMipLevels(d.width, d.height, d.depth));
        return {handle(op(MtlOp_CREATE_TEXTURE, 0, 0, row.data()))};
    }
    void destroyTexture(TextureHandle h) override { op(MtlOp_DESTROY_TEXTURE, h.id); }
    void updateTexture(TextureHandle h, int x, int y, int w, int height, const void* pixels, int rowPitch) override {
        Row row(0, 0, x, y, 0, w, height, 1, rowPitch, 0, pixels);
        op(MtlOp_UPDATE_TEXTURE, h.id, 0, row.data());
    }
    bool updateTextureRegion(TextureHandle h, const TextureUploadDesc& u) override {
        Row<13> t;
        if (!u.data || !op(MtlOp_TEXTURE_INFO, h.id, 0, t.data())) return false;
        const auto format = PixelFormat(t[2]);
        if (format == PixelFormat::Depth || isCompressedTextureFormat(format)) return false;
        Row row(u.mipLevel, u.arrayLayer, u.x, u.y, u.z, u.width, u.height, u.depth, u.rowPitchBytes, u.slicePitchBytes, u.data,
                uncompressedTexturePixelBytes(format));
        return op(MtlOp_UPDATE_REGION, h.id, 0, row.data()) != 0;
    }
    bool copyStorageBufferToTexture2D(BufferHandle from, TextureHandle to, const BufferTextureCopy2D& c) override {
        Row<3> source;
        Row<13> t;
        bool fits = op(MtlOp_BUFFER_INFO, from.id, 0, source.data()) && op(MtlOp_TEXTURE_INFO, to.id, 0, t.data());
        if (fits) {
            const auto format = PixelFormat(t[2]);
            const size_t pixel = format == PixelFormat::RGBA16F ? 8 : format == PixelFormat::RGBA32F ? 16 : 4;
            fits = validBufferTextureCopy2D(c, size_t(source[0]), int(t[0]), int(t[1]), pixel) &&
                   (pixel == 4 || !c.generateMipmaps || supportsHdrTextureMipGeneration(format));
        }
        Row row(c.width, c.height, c.sourceOffset, c.rowPitchBytes, c.generateMipmaps, maxTextureMipLevels(c.width, c.height, 1), fits);
        return op(MtlOp_COPY_TO_TEXTURE, from.id, to.id, row.data()) != 0;
    }
    bool textureInfo(TextureHandle h, TextureInfo& out) const override {
        Row<13> t;
        if (!op(MtlOp_TEXTURE_INFO, h.id, 0, t.data())) return false;
        out = {int(t[0]), int(t[1]), PixelFormat(t[2]), int(t[3])};
        return true;
    }
    std::vector<TextureResourceInfo> textureResources() const override {
        std::vector<TextureResourceInfo> all;
        const int64_t last = op(MtlOp_TEXTURE_COUNT);
        for (int64_t i = 1; i <= last; ++i) {
            TextureDesc d;
            Row<13> t;
            if (!op(MtlOp_TEXTURE_INFO, i, 0, t.data())) continue;
            fill(d, t);
            all.push_back({{uint32_t(i)}, d.dimension, d.format, d.width, d.height, d.depth, d.arrayLayers, d.mipLevels, d.sampleCount,
                           t[9] != 0, t[10] != 0, estimateTextureFootprint(d)});
        }
        return all;
    }
    TextureViewHandle createTextureView(TextureHandle h, const TextureViewDesc& v) override {
        Row<13> t;
        if (!op(MtlOp_TEXTURE_INFO, h.id, 0, t.data()) || t[3] > 1) {
            error_ = "Metal texture view: invalid parent or multisampled resource";
            return {};
        }
        TextureDesc parent;
        fill(parent, t);
        if (!validateTextureViewDesc(parent, v)) {
            error_ = "Metal texture view: mip, layer, aspect or view dimension invalid";
            return {};
        }
        Row row(int(v.dimension), v.baseMipLevel, v.mipLevelCount, v.baseArrayLayer, v.arrayLayerCount);
        return {handle(op(MtlOp_CREATE_VIEW, h.id, 0, row.data()))};
    }
    void destroyTextureView(TextureViewHandle h) override { op(MtlOp_DESTROY_VIEW, h.id); }
    SamplerHandle createSampler(const SamplerDesc& s) override {
        if (!validateSamplerDesc(s) || s.lodBias != 0.0f) {
            error_ = "Metal sampler: invalid descriptor or unsupported LOD bias";
            return {};
        }
        Row row(s.minFilter == Filter::Linear, s.magFilter == Filter::Linear, int(s.mipFilter), int(s.addressU), int(s.addressV),
                int(s.addressW), s.minLod, s.maxLod, s.lodBias, s.maxAnisotropy, s.compare, int(s.comparison));
        return {handle(op(MtlOp_CREATE_SAMPLER, 0, 0, row.data()))};
    }
    void destroySampler(SamplerHandle h) override { op(MtlOp_DESTROY_SAMPLER, h.id); }
    bool bindTextureView(int slot, TextureViewHandle view, SamplerHandle sampler) override {
        return op(MtlOp_BIND_VIEW, slot, pair(view.id, sampler.id)) != 0;
    }
    bool copyColor(TextureHandle from, TextureHandle to) override { return op(MtlOp_COPY_COLOR, from.id, to.id) != 0; }

    // ---- shaders and pipelines
    ShaderHandle createShader(const ShaderDesc& d) override {
        if (!d.msl) { error_ = "shader has no MSL source"; return {}; }
        Row row(d.msl, d.label);
        return {handle(op(MtlOp_CREATE_SHADER, d.linearTarget, 0, row.data()))};
    }
    ShaderJob createShaderAsync(const ShaderDesc& d) override {
        if (!d.msl) return Device::createShaderAsync(d);
        Row row(d.msl, d.label);
        const int64_t job = op(MtlOp_START_SHADER, d.linearTarget, 0, row.data());
        return [this, job](ShaderHandle& out) {
            const int64_t made = op(MtlOp_SHADER_DONE, job);
            if (made < 0) return false;
            out = {handle(made)};
            return true;
        };
    }
    void destroyShader(ShaderHandle h) override { op(MtlOp_DESTROY_SHADER, h.id); }
    PipelineHandle createPipeline(const PipelineDesc& d) override {
        auto row = pipeline(d);
        return {handle(op(MtlOp_CREATE_PIPELINE, 0, 0, row.data()))};
    }
    PipelineJob createPipelineAsync(const PipelineDesc& d) override {
        auto row = pipeline(d);
        const int64_t job = op(MtlOp_START_PIPELINE, 0, 0, row.data());
        if (!job) return Device::createPipelineAsync(d);   // refused: it says why
        return [this, job](PipelineHandle& out) {
            const int64_t made = op(MtlOp_PIPELINE_DONE, job);
            if (made < 0) return false;
            out = {handle(made)};
            return true;
        };
    }
    void destroyPipeline(PipelineHandle h) override { op(MtlOp_DESTROY_PIPELINE, h.id); }
    PipelineColorWarmStatus warmPipelineColorStatus(PipelineHandle h, PixelFormat format) override {
        const int64_t s = op(MtlOp_WARM_PIPELINE, h.id, int(format));
        return s == 1 ? PipelineColorWarmStatus::Ready : s == 2 ? PipelineColorWarmStatus::Pending : PipelineColorWarmStatus::Failed;
    }
    bool warmPipelineColor(PipelineHandle h, PixelFormat format) override {
        return warmPipelineColorStatus(h, format) != PipelineColorWarmStatus::Pending;
    }
    void setAsyncPipelineVariants(bool on) override { op(MtlOp_COMPILE_BEHIND, on); }

    // ---- compute
    ComputeHandle createCompute(const ComputeDesc& d) override {
        if (!d.msl) return {};
        return {handle(op(MtlOp_CREATE_COMPUTE, d.textureTableCapacity, 0, given(d.msl)))};
    }
    void destroyCompute(ComputeHandle h) override { op(MtlOp_DESTROY_COMPUTE, h.id); }
    bool beginCompute(ComputeHandle h) override { return op(MtlOp_BEGIN_COMPUTE, h.id) != 0; }
    void setComputeBuffer(int slot, BufferHandle h) override { op(MtlOp_COMPUTE_BUFFER, slot, h.id); }
    void setComputeTexture(int slot, TextureHandle h) override { op(MtlOp_COMPUTE_TEXTURE, slot, h.id); }
    bool bindComputeStorageTexture(int slot, TextureHandle h) override { return op(MtlOp_COMPUTE_IMAGE, slot, h.id) != 0; }
    void setComputeUniforms(const void* data, size_t size) override { op(MtlOp_COMPUTE_UNIFORMS, int64_t(size), 0, given(data)); }
    void dispatch(uint32_t x, uint32_t y) override { op(MtlOp_DISPATCH, x, y); }
    bool dispatchGpuIndirect(BufferHandle h, size_t offset) override { return op(MtlOp_DISPATCH_GPU, h.id, int64_t(offset)) != 0; }
    bool computeDispatchSucceeded() const override { return seen_[Dispatched] != 0; }
    void endCompute() override { op(MtlOp_END_COMPUTE); }
    TextureTableCaps textureTableCaps() const override {
        if (op(MtlOp_NO_TABLES)) {
            noTables_ = answer_;
            return {false, 0, noTables_.c_str()};
        }
        return {true, uint32_t(facts_[3]), ""};
    }
    TextureTableHandle createTextureTable(uint32_t capacity, const char* label) override {
        return {handle(op(MtlOp_CREATE_TABLE, capacity, 0, given(label)))};
    }
    bool writeTextureTable(TextureTableHandle h, uint32_t first, const TextureHandle* textures, uint32_t count) override {
        static_assert(sizeof(TextureHandle) == 4);
        return op(MtlOp_WRITE_TABLE, h.id, pair(first, count), given(textures)) != 0;
    }
    void destroyTextureTable(TextureTableHandle h) override { op(MtlOp_DESTROY_TABLE, h.id); }
    bool bindComputeTextureTable(TextureTableHandle h) override { return op(MtlOp_COMPUTE_TABLE, h.id) != 0; }

    // ---- what comes back from the GPU
    bool readBuffer(BufferHandle h, void* data, size_t size) override {
        if (!data || !size || seen_[Recording]) return false;
        GpuTransferReservation charge(transientGpuBudget(), size);
        return charge && op(MtlOp_READ_NOW, h.id, int64_t(size), data) != 0;
    }
    bool readBufferAsync(BufferHandle h, size_t size, BufferReadFn fn) override { return readBufferRangeAsync(h, 0, size, std::move(fn)); }
    bool readBufferRangeAsync(BufferHandle h, size_t offset, size_t size, BufferReadFn fn) override {
        if (!fn || !size) return false;
        Row row(offset, size);
        return charged(size, bytesOnly(std::move(fn)), [&](int64_t ticket) { return op(MtlOp_READ_BUFFER, h.id, ticket, row.data()); });
    }
    bool readTextureAsync(TextureHandle h, TextureReadbackDesc what, TextureReadFn fn) override {
        TextureInfo t;
        if (!fn || !textureInfo(h, t) || t.format == PixelFormat::Depth || isCompressedTextureFormat(t.format) || what.mipLevel < 0 ||
            what.mipLevel > 30)
            return false;
        const int pixel = uncompressedTexturePixelBytes(t.format);
        const size_t bytes = padded(size_t(std::max(1, t.width >> what.mipLevel)) * size_t(pixel)) * size_t(std::max(1, t.height >> what.mipLevel));
        return charged(bytes, [fn = std::move(fn), format = t.format](int w, int hh, Bytes data) { fn({w, hh, format, std::move(data)}); },
                       [&](int64_t ticket) {
                           Row row(ticket, pixel);
                           return op(MtlOp_READ_TEXTURE, h.id, pair(what.mipLevel, what.arrayLayer), row.data());
                       });
    }
    bool readDepthTextureAsync(TextureHandle h, DepthReadFn fn) override {
        return fn && charged(picture(h), std::move(fn), [&](int64_t ticket) { return op(MtlOp_READ_DEPTH, h.id, ticket); });
    }
    bool readColorTextureAsync(TextureHandle h, ColorReadFn fn) override {
        return fn && charged(picture(h), std::move(fn), [&](int64_t ticket) { return op(MtlOp_READ_COLOR, h.id, ticket); });
    }
    bool readTexturePixelAsync(TextureHandle h, int x, int y, PixelReadFn fn) override {
        return fn && h.valid() && read(bytesOnly(std::move(fn)), [&](int64_t ticket) {
            Row row(ticket, 0);
            return op(MtlOp_READ_PIXEL, h.id, pair(x, y), row.data());
        });
    }
    // Without a texture: the depth of the screen.
    bool readTextureDepthPixelAsync(TextureHandle h, int x, int y, DepthPixelReadFn fn) override {
        if (!fn) return false;
        return read([fn = std::move(fn)](int, int, Bytes bytes) {
            float depth = 0.0f;
            if (bytes.size() != sizeof depth) return fn(false, depth);
            std::memcpy(&depth, bytes.data(), sizeof depth);
            fn(std::isfinite(depth) && depth >= 0.0f && depth <= 1.0f, depth);
        }, [&](int64_t ticket) {
            Row row(ticket, 1);
            return op(MtlOp_READ_PIXEL, h.id, pair(x, y), row.data());
        });
    }
    bool readColorRGBA8(TextureHandle h, std::vector<uint8_t>& rgba) override {
        rgba.clear();
        if (seen_[Recording]) return false;
        GpuTransferReservation charge(transientGpuBudget(), picture(h));
        if (!charge) return false;
        const int64_t ticket = nextTicket_++;
        waiting_.emplace(ticket, [&rgba](int, int, Bytes bytes) { rgba = std::move(bytes); });
        const bool ok = op(MtlOp_READ_COLOR_NOW, h.id, ticket) != 0;
        waiting_.erase(ticket);
        for (size_t i = 0; i < come_.size(); ++i)
            if (come_[i].ticket == ticket) {
                Read mine = std::move(come_[i]);
                come_.erase(come_.begin() + ptrdiff_t(i));
                mine.fn(mine.w, mine.h, std::move(mine.bytes));
                break;
            }
        return ok;
    }
    bool captureTexture(TextureHandle h, CaptureFn fn) override {
        return fn && read(std::move(fn), [&](int64_t ticket) { return op(MtlOp_READ_CAPTURE, h.id, ticket); });
    }
    void captureNextFrame(CaptureFn fn) override { capture(std::move(fn), {}); }
    void captureNextFrameTagged(TaggedCaptureFn fn) override {
        auto serial = std::make_shared<uint64_t>(0);
        capture([serial, fn = std::move(fn)](int w, int h, Bytes pixels) { if (fn) fn(*serial, w, h, std::move(pixels)); }, serial);
    }
    void setScreenReadable(bool readable) override { op(MtlOp_READABLE, readable); }

    // ---- time
    bool timeGpuFrame(uint64_t tag) override { return op(MtlOp_TIME_FRAME, int64_t(tag)) != 0; }
    std::vector<GpuTiming> takeGpuTimings() override { return times(MtlOp_TAKE_FRAMES); }
    bool beginGpuScope(uint64_t tag) override { return op(MtlOp_BEGIN_SCOPE, int64_t(tag)) != 0; }
    void endGpuScope() override { op(MtlOp_END_SCOPE); }
    std::vector<GpuTiming> takeGpuScopeTimings() override { return times(MtlOp_TAKE_SCOPES); }
    bool enableGpuPassTimeline(bool enabled) override {
        timeline_ = op(MtlOp_TIME_LINE, enabled) != 0 && enabled;
        return timeline_ || !enabled;
    }
    void setGpuPassLabel(const char* label) override { add(Label, 0, Row<1>::cell(label && *label ? label : nullptr)); }
    std::vector<GpuPassFrame> takeGpuPassTimeline() override {
        std::vector<GpuPassFrame> out;
        if (!timeline_) return out;
        Row<5 + 3 * 192> row;
        while (op(MtlOp_TAKE_LINE, 0, 0, row.data())) {
            GpuPassFrame f;
            f.frame = uint64_t(row[0]);
            f.dropped = uint32_t(row[1]);
            f.encoders = uint32_t(row[2]);
            f.frameMs = real(row[3]);
            for (size_t i = 0; i < size_t(row[4]); ++i) {
                const char* label = reinterpret_cast<const char*>(intptr_t(row[5 + 3 * i]));
                f.passes.push_back({label ? label : "frame", real(row[6 + 3 * i]), real(row[7 + 3 * i])});
            }
            out.push_back(std::move(f));
        }
        return out;
    }
    bool enableModelGpuCounters(bool enabled) override { return op(MtlOp_TIME_MODELS, enabled) != 0; }
    bool sampleModelGpuCounter(int phase, bool start) override { return op(MtlOp_MARK_MODEL, phase, start) != 0; }
    std::vector<ModelGpuCounter> takeModelGpuCounters() override {
        Row<4 * 16> row;
        std::vector<ModelGpuCounter> out;
        const int64_t n = op(MtlOp_TAKE_MODELS, 16, 0, row.data());
        for (size_t i = 0; i < size_t(n); ++i)
            out.push_back({uint64_t(row[4 * i]), uint64_t(row[4 * i + 1]), uint64_t(row[4 * i + 2]), row[4 * i + 3] != 0});
        return out;
    }

    // ---- waiting
    bool waitIdle() override {
        const bool ok = op(MtlOp_WAIT_IDLE) != 0;
        tellAll();
        return ok;
    }
    bool waitForSubmittedGpuWork() override { return op(MtlOp_WAIT_SUBMITTED) != 0; }
    bool waitForResourceIdle() override { return op(MtlOp_WAIT_RESOURCES) != 0; }
    uint64_t beginResourceRetirement() override { return uint64_t(op(MtlOp_BEGIN_RETIREMENT)); }
    bool resourceRetirementComplete(uint64_t token) override {
        return resourceRetirementStatus(token) == ResourceRetirementStatus::Complete;
    }
    ResourceRetirementStatus resourceRetirementStatus(uint64_t token) override {
        const int64_t s = op(MtlOp_RETIREMENT, int64_t(token));
        return s == 1 ? ResourceRetirementStatus::Complete : s == 2 ? ResourceRetirementStatus::Failed : ResourceRetirementStatus::Pending;
    }
    void endResourceRetirement(uint64_t token) override { op(MtlOp_END_RETIREMENT, int64_t(token), 0); }
    void abandonRetirementTokenAfterIdle(uint64_t token) override { op(MtlOp_END_RETIREMENT, int64_t(token), 1); }

    // ---- frames
    // Pictures of earlier frames are given first, so that a callback can still make resources outside the frame.
    void beginFrame(int w, int h) override {
        if (seen_[Recording]) return;
        deliver();
        fbW_ = w;
        fbH_ = h;
        op(MtlOp_BEGIN_FRAME, w, h);
        tellAll();
    }
    bool beginOffscreenFrame() override {
        if (seen_[Recording] || !gpuHealthy()) return false;
        deliver();
        const bool ok = op(MtlOp_BEGIN_OFFSCREEN) != 0;
        if (ok && fbW_ <= 0) fbW_ = 64;
        if (ok && fbH_ <= 0) fbH_ = 64;
        tellAll();
        return ok;
    }
    void endFrame() override {
        op(MtlOp_END_FRAME);
        if (captureSerial_ && seen_[Captured] == seen_[Serial]) {
            *captureSerial_ = frameSerial();
            captureSerial_.reset();
        }
        tellAll();
    }

    // ---- drawing
    void beginPass(const PassDesc& d) override {
        Row row(d.colorTarget.id, d.depthTarget.id, d.clearColorEnabled, d.clearDepthEnabled, d.clearColor[0], d.clearColor[1],
                d.clearColor[2], d.clearColor[3], d.clearDepth);
        op(MtlOp_BEGIN_PASS, 0, 0, row.data());
    }
    bool beginRenderTargets(const RenderTargetPassDesc& d) override {
        if (!validateRenderTargetPassDesc(d)) {
            error_ = "Metal: invalid render target pass or an encoder is already active";
            return false;
        }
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
        return op(MtlOp_BEGIN_TARGETS, 0, 0, row.data()) != 0;
    }
    void endPass() override { op(MtlOp_END_PASS); }
    void pushGpuDebugGroup(const char* label) override { if (label && seen_[Tracing]) op(MtlOp_PUSH_GROUP, 0, 0, given(label)); }
    void popGpuDebugGroup() override { if (seen_[Tracing]) op(MtlOp_POP_GROUP); }
    void setBindingCacheEnabled(bool enabled) override { op(MtlOp_CACHE_BINDINGS, enabled); }
    int64_t* commandList() override { return list_.shared(Commands::kAll & ~(1 << Uniforms)); }   // of the first uniforms it keeps the address
    void setViewport(const Rect& r) override { add(Viewport, 0, pair(r.x, r.y), pair(r.w, r.h)); }
    void setScissor(const Rect& r) override { add(Scissor, 0, pair(r.x, r.y), pair(r.w, r.h)); }
    void setPipeline(PipelineHandle h) override { act(Pipeline, h.id); }
    bool setPipelineChecked(PipelineHandle h) override { return op(MtlOp_SET_PIPELINE, h.id) != 0; }
    void setVertexBuffer(BufferHandle h, size_t offset) override { add(Vertices, h.id, int64_t(offset)); }
    void setIndexBuffer(BufferHandle h, size_t offset) override { add(Indices, h.id, int64_t(offset)); }
    void setTexture(int slot, TextureHandle h) override { list_.texture(send(), Texture, slot, h.id); }
    void setUniforms(int slot, const void* data, size_t size) override {
        if (!data || !size) return;
        if (slot == 0 && seen_[InPass]) {
            instances_ = data;
            instanceBytes_ = size;
        }
        list_.uniforms(send(), Uniforms, slot, data, size);
    }
    void draw(uint32_t count, uint32_t first) override { act(Draw, count, first); }
    void drawIndexed(uint32_t count, uint32_t first, int32_t base, uint32_t instances) override {
        act(DrawIndexed, count, pair(first, instances), base);
    }
    bool drawIndexedChecked(uint32_t count, uint32_t first, int32_t base, uint32_t instances, bool) override {
        return op(MtlOp_DRAW_CHECKED, pair(count, instances), pair(first, base)) != 0;
    }
    bool drawIndexedIndirect(BufferHandle commands, size_t offset, uint32_t count, uint32_t stride) override {
        if (!facts_[4]) return false;
        Row row(count, stride);
        return op(MtlOp_DRAW_LIST, commands.id, int64_t(offset), row.data()) != 0;
    }
    bool drawIndexedGpuIndirect(BufferHandle commands, size_t offset) override {
        return op(MtlOp_DRAW_GPU, commands.id, int64_t(offset)) != 0;
    }
    bool drawIndirectInstances(BufferHandle h, size_t command, size_t instances, size_t bytes) override {
        Row row(instances, bytes);
        return op(MtlOp_DRAW_INSTANCES, h.id, int64_t(command), row.data()) != 0;
    }
    bool drawIndirectSlots(BufferHandle h, const uint32_t* slots, size_t count) override {
        return slots && count && op(MtlOp_DRAW_SLOTS, h.id, int64_t(count), given(slots)) != 0;
    }
    bool drawMeshTriangles(uint32_t count, uint32_t first, int32_t base, const void* constants, size_t bytes, MeshletRange groups) override {
        return constants && facts_[6] && mesh(count, first, base, constants, bytes, groups, nullptr, 0, 0);
    }
    bool drawCookedMeshInstances(uint32_t count, uint32_t first, int32_t base, const void* constants, size_t bytes, MeshletRange groups,
                                 const float* instances, size_t instanceBytes, uint32_t instanceCount) override {
        if (!constants || !facts_[6] || !groups.buffer.valid() || !groups.count || !instances || instanceCount < 2 || instanceBytes % 144 ||
            instanceCount > instanceBytes / 144 || instanceBytes / 144 > 256 || instances != instances_ || instanceBytes != instanceBytes_)
            return false;
        return mesh(count, first, base, constants, bytes, groups, instances, instanceBytes, instanceCount);
    }

    // ---- commands that the GPU writes
    void setGpuIcbUniformBinding(bool enabled) override { op(MtlOp_ICB_UNIFORMS, enabled); }
    size_t gpuIcbInstanceUploadBytes() const override { return size_t(op(MtlOp_ICB_BYTES)); }
    uint32_t prepareGpuEncodedIndexedIcb(BufferHandle commands, BufferHandle vertices, BufferHandle indices, const uint32_t* slots,
                                         uint32_t count, const void* instances, size_t bytes) override {
        return icb(commands, vertices, indices, slots, count, instances, bytes, nullptr);
    }
    uint32_t prepareGpuEncodedIndexedIcbWithVirtualMaterials(BufferHandle commands, BufferHandle vertices, BufferHandle indices,
                                                             const uint32_t* slots, uint32_t count, const void* instances, size_t bytes,
                                                             const GpuIcbVirtualMaterial* materials) override {
        if (!facts_[7] || !materials) return 0;
        for (uint32_t i = 0; i < count; ++i)
            if (!materials[i].valid()) return 0;
        return icb(commands, vertices, indices, slots, count, instances, bytes, materials);
    }
    uint32_t prepareGpuEncodedIndexedIcbWithPbrMaterials(BufferHandle commands, BufferHandle vertices, BufferHandle indices,
                                                         const uint32_t* slots, uint32_t count, const void* instances, size_t bytes,
                                                         const GpuIcbPbrMaterial* materials) override {
        if (!facts_[8] || !materials || count < 2 || count > 256) return 0;
        std::vector<GpuIcbVirtualMaterial> all(count);
        for (uint32_t i = 0; i < count; ++i) {
            if (!materials[i].valid()) return 0;
            auto& one = all[i];
            one.hasVirtualTexture = false;
            one.hasPbr = true;
            one.pbrTextures = materials[i].textures;
            one.pbrU2 = materials[i].u2;
            one.graphTextureCount = materials[i].graphTextureCount;
            one.graphTextures = materials[i].graphTextures;
            if (!one.valid()) return 0;
        }
        return icb(commands, vertices, indices, slots, count, instances, bytes, all.data());
    }
    void finishGpuEncodedIcbPreparation() override { op(MtlOp_ICB_END); }
    bool executeGpuEncodedIndexedIcb(uint32_t token) override { return op(MtlOp_ICB_EXECUTE, token) != 0; }
    uint32_t prepareOrderedRuns(BufferHandle commands, BufferHandle index, uint32_t first, uint32_t count, size_t instances,
                                std::span<const MetalOrderedRange> pages) override {
        Row row(commands.id, index.id, first, count, instances, pages.data(), pages.size());
        return handle(op(MtlOp_ORDERED_PREPARE, 0, 0, row.data()));
    }
    bool drawOrderedRuns(uint32_t ticket, uint32_t first, uint32_t count) override {
        return op(MtlOp_ORDERED_DRAW, ticket, pair(first, count)) != 0;
    }

    // ---- ray tracing
    AccelerationStructureHandle createBottomLevelAccel(const BottomLevelAccelDesc& d) override {
        auto row = geometries(d);
        return {handle(op(MtlOp_CREATE_BOTTOM, 0, 0, row.data()))};
    }
    bool refitBottomLevelAccel(AccelerationStructureHandle h, const BottomLevelAccelDesc& d) override {
        auto row = geometries(d);
        return op(MtlOp_REFIT_BOTTOM, h.id, 0, row.data()) != 0;
    }
    bool compactBottomLevelAccel(AccelerationStructureHandle h) override { return op(MtlOp_COMPACT_BOTTOM, h.id) != 0; }
    AccelerationStructureHandle createTopLevelAccel(const TopLevelAccelDesc& d) override {
        Row row(limit(d.initialBuildByteLimit));
        return {handle(op(MtlOp_CREATE_TOP, d.maxInstances, d.flags, row.data()))};
    }
    bool buildTopLevelAccel(AccelerationStructureHandle h, const AccelInstance* instances, uint32_t count, bool refit) override {
        // Read by metal/rays.fdg.
        static_assert(sizeof(AccelInstance) == 60 && offsetof(AccelInstance, userId) == 48 && offsetof(AccelInstance, mask) == 52 &&
                      offsetof(AccelInstance, flags) == 53 && offsetof(AccelInstance, blas) == 56);
        return op(MtlOp_BUILD_TOP, h.id, pair(count, refit), given(instances)) != 0;
    }
    void destroyAccel(AccelerationStructureHandle h) override { op(MtlOp_DESTROY_ACCEL, h.id); }
    bool accelInfo(AccelerationStructureHandle h, AccelStructureInfo& out) const override {
        Row<8> a;
        if (!op(MtlOp_ACCEL_INFO, h.id, 0, a.data())) return false;
        out = {a[0] != 0, AccelState(a[1]), size_t(a[2]), size_t(a[3]), size_t(a[4]), uint64_t(a[5]), uint64_t(a[6]), uint64_t(a[7])};
        return true;
    }
    RayTracingStats rayTracingStats() const override {
        Row<11> n;
        op(MtlOp_RAY_STATS, 0, 0, n.data());
        return {uint32_t(n[0]), uint32_t(n[1]), uint64_t(n[2]), uint64_t(n[3]), uint64_t(n[4]), uint64_t(n[5]), uint64_t(n[6]),
                uint64_t(n[7]), size_t(n[8]), size_t(n[9]), size_t(n[10])};
    }
    bool bindComputeAccel(int slot, AccelerationStructureHandle h) override { return op(MtlOp_COMPUTE_ACCEL, slot, h.id) != 0; }
    uint64_t bufferDeviceAddress(BufferHandle h) override { return uint64_t(op(MtlOp_BUFFER_ADDRESS, h.id)); }
    bool useComputeBuffers(const BufferHandle* buffers, uint32_t count) override {
        static_assert(sizeof(BufferHandle) == 4);
        return (buffers || !count) && op(MtlOp_COMPUTE_READS, count, 0, given(buffers)) != 0;
    }

private:
    using Bytes = std::vector<uint8_t>;
    using Reader = std::function<void(int, int, Bytes)>;
    enum Seen { Healthy, Recording, InPass, Computing, Serial, Dispatched, Captured, Tracing, SeenCount };   // SEEN_* of state.fdg
    struct Read {
        int64_t ticket = 0;
        Reader fn;
        int w = 0, h = 0;
        Bytes bytes;
    };

    // Commands of `play` in metal/draw.fdg. They go to Fledge together, before any other operation.
    enum Command { Pipeline, Texture, Uniforms, Vertices, Indices, Draw, DrawIndexed, Label, Viewport, Scissor, Update };
    struct Send {
        const MetalDevice& to;
        void operator()(int64_t n, void* cells) const { to.call_.fn(to.call_.ctx, MtlOp_PLAY, n, 0, cells); }
    };
    Send send() const { return {*this}; }
    void add(Command what, int64_t x, int64_t a = 0, int64_t b = 0) { list_.add(send(), what, x, a, b); }
    void act(Command what, int64_t x, int64_t a = 0, int64_t b = 0) { list_.act(send(), what, x, a, b); }
    void play() const { list_.play(send()); }
    int64_t op(MtlOp what, int64_t a = 0, int64_t b = 0, void* p = nullptr) const {
        play();
        return call_.fn(call_.ctx, what, a, b, p);
    }
    static uint32_t handle(int64_t v) { return uint32_t(v); }
    static double real(int64_t v) { return std::bit_cast<double>(v); }
    bool between() const { return seen_[Recording] && !seen_[InPass] && !seen_[Computing] && gpuHealthy(); }

    const int64_t* sizes(const TextureDesc& d) {
        sizes_.assign(d.levelSize, d.levelSize && d.levelCount > 0 ? d.levelSize + d.levelCount : d.levelSize);
        return sizes_.data();
    }
    static void fill(TextureDesc& d, const Row<13>& t) {
        d.width = int(t[0]);
        d.height = int(t[1]);
        d.format = PixelFormat(t[2]);
        d.sampleCount = int(t[3]);
        d.dimension = TextureDimension(t[5]);
        d.depth = int(t[6]);
        d.arrayLayers = int(t[7]);
        d.mipLevels = int(t[8]);
    }
    static size_t padded(size_t bytes) { return (bytes + 255) / 256 * 256; }
    // Bytes of a texture with 4 for each pixel on its way back.
    size_t picture(TextureHandle h) const {
        TextureInfo t;
        return textureInfo(h, t) ? padded(size_t(t.width) * 4) * size_t(t.height) : 0;
    }

    static Row<46> pipeline(const PipelineDesc& d) {   // P_* of state.fdg
        Row<46> row;
        size_t at = 0;
        for (int64_t v : {int64_t(d.shader.id), int64_t(d.stride), int64_t(d.primitive == Primitive::Lines), int64_t(d.indexType),
                          int64_t(d.cull), int64_t(d.blend), int64_t(d.depthTest), int64_t(d.depthWrite), int64_t(d.colorWrite),
                          int64_t(d.depthOnly)})
            row.put(at, v);
        row.put(at, d.depthBiasConstant);
        row.put(at, d.depthBiasSlope);
        row.put(at, d.sampleCount);
        row.put(at, d.colorAttachmentCount);
        row.put(at, int(d.colorFormat));
        for (PixelFormat f : d.additionalColorFormats) row.put(at, int(f));
        row.put(at, d.vertexPerInstance);
        row.put(at, d.depthEqualOnly);
        row.put(at, d.depthAlwaysWrite);
        row.put(at, d.attrCount);
        for (const VertexAttr& a : d.attrs) {
            row.put(at, a.location);
            row.put(at, int(a.format));
            row.put(at, a.offset);
        }
        return row;
    }

    bool mesh(uint32_t count, uint32_t first, int32_t base, const void* constants, size_t bytes, MeshletRange groups, const float* instances,
              size_t instanceBytes, uint32_t instanceCount) {
        Row row(count, first, base, constants, bytes, groups.buffer.id, groups.first, groups.count, instanceCount, instanceBytes, instances);
        return op(MtlOp_DRAW_MESH, 0, 0, row.data()) != 0;
    }
    uint32_t icb(BufferHandle commands, BufferHandle vertices, BufferHandle indices, const uint32_t* slots, uint32_t count,
                 const void* instances, size_t bytes, const GpuIcbVirtualMaterial* materials) {
        // Read by metal/gpu_icb.fdg.
        static_assert(sizeof(GpuIcbVirtualMaterial) == 220 && offsetof(GpuIcbVirtualMaterial, params) == 12 &&
                      offsetof(GpuIcbVirtualMaterial, hasVirtualTexture) == 28 && offsetof(GpuIcbVirtualMaterial, hasPbr) == 29 &&
                      offsetof(GpuIcbVirtualMaterial, pbrTextures) == 32 && offsetof(GpuIcbVirtualMaterial, pbrU2) == 56 &&
                      offsetof(GpuIcbVirtualMaterial, graphTextureCount) == 200 && offsetof(GpuIcbVirtualMaterial, graphTextures) == 204);
        if (!slots || !instances) return 0;
        Row row(commands.id, vertices.id, indices.id, slots, count, instances, bytes, materials);
        return handle(op(MtlOp_ICB_PREPARE, 0, 0, row.data()));
    }

    static int64_t limit(uint64_t bytes) { return int64_t(std::min<uint64_t>(bytes, INT64_MAX)); }
    // Without geometries if the description is wrong: Fledge refuses that and counts it.
    static std::vector<int64_t> geometries(const BottomLevelAccelDesc& d) {
        std::vector<int64_t> row{d.flags, limit(d.initialBuildByteLimit), 0};
        if (!validateBottomLevelAccelDesc(d)) return row;
        row[2] = d.geometryCount;
        for (uint32_t i = 0; i < d.geometryCount; ++i) {
            const AccelTriangleGeometry& g = d.geometries[i];
            for (int64_t v : {int64_t(g.vertexBuffer.id), limit(g.vertexOffset), int64_t(g.vertexStride), int64_t(g.vertexCount),
                              int64_t(g.indexBuffer.id), limit(g.indexOffset), int64_t(g.indexCount),
                              int64_t(g.indexType == IndexType::UInt16 ? 2 : 4), int64_t(g.opaque)})
                row.push_back(v);
        }
        return row;
    }

    std::vector<GpuTiming> times(MtlOp what) {
        Row<3 * 64> row;
        const int64_t n = op(what, 64, 0, row.data());
        std::vector<GpuTiming> out;
        for (size_t i = 0; i < size_t(n); ++i) out.push_back({uint64_t(row[3 * i]), real(row[3 * i + 1]), row[3 * i + 2] != 0});
        return out;
    }

    // ---- callbacks of the user: they may use the device, so they run after the operation that brought the bytes
    bool refused() {
        error_ = "Metal: GPU transfer budget exhausted";
        return false;
    }
    template<class Fn> static Reader bytesOnly(Fn fn) {
        return [fn = std::move(fn)](int, int, Bytes bytes) { fn(std::move(bytes)); };
    }
    template<class Start> bool read(Reader fn, Start start) {
        const int64_t ticket = nextTicket_++;
        waiting_.emplace(ticket, std::move(fn));
        if (start(ticket)) return true;
        waiting_.erase(ticket);
        return false;
    }
    template<class Start> bool charged(size_t bytes, Reader fn, Start start) {
        if (!bytes || !seen_[Recording]) return false;
        GpuTransferReservation charge(transientGpuBudget(), bytes);
        if (!charge) return refused();
        if (!read(std::move(fn), start)) return false;
        charge.submitted(gpuSubmissionFence());
        return true;
    }
    void capture(Reader fn, std::shared_ptr<uint64_t> serial) {
        captureSerial_ = std::move(serial);
        const int64_t ticket = nextTicket_++;
        waiting_.emplace(ticket, std::move(fn));
        op(MtlOp_CAPTURE, ticket);
    }
    void tellAll() {
        while (!come_.empty()) {
            auto list = std::move(come_);
            come_.clear();
            for (Read& r : list)
                if (r.fn) r.fn(r.w, r.h, std::move(r.bytes));
        }
    }
    void deliver() {
        (void)transientGpuBudget();
        op(MtlOp_DELIVER);
        tellAll();
    }

    // ---- what Fledge calls; `me` is the device
    static MetalDevice& self(void* me) { return *static_cast<MetalDevice*>(me); }
    static void say(void*, fl_str line) { std::fprintf(stderr, "%.*s\n", int(line.len), line.ptr); }
    static void fault(void* me, fl_str why) { self(me).error_.assign(why.ptr, size_t(why.len)); }
    static void answer(void* me, fl_str text) { self(me).answer_.assign(text.ptr, size_t(text.len)); }
    static void* room(void* me, int64_t ticket, int64_t w, int64_t h, int64_t bytes) {
        auto& d = self(me);
        auto found = d.waiting_.extract(ticket);
        if (found.empty()) return nullptr;
        d.come_.push_back({ticket, std::move(found.mapped()), int(w), int(h), Bytes(size_t(bytes))});
        return d.come_.back().bytes.data();
    }
    static void* library(void* me, fl_str source) {
        return (__bridge void*)self(me).assets_->library(std::string(source.ptr, size_t(source.len)));   // it keeps it
    }
    static int64_t options(void* me) { return int64_t(self(me).assets_->options()); }
    static void prepare(void* me, void* desc) { self(me).assets_->prepare((__bridge MTLRenderPipelineDescriptor*)desc); }
    static void remember(void* me, void* desc) { self(me).assets_->remember((__bridge MTLRenderPipelineDescriptor*)desc); }
    static void failed(void* me, fl_str why) {
        auto& assets = *self(me).assets_;
        ++*assets.failureCounter();
        std::fprintf(stderr, "[metal-assets] pipeline failed: %.*s\n", int(why.len), why.ptr);
        if (assets.strict()) MetalShaderAssets::requiredFailure("pipeline archive miss");
    }
    static void timed(void* me, bool begins) {
        auto& timing = nemi::pulse::platformTiming;
        if (!timing.enabled) return;
        if (begins) { self(me).phaseStart_ = Clock::now(); return; }
        constexpr size_t i = size_t(nemi::pulse::Phase::Drawable);
        timing.ms[i] += std::chrono::duration<double, std::milli>(Clock::now() - self(me).phaseStart_).count();
        timing.observed[i] = true;
    }

    fl_fn_MtlOp_long_long_ptr__long call_{};
    std::array<int64_t, SeenCount> seen_{};
    Row<9> facts_;   // MtlOp_INFO
    mutable Commands list_;
    DeviceInfo info_;
    std::string error_, answer_;
    mutable std::string noTables_;
    std::unique_ptr<MetalShaderAssets> assets_;
    std::vector<int64_t> sizes_;
    std::unordered_map<int64_t, Reader> waiting_;
    std::vector<Read> come_;
    int64_t nextTicket_ = 1;
    std::shared_ptr<uint64_t> captureSerial_;   // where the frame of the next picture is written down
    const void* instances_ = nullptr;           // the last uniforms of slot 0
    size_t instanceBytes_ = 0;
    bool timeline_ = false;
    Clock::time_point phaseStart_;
};

} // namespace

std::unique_ptr<Device> createMetalDevice(void* nativeSurface) { return std::make_unique<MetalDevice>(nativeSurface); }

} // namespace nemi::gfx
