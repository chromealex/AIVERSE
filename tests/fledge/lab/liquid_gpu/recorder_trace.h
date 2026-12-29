// A graphics device that writes down every call into a sum and sometimes refuses one: old and new code are equal if the sums are.
#pragma once
#include "engine/gfx/Gfx.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>

namespace {

namespace gfx = nemi::gfx;

uint64_t state = 0x1234567;
uint32_t random(uint32_t below) {
    state ^= state << 13, state ^= state >> 7, state ^= state << 17;
    return uint32_t((state >> 20) % below);
}
float part() { return float(random(4097)) / 4096.0f; }
float around(float size) { return part() * 2 * size - size; }

uint32_t digest = 2166136261u;
void add(const void* data, size_t size) {
    const auto* p = static_cast<const uint8_t*>(data);
    for (size_t i = 0; i < size; ++i) digest = (digest ^ p[i]) * 16777619u;
}
void add(uint64_t v) { add(&v, 8); }
bool trace = std::getenv("TRACE") != nullptr;
void add(const char* s) { if (trace) std::fprintf(stderr, "%08x %.40s\n", digest, s ? s : "-"); add(s ? s : "-", s ? std::strlen(s) : 1); }

struct Recorder : gfx::Device {
    gfx::DeviceInfo about;
    std::string error;
    uint32_t next = 100, refuses = 0;   // one call of so many; 0 = never
    uint64_t fence = 1, done = 0, gone = 0;
    bool compute = true, reads = true, small = true, healthy = true;
    std::map<uint32_t, gfx::BufferInfo> buffers;
    std::map<uint32_t, gfx::TextureInfo> pictures;
    bool draws = true, images = true;
    gfx::TextureInfo depth;          // of picture 7
    gfx::TextureTableCaps tables{true, 4096, "no tables"};

    bool accepts() {
        if (!refuses || random(refuses)) return true;
        error = "refused " + std::to_string(++next);
        return false;
    }
    const gfx::DeviceInfo& info() const override { return about; }
    const std::string& lastError() const override { return error; }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc& d) override {
        add("buffer"), add(uint64_t(d.type)), add(uint64_t(d.usage)), add(d.size), add(d.snapshotUpdates), add(d.label);
        if (!accepts()) return {};
        buffers[++next] = {d.size, 1, true};
        return {next};
    }
    bool write(const char* name, gfx::BufferHandle h, const void* data, size_t size, size_t offset, bool may) {
        add(name), add(h.id), add(size), add(offset), add(data, size);
        if (buffers.at(h.id).logicalBytes < offset + size) std::printf("A write past the end of a buffer\n"), std::abort();
        return !may || accepts();
    }
    void show(const void* d, size_t n) { if (trace) { std::fprintf(stderr, "bytes %zu:", n); for (size_t i = 0; i < n / 4 && i < 80; ++i) std::fprintf(stderr, " %x", ((const uint32_t*)d)[i]); std::fprintf(stderr, "\n"); } }
    void updateBuffer(gfx::BufferHandle h, const void* data, size_t size, size_t offset) override { show(data, size); write("write", h, data, size, offset, false); }
    bool updateSharedBufferChecked(gfx::BufferHandle h, const void* data, size_t size, size_t offset) override {
        return write("shared", h, data, size, offset, true);
    }
    bool updateStorageBufferChecked(gfx::BufferHandle h, const void* data, size_t size, size_t offset) override {
        return write("checked", h, data, size, offset, true);
    }
    // The order in which several go at once was never fixed.
    void destroyBuffer(gfx::BufferHandle h) override { gone += 1000003ull * h.id, buffers.erase(h.id); }
    bool bufferInfo(gfx::BufferHandle h, gfx::BufferInfo& out) const override {
        const auto it = buffers.find(h.id);
        if (it == buffers.end()) return false;
        out = it->second;
        return true;
    }
    gfx::TextureHandle createTexture(const gfx::TextureDesc& d) override {
        add("picture"), add(uint64_t(d.width)), add(uint64_t(d.height)), add(uint64_t(d.format)), add(uint64_t(d.filter)), add(d.storage), add(d.label);
        if (d.data) add(d.data, 4);
        if (!accepts()) return {};
        pictures[++next] = {d.width, d.height, d.format};
        return {next};
    }
    void updateTexture(gfx::TextureHandle, int, int, int, int, const void*, int) override {}
    void destroyTexture(gfx::TextureHandle h) override { add("picture gone"), add(h.id), pictures.erase(h.id); }
    bool textureInfo(gfx::TextureHandle h, gfx::TextureInfo& out) const override {
        if (h.id == 7) { out = depth; return true; }
        const auto it = pictures.find(h.id);
        if (it == pictures.end()) return false;
        out = it->second;
        return true;
    }
    bool supportsCompute() const override { return compute; }
    bool supportsStorageUniformCompute(uint32_t) const override { return true; }
    bool supportsGlesComputeResources(uint32_t, uint32_t) const override { return small; }
    bool supportsComputeGeometryRead() const override { return reads; }
    bool computeGeometryReadable(gfx::BufferHandle h) const override { return buffers.count(h.id) != 0; }
    gfx::ComputeHandle createCompute(const gfx::ComputeDesc& d) override {
        add("kernel"), add(d.label), add(uint64_t(d.vulkanLayout)), add(d.textureTableCapacity);
        add(d.glsl && *d.glsl), add(d.msl && *d.msl);
        if (!accepts()) return {};
        return {++next};
    }
    void destroyCompute(gfx::ComputeHandle h) override { add("kernel gone"), add(h.id); }
    bool beginCompute(gfx::ComputeHandle h) override { add("begin"), add(h.id); return accepts(); }
    void setComputeBuffer(int slot, gfx::BufferHandle h) override { add("set buffer"), add(uint64_t(slot)), add(h.id); }
    bool bindComputeGeometryRead(int slot, gfx::BufferHandle h, bool current) override {
        add("read"), add(uint64_t(slot)), add(h.id), add(current);
        return accepts();
    }
    void setComputeTexture(int slot, gfx::TextureHandle h) override { add("set picture"), add(uint64_t(slot)), add(h.id); }
    bool bindComputeStorageTexture(int slot, gfx::TextureHandle h) override { add("into"), add(uint64_t(slot)), add(h.id); return accepts(); }
    void setComputeUniforms(const void* data, size_t size) override { show(data, size); add("numbers"), add(size), add(data, size); }
    bool dispatchChecked(uint32_t x, uint32_t y) override { add("run"), add(x), add(y); return accepts(); }
    void endCompute() override { add("end"); }
    gfx::TextureTableCaps textureTableCaps() const override { return tables; }
    bool bindComputeTextureTable(gfx::TextureTableHandle h) override { add("table"), add(h.id); return accepts(); }
    bool bindComputeAccel(int slot, gfx::AccelerationStructureHandle h) override { add("scene"), add(uint64_t(slot)), add(h.id); return accepts(); }
    bool useComputeBuffers(const gfx::BufferHandle* list, uint32_t count) override { add("use"), add(list, 4 * size_t(count)); return accepts(); }
    bool supportsGpuAuthoredIndirectDraw() const override { return draws; }
    bool supportsStorageTexture(gfx::PixelFormat, gfx::TextureDimension) const override { return images; }
    void dispatch(uint32_t x, uint32_t y) override { add("go"), add(x), add(y); }
    bool gpuHealthy() const override { return healthy; }
    uint64_t frameSerial() const override { return fence; }
    uint64_t gpuSubmissionFence() const override { return fence; }
    uint64_t gpuCompletedFence() const override { return done; }

    gfx::ShaderHandle createShader(const gfx::ShaderDesc&) override { return {++next}; }
    void destroyShader(gfx::ShaderHandle h) override { add("shader gone"), add(h.id); }
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc&) override { return {++next}; }
    void destroyPipeline(gfx::PipelineHandle h) override { add("pipeline gone"), add(h.id); }
    void beginFrame(int, int) override {}
    void endFrame() override {}
    void beginPass(const gfx::PassDesc&) override {}
    void endPass() override {}
    void setViewport(const gfx::Rect&) override {}
    void setScissor(const gfx::Rect&) override {}
    void setPipeline(gfx::PipelineHandle) override {}
    void setVertexBuffer(gfx::BufferHandle, size_t) override {}
    void setIndexBuffer(gfx::BufferHandle, size_t) override {}
    void setTexture(int, gfx::TextureHandle) override {}
    void setUniforms(int, const void*, size_t) override {}
    void draw(uint32_t, uint32_t) override {}
    void drawIndexed(uint32_t, uint32_t, int32_t, uint32_t) override {}

    void next_frame() {
        ++fence;
        if (random(3)) done = fence - 1 - random(uint32_t(std::min<uint64_t>(fence - done, 3)));
        add(gone);
    }
};

} // namespace
