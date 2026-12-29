// The OpenGL device (GLES 3, WebGL 2, desktop OpenGL 3.3) as a gfx::Device for C++. All of its work is Fledge code (opengl/calls.fdg);
// here are only the arguments, the checks of descriptions that all backends share and the callbacks of the user, until their callers
// move too. WglWindow.h makes the contexts of Studio on Windows.
#include "engine/gfx/ColorSpace.h"
#include "engine/gfx/Gfx.h"
#include "engine/gfx/GlesShaderPrelude.h"
#include "engine/gfx/GpuAllocationBudget.h"
#include "engine/gfx/PendingProgramBind.h"
#include "engine/gfx/VertexPlanes.h"
#include "engine/gfx/fledge/Commands.h"
#include "engine/gfx/gl/fledge/ProgramThreads.h"
#include "engine/gfx/gl/GLApi.h"
#include "engine/gfx/gl/GlExternalBlit.h"
#include "engine/gfx/gl/fledge/generated/nemi_gl_fdg.h"
#if defined(_WIN32)
#include "engine/gfx/gl/WglWindow.h"
#endif
#if defined(__EMSCRIPTEN__)
#include <emscripten.h>
#include <emscripten/html5.h>
#endif
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <stdexcept>
#include <unordered_map>

#if defined(__EMSCRIPTEN__)
// WebGL maps no buffers, and Emscripten has these only as part of its emulation of all of ES 3 (-sFULL_ES3). The Fledge code names them
// for other systems and does not call them here.
extern "C" void* glMapBufferRange(GLenum, GLintptr, GLsizeiptr, GLbitfield) { return nullptr; }
extern "C" GLboolean glUnmapBuffer(GLenum) { return 0; }
#endif

#if defined(NEMI_GL_LOADER)
#define NEMI_GL_DEFINE(ret, name, args) thread_local PFN_##name name = nullptr;
NEMI_GL_FUNCS(NEMI_GL_DEFINE)
#undef NEMI_GL_DEFINE
namespace nemi::gfx {
bool loadGLFunctions() {   // for the C++ that still calls OpenGL itself
    bool ok = true;
#define NEMI_GL_LOAD(ret, name, args) name = (PFN_##name)wglGetProcAddress(#name); if (!name) ok = false;
    NEMI_GL_FUNCS(NEMI_GL_LOAD)
#undef NEMI_GL_LOAD
    return ok;
}
} // namespace nemi::gfx
#endif

namespace nemi::gfx {
namespace {

enum System { Gles, Web, Apple, Windows };   // state.fdg
#if defined(__EMSCRIPTEN__)
constexpr System kSystem = Web;
#elif defined(__APPLE__)
constexpr System kSystem = Apple;
#elif defined(_WIN32)
constexpr System kSystem = Windows;
#else
constexpr System kSystem = Gles;
#endif
// In the browser a question about errors waits for the GPU process: NEMI_GL_CHECKS asks all the same.
#if defined(__EMSCRIPTEN__) && !defined(NEMI_GL_CHECKS)
constexpr bool kAskAlways = false;
#else
constexpr bool kAskAlways = true;
#endif
#if defined(__ANDROID__)
constexpr bool kAndroid = true;
#else
constexpr bool kAndroid = false;
#endif

fl_str text(const std::string& s) { return {s.data(), int64_t(s.size())}; }
bool env(const char* name, const char* value) {
    const char* v = std::getenv(name);
    return v && std::strcmp(v, value) == 0;
}

// A mistake in the Fledge code, such as an index outside its array: the operation gives 0.
void reportErrors() {
    static std::once_flag once;
    std::call_once(once, [] {
        nemi_gl_fdg_on_error([](void*, const char* json) { std::fprintf(stderr, "[gfx] OpenGL: %s\n", json); }, nullptr);
    });
}
thread_local int liveDevices = 0;

class OpenGLDevice final : public Device {
public:
#if defined(_WIN32)
    explicit OpenGLDevice(std::unique_ptr<WglWindow> window) : OpenGLDevice(Backend::GL33) { window_ = std::move(window); }
#endif
    explicit OpenGLDevice(Backend flavor) {
        reportErrors();
        info_.backend = flavor;
        info_.clipDepthZeroToOne = false;
        const bool desktop = flavor == Backend::GL33;
        const char* uniforms = std::getenv("NEMI_GL_UBO");
        const bool pools = uniforms && *uniforms ? std::strcmp(uniforms, "pool") == 0 : !desktop;
        blocking_ = std::getenv("NEMI_BLOCKING_SHADERS") != nullptr;
        bool keeps = false;
#if defined(__linux__)
        keeps = threads_.keeps();
#endif
        Row row(int(kSystem), desktop, seen_.data(), kAskAlways, pools, env("NEMI_GL_UNIFORM_MAP", "1"), blocking_,
                !env("NEMI_GL_NATIVE_BASE_VERTEX", "0"), env("NEMI_GLES_GPU_TIMING", "1"), keeps, env("NEMI_GL_PROGRAM_LOG", "1"), kAndroid);
        const std::string color = colorShaderPrefix(false, false), linear = colorShaderPrefix(false, true);
        call_ = nemi_gl_fdg_open({say, this}, {log, this}, {fault, this}, {answer, this}, {room, this}, {alive, this}, {usable, this},
                                 {now, this}, {enable, this}, {build, this}, {job, this}, {binary, this}, {keep, this}, row.data(),
                                 text(desktop ? kGlCoreShaderPrelude : kGlesShaderPrelude), text(color), text(linear));
        nemi_gl_fdg_keep();
        if (!call_.fn) throw std::runtime_error("OpenGL: the backend failed to start");
        ++liveDevices;
        info_.name = answer_;
        op(GlOp_INFO, 0, 0, facts_.data());
#if defined(__linux__)
        if (!facts_[2] && threads_.start()) op(GlOp_SET_THREADS);
#endif
    }
    ~OpenGLDevice() override {
#if defined(_WIN32)
        if (window_ && !window_->activate()) return;   // the names are not those of another context
#endif
        if (!call_.fn) return;
        op(GlOp_CLOSE);
        if (--liveDevices == 0) nemi_gl_fdg_thread_end();
    }

    // ---- what it is
    const DeviceInfo& info() const override { return info_; }
    int hardwareFragmentSamplerLimit() const override { return int(facts_[0]); }
    // Only where reads come back over a frame.
    uint64_t frameSerial() const override { return kSystem != Web && kSystem != Windows && seen_[Frame] ? uint64_t(seen_[Serial]) : 0; }
    uint64_t gpuSubmissionFence() const override { return seen_[Frame] && seen_[Healthy] ? uint64_t(seen_[Token]) : 0; }
    uint64_t gpuCompletedFence() const override { return uint64_t(seen_[Completed]); }
    bool gpuHealthy() const override { return seen_[Healthy] != 0; }
    const std::string& lastError() const override { play(); return error_; }
    bool supports(PixelFormat f) const override { return op(GlOp_SUPPORTS, int(f)) != 0; }
    // 1D textures and arrays of cubes need more than GLES 3 and OpenGL 3.3.
    bool supportsTextureDimension(TextureDimension d) const override {
        return d == TextureDimension::Texture2D || d == TextureDimension::Texture2DArray || d == TextureDimension::Texture3D ||
               d == TextureDimension::Cube;
    }
    bool supportsTextureViews() const override { return false; }   // only the view of the whole
    bool supportsRenderTargetPasses() const override { return true; }
    bool supportsPersistentDepthAtlas() const override { return gpuHealthy(); }
    bool nativeBaseVertex() const { return seen_[BaseVertex] != 0; }

    // ---- buffers
    BufferHandle createBuffer(const BufferDesc& d) override {
        static_assert(sizeof(VertexPlanes) == 40 && offsetof(VertexPlanes, offsets) == 0 && offsetof(VertexPlanes, count) == 36);
        Row row(int(d.type), d.size, d.usage == Usage::Dynamic, d.data, d.vertexPlanes);
        return {id(op(GlOp_CREATE_BUFFER, 0, 0, row.data()))};
    }
    void updateBuffer(BufferHandle h, const void* data, size_t size, size_t offset) override {
        if (size > size_t(PTRDIFF_MAX) / 4 || offset > size_t(PTRDIFF_MAX) / 4) return;
        Row row(data, size);
        op(GlOp_UPDATE_BUFFER, h.id, int64_t(offset), row.data());
    }
    bool bufferInfo(BufferHandle h, BufferInfo& out) const override {
        Row<2> row;
        if (!op(GlOp_BUFFER_INFO, h.id, 0, row.data())) return false;
        out = {size_t(row[0]), 1};
        if (kSystem == Gles) out.computeStorageBindable = row[1] != 0;
        return true;
    }
    void destroyBuffer(BufferHandle h) override { op(GlOp_DESTROY_BUFFER, h.id); }
    bool updateStorageBufferChecked(BufferHandle h, const void* data, size_t size, size_t offset) override {
        Row row(data, size);
        return op(GlOp_UPDATE_STORAGE, h.id, int64_t(offset), row.data()) != 0;
    }
    bool supportsStorageBufferCopy() const override { return supportsCompute(); }
    bool copyStorageBufferChecked(BufferHandle from, BufferHandle to, size_t bytes, size_t fromAt, size_t toAt) override {
        Row row(from.id, to.id, bytes, fromAt, toAt);
        return op(GlOp_COPY_STORAGE, 0, 0, row.data()) != 0;
    }
    bool supportsStorageBufferTextureCopy() const override { return supportsCompute(); }
    bool copyStorageBufferToTexture2D(BufferHandle from, TextureHandle to, const BufferTextureCopy2D& c) override {
        Row<2> source;
        Row<11> t;
        if (!op(GlOp_BUFFER_INFO, from.id, 0, source.data()) || !op(GlOp_TEXTURE_INFO, to.id, 0, t.data()) || c.generateMipmaps ||
            !validBufferTextureCopy2D(c, size_t(source[0]), int(t[0]), int(t[1]), pixelBytes(PixelFormat(t[2])))) {
            error_ = "GL: rejected storage buffer to RGBA texture copy";
            return false;
        }
        Row row(c.width, c.height, c.sourceOffset, c.rowPitchBytes);
        return op(GlOp_COPY_TO_TEXTURE, from.id, to.id, row.data()) != 0;
    }

    // ---- textures
    TextureHandle createTexture(const TextureDesc& d) override {
        if (const auto e = validateTextureDesc(d); e != TextureDescError::None) { error_ = textureDescErrorString(e); return {}; }
        static_assert(sizeof(size_t) == 8 || sizeof(size_t) == 4);
        // Levels as 8-byte values also where a pointer has 4.
        levels_.resize(size_t(std::max(0, d.levelCount)) * 2);
        const bool levels = d.levelCount > 0 && d.levelData && d.levelSize;
        for (int i = 0; levels && i < d.levelCount; ++i) {
            levels_[size_t(i)] = Row<1>::cell(d.levelData[i]);
            levels_[size_t(d.levelCount + i)] = int64_t(d.levelSize[i]);
        }
        Row row(d.width, d.height, int(d.format), d.filter == Filter::Linear, d.repeat, d.renderTarget, d.compare, d.mipmaps, d.data,
                d.levelCount, levels ? levels_.data() : nullptr, levels ? levels_.data() + d.levelCount : nullptr, d.storage,
                int(d.dimension), d.depth, d.arrayLayers, d.mipLevels, d.sampleCount);
        return {id(op(GlOp_CREATE_TEXTURE, 0, 0, row.data()))};
    }
    void destroyTexture(TextureHandle h) override { op(GlOp_DESTROY_TEXTURE, h.id); }
    void updateTexture(TextureHandle h, int x, int y, int w, int height, const void* pixels, int rowPitch) override {
        Row row(0, 0, x, y, 0, w, height, 1, rowPitch, 0, pixels);
        if (!op(GlOp_UPDATE_TEXTURE, h.id, kSystem != Web, row.data()) && error_.empty()) error_ = "GL: legacy Texture2D upload rejected";
    }
    bool updateTextureRegion(TextureHandle h, const TextureUploadDesc& u) override {
        Row row(u.mipLevel, u.arrayLayer, u.x, u.y, u.z, u.width, u.height, u.depth, u.rowPitchBytes, u.slicePitchBytes, u.data);
        return op(GlOp_UPDATE_TEXTURE, h.id, kSystem != Web || u.checkErrors, row.data()) != 0;
    }
    bool textureInfo(TextureHandle h, TextureInfo& out) const override {
        Row<11> t;
        if (!op(GlOp_TEXTURE_INFO, h.id, 0, t.data())) return false;
        out = {int(t[0]), int(t[1]), PixelFormat(t[2]), int(t[3]), t[4] != 0};
        return true;
    }
    std::vector<TextureResourceInfo> textureResources() const override {
        std::vector<TextureResourceInfo> all;
        const int64_t last = op(GlOp_TEXTURE_COUNT);
        for (int64_t i = 1; i <= last; ++i) {
            TextureDesc d;
            Row<11> t;
            if (!op(GlOp_TEXTURE_INFO, i, 0, t.data())) continue;
            fill(d, t);
            all.push_back({{uint32_t(i)}, d.dimension, d.format, d.width, d.height, d.depth, d.arrayLayers, d.mipLevels, d.sampleCount,
                           t[9] != 0, t[10] != 0, estimateTextureFootprint(d)});
        }
        return all;
    }
    TextureViewHandle createTextureView(TextureHandle h, const TextureViewDesc& v) override {
        Row<11> t;
        TextureDesc parent;
        if (op(GlOp_TEXTURE_INFO, h.id, 0, t.data())) {
            fill(parent, t);
            parent.sampleCount = 1;
            if (!validateTextureViewDesc(parent, v)) {
                error_ = "GL texture view: only whole-resource identity views are supported";
                return {};
            }
        }
        Row row(int(v.dimension), v.baseMipLevel, v.mipLevelCount, v.baseArrayLayer, v.arrayLayerCount);
        return {id(op(GlOp_CREATE_VIEW, h.id, 0, row.data()))};
    }
    void destroyTextureView(TextureViewHandle h) override { op(GlOp_DESTROY_VIEW, h.id); }
    SamplerHandle createSampler(const SamplerDesc& s) override {
        if (!validateSamplerDesc(s)) { error_ = "GL sampler: unsupported addressing, anisotropy or LOD bias"; return {}; }
        Row row(s.minFilter == Filter::Linear, s.magFilter == Filter::Linear, int(s.mipFilter), int(s.addressU), int(s.addressV),
                int(s.addressW), s.minLod, s.maxLod, s.lodBias, s.maxAnisotropy, s.compare, int(s.comparison));
        return {id(op(GlOp_CREATE_SAMPLER, 0, 0, row.data()))};
    }
    void destroySampler(SamplerHandle h) override { op(GlOp_DESTROY_SAMPLER, h.id); }
    bool bindTextureView(int slot, TextureViewHandle view, SamplerHandle sampler) override {
        return op(GlOp_BIND_VIEW, slot, pair(view.id, sampler.id)) != 0;
    }
    bool copyColor(TextureHandle from, TextureHandle to) override { return op(GlOp_COPY_COLOR, from.id, to.id) != 0; }
    bool copyColorDepth(TextureHandle color, TextureHandle depth, TextureHandle toColor, TextureHandle toDepth) override {
        Row row(color.id, depth.id, toColor.id, toDepth.id);
        return op(GlOp_COPY_COLOR_DEPTH, 0, 0, row.data()) != 0;
    }
    // Into a framebuffer, or a texture of the same size, that is not of this device.
    bool blitOut(TextureHandle from, unsigned to, bool texture, int x, int y, int w, int h) {
        Row row(to, x, y, w, h);
        return op(GlOp_BLIT_OUT, from.id, texture, row.data()) != 0;
    }

    // ---- shaders and pipelines
    void setGlslPrelude(const std::string& defines) override { prelude_ = defines; }
    void setDeferredShaderBuild(bool on) override {
        deferred_ = on;
        op(GlOp_SET_DEFERRED, on);
    }
    bool deferredShaderBuild() const override { return deferred_; }
    bool needsSlicedLoadingShaderWarmup() const override {
        return ::nemi::gfx::needsSlicedLoadingShaderWarmup(kSystem == Web, deferred_, facts_[2] != 0, blocking_);
    }
    void beginLoadingShaderWarmup(unsigned links) override { if (needsSlicedLoadingShaderWarmup()) op(GlOp_SET_BUDGET, 1, links); }
    void endLoadingShaderWarmup() override { op(GlOp_SET_BUDGET, 0); }
    ShaderHandle createShader(const ShaderDesc& d) override {
        if (!d.glslVertex || !d.glslFragment) { error_ = "shader has no GLSL source"; return {}; }
        Row row(d.glslVertex, d.glslFragment, prelude_.c_str(), d.label ? d.label : "", d.textureSlots, d.uniformSlots, d.linearTarget,
                d.requireLinkedProgram);
        return {id(op(GlOp_CREATE_SHADER, 0, 0, row.data()))};
    }
    void destroyShader(ShaderHandle h) override { op(GlOp_DESTROY_SHADER, h.id); }
    PipelineHandle createPipeline(const PipelineDesc& d) override {
        Row<22 + 3 * 8> row;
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
        return {id(op(GlOp_CREATE_PIPELINE, 0, 0, row.data()))};
    }
    void destroyPipeline(PipelineHandle h) override { op(GlOp_DESTROY_PIPELINE, h.id); }
    PipelineColorWarmStatus warmPipelineColorStatus(PipelineHandle h, PixelFormat format) override {
        return PipelineColorWarmStatus(op(GlOp_WARM_PIPELINE, h.id, int(format)));
    }
    bool warmPipelineColor(PipelineHandle h, PixelFormat format) override {
        return warmPipelineColorStatus(h, format) != PipelineColorWarmStatus::Pending;
    }

    // ---- compute, on GLES 3.1
    bool supportsCompute() const override { return op(GlOp_SUPPORTS_COMPUTE) != 0; }
    bool supportsStorageTexture(PixelFormat f, TextureDimension d) const override {
        return f == PixelFormat::RGBA16F && d == TextureDimension::Texture2D && op(GlOp_SUPPORTS_IMAGE) != 0;
    }
    bool supportsGlesComputeResources(uint32_t buffers, uint32_t textures) const override {
        return op(GlOp_SUPPORTS_SLOTS, buffers, textures) != 0;
    }
    bool supportsStorageUniformCompute(uint32_t slots) const override { return slots == 9 && supportsGlesComputeResources(slots - 1, 0); }
    ComputeHandle createCompute(const ComputeDesc& d) override {
        if (!d.glsl || !supportsCompute() || seen_[InPass]) return {};
        const bool mixed = d.vulkanLayout == VulkanComputeLayout::TextureResources;
        Row row(mixed, d.glesPortable && (mixed || d.vulkanLayout == VulkanComputeLayout::StorageUniforms), d.localSizeX, d.localSizeY,
                d.glesBufferMask, d.glesSampledMask, d.glesRgba16fOutput, d.textureTableCapacity, d.glsl);
        return {id(op(GlOp_CREATE_COMPUTE, 0, 0, row.data()))};
    }
    void destroyCompute(ComputeHandle h) override { op(GlOp_DESTROY_COMPUTE, h.id); }
    bool beginCompute(ComputeHandle h) override { return op(GlOp_BEGIN_COMPUTE, h.id) != 0; }
    void setComputeBuffer(int slot, BufferHandle h) override { op(GlOp_COMPUTE_BUFFER, slot, h.id); }
    void setComputeTexture(int slot, TextureHandle h) override { op(GlOp_COMPUTE_TEXTURE, slot, h.id); }
    bool bindComputeStorageTexture(int slot, TextureHandle h) override { return op(GlOp_COMPUTE_IMAGE, slot, h.id) != 0; }
    void setComputeUniforms(const void* data, size_t size) override { op(GlOp_COMPUTE_UNIFORMS, int64_t(size), 0, given(data)); }
    bool dispatchChecked(uint32_t x, uint32_t y) override { return op(GlOp_DISPATCH, x, y) != 0; }
    void dispatch(uint32_t x, uint32_t y) override { dispatchChecked(x, y); }
    bool computeDispatchSucceeded() const override { return op(GlOp_COMPUTE_DONE) != 0; }
    void endCompute() override { op(GlOp_END_COMPUTE); }

    // ---- what comes back from the GPU
    bool readBuffer(BufferHandle h, void* data, size_t size) override { return op(GlOp_READ_NOW, h.id, int64_t(size), data) != 0; }
    bool readBufferAsync(BufferHandle h, size_t size, BufferReadFn fn) override {
        if (!fn || !size || size > 65536 || kSystem != Gles) return false;
        auto charge = std::make_shared<Charge>(transientGpuBudget(), size);   // until the bytes are here
        return charge->bytes && read([fn = std::move(fn), charge](int, int, Bytes bytes) { fn(std::move(bytes)); },
                                     [&](int64_t ticket) { return op(GlOp_READ_BUFFER, h.id, int64_t(size), &ticket); });
    }
    bool readTextureAsync(TextureHandle h, TextureReadbackDesc what, TextureReadFn fn) override {
        TextureInfo t;
        if (!fn || !textureInfo(h, t)) return false;
        return read([fn = std::move(fn), format = t.format](int w, int hh, Bytes bytes) { fn({w, hh, format, std::move(bytes)}); },
                    [&](int64_t ticket) { return op(GlOp_READ_TEXTURE, h.id, pair(what.mipLevel, what.arrayLayer), &ticket); });
    }
    bool readTexturePixelAsync(TextureHandle h, int x, int y, PixelReadFn fn) override {
        if (kSystem == Web || kSystem == Windows) return false;   // there the callers have a way of their own
        return fn && read([fn = std::move(fn)](int, int, Bytes bytes) { fn(std::move(bytes)); },
                          [&](int64_t ticket) { return op(GlOp_READ_PIXEL, h.id, pair(x, y), &ticket); });
    }
    bool captureTexture(TextureHandle h, CaptureFn fn) override {
        const bool ok = fn && read(std::move(fn), [&](int64_t ticket) { return op(GlOp_READ_CAPTURE, h.id, ticket); });
        tellAll();
        return ok;
    }
    void captureNextFrame(CaptureFn fn) override {
        if (captureTicket_) waiting_.erase(captureTicket_);
        captureTicket_ = 0;
        if (!fn) return;
        captureTicket_ = nextTicket_++;
        waiting_.emplace(captureTicket_, std::move(fn));
    }
    void captureNextFrameTagged(TaggedCaptureFn fn) override {
        captureNextFrame([this, fn = std::move(fn)](int w, int h, Bytes pixels) {
            if (fn) fn(w > 0 && h > 0 ? uint64_t(seen_[Serial]) : 0, w, h, std::move(pixels));
        });
    }

    // ---- time
    bool timeGpuFrame(uint64_t tag) override { return op(GlOp_BEGIN_TIME, int64_t(tag), 0) != 0; }
    std::vector<GpuTiming> takeGpuTimings() override { return times(false); }
    bool beginGpuScope(uint64_t tag) override { return op(GlOp_BEGIN_TIME, int64_t(tag), 1) != 0; }
    void endGpuScope() override { op(GlOp_END_SCOPE); }
    std::vector<GpuTiming> takeGpuScopeTimings() override { return times(true); }

    // ---- waiting
    bool waitIdle() override { return op(GlOp_WAIT_IDLE) != 0; }
    bool waitForResourceIdle() override { return op(GlOp_WAIT_IDLE) != 0; }
    bool waitForSubmittedGpuWork() override { return op(GlOp_WAIT_SUBMITTED) != 0; }
    uint64_t beginResourceRetirement() override { return uint64_t(op(GlOp_BEGIN_RETIREMENT)); }
    bool resourceRetirementComplete(uint64_t token) override {
        return resourceRetirementStatus(token) == ResourceRetirementStatus::Complete;
    }
    ResourceRetirementStatus resourceRetirementStatus(uint64_t token) override {
        const int64_t s = op(GlOp_RETIREMENT, int64_t(token));
        return s == 1 ? ResourceRetirementStatus::Complete : s == 2 ? ResourceRetirementStatus::Failed : ResourceRetirementStatus::Pending;
    }
    void endResourceRetirement(uint64_t token) override { op(GlOp_END_RETIREMENT, int64_t(token), 0); }
    void abandonRetirementTokenAfterIdle(uint64_t token) override { op(GlOp_END_RETIREMENT, int64_t(token), 1); }

    // ---- frames
    void beginFrame(int w, int h) override {
        fbW_ = w;
        fbH_ = h;
        op(GlOp_BEGIN_FRAME, w, h);
        tellAll();
    }
    void endFrame() override {
        op(GlOp_END_FRAME, captureTicket_);
        tellAll();
#if defined(__linux__)
        threads_.frame();
#endif
#if defined(_WIN32)
        if (window_ && !window_->present()) seen_[Healthy] = 0;
#endif
    }

    // ---- drawing
    void beginPass(const PassDesc& d) override {
        Row row(d.colorTarget.id, d.depthTarget.id, d.clearColorEnabled, d.clearDepthEnabled, d.clearColor[0], d.clearColor[1],
                d.clearColor[2], d.clearColor[3], d.clearDepth, d.requireLinkedPrograms);
        op(GlOp_BEGIN_PASS, 0, 0, row.data());
    }
    bool beginRenderTargets(const RenderTargetPassDesc& d) override {
        if (!validateRenderTargetPassDesc(d)) { error_ = "GL: invalid or nested render target pass"; return false; }
        Row<3 + 5 * 11> row;
        size_t at = 0;
        row.put(at, d.colorCount);
        row.put(at, d.clearDepth);
        row.put(at, d.requireLinkedPrograms);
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
        return op(GlOp_BEGIN_TARGETS, 0, 0, row.data()) != 0;
    }
    void endPass() override { op(GlOp_END_PASS); }
    int64_t* commandList() override { return list_.shared(Commands::kAll); }
    void setViewport(const Rect& r) override { add(Viewport, 0, pair(r.x, r.y), pair(r.w, r.h)); }
    void setScissor(const Rect& r) override { add(Scissor, 0, pair(r.x, r.y), pair(r.w, r.h)); }
    void setPipeline(PipelineHandle h) override { act(Pipeline, h.id); }
    bool setPipelineChecked(PipelineHandle h) override {
        return seen_[InPass] && gpuHealthy() && op(GlOp_SET_PIPELINE, h.id) != 0;   // 0: a refused format, or a program still building
    }
    void setVertexBuffer(BufferHandle h, size_t offset) override { add(Vertices, h.id, int64_t(offset)); }
    void setIndexBuffer(BufferHandle h, size_t offset) override { add(Indices, h.id, int64_t(offset)); }
    void setTexture(int slot, TextureHandle h) override { list_.texture(send(), Texture, slot, h.id); }
    void setUniforms(int slot, const void* data, size_t size) override {
        list_.uniforms(send(), Uniforms, slot, data, size);
    }
    void draw(uint32_t count, uint32_t first) override { act(Draw, count, first); }
    void drawIndexed(uint32_t count, uint32_t first, int32_t base, uint32_t instances) override {
        act(DrawIndexed, count, pair(first, instances), base);
    }
    bool drawIndexedChecked(uint32_t count, uint32_t first, int32_t base, uint32_t instances, bool) override {
        return op(GlOp_DRAW_CHECKED, pair(count, instances), pair(first, base)) != 0;
    }

#if defined(_WIN32)
    bool activateWgl() {
        return info_.backend == Backend::GL33 && (window_ ? window_->activate() : external_ && external_ == wglGetCurrentContext());
    }
#endif

private:
    using Bytes = std::vector<uint8_t>;
    using Reader = std::function<void(int, int, Bytes)>;
    enum Seen { Healthy, Frame, InPass, Serial, Token, Completed, BaseVertex, Computing, SeenCount };   // SEEN_* of state.fdg
    struct Read {
        int64_t ticket = 0;
        Reader fn;
        int w = 0, h = 0;
        Bytes bytes;
    };
    struct Charge {
        GpuAllocationBudget& budget;
        size_t bytes;
        Charge(GpuAllocationBudget& b, size_t n) : budget(b), bytes(b.reserve(n) ? n : 0) {}
        ~Charge() { if (bytes) budget.retire(bytes, 0); }
        Charge(const Charge&) = delete;
        Charge& operator=(const Charge&) = delete;
    };

    // Commands of `play` in draw.fdg. They go to Fledge together, before any other operation.
    enum Command { Pipeline, Texture, Uniforms, Vertices, Indices, Draw, DrawIndexed, Viewport = 8, Scissor };
    struct Send {
        const OpenGLDevice& to;
        void operator()(int64_t n, void* cells) const { to.call_.fn(to.call_.ctx, GlOp_PLAY, n, 0, cells); }
    };
    Send send() const { return {*this}; }
    void add(Command what, int64_t x, int64_t a = 0, int64_t b = 0) { list_.add(send(), what, x, a, b); }
    void act(Command what, int64_t x, int64_t a = 0, int64_t b = 0) { list_.act(send(), what, x, a, b); }
    void play() const { list_.play(send()); }

    int64_t op(GlOp what, int64_t a = 0, int64_t b = 0, void* p = nullptr) const {
#if defined(_WIN32)
        if (window_ && !window_->activate()) throw std::runtime_error("Cannot activate the OpenGL view on this thread");
#endif
        play();
        return call_.fn(call_.ctx, what, a, b, p);
    }
    static uint32_t id(int64_t v) { return uint32_t(v); }
    static size_t pixelBytes(PixelFormat f) { return f == PixelFormat::RGBA16F ? 8 : f == PixelFormat::RGBA32F ? 16 : 4; }
    static void fill(TextureDesc& d, const Row<11>& t) {
        d.width = int(t[0]);
        d.height = int(t[1]);
        d.format = PixelFormat(t[2]);
        d.sampleCount = int(t[3]);
        d.dimension = TextureDimension(t[5]);
        d.depth = d.dimension == TextureDimension::Texture3D ? int(t[6]) : 1;
        d.arrayLayers = int(t[7]);
        d.mipLevels = int(t[8]);
    }
    std::vector<GpuTiming> times(bool scopes) {
        std::vector<GpuTiming> out;
        for (Row<3> t; op(GlOp_TAKE_TIME, scopes, 0, t.data());) out.push_back({uint64_t(t[0]), double(t[1]) / 1e6, t[2] != 0});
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

    // ---- what Fledge calls; `me` is the device
    static OpenGLDevice& self(void* me) { return *static_cast<OpenGLDevice*>(me); }
    static void say(void*, fl_str line) { std::fprintf(stderr, "%.*s\n", int(line.len), line.ptr); }
    static void log(void*, fl_str line) { std::printf("%.*s\n", int(line.len), line.ptr); }
    static void fault(void* me, fl_str why) { self(me).error_.assign(why.ptr, size_t(why.len)); }
    static void answer(void* me, fl_str text) { self(me).answer_.assign(text.ptr, size_t(text.len)); }
    static double now(void*) { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
    static void* room(void* me, int64_t ticket, int64_t w, int64_t h, int64_t bytes) {
        auto& d = self(me);
        if (ticket == d.captureTicket_) d.captureTicket_ = 0;
        if (!d.come_.empty() && d.come_.back().ticket == ticket) {   // it failed after all
            d.come_.back().w = d.come_.back().h = 0;
            d.come_.back().bytes.clear();
            return nullptr;
        }
        auto found = d.waiting_.extract(ticket);
        if (found.empty()) return nullptr;
        d.come_.push_back({ticket, std::move(found.mapped()), int(w), int(h), Bytes(size_t(bytes))});
        return d.come_.back().bytes.data();
    }
#if defined(__EMSCRIPTEN__)
    static bool alive(void*) {
        const auto context = emscripten_webgl_get_current_context();
        return context > 0 && !emscripten_is_webgl_context_lost(context);
    }
    // isShader would make the browser finish all commands before, so the table of Emscripten is asked.
    static bool usable(void*, int32_t shader) { return EM_ASM_INT({ return GL.shaders[$0] != null; }, shader) != 0; }
    static bool enable(void*, fl_str name) {
        return emscripten_webgl_enable_extension(emscripten_webgl_get_current_context(), std::string(name.ptr, size_t(name.len)).c_str());
    }
#else
    static bool alive(void*) { return true; }
    static bool usable(void*, int32_t) { return true; }
    static bool enable(void*, fl_str) { return true; }
#endif
#if defined(__linux__)
    static int64_t build(void* me, fl_str vertex, fl_str fragment, int64_t key) {
        return self(me).threads_.build({vertex.ptr, size_t(vertex.len)}, {fragment.ptr, size_t(fragment.len)}, key);
    }
    static int64_t job(void* me, int32_t what, int64_t id) { return self(me).threads_.job(what, id); }
    static bool binary(void* me, int64_t job, int64_t key, void* row) {
        return self(me).threads_.binary(job, key, static_cast<int64_t*>(row));
    }
    static bool keep(void* me, int64_t key, int32_t format, void* data, int64_t bytes) {
        return self(me).threads_.keep(key, uint32_t(format), static_cast<const char*>(data), size_t(bytes));
    }
#else
    static int64_t build(void*, fl_str, fl_str, int64_t) { return 0; }
    static int64_t job(void*, int32_t, int64_t) { return 0; }
    static bool binary(void*, int64_t, int64_t, void*) { return false; }
    static bool keep(void*, int64_t, int32_t, void*, int64_t) { return false; }
#endif

#if defined(_WIN32)
    HGLRC external_ = wglGetCurrentContext();
    std::unique_ptr<WglWindow> window_;
#endif
    fl_fn_GlOp_long_long_ptr__long call_{};
    std::array<int64_t, SeenCount> seen_{};
    Row<4> facts_;   // GlOp_INFO
    mutable Commands list_;
    DeviceInfo info_;
    std::string error_, answer_, prelude_;
    bool deferred_ = false, blocking_ = false;
    std::vector<int64_t> levels_;
    std::unordered_map<int64_t, Reader> waiting_;
    std::vector<Read> come_;
    int64_t nextTicket_ = 1, captureTicket_ = 0;
#if defined(__linux__)
    detail::ProgramThreads threads_{kAndroid ? 1 : 0};
#endif
};

} // namespace

#if defined(_WIN32)
bool activateWglDevice(Device& device) {
    auto* gl = dynamic_cast<OpenGLDevice*>(&device);
    return gl && gl->activateWgl();
}
bool blitWglColor(Device& device, TextureHandle source, GLuint destination, int width, int height) {
    auto* gl = dynamic_cast<OpenGLDevice*>(&device);
    return gl && gl->activateWgl() && gl->blitOut(source, destination, true, 0, 0, width, height);
}
std::unique_ptr<Device> createWglWindowDevice(HWND window) {
    if (!window) throw std::invalid_argument("OpenGL view requires a child window");
    return std::make_unique<OpenGLDevice>(std::make_unique<WglWindow>(window));
}
#endif
bool blitGlColorToFramebuffer(Device& device, TextureHandle source, unsigned framebuffer, int x, int y, int width, int height) {
    auto* gl = dynamic_cast<OpenGLDevice*>(&device);
    return gl && gl->blitOut(source, framebuffer, false, x, y, width, height);
}
std::unique_ptr<Device> createGLDevice(Backend flavor) { return std::make_unique<OpenGLDevice>(flavor); }

} // namespace nemi::gfx
