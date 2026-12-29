// The Vulkan device as a gfx::Device for C++. All of its work is Fledge code (vulkan/calls.fdg); here are only the arguments, the
// checks of descriptions that all backends share, the callbacks of the user and the shader compiler, until their callers move too.
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/gfx/vulkan/VkShaderCompiler.h"

#if INTPTR_MAX == INT64_MAX   // Vulkan of Fledge's std has 64-bit handles in pointers
#include "engine/gfx/GpuPreference.h"
#include "engine/gfx/RayTracing.h"
#include "engine/pulse/PlatformTiming.h"
#include "generated/nemi_gfx_fdg.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <future>
#include <initializer_list>
#include <mutex>
#include <unordered_map>

namespace nemi::gfx::vk {
namespace {

using Clock = std::chrono::steady_clock;

double msSince(Clock::time_point start) { return std::chrono::duration<double, std::milli>(Clock::now() - start).count(); }

// The arguments of an operation: numbers, pointers and floats, 8 bytes each.
template<size_t N> struct Row {
    std::array<int64_t, N> v{};

    template<class T> static int64_t cell(T value) {
        if constexpr (std::is_same_v<T, float>) return int64_t(std::bit_cast<uint32_t>(value));
        else if constexpr (std::is_pointer_v<T>) return reinterpret_cast<intptr_t>(value);
        else return int64_t(value);
    }
    Row() = default;
    template<class... T> explicit Row(T... values) : v{cell(values)...} { static_assert(sizeof...(T) <= N); }
    template<class T> void set(size_t i, T value) { v[i] = cell(value); }
    template<class T> void put(size_t& at, T value) { v[at++] = cell(value); }
    void* data() { return v.data(); }
    int64_t operator[](size_t i) const { return v[i]; }
};
template<class... T> Row(T...) -> Row<sizeof...(T)>;

void* given(const void* p) { return const_cast<void*>(p); }   // Fledge only reads it
int64_t pair(int64_t low, int64_t high) { return int64_t(uint64_t(uint32_t(low)) | uint64_t(high) << 32); }
fl_str text(const std::string& s) { return {s.data(), int64_t(s.size())}; }

std::string lines(const std::vector<std::string>& list) {
    std::string all;
    for (const auto& s : list) all += s + "\n";
    return all;
}

// A mistake in the Fledge code, such as an index outside its array: the operation gives 0.
void reportErrors() {
    static std::once_flag once;
    std::call_once(once, [] {
        nemi_gfx_fdg_on_error([](void*, const char* json) { std::fprintf(stderr, "[gfx] Vulkan: %s\n", json); }, nullptr);
    });
}

// For the first device: Fledge's std reads the functions of the driver without the loader between them.
bool firstDevice() {
    static std::atomic<int> count{0};
    return count++ == 0;
}

thread_local int liveDevices = 0;

// Swapchain pixel -> logical (landscape) screen -> bottom-up back buffer.
constexpr const char* kTurn = R"(#version 450
layout(local_size_x = 8, local_size_y = 8) in;
layout(set = 0, binding = 0) uniform sampler2D src;
layout(set = 0, binding = 1, rgba8) uniform writeonly image2D dst;
layout(push_constant) uniform Push { int mode; } push;
void main() {
    ivec2 size = imageSize(dst);
    ivec2 p = ivec2(gl_GlobalInvocationID.xy);
    if (p.x >= size.x || p.y >= size.y) return;
    vec2 xy = (vec2(p) + 0.5) / vec2(size);
    vec2 s = push.mode == 1 ? vec2(xy.y, xy.x) : vec2(1.0 - xy.y, 1.0 - xy.x);
    imageStore(dst, p, textureLod(src, s, 0.0));
})";

} // namespace

class VulkanDevice final : public Device {
public:
    VulkanDevice() = default;
    VulkanDevice(const VulkanDevice&) = delete;
    VulkanDevice& operator=(const VulkanDevice&) = delete;
    ~VulkanDevice() override {
        if (!call_.fn) return;
        op(GfxOp_CLOSE);
        if (--liveDevices == 0) nemi_gfx_fdg_thread_end();
    }

    bool init(const VulkanWindow& window, const std::string& folder, std::string& error) {
        reportErrors();
        Row row(int(window.kind), window.display, window.window, window.vsync, int(gpuPreference()), firstDevice(), seen_.data());
        const auto& asked = vulkanExtensionRequests();
        call_ = nemi_gfx_fdg_vulkan({say, this}, {fault, this}, {answer, this}, {phase, this}, {built, this}, {variant, this},
                                    {room, this}, row.data(), text(folder), text(lines(asked.instance)), text(lines(asked.device)));
        nemi_gfx_fdg_keep();
        if (!call_.fn) { error = "Vulkan: the backend failed to start"; return false; }
        ++liveDevices;
        if (!seen_[Open]) { error = error_; return false; }
        describe();
        buildStats_.cacheBytesLoaded = uint64_t(seen_[CacheBytes]);
        if (window.kind == VulkanWindow::Kind::Android) compileTurn();
        return true;
    }
    bool setWindow(const VulkanWindow* w) {
        Row row(w ? int(w->kind) : 0, w ? w->display : nullptr, w ? w->window : 0);
        return op(GfxOp_SET_WINDOW, 0, 0, row.data()) != 0;
    }

    // ---- what it is
    const DeviceInfo& info() const override { return info_; }
    int maxFragmentTextureSlots() const override { return int(facts_[3]); }
    uint64_t frameSerial() const override { return gpuHealthy() ? uint64_t(seen_[Serial]) : 0; }
    uint64_t completedFrameSerial() const override { return gpuHealthy() ? uint64_t(seen_[Completed]) : 0; }
    uint64_t gpuSubmissionFence() const override { return seen_[Recording] ? frameSerial() : 0; }
    uint64_t gpuCompletedFence() const override { return completedFrameSerial(); }
    bool gpuHealthy() const override { return seen_[Healthy] != 0; }
    const std::string& lastError() const override { play(); return error_; }
    bool supports(PixelFormat f) const override { return op(GfxOp_SUPPORTS, int(f)) != 0; }
    bool supportsCompute() const override { return facts_[2] && gpuHealthy(); }
    bool supportsStorageTexture(PixelFormat f, TextureDimension d) const override {
        return op(GfxOp_SUPPORTS_STORAGE, int(f), int(d)) != 0;
    }
    bool supportsStorageUniformCompute(uint32_t slots) const override { return op(GfxOp_SUPPORTS_SLOTS, 2, slots) != 0; }
    bool supportsBufferPushConstantCompute(uint32_t slots) const override { return op(GfxOp_SUPPORTS_SLOTS, 1, slots) != 0; }
    bool supportsComputeGeometryRead() const override { return op(GfxOp_SUPPORTS_GEOMETRY) != 0; }
    bool supportsGpuComputeIndirect() const override { return supportsCompute(); }
    bool supportsTextureViews() const override { return true; }
    bool supportsTextureDimension(TextureDimension d) const override { return d != TextureDimension::CubeArray || facts_[4]; }
    bool supportsStorageBufferCopy() const override { return supportsCompute(); }
    bool supportsStorageBufferTextureCopy() const override { return supportsCompute(); }
    bool supportsHdrTextureMipGeneration(PixelFormat f) const override { return op(GfxOp_SUPPORTS_HDR_MIPS, int(f)) != 0; }
    bool canUpdateSharedBuffers() const override { return !seen_[InPass] && !seen_[Computing]; }
    bool supportsOffscreenFrames() const override { return supportsCompute(); }
    bool supportsRenderTargetPasses() const override { return true; }
    bool supportsPersistentDepthAtlas() const override { return true; }
    bool supportsMultiDrawIndirect() const override { return facts_[5] != 0; }
    bool supportsGpuAuthoredIndirectDraw() const override { return facts_[6] && supportsCompute(); }
    PipelineBuildStats pipelineBuildStats() const override { return buildStats_; }

    // ---- buffers
    BufferHandle createBuffer(const BufferDesc& d) override {
        Row row(int(d.type), d.size, d.usage == Usage::Dynamic, d.discardOnUpdate, d.data);
        return {id(op(GfxOp_CREATE_BUFFER, 0, 0, row.data()))};
    }
    void updateBuffer(BufferHandle h, const void* data, size_t size, size_t offset) override {
        Row row(data, size);
        op(GfxOp_UPDATE_BUFFER, h.id, int64_t(offset), row.data());
    }
    bool updateSharedBufferChecked(BufferHandle h, const void* data, size_t size, size_t offset) override {
        Row row(data, size);
        return op(GfxOp_UPDATE_SHARED, h.id, int64_t(offset), row.data()) != 0;
    }
    bool updateStorageBufferChecked(BufferHandle h, const void* data, size_t size, size_t offset) override {
        if (!data || !size) return false;
        GpuTransferReservation charge(transientGpuBudget(), size);
        if (!charge) return false;
        Row row(data, size);
        if (!op(GfxOp_UPDATE_STORAGE, h.id, int64_t(offset), row.data())) return false;
        charge.submitted(gpuSubmissionFence());
        return true;
    }
    bool copyStorageBufferChecked(BufferHandle from, BufferHandle to, size_t bytes, size_t fromAt, size_t toAt) override {
        Row row(from.id, to.id, bytes, fromAt, toAt);
        return op(GfxOp_COPY_STORAGE, 0, 0, row.data()) != 0;
    }
    bool bufferInfo(BufferHandle h, BufferInfo& out) const override {
        Row<3> row;
        if (!op(GfxOp_BUFFER_INFO, h.id, 0, row.data())) return false;
        out = {size_t(row[0]), uint32_t(row[1]), row[2] != 0};
        return true;
    }
    void destroyBuffer(BufferHandle h) override { op(GfxOp_DESTROY_BUFFER, h.id); }
    BufferUpdateStats bufferUpdateStats(BufferHandle h) override {
        Row<9> row;
        BufferUpdateStats out;
        if (!op(GfxOp_BUFFER_STATS, h.id, 0, row.data())) return out;
        out.available = true;
        out.updateCalls = uint64_t(row[0]);
        out.requestedBytes = uint64_t(row[1]);
        out.mappedWriteBytes = uint64_t(row[2]);
        out.cpuShadowWriteBytes = uint64_t(row[3]);
        out.preservedBytes = uint64_t(row[4]);
        out.allocations = uint64_t(row[5]);
        out.reused = uint64_t(row[6]);
        out.retainedBufferBytes = size_t(row[7]);
        out.retainedCpuShadowBytes = size_t(row[8]);
        return out;
    }

    // ---- textures
    TextureHandle createTexture(const TextureDesc& d) override {
        if (const char* wrong = wrongTexture(d)) { error_ = wrong; return {}; }
        const bool blocks = isCompressedTextureFormat(d.format);
        Row row(d.width, d.height, int(d.format), d.filter == Filter::Linear, d.repeat, d.renderTarget, d.compare, d.mipmaps, d.data,
                d.levelCount, d.levelData, d.levelSize, d.storage, int(d.dimension), d.depth, d.arrayLayers, d.mipLevels, d.sampleCount,
                blocks ? compressedTextureBlockSize(d.format) : 0, blocks ? compressedTextureBlockBytes(d.format) : 0);
        return {id(op(GfxOp_CREATE_TEXTURE, 0, 0, row.data()))};
    }
    void destroyTexture(TextureHandle h) override { op(GfxOp_DESTROY_TEXTURE, h.id); }
    // May come inside a pass, for example new glyphs of a font: the new rectangle is one that no draw of this frame has read, so the
    // commands before the frame can carry it.
    void updateTexture(TextureHandle h, int x, int y, int w, int height, const void* pixels, int rowPitch) override {
        if (!pixels || rowPitch < 0) { error_ = "Vulkan texture update has invalid source or row pitch"; return; }
        Row<11> t;
        if (!op(GfxOp_TEXTURE_INFO, h.id, 0, t.data())) return;
        const auto format = PixelFormat(t[2]);
        if (t[3] > 1 || TextureDimension(t[5]) != TextureDimension::Texture2D || format == PixelFormat::Depth ||
            isCompressedTextureFormat(format) || w <= 0 || height <= 0)
            return;
        Row row(0, 0, x, y, 0, w, height, 1, rowPitch, 0, pixels);
        if (!op(GfxOp_UPDATE_TEXTURE, h.id, 1, row.data()) && error_.empty()) error_ = "Vulkan texture update failed";
    }
    bool updateTextureRegion(TextureHandle h, const TextureUploadDesc& u) override {
        Row row(u.mipLevel, u.arrayLayer, u.x, u.y, u.z, u.width, u.height, u.depth, u.rowPitchBytes, u.slicePitchBytes, u.data);
        return op(GfxOp_UPDATE_TEXTURE, h.id, 0, row.data()) != 0;
    }
    bool copyStorageBufferToTexture2D(BufferHandle from, TextureHandle to, const BufferTextureCopy2D& c) override {
        Row<3> source;
        Row<11> t;
        if (!op(GfxOp_BUFFER_INFO, from.id, 0, source.data()) || !op(GfxOp_TEXTURE_INFO, to.id, 0, t.data()) ||
            !validBufferTextureCopy2D(c, size_t(source[0]), int(t[0]), int(t[1]), c.bytesPerPixel)) {
            error_ = "Vulkan: rejected storage buffer to RGBA texture copy";
            return false;
        }
        Row row(c.width, c.height, c.sourceOffset, c.rowPitchBytes, c.generateMipmaps, c.bytesPerPixel);
        return op(GfxOp_COPY_TO_TEXTURE, from.id, to.id, row.data()) != 0;
    }
    bool textureInfo(TextureHandle h, TextureInfo& out) const override {
        Row<11> t;
        if (!op(GfxOp_TEXTURE_INFO, h.id, 0, t.data())) return false;
        out = {int(t[0]), int(t[1]), PixelFormat(t[2]), int(t[3]), t[4] != 0};
        return true;
    }
    std::vector<TextureResourceInfo> textureResources() const override {
        std::vector<TextureResourceInfo> all;
        const int64_t last = op(GfxOp_TEXTURE_COUNT);
        for (int64_t i = 1; i <= last; ++i) {
            TextureDesc d;
            Row<11> t;
            if (!op(GfxOp_TEXTURE_INFO, i, 0, t.data())) continue;
            fill(d, t);
            all.push_back({{uint32_t(i)}, d.dimension, d.format, d.width, d.height, d.depth, d.arrayLayers, d.mipLevels, d.sampleCount,
                           t[9] != 0, t[10] != 0, estimateTextureFootprint(d)});
        }
        return all;
    }
    TextureViewHandle createTextureView(TextureHandle h, const TextureViewDesc& v) override {
        Row<11> t;
        TextureDesc parent;
        if (op(GfxOp_TEXTURE_INFO, h.id, 0, t.data()) && t[3] == 1) {
            fill(parent, t);
            if (!validateTextureViewDesc(parent, v)) {
                error_ = "Vulkan texture view: invalid mip, layer, aspect or dimension";
                return {};
            }
        }
        Row row(int(v.dimension), v.baseMipLevel, v.mipLevelCount, v.baseArrayLayer, v.arrayLayerCount);
        return {id(op(GfxOp_CREATE_VIEW, h.id, 0, row.data()))};
    }
    void destroyTextureView(TextureViewHandle h) override { op(GfxOp_DESTROY_VIEW, h.id); }
    SamplerHandle createSampler(const SamplerDesc& s) override {
        if (!validateSamplerDesc(s)) { error_ = "Vulkan sampler: unsupported LOD bias or anisotropy"; return {}; }
        Row row(s.minFilter == Filter::Linear, s.magFilter == Filter::Linear, int(s.mipFilter), int(s.addressU), int(s.addressV),
                int(s.addressW), s.minLod, s.maxLod, s.lodBias, s.maxAnisotropy, s.compare, int(s.comparison));
        return {id(op(GfxOp_CREATE_SAMPLER, 0, 0, row.data()))};
    }
    void destroySampler(SamplerHandle h) override { op(GfxOp_DESTROY_SAMPLER, h.id); }
    bool bindTextureView(int slot, TextureViewHandle view, SamplerHandle sampler) override {
        return op(GfxOp_BIND_VIEW, slot, pair(view.id, sampler.id)) != 0;
    }
    bool copyColor(TextureHandle from, TextureHandle to) override { return op(GfxOp_COPY_COLOR, from.id, to.id) != 0; }

    // ---- shaders and pipelines
    void setGlslPrelude(const std::string& defines) override { glslPrelude_ = defines; }
    ShaderHandle createShader(const ShaderDesc& d) override {
        if (!d.glslVertex || !d.glslFragment) { error_ = "shader has no GLSL source"; return {}; }
        const auto start = Clock::now();
        // The host's defines stay in the stored source, so the forms made later have them.
        Source source{glslPrelude_ + d.glslVertex, glslPrelude_ + d.glslFragment, d.linearTarget};
        SpirvProgram program;
        ShaderHandle h;
        if (compileProgram(source.vertex, source.fragment, source.linear, program)) h = publish(std::move(source), program);
        else error_ = program.error;
        ++buildStats_.shaders;
        buildStats_.shaderMs += msSince(start);
        return h;
    }
    // Compiled by a thread; the poll on the device's thread makes the modules.
    ShaderJob createShaderAsync(const ShaderDesc& d) override {
        if (!d.glslVertex || !d.glslFragment) return Device::createShaderAsync(d);
        struct Job {
            Source source;
            std::future<SpirvProgram> program;
            ShaderHandle handle;
            bool done = false;
        };
        auto job = std::make_shared<Job>();
        job->source = {glslPrelude_ + d.glslVertex, glslPrelude_ + d.glslFragment, d.linearTarget};
        try {
            job->program = std::async(std::launch::async, [source = job->source] {
                SpirvProgram program;
                if (!compileProgram(source.vertex, source.fragment, source.linear, program) && program.error.empty())
                    program.error = "GLSL compilation failed";
                return program;
            });
        } catch (const std::exception&) {
            return Device::createShaderAsync(d);   // no thread: compile here
        }
        ++buildStats_.asyncShaders;
        return [this, job](ShaderHandle& out) {
            if (!job->done) {
                if (job->program.wait_for(std::chrono::seconds(0)) != std::future_status::ready) return false;
                const SpirvProgram program = job->program.get();
                job->done = true;
                if (program.error.empty()) job->handle = publish(std::move(job->source), program);
                else error_ = program.error;
            }
            out = job->handle;
            return true;
        };
    }
    void destroyShader(ShaderHandle h) override {
        op(GfxOp_DESTROY_SHADER, h.id);
        sources_.erase(h.id);
    }
    PipelineHandle createPipeline(const PipelineDesc& d) override {
        Row<47> row;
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
        const std::string label = d.label ? d.label : "";
        row.put(at, label.c_str());
        return {id(op(GfxOp_CREATE_PIPELINE, 0, 0, row.data()))};
    }
    void destroyPipeline(PipelineHandle h) override { op(GfxOp_DESTROY_PIPELINE, h.id); }
    // Builds the forms for the HDR passes drawn so far, so that a material does not build its first one inside a frame.
    PipelineColorWarmStatus warmPipelineColorStatus(PipelineHandle h, PixelFormat format) override {
        const bool hdr = format == PixelFormat::RGBA16F;
        const int64_t count = hdr ? op(GfxOp_WARM_PIPELINE, h.id) : 0;
        if (count < 0) { error_ = "warm: invalid pipeline"; return PipelineColorWarmStatus::Failed; }
        buildStats_.warmedVariants += uint64_t(count);
        return PipelineColorWarmStatus::Ready;
    }
    bool warmPipelineColor(PipelineHandle h, PixelFormat format) override {
        return warmPipelineColorStatus(h, format) != PipelineColorWarmStatus::Pending;
    }

    // ---- compute
    ComputeHandle createCompute(const ComputeDesc& d) override {
        if (!d.glsl) { error_ = "Vulkan: compute requires a compute-capable queue and GLSL source"; return {}; }
        const int layout = d.vulkanLayout == VulkanComputeLayout::BufferPushConstants ? 1
                         : d.vulkanLayout == VulkanComputeLayout::StorageUniforms ? 2
                         : d.vulkanLayout == VulkanComputeLayout::TextureResourcesRayQuery ? 3 : 0;
        Row<9> row(nullptr, 0, layout, d.sampledTextureSlots, d.localSizeX, d.localSizeY, d.writesVertexInput, d.storageUniformSlots,
                   d.textureTableCapacity);
        if (!op(GfxOp_CREATE_COMPUTE, 0, 0, row.data())) return {};   // what the GPU cannot run is not compiled
        std::vector<uint32_t> code;
        if (!(layout == 1 || layout == 2 ? compileComputeProgram(d.glsl, code, &error_)
              : layout == 3              ? compileRayQueryComputeProgram(d.glsl, code, error_)
                                         : compileComputeProgram(d.glsl, code, error_)))
            return {};
        row.set(0, code.data());
        row.set(1, code.size() * 4);
        const ComputeHandle h{id(op(GfxOp_CREATE_COMPUTE, 0, 0, row.data()))};
        if (h.valid()) error_.clear();
        return h;
    }
    void destroyCompute(ComputeHandle h) override { op(GfxOp_DESTROY_COMPUTE, h.id); }
    bool beginCompute(ComputeHandle h) override { return cleared(op(GfxOp_BEGIN_COMPUTE, h.id)); }
    void setComputeBuffer(int slot, BufferHandle h) override { op(GfxOp_COMPUTE_BUFFER, slot, h.id); }
    bool computeGeometryReadable(BufferHandle h) const override { return op(GfxOp_GEOMETRY_READABLE, h.id) & 1; }
    bool computeVertexStreamReadable(BufferHandle h) const override { return op(GfxOp_GEOMETRY_READABLE, h.id) & 2; }
    bool computeIndexStreamReadable(BufferHandle h) const override { return op(GfxOp_GEOMETRY_READABLE, h.id) & 4; }
    bool bindComputeGeometryRead(int slot, BufferHandle h) override { return op(GfxOp_COMPUTE_GEOMETRY, slot, h.id) != 0; }
    void setComputeTexture(int slot, TextureHandle h) override { op(GfxOp_COMPUTE_TEXTURE, slot, h.id); }
    bool bindComputeStorageTexture(int slot, TextureHandle h) override { return op(GfxOp_COMPUTE_IMAGE, slot, h.id) != 0; }
    void setComputeUniforms(const void* data, size_t size) override { op(GfxOp_COMPUTE_UNIFORMS, int64_t(size), 0, given(data)); }
    void dispatch(uint32_t x, uint32_t y) override { dispatchChecked(x, y); }
    bool dispatchChecked(uint32_t x, uint32_t y) override { return cleared(op(GfxOp_DISPATCH, x, y)); }
    bool dispatchGpuIndirect(BufferHandle h, size_t offset) override {
        return h.valid() && cleared(op(GfxOp_DISPATCH_INDIRECT, h.id, int64_t(offset)));
    }
    void endCompute() override { op(GfxOp_END_COMPUTE); }
    TextureTableCaps textureTableCaps() const override {
        if (op(GfxOp_NO_TABLES)) {
            noTables_ = answer_;
            return {false, 0, noTables_.c_str()};
        }
        return {true, uint32_t(facts_[7]), ""};
    }
    TextureTableHandle createTextureTable(uint32_t capacity, const char*) override {
        const TextureTableHandle h{id(op(GfxOp_CREATE_TABLE, capacity))};
        if (h.valid()) error_.clear();
        return h;
    }
    bool writeTextureTable(TextureTableHandle h, uint32_t first, const TextureHandle* textures, uint32_t count) override {
        static_assert(sizeof(TextureHandle) == 4);
        return cleared(op(GfxOp_WRITE_TABLE, h.id, pair(first, count), given(textures)));
    }
    void destroyTextureTable(TextureTableHandle h) override { op(GfxOp_DESTROY_TABLE, h.id); }
    bool bindComputeTextureTable(TextureTableHandle h) override { return op(GfxOp_COMPUTE_TABLE, h.id) != 0; }

    // ---- what comes back from the GPU
    bool readBuffer(BufferHandle h, void* data, size_t size) override {
        if (!data || !size) return false;
        GpuTransferReservation charge(transientGpuBudget(), size);
        return charge && op(GfxOp_READ_NOW, h.id, int64_t(size), data) != 0;
    }
    bool readBufferAsync(BufferHandle h, size_t size, BufferReadFn fn) override { return readBufferRangeAsync(h, 0, size, std::move(fn)); }
    bool readBufferRangeAsync(BufferHandle h, size_t offset, size_t size, BufferReadFn fn) override {
        if (!fn || !size) return false;
        GpuTransferReservation charge(transientGpuBudget(), size);
        if (!charge) return false;
        Row row(offset, size);
        if (!read([fn = std::move(fn)](int, int, Bytes bytes) { fn(std::move(bytes)); },
                  [&](int64_t ticket) { return op(GfxOp_READ_BUFFER, h.id, ticket, row.data()); }))
            return false;
        charge.submitted(gpuSubmissionFence());
        return true;
    }
    bool readTextureAsync(TextureHandle h, TextureReadbackDesc what, TextureReadFn fn) override {
        TextureInfo t;
        if (!fn || !textureInfo(h, t)) return false;
        return read([fn = std::move(fn), format = t.format](int w, int hh, Bytes bytes) { fn({w, hh, format, std::move(bytes)}); },
                    [&](int64_t ticket) { return op(GfxOp_READ_TEXTURE, h.id, pair(what.mipLevel, what.arrayLayer), &ticket); });
    }
    bool readDepthTextureAsync(TextureHandle h, DepthReadFn fn) override {
        return fn && read(std::move(fn), [&](int64_t ticket) { return op(GfxOp_READ_DEPTH, h.id, ticket); });
    }
    bool readColorTextureAsync(TextureHandle h, ColorReadFn fn) override {
        Row<11> t;
        if (!fn || !op(GfxOp_TEXTURE_INFO, h.id, 0, t.data()) || PixelFormat(t[2]) != PixelFormat::RGBA8 ||
            TextureDimension(t[5]) != TextureDimension::Texture2D)
            return false;
        return read(std::move(fn), [&](int64_t ticket) { return op(GfxOp_READ_TEXTURE, h.id, 0, &ticket); });
    }
    bool readTexturePixelAsync(TextureHandle h, int x, int y, PixelReadFn fn) override {
        return fn && read([fn = std::move(fn)](int, int, Bytes bytes) { fn(std::move(bytes)); },
                          [&](int64_t ticket) { return op(GfxOp_READ_PIXEL, h.id, pair(x, y), &ticket); });
    }
    bool captureTexture(TextureHandle h, CaptureFn fn) override {
        return fn && read(std::move(fn), [&](int64_t ticket) { return op(GfxOp_READ_CAPTURE, h.id, ticket); });
    }
    void captureNextFrame(CaptureFn fn) override {
        if (captureTicket_) waiting_.erase(captureTicket_);
        captureTicket_ = 0;
        if (!fn) return;
        captureTicket_ = nextTicket_++;
        waiting_.emplace(captureTicket_, std::move(fn));
    }
    void captureNextFrameTagged(TaggedCaptureFn fn) override {
        captureNextFrame([this, fn = std::move(fn)](int w, int h, Bytes pixels) { if (fn) fn(endedSerial_, w, h, std::move(pixels)); });
    }

    // ---- time
    bool timeGpuFrame(uint64_t tag) override { return op(GfxOp_TIME_FRAME, int64_t(tag)) != 0; }
    std::vector<GpuTiming> takeGpuTimings() override { return times(false); }
    bool beginGpuScope(uint64_t tag) override { return op(GfxOp_BEGIN_SCOPE, int64_t(tag)) != 0; }
    void endGpuScope() override { op(GfxOp_END_SCOPE); }
    std::vector<GpuTiming> takeGpuScopeTimings() override { return times(true); }

    // ---- waiting
    bool waitIdle() override { return waited(GfxOp_WAIT_IDLE); }
    bool waitForSubmittedGpuWork() override { return waited(GfxOp_WAIT_SUBMITTED); }
    bool waitForResourceIdle() override { return waited(GfxOp_WAIT_RESOURCES); }
    uint64_t beginResourceRetirement() override { return uint64_t(op(GfxOp_BEGIN_RETIREMENT)); }
    bool resourceRetirementComplete(uint64_t token) override {
        return resourceRetirementStatus(token) == ResourceRetirementStatus::Complete;
    }
    ResourceRetirementStatus resourceRetirementStatus(uint64_t token) override {
        const int64_t s = op(GfxOp_RETIREMENT, int64_t(token));
        return s == 1 ? ResourceRetirementStatus::Complete : s == 2 ? ResourceRetirementStatus::Failed : ResourceRetirementStatus::Pending;
    }
    void endResourceRetirement(uint64_t token) override { op(GfxOp_END_RETIREMENT, int64_t(token), 0); }
    void abandonRetirementTokenAfterIdle(uint64_t token) override { op(GfxOp_END_RETIREMENT, int64_t(token), 1); }

    // ---- frames
    void beginFrame(int w, int h) override {
        if (!canBegin()) return;
        fbW_ = w;
        fbH_ = h;
        op(GfxOp_BEGIN_FRAME, w, h);
        tellAll();
    }
    bool beginOffscreenFrame() override {
        if (!supportsOffscreenFrames() || !canBegin()) return false;
        const bool ok = op(GfxOp_BEGIN_OFFSCREEN) != 0;
        tellAll();
        return ok;
    }
    void endFrame() override {
        endedSerial_ = frameSerial();
        op(GfxOp_END_FRAME, captureTicket_);
        tellAll();
    }

    // ---- drawing
    void beginPass(const PassDesc& d) override {
        Row row(d.colorTarget.id, d.depthTarget.id, d.clearColorEnabled, d.clearDepthEnabled, d.clearColor[0], d.clearColor[1],
                d.clearColor[2], d.clearColor[3], d.clearDepth);
        op(GfxOp_BEGIN_PASS, 0, 0, row.data());
    }
    bool beginRenderTargets(const RenderTargetPassDesc& d) override {
        if (!validateRenderTargetPassDesc(d)) { error_ = "Vulkan: invalid or nested render-target pass"; return false; }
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
        return op(GfxOp_BEGIN_TARGETS, 0, 0, row.data()) != 0;
    }
    void endPass() override { op(GfxOp_END_PASS); }
    void setViewport(const Rect& r) override { add(Viewport, 0, pair(r.x, r.y), pair(r.w, r.h)); }
    void setScissor(const Rect& r) override { add(Scissor, 0, pair(r.x, r.y), pair(r.w, r.h)); }
    void setPipeline(PipelineHandle h) override { add(Pipeline, h.id); }
    bool setPipelineChecked(PipelineHandle h) override { return op(GfxOp_SET_PIPELINE, h.id) != 0; }
    void setVertexBuffer(BufferHandle h, size_t offset) override { add(Vertices, h.id, int64_t(offset)); }
    void setIndexBuffer(BufferHandle h, size_t offset) override { add(Indices, h.id, int64_t(offset)); }
    void setTexture(int slot, TextureHandle h) override { add(Texture, slot, h.id); }
    void setUniforms(int slot, const void* data, size_t size) override {
        const size_t room = (size + 7) & ~size_t(7);
        if (bytes_.size() - used_ < room) {   // the commands before point into it
            play();
            if (bytes_.size() < room) bytes_.resize(2 * room);
        }
        if (data) std::memcpy(bytes_.data() + used_, data, size);
        add(Uniforms, slot, Row<1>::cell(bytes_.data() + used_), data ? int64_t(size) : 0);
        used_ += room;
    }
    void draw(uint32_t count, uint32_t first) override { add(Draw, count, first); }
    void drawIndexed(uint32_t count, uint32_t first, int32_t base, uint32_t instances) override {
        add(DrawIndexed, count, pair(first, instances), base);
    }
    void drawIndexedCanonical(uint32_t count, uint32_t first, int32_t base, uint32_t instances) override {
        add(DrawCanonical, count, pair(first, instances), base);
    }
    bool drawIndexedChecked(uint32_t count, uint32_t first, int32_t base, uint32_t instances, bool canonical) override {
        return op(GfxOp_DRAW_CHECKED, pair(count, instances), pair(first, base), canonical ? this : nullptr) != 0;
    }
    bool drawIndexedIndirect(BufferHandle commands, size_t offset, uint32_t count, uint32_t stride) override {
        Row row(count, stride);
        return op(GfxOp_DRAW_INDIRECT, commands.id, int64_t(offset), row.data()) != 0;
    }
    bool drawIndexedGpuIndirect(BufferHandle commands, size_t offset) override {
        return op(GfxOp_DRAW_GPU_INDIRECT, commands.id, int64_t(offset)) != 0;
    }

    // ---- ray tracing
    AccelerationStructureHandle createBottomLevelAccel(const BottomLevelAccelDesc& d) override {
        auto row = geometries(d);
        const AccelerationStructureHandle h{id(op(GfxOp_CREATE_BOTTOM, 0, 0, row.data()))};
        if (h.valid()) error_.clear();
        return h;
    }
    bool refitBottomLevelAccel(AccelerationStructureHandle h, const BottomLevelAccelDesc& d) override {
        auto row = geometries(d);
        return cleared(op(GfxOp_REFIT_BOTTOM, h.id, 0, row.data()));
    }
    bool compactBottomLevelAccel(AccelerationStructureHandle h) override { return op(GfxOp_COMPACT_BOTTOM, h.id) != 0; }
    AccelerationStructureHandle createTopLevelAccel(const TopLevelAccelDesc& d) override {
        Row row(limit(d.initialBuildByteLimit));
        const AccelerationStructureHandle h{id(op(GfxOp_CREATE_TOP, d.maxInstances, d.flags, row.data()))};
        if (h.valid()) error_.clear();
        return h;
    }
    bool buildTopLevelAccel(AccelerationStructureHandle h, const AccelInstance* instances, uint32_t count, bool refit) override {
        // Read by vulkan/rays.fdg.
        static_assert(sizeof(AccelInstance) == 60 && offsetof(AccelInstance, userId) == 48 && offsetof(AccelInstance, mask) == 52 &&
                      offsetof(AccelInstance, flags) == 53 && offsetof(AccelInstance, blas) == 56);
        return cleared(op(GfxOp_BUILD_TOP, h.id, pair(count, refit), given(instances)));
    }
    void destroyAccel(AccelerationStructureHandle h) override { op(GfxOp_DESTROY_ACCEL, h.id); }
    bool accelInfo(AccelerationStructureHandle h, AccelStructureInfo& out) const override {
        Row<8> a;
        if (!op(GfxOp_ACCEL_INFO, h.id, 0, a.data())) return false;
        out = {a[0] != 0, AccelState(a[1]), size_t(a[2]), size_t(a[3]), size_t(a[4]), uint64_t(a[5]), uint64_t(a[6]), uint64_t(a[7])};
        return true;
    }
    RayTracingStats rayTracingStats() const override {
        Row<11> n;
        op(GfxOp_RAY_STATS, 0, 0, n.data());
        return {uint32_t(n[0]), uint32_t(n[1]), uint64_t(n[2]), uint64_t(n[3]), uint64_t(n[4]), uint64_t(n[5]), uint64_t(n[6]),
                uint64_t(n[7]), size_t(n[8]), size_t(n[9]), size_t(n[10])};
    }
    bool bindComputeAccel(int slot, AccelerationStructureHandle h) override { return op(GfxOp_COMPUTE_ACCEL, slot, h.id) != 0; }
    uint64_t bufferDeviceAddress(BufferHandle h) override { return uint64_t(op(GfxOp_BUFFER_ADDRESS, h.id)); }
    bool useComputeBuffers(const BufferHandle*, uint32_t) override { return info_.rayTracing && seen_[Computing]; }

    // ---- for libraries of vendors
    bool nativeVulkanContext(NativeVulkanContext& out) override {
        Row<6> n;
        if (!op(GfxOp_NATIVE, 0, 0, n.data())) return false;
        out = {pointer(n[0]), pointer(n[1]), pointer(n[2]), pointer(n[3]), pointer(n[4]), uint32_t(n[5])};
        return true;
    }
    bool nativeVulkanImage(TextureHandle h, NativeVulkanImage& out) const override {
        Row<7> n;
        if (!op(GfxOp_NATIVE_IMAGE, h.id, 0, n.data())) return false;
        out = {pointer(n[0]), pointer(n[1]), uint32_t(n[2]), int(n[3]), int(n[4]), n[5] != 0, n[6] != 0};
        return true;
    }
    bool nativeVulkanImageBarrier(TextureHandle h, uint32_t from, uint32_t to) override {
        return op(GfxOp_NATIVE_BARRIER, h.id, pair(from, to)) != 0;
    }

private:
    using Bytes = std::vector<uint8_t>;
    using Reader = std::function<void(int, int, Bytes)>;
    enum Seen { Serial, Completed, Healthy, Recording, InPass, Computing, Built, CacheBytes, Open, SeenCount };   // SEEN_* of state.fdg
    struct Source {
        std::string vertex, fragment;
        bool linear = false;
    };
    struct Read {
        Reader fn;
        int w = 0, h = 0;
        Bytes bytes;
    };

    // Commands of `play` in vulkan/draw.fdg. They go to Fledge together, before any other operation.
    enum Command { Pipeline, Texture, Uniforms, Vertices, Indices, Draw, DrawIndexed, DrawCanonical, Viewport, Scissor };
    static constexpr size_t kCommands = 256;
    void add(Command what, int64_t x, int64_t a = 0, int64_t b = 0) {
        if (count_ == kCommands) play();
        int64_t* c = &list_[3 * count_++];
        c[0] = pair(what, x);
        c[1] = a;
        c[2] = b;
    }
    void play() const {
        const size_t n = count_;
        count_ = used_ = 0;
        if (n) call_.fn(call_.ctx, GfxOp_PLAY, int64_t(n), 0, list_.data());
    }
    int64_t op(GfxOp what, int64_t a = 0, int64_t b = 0, void* p = nullptr) const {
        play();
        return call_.fn(call_.ctx, what, a, b, p);
    }
    static uint32_t id(int64_t v) { return uint32_t(v); }
    static void* pointer(int64_t v) { return reinterpret_cast<void*>(intptr_t(v)); }
    // An operation that starts anew: the text of an older error goes.
    bool cleared(int64_t done) {
        if (done) error_.clear();
        return done != 0;
    }

    void describe() {
        op(GfxOp_INFO, 0, 0, facts_.data());
        constexpr GpuExecutionKind kinds[] = {GpuExecutionKind::Unknown, GpuExecutionKind::Physical, GpuExecutionKind::Physical,
                                              GpuExecutionKind::Virtual, GpuExecutionKind::Software};   // by VkPhysicalDeviceType
        const int64_t type = facts_[0], version = facts_[1];
        info_.backend = Backend::Vulkan;
        info_.executionKind = type >= 0 && type < 5 ? kinds[type] : GpuExecutionKind::Unknown;
        info_.name = "Vulkan " + answer_ + " / " + std::to_string(version >> 22 & 127) + "." + std::to_string(version >> 12 & 1023) + "." +
                     std::to_string(version & 4095);
        info_.rayTracing = facts_[8] != 0;
        info_.rayTracingHardware = info_.rayTracing && type != 4;
        if (info_.rayTracing)
            info_.rayTracingLimits = {uint64_t(facts_[9]), uint64_t(facts_[10]), uint64_t(facts_[11]), uint32_t(facts_[12]), true, true};
    }

    // On Android the picture is turned here for a screen on its side, instead of by the system after every frame.
    void compileTurn() {
        std::string wrong;
        if (compileComputeProgram(std::string(kTurn), turn_, &wrong)) op(GfxOp_SET_TURN, int64_t(turn_.size() * 4), 0, turn_.data());
        else std::fprintf(stderr, "[gfx] Vulkan: pre-rotation shader failed: %s\n", wrong.c_str());
    }

    const char* wrongTexture(const TextureDesc& d) const {
        if (const auto e = validateTextureDesc(d); e != TextureDescError::None) return textureDescErrorString(e);
        if (!supportsTextureDimension(d.dimension)) return "Vulkan: requested texture dimension unsupported by the physical device";
        if (d.renderTarget && isExtendedDataTextureFormat(d.format))
            return "Vulkan: R/RG render targets require matching pipeline color formats";
        // Only an HDR image of a scene may be a target and be written by compute.
        const bool hdr = d.format == PixelFormat::RGBA16F && d.dimension == TextureDimension::Texture2D;
        if (d.storage && (!supportsStorageTexture(d.format, d.dimension) || d.sampleCount != 1 || (d.renderTarget && !hdr) || d.mipmaps ||
                          d.compare || d.mipLevels > 1 || d.levelCount > 1))
            return "Vulkan: unsupported storage image format, dimensions or usage";
        if ((d.dimension == TextureDimension::Texture1D || d.dimension == TextureDimension::Texture3D) &&
            (d.renderTarget || d.format == PixelFormat::Depth))
            return "Vulkan: 1D/3D render attachments unsupported";
        return nullptr;
    }
    static void fill(TextureDesc& d, const Row<11>& t) {
        d.width = int(t[0]);
        d.height = int(t[1]);
        d.format = PixelFormat(t[2]);
        d.sampleCount = int(t[3]);
        d.dimension = TextureDimension(t[5]);
        d.depth = int(t[6]);
        d.arrayLayers = int(t[7]);
        d.mipLevels = int(t[8]);
    }

    ShaderHandle publish(Source&& source, const SpirvProgram& p) {
        Row row(p.vertex.data(), p.vertex.size() * 4, p.fragment.data(), p.fragment.size() * 4, source.linear, p.shadowSlots);
        const ShaderHandle h{id(op(GfxOp_CREATE_SHADER, 0, 0, row.data()))};
        if (h.valid()) sources_[h.id] = std::move(source);
        else error_ = "vkCreateShaderModule failed";
        return h;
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

    std::vector<GpuTiming> times(bool scopes) {
        Row<128 * 2> row;
        const int64_t n = op(GfxOp_TAKE_TIMES, scopes, 0, row.data());
        std::vector<GpuTiming> out;
        for (size_t i = 0; i < size_t(n); ++i) out.push_back({uint64_t(row[i * 2]), double(row[i * 2 + 1]) / 1e9, row[i * 2 + 1] > 0});
        return out;
    }

    // ---- callbacks of the user: they may use the device, so they run after the operation that brought the bytes
    template<class Start> bool read(Reader fn, Start start) {
        const int64_t ticket = nextTicket_++;
        waiting_.emplace(ticket, std::move(fn));
        if (start(ticket)) return true;
        waiting_.erase(ticket);
        return false;
    }
    void tellAll() {
        while (!come_.empty()) {
            auto list = std::move(come_);
            come_.clear();
            for (Read& r : list) r.fn(r.w, r.h, std::move(r.bytes));
        }
    }
    bool waited(GfxOp what) {
        const bool ok = op(what) != 0;
        tellAll();
        return ok;
    }
    // Pictures of earlier frames are given first, so that a callback can still make resources outside the frame.
    bool canBegin() {
        if (!gpuHealthy() || seen_[Recording]) return false;
        op(GfxOp_DELIVER);
        tellAll();
        return true;
    }

    // ---- what Fledge calls; `me` is the device
    static VulkanDevice& self(void* me) { return *static_cast<VulkanDevice*>(me); }
    static void say(void*, fl_str line) { std::fprintf(stderr, "%.*s\n", int(line.len), line.ptr); }
    static void fault(void* me, fl_str why) { self(me).error_.assign(why.ptr, size_t(why.len)); }
    static void answer(void* me, fl_str text) { self(me).answer_.assign(text.ptr, size_t(text.len)); }
    static void phase(void* me, int32_t which, bool begins) {
        constexpr nemi::pulse::Phase phases[] = {nemi::pulse::Phase::FrameSlot, nemi::pulse::Phase::Drawable, nemi::pulse::Phase::Present};
        auto& timing = nemi::pulse::platformTiming;
        if (!timing.enabled || which < 0 || which > 2) return;
        if (begins) { self(me).phaseStart_ = Clock::now(); return; }
        const size_t i = size_t(phases[which]);
        timing.ms[i] += msSince(self(me).phaseStart_);
        timing.observed[i] = true;
    }
    static void built(void* me, int32_t, bool begins) {
        auto& d = self(me);
        if (begins) { d.buildStart_ = Clock::now(); return; }
        ++d.buildStats_.pipelines;
        d.buildStats_.pipelineMs += msSince(d.buildStart_);
    }
    static void* variant(void* me, int64_t shader, int64_t mask, bool linear) {
        auto& d = self(me);
        const auto source = d.sources_.find(uint32_t(shader));
        if (source == d.sources_.end()) return nullptr;
        const std::string& vertex = source->second.vertex;
        d.variant_ = {};
        if (!compileProgram(mask ? scaleUByte4Inputs(vertex, uint32_t(mask)) : vertex, source->second.fragment, linear, d.variant_)) {
            std::fprintf(stderr, "[gfx] %s shader: %s\n", mask ? "UByte4 rescaled" : "HDR", d.variant_.error.c_str());
            return nullptr;
        }
        d.variantRow_ = Row<4>(d.variant_.vertex.data(), d.variant_.vertex.size() * 4, d.variant_.fragment.data(),
                               d.variant_.fragment.size() * 4);
        return d.variantRow_.data();
    }
    static void* room(void* me, int64_t ticket, int64_t w, int64_t h, int64_t bytes) {
        auto& d = self(me);
        if (ticket == d.captureTicket_) d.captureTicket_ = 0;
        auto found = d.waiting_.extract(ticket);
        if (found.empty()) return nullptr;
        d.come_.push_back({std::move(found.mapped()), int(w), int(h), Bytes(size_t(bytes))});
        return d.come_.back().bytes.data();
    }

    fl_fn_GfxOp_long_long_ptr__long call_{};
    std::array<int64_t, SeenCount> seen_{};
    Row<13> facts_;   // GfxOp_INFO
    mutable std::array<int64_t, 3 * kCommands> list_;
    mutable size_t count_ = 0, used_ = 0;       // commands, bytes of their uniforms
    std::vector<char> bytes_ = std::vector<char>(1 << 16);
    DeviceInfo info_;
    std::string error_, answer_, glslPrelude_;
    mutable std::string noTables_;
    PipelineBuildStats buildStats_;
    std::unordered_map<uint32_t, Source> sources_;
    std::unordered_map<int64_t, Reader> waiting_;
    std::vector<Read> come_;
    int64_t nextTicket_ = 1, captureTicket_ = 0;
    uint64_t endedSerial_ = 0;
    std::vector<uint32_t> turn_;
    SpirvProgram variant_;
    Row<4> variantRow_;
    Clock::time_point phaseStart_, buildStart_;
};

} // namespace nemi::gfx::vk

namespace nemi::gfx {
namespace {
// Folder of a desktop user for compiled programs and pipelines: NEMI_VK_CACHE_DIR (or "off"), else the usual place for caches.
std::string defaultVulkanCacheDir() {
    if (const char* e = std::getenv("NEMI_VK_CACHE_DIR"); e && *e)
        return std::string(e) == "off" || std::string(e) == "0" ? std::string() : std::string(e);
#ifdef _WIN32
    if (const char* l = std::getenv("LOCALAPPDATA"); l && *l) return std::string(l) + "\\Nemi\\vk-cache";
#else
    if (const char* x = std::getenv("XDG_CACHE_HOME"); x && *x) return std::string(x) + "/nemi/vk-cache";
    if (const char* h = std::getenv("HOME"); h && *h) return std::string(h) + "/.cache/nemi/vk-cache";
#endif
    return {};
}
} // namespace

std::unique_ptr<Device> createVulkanDevice(const VulkanWindow& window, std::string* error) {
    std::string folder = window.shaderCacheDir;
    const bool own = folder.empty() && window.kind != VulkanWindow::Kind::None && window.kind != VulkanWindow::Kind::Android;
    if (own) folder = defaultVulkanCacheDir();
    if (!folder.empty()) {
        std::error_code ec;
        std::filesystem::create_directories(folder, ec);
        if (ec) folder.clear();
    }
    // Programs in a folder of their translator: another one never reads them.
    if (!folder.empty()) vk::setShaderCacheDir(own ? folder + "/spv-" + vk::shaderTranslatorBuildId() : folder);
    auto device = std::make_unique<vk::VulkanDevice>();
    std::string wrong;
    if (device->init(window, folder, wrong)) return device;
    if (error) *error = wrong;
    return nullptr;
}

bool vulkanSetWindow(Device& device, const VulkanWindow* window) {
    return device.info().backend == Backend::Vulkan && static_cast<vk::VulkanDevice&>(device).setWindow(window);
}

} // namespace nemi::gfx

#else

namespace nemi::gfx {

std::unique_ptr<Device> createVulkanDevice(const VulkanWindow&, std::string* error) {
    if (error) *error = "Vulkan: needs a 64-bit program";
    return nullptr;
}

bool vulkanSetWindow(Device&, const VulkanWindow*) { return false; }

} // namespace nemi::gfx

#endif
