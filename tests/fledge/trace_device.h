#pragma once
// A device that does nothing and notes everything it is told, for comparing code that drives a graphics card with what it did before.
// `fails`: that many of 1000 things that can fail do. With NEMI_TRACE in the environment every call is a line on stderr, with the
// hash after it: to find where two runs part.
#include "engine/gfx/Gfx.h"
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct TraceDevice : nemi::gfx::Device {
    using Bytes = const unsigned char*;
    nemi::gfx::DeviceInfo about;
    std::string error = "error of the device";
    uint64_t hash = 1469598103934665603ull, calls = 0;
    uint32_t made = 100, dice = 12345;
    int fails = 0;
    uint64_t fence = 1, completed = 0;
    bool healthy = true, atlas = true, targets = true, one = true, many = true, idle = true, scopes = false;
    const bool told = std::getenv("NEMI_TRACE") != nullptr;
    std::map<uint32_t, nemi::gfx::BufferInfo> buffers;
    std::map<uint32_t, nemi::gfx::TextureInfo> textures;
    std::vector<GpuTiming> times;
    struct Reading { TextureReadFn to; int width, height; };
    std::vector<Reading> readings;   // asked for with readTextureAsync: the test answers when it likes

    void add(uint64_t v) { hash = (hash ^ v) * 1099511628211ull, hash ^= hash >> 29; }
    void bytes(const void* p, size_t n) {
        add(n);
        if (!p) return add(77);
        for (size_t i = 0; i + 4 <= n; i += 4) {
            uint32_t w;
            std::memcpy(&w, Bytes(p) + i, 4);
            add(w == 0x80000000u ? 0 : w);   // the sign of a zero may differ
        }
        for (size_t i = n / 4 * 4; i < n; ++i) add(Bytes(p)[i]);
    }
    void word(const char* s) { bytes(s ? s : "", s ? std::strlen(s) : 0); }
    void note(const char* name, std::initializer_list<double> values = {}) {
        ++calls, word(name);
        for (const double v : values) {
            const double x = v == 0 ? 0 : v;
            uint64_t w;
            std::memcpy(&w, &x, 8);
            add(w);
        }
        if (!told) return;
        std::fputs(name, stderr);
        for (const double v : values) std::fprintf(stderr, " %.9g", v);
        std::fprintf(stderr, " #%08x\n", unsigned(hash));
    }
    bool good() {
        dice = dice * 1664525u + 1013904223u;
        return int((dice >> 8) % 1000) >= fails;
    }

    const nemi::gfx::DeviceInfo& info() const override { return about; }
    const std::string& lastError() const override { return error; }
    bool supports(nemi::gfx::PixelFormat) const override { return true; }
    bool supportsTextureDimension(nemi::gfx::TextureDimension) const override { return true; }
    bool supportsTextureViews() const override { return true; }
    bool supportsPersistentDepthAtlas() const override { return atlas; }
    bool supportsRenderTargetPasses() const override { return targets; }
    bool supportsGpuAuthoredIndirectDraw() const override { return one; }
    bool supportsMultiDrawIndirect() const override { return many; }
    bool supportsCompute() const override { return true; }
    bool gpuHealthy() const override { return healthy; }
    bool waitForResourceIdle() override { return note("wait idle"), idle; }
    uint64_t gpuSubmissionFence() const override { return fence; }
    uint64_t gpuCompletedFence() const override { return completed; }
    uint64_t frameSerial() const override { return fence; }

    nemi::gfx::BufferHandle createBuffer(const nemi::gfx::BufferDesc& d) override {
        note("create buffer", {double(d.type), double(d.usage), double(d.size), double(d.snapshotUpdates), double(d.discardOnUpdate)});
        word(d.label), bytes(d.data, d.data ? d.size : 0);
        if (!good()) return {};
        buffers[++made] = {d.size, 1, true};
        return {made};
    }
    void updateBuffer(nemi::gfx::BufferHandle b, const void* p, size_t n, size_t at) override {
        note("update buffer", {double(b.id), double(n), double(at)}), bytes(p, n);
        if (buffers.count(b.id) && buffers[b.id].logicalBytes < at + n) buffers[b.id].logicalBytes = at + n;
    }
    bool updateStorageBufferChecked(nemi::gfx::BufferHandle b, const void* p, size_t n, size_t at) override { return note("update storage", {double(b.id), double(n), double(at)}), bytes(p, n), good(); }
    bool updateSharedBufferChecked(nemi::gfx::BufferHandle b, const void* p, size_t n, size_t at) override { return note("update shared", {double(b.id), double(n), double(at)}), bytes(p, n), good(); }
    void destroyBuffer(nemi::gfx::BufferHandle b) override { note("destroy buffer", {double(b.id)}), buffers.erase(b.id); }
    bool bufferInfo(nemi::gfx::BufferHandle b, nemi::gfx::BufferInfo& out) const override {
        const auto i = buffers.find(b.id);
        if (i != buffers.end()) out = i->second;
        return i != buffers.end();
    }
    nemi::gfx::TextureHandle createTexture(const nemi::gfx::TextureDesc& d) override {
        note("create texture", {double(d.width), double(d.height), double(d.format), double(d.filter), double(d.repeat), double(d.renderTarget), double(d.compare), double(d.mipmaps),
                                double(d.levelCount), double(d.storage), double(d.dimension), double(d.depth), double(d.arrayLayers), double(d.mipLevels), double(d.sampleCount), double(d.data != nullptr)});
        word(d.label);
        if (!good()) return {};
        nemi::gfx::TextureInfo t;
        t.width = d.width, t.height = d.height, t.format = d.format, t.sampleCount = d.sampleCount;
        textures[++made] = t;
        return {made};
    }
    void updateTexture(nemi::gfx::TextureHandle t, int x, int y, int w, int h, const void* p, int pitch) override {
        note("update texture", {double(t.id), double(x), double(y), double(w), double(h), double(pitch)}), bytes(p, size_t(pitch) * size_t(h));
    }
    bool updateTextureRegion(nemi::gfx::TextureHandle t, const nemi::gfx::TextureUploadDesc& d) override {
        note("update region", {double(t.id), double(d.mipLevel), double(d.arrayLayer), double(d.x), double(d.y), double(d.z), double(d.width), double(d.height), double(d.depth), double(d.rowPitchBytes),
                               double(d.slicePitchBytes), double(d.checkErrors)});
        if (d.rowPitchBytes > 0 && d.depth == 1) bytes(d.data, size_t(d.rowPitchBytes) * size_t(d.height));
        return good();
    }
    void destroyTexture(nemi::gfx::TextureHandle t) override { note("destroy texture", {double(t.id)}), textures.erase(t.id); }
    bool textureInfo(nemi::gfx::TextureHandle t, nemi::gfx::TextureInfo& out) const override {
        const auto i = textures.find(t.id);
        if (i != textures.end()) out = i->second;
        return i != textures.end();
    }
    nemi::gfx::TextureViewHandle createTextureView(nemi::gfx::TextureHandle t, const nemi::gfx::TextureViewDesc& d) override {
        note("create view", {double(t.id), double(d.dimension), double(d.aspect), double(d.baseMipLevel), double(d.mipLevelCount), double(d.baseArrayLayer), double(d.arrayLayerCount)});
        return {good() ? ++made : 0};
    }
    void destroyTextureView(nemi::gfx::TextureViewHandle v) override { note("destroy view", {double(v.id)}); }
    nemi::gfx::SamplerHandle createSampler(const nemi::gfx::SamplerDesc& d) override {
        note("create sampler", {double(d.minFilter), double(d.magFilter), double(d.mipFilter), double(d.addressU), double(d.addressV), double(d.addressW), d.minLod, d.maxLod, d.lodBias, d.maxAnisotropy, double(d.compare), double(d.comparison)});
        return {good() ? ++made : 0};
    }
    void destroySampler(nemi::gfx::SamplerHandle s) override { note("destroy sampler", {double(s.id)}); }
    nemi::gfx::ShaderHandle createShader(const nemi::gfx::ShaderDesc& d) override {
        note("create shader", {double(d.textureSlots), double(d.uniformSlots), double(d.linearTarget), double(d.cpu), double(d.requireLinkedProgram)});
        for (const char* s : {d.glslVertex, d.glslFragment, d.msl, d.hlsl9, d.hlsl11, d.label}) word(s);
        return {good() ? ++made : 0};
    }
    void destroyShader(nemi::gfx::ShaderHandle s) override { note("destroy shader", {double(s.id)}); }
    nemi::gfx::PipelineHandle createPipeline(const nemi::gfx::PipelineDesc& d) override {
        note("create pipeline", {double(d.shader.id), double(d.attrCount), double(d.stride), double(d.primitive), double(d.indexType), double(d.cull), double(d.blend), double(d.depthTest), double(d.depthWrite),
                                 double(d.colorWrite), double(d.depthOnly), d.depthBiasConstant, d.depthBiasSlope, double(d.colorFormat), double(d.sampleCount), double(d.colorAttachmentCount),
                                 double(d.vertexPerInstance), double(d.depthEqualOnly), double(d.depthAlwaysWrite)});
        for (int i = 0; i < d.attrCount; ++i) add(uint64_t(d.attrs[i].location) << 40 | uint64_t(d.attrs[i].format) << 32 | uint64_t(d.attrs[i].offset));
        for (int i = 1; i < d.colorAttachmentCount; ++i) add(uint64_t(d.additionalColorFormats[i - 1]));
        word(d.label);
        return {good() ? ++made : 0};
    }
    void destroyPipeline(nemi::gfx::PipelineHandle p) override { note("destroy pipeline", {double(p.id)}); }
    bool copyColor(nemi::gfx::TextureHandle a, nemi::gfx::TextureHandle b) override { return note("copy color", {double(a.id), double(b.id)}), good(); }
    bool copyColorDepth(nemi::gfx::TextureHandle a, nemi::gfx::TextureHandle b, nemi::gfx::TextureHandle c, nemi::gfx::TextureHandle d) override {
        return note("copy color depth", {double(a.id), double(b.id), double(c.id), double(d.id)}), good();
    }

    bool readTextureAsync(nemi::gfx::TextureHandle t, nemi::gfx::TextureReadbackDesc d, TextureReadFn to) override {
        note("read texture", {double(t.id), double(d.mipLevel), double(d.arrayLayer)});
        if (!good() || !textures.count(t.id)) return false;
        readings.push_back({std::move(to), textures[t.id].width, textures[t.id].height});
        return true;
    }
    nemi::gfx::ComputeHandle createCompute(const nemi::gfx::ComputeDesc& d) override { return note("create compute", {double(d.localSizeX), double(d.localSizeY)}), word(d.label), nemi::gfx::ComputeHandle{good() ? ++made : 0}; }
    void destroyCompute(nemi::gfx::ComputeHandle c) override { note("destroy compute", {double(c.id)}); }
    bool beginCompute(nemi::gfx::ComputeHandle c) override { return note("begin compute", {double(c.id)}), good(); }
    void setComputeBuffer(int s, nemi::gfx::BufferHandle b) override { note("compute buffer", {double(s), double(b.id)}); }
    void setComputeTexture(int s, nemi::gfx::TextureHandle t) override { note("compute texture", {double(s), double(t.id)}); }
    bool bindComputeStorageTexture(int s, nemi::gfx::TextureHandle t) override { return note("compute image", {double(s), double(t.id)}), good(); }
    void setComputeUniforms(const void* p, size_t n) override { note("compute uniforms"), bytes(p, n); }
    void dispatch(uint32_t x, uint32_t y) override { note("dispatch", {double(x), double(y)}); }
    bool dispatchChecked(uint32_t x, uint32_t y) override { return note("dispatch checked", {double(x), double(y)}), good(); }
    void endCompute() override { note("end compute"); }
    bool computeDispatchSucceeded() const override { return true; }

    bool beginGpuScope(uint64_t tag) override { return scopes ? (note("begin scope", {double(tag)}), true) : false; }
    void endGpuScope() override { note("end scope"); }
    std::vector<GpuTiming> takeGpuScopeTimings() override { return std::move(times); }
    void beginFrame(int, int) override {}
    void endFrame() override {}
    void beginPass(const nemi::gfx::PassDesc& d) override {
        note("begin pass", {double(d.colorTarget.id), double(d.depthTarget.id), d.clearColor[0], d.clearColor[1], d.clearColor[2], d.clearColor[3], double(d.clearColorEnabled), double(d.clearDepthEnabled), d.clearDepth,
                            double(d.requireLinkedPrograms)});
    }
    bool beginRenderTargets(const nemi::gfx::RenderTargetPassDesc& d) override {
        note("begin targets", {double(d.colorCount), d.clearDepth, double(d.requireLinkedPrograms)});
        for (int i = -1; i < d.colorCount; ++i) {
            const auto& a = i < 0 ? d.depth : d.colors[size_t(i)];
            note("target", {double(a.texture.id), double(a.mipLevel), double(a.arrayLayer), double(a.clear), double(a.resolveTexture.id), double(a.resolveMipLevel), double(a.resolveArrayLayer)});
            if (i >= 0) bytes(a.clearColor, 16);
        }
        return good();
    }
    void endPass() override { note("end pass"); }
    void setViewport(const nemi::gfx::Rect& r) override { note("viewport", {double(r.x), double(r.y), double(r.w), double(r.h)}); }
    void setScissor(const nemi::gfx::Rect& r) override { note("scissor", {double(r.x), double(r.y), double(r.w), double(r.h)}); }
    void setPipeline(nemi::gfx::PipelineHandle p) override { note("pipeline", {double(p.id)}); }
    bool setPipelineChecked(nemi::gfx::PipelineHandle p) override { return note("pipeline checked", {double(p.id)}), good(); }
    void setVertexBuffer(nemi::gfx::BufferHandle b, size_t at) override { note("vertices", {double(b.id), double(at)}); }
    void setIndexBuffer(nemi::gfx::BufferHandle b, size_t at) override { note("indices", {double(b.id), double(at)}); }
    void setTexture(int s, nemi::gfx::TextureHandle t) override { note("texture", {double(s), double(t.id)}); }
    bool bindTextureView(int s, nemi::gfx::TextureViewHandle v, nemi::gfx::SamplerHandle p) override { return note("view", {double(s), double(v.id), double(p.id)}), good(); }
    void setUniforms(int s, const void* p, size_t n) override { note("uniforms", {double(s)}), bytes(p, n); }
    void draw(uint32_t n, uint32_t first) override { note("draw", {double(n), double(first)}); }
    void drawIndexed(uint32_t n, uint32_t first, int32_t base, uint32_t instances) override { note("draw indexed", {double(n), double(first), double(base), double(instances)}); }
    void drawIndexedCanonical(uint32_t n, uint32_t first, int32_t base, uint32_t instances) override { note("draw canonical", {double(n), double(first), double(base), double(instances)}); }
    bool drawIndexedChecked(uint32_t n, uint32_t first, int32_t base, uint32_t instances, bool canonical) override {
        return note("draw checked", {double(n), double(first), double(base), double(instances), double(canonical)}), good();
    }
    bool drawIndexedGpuIndirect(nemi::gfx::BufferHandle b, size_t at) override { return note("draw gpu", {double(b.id), double(at)}), good(); }
    bool drawIndexedIndirect(nemi::gfx::BufferHandle b, size_t at, uint32_t draws, uint32_t stride) override { return note("draw indirect", {double(b.id), double(at), double(draws), double(stride)}), good(); }
};
