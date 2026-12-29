// What code in Fledge asks a graphics device for arrives as it was meant (engine/fledge/gpu*.fdg, DeviceDoor.cpp): a device that writes down
// every call, and a picture from Fledge on Vulkan where there is a driver.
#include "engine/compute/shaders/generated/radix_sort.h"
#include "engine/fledge/Call.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/gfx/fledge/Commands.h"
#if NEMI_WITH_VULKAN
#include "engine/gfx/vulkan/Vulkan.h"
#endif

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <utility>

#if NEMI_WITH_METAL
// Packed shaders are not used here.
namespace nemi::platform { bool readContentFile(const std::string&, std::string& out) { out.clear(); return false; } }
#endif

using namespace nemi::gfx;

namespace {
int errors = 0;
#define CHECK(c) do { if (!(c)) { ++errors; std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

struct Written : Device {
    std::ostringstream log;
    bool quiet = false;
    DeviceInfo about;
    std::string error = "an error";
    uint32_t next = 100;
    int polls = 0;
    std::vector<std::function<void()>> later;

    Written() {
        about.backend = Backend::Vulkan;
        about.renderTargetFlipY = true;
        about.name = "Writer";
        about.executionKind = GpuExecutionKind::Virtual;
        about.rayTracing = true;
        about.rayTracingLimits = {1000, 2000, 3000, 256, true, false};
    }
    template<class... T> void w(const char* name, const T&... values) {
        if (quiet) return;
        log << name;
        ((log << ' ', put(values)), ...);
        log << '\n';
    }
    template<class T> void put(const T& v) {
        if constexpr (std::is_enum_v<T>) log << int(v);
        else if constexpr (std::is_same_v<T, bool>) log << (v ? "yes" : "no");
        else if constexpr (std::is_same_v<T, uint8_t>) log << int(v);
        else log << v;
    }
    template<class T> void put(const Handle<T>& h) { log << '#' << h.id; }
    void put(const char* const& s) { log << (s ? s : "-"); }
    void put(const RenderTargetAttachment& a) {
        log << '[';
        put(a.texture);
        log << ' ' << a.mipLevel << ' ' << a.arrayLayer << ' ' << a.clear << ' ' << a.clearColor[0] << ' ' << a.clearColor[1] << ' ' << a.clearColor[2]
            << ' ' << a.clearColor[3] << ' ';
        put(a.resolveTexture);
        log << ' ' << a.resolveMipLevel << ' ' << a.resolveArrayLayer << ']';
    }
    struct Bytes { const void* p; size_t n; };
    void put(const Bytes& b) {
        log << '{';
        for (size_t i = 0; i < b.n; ++i) log << (i ? " " : "") << int(static_cast<const uint8_t*>(b.p)[i]);
        log << '}';
    }
    template<class H> H id() { return H{next++}; }

    const DeviceInfo& info() const override { return about; }
    int maxFragmentTextureSlots() const override { return 32; }
    int hardwareFragmentSamplerLimit() const override { return 17; }
    size_t maxUniformBytes() const override { return 8192; }
    const std::string& lastError() const override { return error; }

    BufferHandle createBuffer(const BufferDesc& d) override {
        w("createBuffer", d.type, d.usage, d.size, d.data ? Bytes{d.data, d.size} : Bytes{nullptr, 0}, d.label, d.snapshotUpdates, d.discardOnUpdate);
        return id<BufferHandle>();
    }
    void updateBuffer(BufferHandle h, const void* p, size_t n, size_t at) override { w("updateBuffer", h, Bytes{p, n}, at); }
    bool updateSharedBufferChecked(BufferHandle h, const void* p, size_t n, size_t at) override { return w("updateShared", h, Bytes{p, n}, at), true; }
    bool updateStorageBufferChecked(BufferHandle h, const void* p, size_t n, size_t at) override { return w("updateStorage", h, Bytes{p, n}, at), false; }
    bool copyStorageBufferChecked(BufferHandle a, BufferHandle b, size_t n, size_t x, size_t y) override { return w("copyStorage", a, b, n, x, y), true; }
    void destroyBuffer(BufferHandle h) override { w("destroyBuffer", h); }
    BufferUpdateStats bufferUpdateStats(BufferHandle) override { return {true, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}; }
    bool bufferInfo(BufferHandle, BufferInfo& o) const override { return o = {4096, 3, true}, true; }
    uint64_t bufferDeviceAddress(BufferHandle h) override { return 0x1000000000ull + h.id; }
    bool canUpdateSharedBuffers() const override { return false; }

    ComputeHandle createCompute(const ComputeDesc& d) override {
        const std::string glsl(d.glsl);
        w("createCompute", glsl.size() > 40 ? "(kernel)" : glsl.c_str(), std::strlen(d.msl) > 40 ? "(kernel)" : d.msl, d.label, d.vulkanLayout, d.localSizeX,
          d.localSizeY, d.sampledTextureSlots, d.storageUniformSlots, d.textureTableCapacity, d.glesPortable, d.glesBufferMask, d.glesSampledMask,
          d.glesRgba16fOutput, d.writesVertexInput);
        return id<ComputeHandle>();
    }
    void destroyCompute(ComputeHandle h) override { w("destroyCompute", h); }
    bool beginCompute(ComputeHandle h) override { return w("beginCompute", h), true; }
    void setComputeBuffer(int s, BufferHandle h) override { w("setComputeBuffer", s, h); }
    bool bindComputeGeometryRead(int s, BufferHandle h, bool now) override { return w("bindComputeGeometryRead", s, h, now), true; }
    bool computeGeometryReadable(BufferHandle) const override { return true; }
    bool computeVertexStreamReadable(BufferHandle) const override { return false; }
    bool computeIndexStreamReadable(BufferHandle) const override { return true; }
    void setComputeTexture(int s, TextureHandle h) override { w("setComputeTexture", s, h); }
    bool bindComputeStorageTexture(int s, TextureHandle h) override { return w("bindComputeStorageTexture", s, h), true; }
    void setComputeUniforms(const void* p, size_t n) override { w("setComputeUniforms", Bytes{p, n}); }
    bool dispatchChecked(uint32_t x, uint32_t y) override { return w("dispatch", x, y), true; }
    bool dispatchGpuIndirect(BufferHandle h, size_t at) override { return w("dispatchGpuIndirect", h, at), true; }
    void endCompute() override { w("endCompute"); }
    bool computeDispatchSucceeded() const override { return true; }
    bool useComputeBuffers(const BufferHandle* b, uint32_t n) override { return w("useComputeBuffers", n, b[0], b[n - 1]), true; }

    bool readBuffer(BufferHandle h, void* to, size_t n) override {
        w("readBuffer", h, n);
        if (h.id == 42) return false;
        for (size_t i = 0; i < n; ++i) static_cast<uint8_t*>(to)[i] = uint8_t(i);
        return true;
    }
    bool readBufferRangeAsync(BufferHandle h, size_t at, size_t n, BufferReadFn f) override {
        w("readBufferRangeAsync", h, at, n);
        return later.push_back([f, n] { f(std::vector<uint8_t>(n, 2)); }), true;
    }
    bool readTextureAsync(TextureHandle h, TextureReadbackDesc d, TextureReadFn f) override {
        w("readTextureAsync", h, d.mipLevel, d.arrayLayer);
        return later.push_back([f] { f({3, 1, PixelFormat::RGBA16F, std::vector<uint8_t>(24, 1)}); }), true;
    }
    bool readColorTextureAsync(TextureHandle h, ColorReadFn f) override { return w("readColorTextureAsync", h), later.push_back([f] { f(1, 2, std::vector<uint8_t>(8, 1)); }), true; }
    bool readDepthTextureAsync(TextureHandle h, DepthReadFn f) override { return w("readDepthTextureAsync", h), later.push_back([f] { f(0, 0, {}); }), true; }
    bool readTexturePixelAsync(TextureHandle h, int x, int y, PixelReadFn f) override { return w("readTexturePixelAsync", h, x, y), later.push_back([f] { f({9, 8, 7, 6}); }), true; }
    bool readTextureDepthPixelAsync(TextureHandle h, int x, int y, DepthPixelReadFn f) override { return w("readTextureDepthPixelAsync", h, x, y), later.push_back([f] { f(true, 0.625f); }), true; }
    bool captureTexture(TextureHandle h, CaptureFn) override { return w("captureTexture", h), false; }
    void captureNextFrameTagged(TaggedCaptureFn f) override { w("captureNextFrame"), later.push_back([f] { f(77, 1, 1, {1, 2, 3, 4}); }); }

    void beginFrame(int x, int y) override {
        w("beginFrame", x, y);
        fbW_ = x, fbH_ = y;
        for (auto& f : later) f();
        later.clear();
    }
    bool beginOffscreenFrame() override { return w("beginOffscreenFrame"), true; }
    void endFrame() override { w("endFrame"); }
    double gpuFrameMs() const override { return 1.25; }
    uint64_t frameSerial() const override { return 12; }
    uint64_t completedFrameSerial() const override { return 10; }
    uint64_t gpuSubmissionFence() const override { return 22; }
    uint64_t gpuCompletedFence() const override { return 20; }
    bool waitIdle() override { return w("waitIdle"), true; }
    bool waitForSubmittedGpuWork() override { return w("waitForSubmittedGpuWork"), false; }
    bool waitForResourceIdle() override { return w("waitForResourceIdle"), true; }
    uint64_t beginResourceRetirement() override { return 88; }
    ResourceRetirementStatus resourceRetirementStatus(uint64_t t) override { return t == 88 ? ResourceRetirementStatus::Failed : ResourceRetirementStatus::Pending; }
    void endResourceRetirement(uint64_t t) override { w("endResourceRetirement", t); }
    void abandonRetirementTokenAfterIdle(uint64_t t) override { w("abandonRetirementTokenAfterIdle", t); }
    bool timeGpuFrame(uint64_t t) override { return w("timeGpuFrame", t), true; }
    bool beginGpuScope(uint64_t t) override { return w("beginGpuScope", t), true; }
    void endGpuScope() override { w("endGpuScope"); }
    std::vector<GpuTiming> takeGpuTimings() override { return once(0) ? std::vector<GpuTiming>{{1, 0.5, true}, {2, 0, false}} : std::vector<GpuTiming>{}; }
    std::vector<GpuTiming> takeGpuScopeTimings() override { return once(1) ? std::vector<GpuTiming>{{3, 0.000001, true}} : std::vector<GpuTiming>{}; }
    bool given[4] = {};
    bool once(int i) { return !std::exchange(given[i], true); }

    bool supportsCompute() const override { return true; }
    bool supportsResidentCompute() const override { return false; }
    bool supportsStorageUniformCompute(uint32_t n) const override { return n == 1; }
    bool supportsBufferPushConstantCompute(uint32_t n) const override { return n == 2; }
    bool supportsGlesComputeResources(uint32_t a, uint32_t b) const override { return a == 1 && b == 2; }
    bool supportsComputeGeometryRead() const override { return true; }
    bool supportsStorageBufferTextureCopy() const override { return true; }
    bool supportsHdrTextureMipGeneration(PixelFormat f) const override { return f == PixelFormat::R8; }
    bool supports(PixelFormat f) const override { return f == PixelFormat::Depth; }
    bool supportsTextureDimension(TextureDimension d) const override { return d == TextureDimension::Texture2D; }
    bool supportsStorageTexture(PixelFormat f, TextureDimension d) const override { return f == PixelFormat::R8 && d == TextureDimension::Texture3D; }
    bool supportsOffscreenFrames() const override { return true; }
    bool supportsMultiDrawIndirect() const override { return true; }
    bool supportsMeshletTables() const override { return true; }
    bool supportsGpuEncodedIcb() const override { return true; }
    TextureTableCaps textureTableCaps() const override { return {false, 512, ""}; }

    void setAsyncPipelineVariants(bool v) override { w("setAsyncPipelineVariants", v); }
    void setScreenReadable(bool v) override { w("setScreenReadable", v); }
    void setDeferredShaderBuild(bool v) override { w("setDeferredShaderBuild", v); }
    void setBindingCacheEnabled(bool v) override { w("setBindingCacheEnabled", v); }
    void beginLoadingShaderWarmup(unsigned n) override { w("beginLoadingShaderWarmup", n); }
    void endLoadingShaderWarmup() override { w("endLoadingShaderWarmup"); }
    void setGpuIcbUniformBinding(bool v) override { w("setGpuIcbUniformBinding", v); }

    TextureHandle createTexture(const TextureDesc& d) override {
        w("createTexture", d.width, d.height, d.format, d.filter, d.repeat, d.renderTarget, d.compare, d.mipmaps, d.storage, d.dimension, d.depth,
          d.arrayLayers, d.mipLevels, d.sampleCount, d.levelCount, d.label, d.data != nullptr);
        for (int i = 0; i < d.levelCount; ++i) w("  level", d.levelSize[i], static_cast<const char*>(d.levelData[i]) - static_cast<const char*>(d.levelData[0]));
        return id<TextureHandle>();
    }
    void updateTexture(TextureHandle h, int x, int y, int a, int b, const void* p, int pitch) override { w("updateTexture", h, x, y, a, b, Bytes{p, 8}, pitch); }
    bool updateTextureRegion(TextureHandle h, const TextureUploadDesc& d) override {
        return w("updateTextureRegion", h, d.mipLevel, d.arrayLayer, d.x, d.y, d.z, d.width, d.height, d.depth, d.rowPitchBytes, d.slicePitchBytes, Bytes{d.data, 8}, d.checkErrors), true;
    }
    void destroyTexture(TextureHandle h) override { w("destroyTexture", h); }
    bool textureInfo(TextureHandle, TextureInfo& o) const override { return o = {4, 2, PixelFormat::R16F, 8, false}, true; }
    std::vector<TextureResourceInfo> textureResources() const override {
        return {{{5}, TextureDimension::Texture3D, PixelFormat::R8, 1, 2, 3, 4, 5, 6, true, false, 1ull << 40}, {}};
    }
    bool copyStorageBufferToTexture2D(BufferHandle b, TextureHandle t, const BufferTextureCopy2D& c) override {
        return w("copyStorageBufferToTexture2D", b, t, c.width, c.height, c.sourceOffset, c.rowPitchBytes, c.generateMipmaps, c.bytesPerPixel), true;
    }
    bool copyColor(TextureHandle a, TextureHandle b) override { return w("copyColor", a, b), false; }
    bool copyColorDepth(TextureHandle a, TextureHandle b, TextureHandle c, TextureHandle d) override { return w("copyColorDepth", a, b, c, d), true; }
    TextureViewHandle createTextureView(TextureHandle h, const TextureViewDesc& d) override {
        w("createTextureView", h, d.dimension, d.aspect, d.baseMipLevel, d.mipLevelCount, d.baseArrayLayer, d.arrayLayerCount);
        return id<TextureViewHandle>();
    }
    void destroyTextureView(TextureViewHandle h) override { w("destroyTextureView", h); }
    SamplerHandle createSampler(const SamplerDesc& d) override {
        w("createSampler", d.minFilter, d.magFilter, d.mipFilter, d.addressU, d.addressV, d.addressW, d.minLod, d.maxLod, d.lodBias, d.maxAnisotropy, d.compare, d.comparison);
        return id<SamplerHandle>();
    }
    void destroySampler(SamplerHandle h) override { w("destroySampler", h); }
    bool bindTextureView(int s, TextureViewHandle v, SamplerHandle p) override { return w("bindTextureView", s, v, p), true; }

    void setGlslPrelude(const std::string& s) override { w("setGlslPrelude", s); }
    ShaderHandle createShader(const ShaderDesc& d) override {
        w("createShader", d.glslVertex, d.glslFragment, d.msl, d.hlsl9, d.hlsl11, d.label, d.textureSlots, d.uniformSlots, d.linearTarget, d.requireLinkedProgram, d.cpu);
        return id<ShaderHandle>();
    }
    ShaderJob createShaderAsync(const ShaderDesc& d) override {
        const auto h = createShader(d);
        return [this, h](ShaderHandle& to) { return ++polls > 1 && (to = h, true); };
    }
    void destroyShader(ShaderHandle h) override { w("destroyShader", h); }
    PipelineHandle createPipeline(const PipelineDesc& d) override {
        w("createPipeline", d.shader, d.stride, d.primitive, d.indexType, d.cull, d.blend, d.depthTest, d.depthWrite, d.colorWrite, d.depthOnly, d.depthEqualOnly,
          d.depthAlwaysWrite, d.vertexPerInstance, d.depthBiasConstant, d.depthBiasSlope, d.sampleCount, d.colorAttachmentCount, d.colorFormat,
          d.additionalColorFormats[0], d.additionalColorFormats[1], d.additionalColorFormats[2], d.label);
        for (int i = 0; i < d.attrCount; ++i) w("  attribute", d.attrs[i].location, d.attrs[i].format, d.attrs[i].offset);
        return id<PipelineHandle>();
    }
    void destroyPipeline(PipelineHandle h) override { w("destroyPipeline", h); }
    PipelineColorWarmStatus warmPipelineColorStatus(PipelineHandle h, PixelFormat f) override { return w("warm", h, f), PipelineColorWarmStatus::Failed; }
    PipelineBuildStats pipelineBuildStats() const override { return {1, 2, 3, 4, 5.5, 6.25, 7}; }

    void beginPass(const PassDesc& d) override {
        w("beginPass", d.colorTarget, d.depthTarget, d.clearColor[0], d.clearColor[1], d.clearColor[2], d.clearColor[3], d.clearColorEnabled, d.clearDepthEnabled,
          d.clearDepth, d.requireLinkedPrograms);
    }
    bool beginRenderTargets(const RenderTargetPassDesc& d) override {
        w("beginRenderTargets", d.colorCount, d.colors[0], d.colors[1], d.depth, d.clearDepth, d.requireLinkedPrograms);
        return true;
    }
    void endPass() override { w("endPass"); }
    void pushGpuDebugGroup(const char* s) override { w("pushGpuDebugGroup", s); }
    void popGpuDebugGroup() override { w("popGpuDebugGroup"); }
    void setViewport(const Rect& r) override { w("setViewport", r.x, r.y, r.w, r.h); }
    void setScissor(const Rect& r) override { w("setScissor", r.x, r.y, r.w, r.h); }
    void setPipeline(PipelineHandle h) override { w("setPipeline", h); }
    bool setPipelineChecked(PipelineHandle h) override { return w("setPipelineChecked", h), true; }
    void setVertexBuffer(BufferHandle h, size_t at) override { w("setVertexBuffer", h, at); }
    void setIndexBuffer(BufferHandle h, size_t at) override { w("setIndexBuffer", h, at); }
    void setTexture(int s, TextureHandle h) override { w("setTexture", s, h); }
    void setUniforms(int s, const void* p, size_t n) override { w("setUniforms", s, Bytes{p, n}); }
    void draw(uint32_t n, uint32_t first) override { w("draw", n, first); }
    void drawIndexed(uint32_t n, uint32_t first, int32_t base, uint32_t instances) override { w("drawIndexed", n, first, base, instances); }
    void drawIndexedCanonical(uint32_t n, uint32_t first, int32_t base, uint32_t instances) override { w("drawIndexedCanonical", n, first, base, instances); }
    bool drawIndexedChecked(uint32_t n, uint32_t first, int32_t base, uint32_t instances, bool canonical) override {
        return w("drawIndexedChecked", n, first, base, instances, canonical), true;
    }
    bool drawIndexedIndirect(BufferHandle h, size_t at, uint32_t n, uint32_t stride) override { return w("drawIndexedIndirect", h, at, n, stride), true; }
    bool drawIndexedGpuIndirect(BufferHandle h, size_t at) override { return w("drawIndexedGpuIndirect", h, at), false; }
    bool drawMeshTriangles(uint32_t n, uint32_t first, int32_t base, const void* p, size_t bytes, MeshletRange m) override {
        return w("drawMeshTriangles", n, first, base, Bytes{p, bytes}, m.buffer, m.first, m.count), true;
    }
    uint64_t meshDrawCount() const override { return 5; }
    uint64_t meshletTableDrawCount() const override { return 6; }

    uint32_t prepareGpuEncodedIndexedIcb(BufferHandle a, BufferHandle b, BufferHandle c, const uint32_t* s, uint32_t n, const void* p, size_t bytes) override {
        return w("prepareIcb", a, b, c, s[0], s[1], n, Bytes{p, bytes}), 201;
    }
    uint32_t prepareGpuEncodedIndexedIcbWithVirtualMaterials(BufferHandle, BufferHandle, BufferHandle, const uint32_t* s, uint32_t n, const void*, size_t,
                                                             const GpuIcbVirtualMaterial* m) override {
        const auto& x = m[1];
        w("prepareIcbVirtual", s[1], n, x.physicalAtlas, x.pageTable, x.alphaCoverage, bits(x.params[0]), bits(x.params[3]), x.hasVirtualTexture, x.hasPbr,
          x.pbrTextures[0], x.pbrTextures[5], bits(x.pbrU2[0]), bits(x.pbrU2[35]), x.graphTextureCount, x.graphTextures[0], x.graphTextures[3]);
        return 202;
    }
    uint32_t prepareGpuEncodedIndexedIcbWithPbrMaterials(BufferHandle, BufferHandle, BufferHandle, const uint32_t* s, uint32_t n, const void*, size_t,
                                                         const GpuIcbPbrMaterial* m) override {
        const auto& x = m[1];
        w("prepareIcbPbr", s[1], n, x.textures[0], x.textures[5], bits(x.u2[0]), bits(x.u2[35]), x.graphTextureCount, x.graphTextures[0], x.graphTextures[3]);
        return 0;
    }
    static uint32_t bits(float f) { return std::bit_cast<uint32_t>(f); }
    bool executeGpuEncodedIndexedIcb(uint32_t t) override { return w("executeIcb", t), t == 201; }
    void finishGpuEncodedIcbPreparation() override { w("finishIcb"); }
    size_t gpuIcbInstanceUploadBytes() const override { return 1234; }

    void geometry(const char* name, const BottomLevelAccelDesc& d) {
        const auto& g = d.geometries[0];
        w(name, d.geometryCount, g.vertexBuffer, g.vertexOffset, g.vertexStride, g.vertexCount, g.positionFormat, g.indexBuffer, g.indexOffset, g.indexType, g.indexCount,
          g.opaque, d.flags, d.label, d.initialBuildByteLimit);
    }
    AccelerationStructureHandle createBottomLevelAccel(const BottomLevelAccelDesc& d) override { return geometry("createBottomLevelAccel", d), id<AccelerationStructureHandle>(); }
    bool refitBottomLevelAccel(AccelerationStructureHandle h, const BottomLevelAccelDesc& d) override { return w("refit", h), geometry("  with", d), true; }
    bool compactBottomLevelAccel(AccelerationStructureHandle h) override { return w("compact", h), false; }
    AccelerationStructureHandle createTopLevelAccel(const TopLevelAccelDesc& d) override {
        return w("createTopLevelAccel", d.maxInstances, d.flags, d.label, d.initialBuildByteLimit), id<AccelerationStructureHandle>();
    }
    bool buildTopLevelAccel(AccelerationStructureHandle h, const AccelInstance* i, uint32_t n, bool refit) override {
        w("buildTopLevelAccel", h, n, refit, i[0].blas, i[1].transform[0], i[1].transform[3], i[1].transform[11], i[1].userId, i[1].mask, i[1].flags, i[1].blas);
        return true;
    }
    void destroyAccel(AccelerationStructureHandle h) override { w("destroyAccel", h); }
    bool accelInfo(AccelerationStructureHandle, AccelStructureInfo& o) const override { return o = {true, AccelState::Compacted, 1, 2, 3, 4, 5, 6}, true; }
    RayTracingStats rayTracingStats() const override { return {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}; }
    bool bindComputeAccel(int s, AccelerationStructureHandle h) override { return w("bindComputeAccel", s, h), true; }
    TextureTableHandle createTextureTable(uint32_t n, const char* s) override { return w("createTextureTable", n, s), id<TextureTableHandle>(); }
    bool writeTextureTable(TextureTableHandle h, uint32_t first, const TextureHandle* t, uint32_t n) override { return w("writeTextureTable", h, first, t[0], t[1], t[2], n), true; }
    void destroyTextureTable(TextureTableHandle h) override { w("destroyTextureTable", h); }
    bool bindComputeTextureTable(TextureTableHandle h) override { return w("bindComputeTextureTable", h), true; }

    bool enableGpuPassTimeline(bool v) override { return w("enableGpuPassTimeline", v), true; }
    void setGpuPassLabel(const char* s) override { w("setGpuPassLabel", s); }
    std::vector<GpuPassFrame> takeGpuPassTimeline() override {
        return once(2) ? std::vector<GpuPassFrame>{{4, 2.5, 3, 1, {{"sky", 0.5, 0.25}, {"sun", 1, 2}}}, {5, 1, 0, 0, {}}} : std::vector<GpuPassFrame>{};
    }
    bool enableModelGpuCounters(bool v) override { return w("enableModelGpuCounters", v), true; }
    bool sampleModelGpuCounter(int p, bool s) override { return w("sampleModelGpuCounter", p, s), true; }
    std::vector<ModelGpuCounter> takeModelGpuCounters() override { return once(3) ? std::vector<ModelGpuCounter>{{1, 2, 3, true}} : std::vector<ModelGpuCounter>{}; }
    bool nativeVulkanContext(NativeVulkanContext& o) override {
        const auto p = [](intptr_t v) { return reinterpret_cast<void*>(v); };
        return o = {p(1), p(2), p(3), p(4), p(5), 6}, true;
    }
    bool nativeVulkanImage(TextureHandle h, NativeVulkanImage& o) const override { return o = {reinterpret_cast<void*>(intptr_t(h.id)), reinterpret_cast<void*>(8), 37, 4, 2, false, true}, true; }
    bool nativeVulkanImageBarrier(TextureHandle h, uint32_t a, uint32_t b) override { return w("nativeVulkanImageBarrier", h, a, b), true; }
};

std::string calls(Written& d) {
    DeviceDoor door(d);
    const nemi::fledge::detail::ThreadMemory memory;
    const nemi::compute::Kernel kernel = nemi::compute::radix_sort::count();
    const fl_str said = nemi_fdg_gpu_calls(door.door(), const_cast<nemi::compute::Kernel*>(&kernel));
    if (const char* e = nemi_fdg_error()) return e;
    return d.log.str() + "----\n" + std::string(said.ptr, size_t(said.len));
}

[[maybe_unused]] void picture(Device& d) {
    constexpr int size = 16;
    DeviceDoor door(d);
    const nemi::fledge::detail::ThreadMemory memory;
    d.beginFrame(size, size);
    const int64_t ticket = nemi_fdg_gpu_picture(door.door(), size);
    if (const char* e = nemi_fdg_error()) std::printf("%s\n", e);
    d.endFrame();
    CHECK(ticket != 0);
    if (!ticket) std::printf("%s\n", d.lastError().c_str());
    std::vector<uint32_t> got(size_t(size) * size);
    int64_t n = -1;
    for (int i = 0; i < 100 && n < 0; ++i) {
        d.waitForSubmittedGpuWork();
        d.beginFrame(size, size);
        n = nemi_fdg_gpu_read(door.door(), ticket, {got.data(), int64_t(got.size())});
        d.endFrame();
    }
    CHECK(n == int64_t(got.size()) * 4);
    int wrong = 0;
    for (int y = 0; y < size; ++y)
        for (int x = 0; x < size; ++x) wrong += got[size_t(y * size + x)] != (x < size / 2 ? 0xFF0000FFu : 0xFF003300u);
    CHECK(wrong == 0);
}

// A device with a list of commands, as the backends in Fledge have it. What comes to the list, its uniforms by their bytes, and where it was
// sent is the same if code in Fledge writes into it or C++ calls the device.
struct Listed : Written {
    int64_t takes;
    mutable Commands list;
    std::string played;
    explicit Listed(int64_t t) : takes(t) {}
    auto send() {
        return [this](int64_t n, const int64_t* c) {
            if (quiet) return;
            for (; n--; c += 3) {
                char text[100];
                std::snprintf(text, sizeof text, "%d %d ", int(c[0] & 15), int(c[0] >> 32));
                played += text;
                if ((c[0] & 15) == 2) played.append(reinterpret_cast<const char*>(intptr_t(c[1])), size_t(c[2]));
                else played.append(reinterpret_cast<const char*>(c + 1), 16);
            }
            played += "sent\n";
        };
    }
    int64_t* commandList() override { return takes ? list.shared(takes) : nullptr; }
    void setViewport(const Rect& r) override { list.add(send(), 8, 0, pair(r.x, r.y), pair(r.w, r.h)); }
    void setScissor(const Rect& r) override { list.add(send(), 9, 0, pair(r.x, r.y), pair(r.w, r.h)); }
    void setPipeline(PipelineHandle h) override { list.act(send(), 0, h.id); }
    void setVertexBuffer(BufferHandle h, size_t at) override { list.add(send(), 3, h.id, int64_t(at)); }
    void setIndexBuffer(BufferHandle h, size_t at) override { list.add(send(), 4, h.id, int64_t(at)); }
    void setTexture(int slot, TextureHandle h) override { list.texture(send(), 1, slot, h.id); }
    void setUniforms(int slot, const void* p, size_t n) override { list.uniforms(send(), 2, slot, p, n); }
    void draw(uint32_t n, uint32_t first) override { list.act(send(), 5, n, first); }
    void drawIndexed(uint32_t n, uint32_t first, int32_t base, uint32_t instances) override { list.act(send(), 6, n, pair(first, instances), base); }
    void drawIndexedCanonical(uint32_t n, uint32_t first, int32_t base, uint32_t instances) override {
        list.act(send(), 7, n, pair(first, instances), base);
    }
};

void say(Device& d, const std::vector<int64_t>& rows) {
    for (const int64_t* r = rows.data(); r != rows.data() + rows.size(); r += 5) {
        const auto u = [r](int i) { return uint32_t(r[i]); };
        const auto i = [r](int k) { return int(r[k]); };
        switch (r[0]) {
            case 0: d.setPipeline({u(1)}); break;
            case 1: d.setTexture(i(1), {u(2)}); break;
            case 2: {
                std::vector<float> v;
                for (int k = 0; k < i(2); ++k) v.push_back(float(i(3) + k));
                d.setUniforms(i(1), v.data(), v.size() * 4);
                break;
            }
            case 3: d.setVertexBuffer({u(1)}, size_t(r[2])); break;
            case 4: d.setIndexBuffer({u(1)}, size_t(r[2])); break;
            case 5: d.draw(u(1), u(2)); break;
            case 6: d.drawIndexed(u(1), u(2), i(3), u(4)); break;
            case 7: d.drawIndexedCanonical(u(1), u(2), i(3), u(4)); break;
            case 8: d.setViewport({i(1), i(2), i(3), i(4)}); break;
            case 9: d.setScissor({i(1), i(2), i(3), i(4)}); break;
            default: {
                const uint32_t v[3] = {u(2), u(3), u(4)};
                d.setUniforms(i(1), v, sizeof v);
            }
        }
    }
}

void lists() {
    uint64_t state = 7;
    const auto random = [&state](int n) {
        state = state * 6364136223846793005u + 1442695040888963407u;
        return int64_t((state >> 33) % uint64_t(n));
    };
    for (int round = 0; round < 300; ++round) {
        const int64_t takes = round % 3 == 0 ? Commands::kAll : round % 3 == 1 ? 0 : random(1024);
        Listed a(takes), b(0);
        DeviceDoor door(a);
        const nemi::fledge::detail::ThreadMemory memory;
        for (int part = 0; part < 4; ++part) {
            std::vector<int64_t> rows;
            const int most = random(4) ? 40 : 1500;
            for (int64_t n = random(600); n--;) {
                const int64_t what = random(11), slot = random(20) ? random(5) : random(80);
                int64_t r[5] = {what, slot, random(9), random(100), 1 + random(3)};
                if (what == 2) r[2] = 1 + random(most);
                if (what == 3 || what == 4) r[2] = random(2) * 5000000000;
                if (what == 6) r[3] -= 50;
                rows.insert(rows.end(), r, r + 5);
            }
            CHECK(nemi_fdg_gpu_steps(door.door(), {rows.data(), int64_t(rows.size())}) == int(rows.size() / 5));
            say(b, rows);
            if (random(2)) {   // C++ goes on in the list that Fledge wrote
                const std::vector<int64_t> more = {1, 2, 8, 0, 0, 2, 1, 4, 5, 0, 5, 3, 0, 0, 0};
                say(a, more);
                say(b, more);
            }
            if (random(2)) a.list.play(a.send()), b.list.play(b.send());
        }
        a.list.play(a.send());
        b.list.play(b.send());
        if (a.played != b.played) {
            CHECK(a.played == b.played);
            std::printf("round %d\n", round);
            return;
        }
    }
}

void speed(Written& d) {
    d.quiet = true;
    DeviceDoor door(d);
    const nemi::fledge::detail::ThreadMemory memory;
    constexpr int n = 200000;
    double fledge = 1e9, cpp = 1e9;
    for (int round = 0; round < 5; ++round) {
        const auto t0 = std::chrono::steady_clock::now();
        nemi_fdg_gpu_draws(door.door(), n);
        const auto t1 = std::chrono::steady_clock::now();
        Device* volatile hidden = &d;   // calls of a device whose class the compiler does not know
        Device& device = *hidden;
        float numbers[16] = {};
        for (int i = 0; i < n; ++i) {
            numbers[0] = float(i);
            device.setPipeline({1});
            device.setVertexBuffer({1}, 0);
            device.setUniforms(0, numbers, sizeof numbers);
            device.drawIndexed(6, 0, 0, 1);
        }
        const auto t2 = std::chrono::steady_clock::now();
        fledge = std::min(fledge, std::chrono::duration<double, std::nano>(t1 - t0).count() / n);
        cpp = std::min(cpp, std::chrono::duration<double, std::nano>(t2 - t1).count() / n);
    }
    std::printf("a draw of four calls: Fledge %.1f ns, C++ %.1f ns\n", fledge, cpp);
}

const char* const kExpected =
#include "gpu_door.inc"
;
}

int main(int argc, char** argv) {
    Written d;
    const std::string got = calls(d);
    if (argc > 1 && !std::strcmp(argv[1], "--print")) return std::printf("%s", got.c_str()), 0;
    if (got != kExpected) {
        ++errors;
        std::istringstream a(got), b(kExpected);
        std::string x, y;
        for (int line = 1; std::getline(a, x); ++line) {
            if (!std::getline(b, y)) y.clear();
            if (x != y) std::printf("line %d: %s\n   was to be: %s\n", line, x.c_str(), y.c_str());
        }
    }
    lists();
    if (argc > 1 && !std::strcmp(argv[1], "--speed")) {
        speed(d);
        Listed listed(Commands::kAll);
        speed(listed);
    }
#if NEMI_WITH_VULKAN
    std::string error;
    if (auto device = createVulkanDevice(VulkanWindow{}, &error)) picture(*device);
    else std::printf("no Vulkan here: %s\n", error.c_str());
#endif
#if NEMI_WITH_METAL
    if (auto device = createMetalDevice(nullptr)) picture(*device);
    else std::printf("no Metal here\n");
#endif
    if (!errors) std::printf("gpu door ok\n");
    return errors != 0;
}
