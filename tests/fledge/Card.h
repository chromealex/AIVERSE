// A graphics card that only writes down what it is told, and fails when it is asked to: for tests of what goes to the card.
#pragma once
#include "People.h"
#include "engine/gfx/Gfx.h"
#include <cstring>
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace people_tests {
using namespace nemi;
class Card : public gfx::Device {
public:
    gfx::DeviceInfo about{};
    std::string error;
    uint32_t next = 1;
    uint64_t frame = 1;
    int fails = -1; // how many calls that can fail go well before one does not
    bool healthy = true, writes = true;
    struct Buffer {
        std::string label;
        std::vector<unsigned char> bytes;
    };
    std::map<uint32_t, Buffer> buffers;
    std::map<uint32_t, std::string> things; // all the others
    Digest seen;
    int draws = 0, kernels = 0, strange = 0;
    std::function<void(std::vector<uint8_t>)> pixel;
    std::function<void(bool, float)> depth;

    bool well() { return fails < 0 || fails-- != 0; }
    void note(const void* p, size_t n) {
        if (writes) seen.h = fnv1a64(static_cast<const uint8_t*>(p), n, seen.h), seen.add(int(n));
    }
    void note(const Buffer& b) { note(b.label.data(), b.label.size()), note(b.bytes.data(), b.bytes.size()); }
    uint32_t make(const char* label) {
        if (!well()) return 0;
        things[next] = label;
        return next++;
    }
    const gfx::DeviceInfo& info() const override { return about; }
    const std::string& lastError() const override { return error; }
    bool gpuHealthy() const override { return healthy; }
    bool supportsCompute() const override { return true; }
    uint64_t frameSerial() const override { return frame; }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc& d) override {
        if (!well()) return {};
        auto& b = buffers[next];
        b.label = d.label ? d.label : "", b.bytes.resize(d.size);
        if (d.data) std::memcpy(b.bytes.data(), d.data, d.size);
        return {next++};
    }
    void updateBuffer(gfx::BufferHandle, const void*, size_t, size_t = 0) override {}
    void destroyBuffer(gfx::BufferHandle h) override { strange += !buffers.erase(h.id); }
    gfx::TextureHandle createTexture(const gfx::TextureDesc& d) override {
        for (int x : {d.width, d.height, int(d.format), int(d.renderTarget), int(d.filter), int(d.mipmaps), d.sampleCount}) seen.add(x);
        return {make(d.label)};
    }
    void updateTexture(gfx::TextureHandle, int, int, int, int, const void*, int) override {}
    void destroyTexture(gfx::TextureHandle h) override { gone(h.id); }
    gfx::ShaderHandle createShader(const gfx::ShaderDesc& d) override {
        for (const char* t : {d.glslVertex, d.glslFragment, d.msl}) seen.add(std::string(t));
        seen.add(d.textureSlots), seen.add(d.uniformSlots);
        return {make(d.label)};
    }
    void destroyShader(gfx::ShaderHandle h) override { gone(h.id); }
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc& d) override {
        for (int x : {int(d.stride), int(d.primitive), int(d.cull), int(d.blend), int(d.depthTest), int(d.depthWrite), int(d.colorWrite), int(d.colorFormat),
                      d.sampleCount, d.attrCount}) seen.add(x);
        for (int i = 0; i < d.attrCount; ++i) seen.add(int(d.attrs[i].location)), seen.add(int(d.attrs[i].format)), seen.add(int(d.attrs[i].offset));
        return {make(d.label)};
    }
    void destroyPipeline(gfx::PipelineHandle h) override { gone(h.id); }
    gfx::ComputeHandle createCompute(const gfx::ComputeDesc& d) override {
        seen.add(std::string(d.msl));
        return {make(d.label)};
    }
    void destroyCompute(gfx::ComputeHandle h) override { gone(h.id); }
    void gone(uint32_t id) { seen.add(things.at(id)), things.erase(id); }

    uint32_t kernel = 0, pipeline = 0, vertices = 0, texture = 0;
    std::map<int, uint32_t> bound;
    std::map<int, std::vector<unsigned char>> uniforms;
    bool beginCompute(gfx::ComputeHandle h) override {
        bound.clear(), kernel = h.id;
        return well();
    }
    void setComputeBuffer(int slot, gfx::BufferHandle h) override { bound[slot] = h.id; }
    void setComputeUniforms(const void* p, size_t n) override { uniforms[9].assign((const unsigned char*)p, (const unsigned char*)p + n); }
    void dispatch(uint32_t x, uint32_t y = 1) override {
        if (!writes) return;
        ++kernels, seen.add(things.at(kernel)), seen.add(int(x)), seen.add(int(y)), note(uniforms[9].data(), uniforms[9].size());
        for (auto [slot, id] : bound) {
            seen.add(slot);
            if (buffers.count(id)) note(buffers[id]); else seen.add(int(id));
        }
    }
    void endCompute() override {}
    void beginFrame(int, int) override { ++frame; }
    void endFrame() override {}
    bool waitForResourceIdle() override { return well(); }
    void beginPass(const gfx::PassDesc& p) override {
        seen.add(things.at(p.colorTarget.id)), seen.add(things.at(p.depthTarget.id));
        for (float x : p.clearColor) seen.add(x);
        seen.add(int(p.clearColorEnabled)), seen.add(int(p.clearDepthEnabled)), seen.add(p.clearDepth);
    }
    void endPass() override { seen.add(77); }
    void setViewport(const gfx::Rect& r) override { seen.add(r.x), seen.add(r.y), seen.add(r.w), seen.add(r.h); }
    void setScissor(const gfx::Rect& r) override { seen.add(r.x), seen.add(r.y), seen.add(r.w), seen.add(r.h); }
    void setPipeline(gfx::PipelineHandle h) override { pipeline = h.id, texture = 0, uniforms.clear(); }
    void setVertexBuffer(gfx::BufferHandle h, size_t = 0) override { vertices = h.id; }
    void setIndexBuffer(gfx::BufferHandle, size_t = 0) override {}
    void setTexture(int, gfx::TextureHandle h) override { texture = h.id; }
    void setUniforms(int slot, const void* p, size_t n) override { uniforms[slot].assign((const unsigned char*)p, (const unsigned char*)p + n); }
    void draw(uint32_t n, uint32_t first = 0) override {
        if (!writes) return;
        ++draws, seen.add(things.at(pipeline)), seen.add(int(n)), seen.add(int(first)), seen.add(int(texture)), note(buffers.at(vertices));
        for (const auto& [slot, u] : uniforms) seen.add(slot), note(u.data(), u.size());
    }
    void drawIndexed(uint32_t, uint32_t = 0, int32_t = 0, uint32_t = 1) override {}
    bool readTexturePixelAsync(gfx::TextureHandle h, int x, int y, std::function<void(std::vector<uint8_t>)> done) override {
        seen.add(things.at(h.id)), seen.add(x), seen.add(y);
        if (!well()) return false;
        pixel = std::move(done);
        return true;
    }
    bool readTextureDepthPixelAsync(gfx::TextureHandle h, int x, int y, std::function<void(bool, float)> done) override {
        seen.add(things.at(h.id)), seen.add(x), seen.add(y);
        if (!well()) return false;
        depth = std::move(done);
        return true;
    }
};
} // namespace people_tests
