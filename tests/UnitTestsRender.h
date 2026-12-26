#pragma once
// nemi_tests helpers: recording gfx devices for renderer tests (no GPU).
#include "UnitTests.h"
#include "engine/gfx/Gfx.h"
namespace entityfxtest {
// Records what the renderer submits: per draw the pipeline's blend / depth write and the per-instance block.
class RecordingDevice : public nemi::gfx::Device {
public:
    struct Draw { bool blend = false, depthWrite = true; std::vector<float> inst; uint32_t instances = 1; bool colorWrite = true; };
    size_t uniformLimit=4096;
    size_t maxUniformBytes() const override { return uniformLimit; }
    std::vector<Draw> draws;
    std::vector<nemi::gfx::PipelineDesc> pipes;
    const nemi::gfx::DeviceInfo& info() const override { return info_; }
    nemi::gfx::BufferHandle createBuffer(const nemi::gfx::BufferDesc&) override { return {++next_}; }
    void updateBuffer(nemi::gfx::BufferHandle, const void*, size_t, size_t) override {}
    void destroyBuffer(nemi::gfx::BufferHandle) override {}
    nemi::gfx::TextureHandle createTexture(const nemi::gfx::TextureDesc&) override { return {++next_}; }
    void updateTexture(nemi::gfx::TextureHandle, int, int, int, int, const void*, int) override {}
    void destroyTexture(nemi::gfx::TextureHandle) override {}
    nemi::gfx::ShaderHandle createShader(const nemi::gfx::ShaderDesc&) override { return {++next_}; }
    void destroyShader(nemi::gfx::ShaderHandle) override {}
    nemi::gfx::PipelineHandle createPipeline(const nemi::gfx::PipelineDesc& d) override { pipes.push_back(d); return {uint32_t(pipes.size())}; }
    void destroyPipeline(nemi::gfx::PipelineHandle) override {}
    const std::string& lastError() const override { return err_; }
    // Recording-only RHI; draw calls capture CPU state with no submitted GPU
    // work. Explicitly confirm the idle barrier required by Renderer3D.
    bool waitForResourceIdle() override { return true; }
    void beginFrame(int, int) override {}
    void endFrame() override {}
    void beginPass(const nemi::gfx::PassDesc&) override {}
    void endPass() override {}
    void setViewport(const nemi::gfx::Rect&) override {}
    void setScissor(const nemi::gfx::Rect&) override {}
    void setPipeline(nemi::gfx::PipelineHandle p) override { pipe_ = p.id; }
    void setVertexBuffer(nemi::gfx::BufferHandle, size_t) override {}
    void setIndexBuffer(nemi::gfx::BufferHandle, size_t) override {}
    void setTexture(int, nemi::gfx::TextureHandle) override {}
    void setUniforms(int slot, const void* d, size_t n) override {
        if (slot == 0) { const float* f = static_cast<const float*>(d); u0_.assign(f, f + n / sizeof(float)); }
    }
    void draw(uint32_t, uint32_t) override {}
    void drawIndexed(uint32_t, uint32_t, int32_t, uint32_t instances) override {
        if (pipe_ == 0 || pipe_ > pipes.size()) return;
        const auto& p = pipes[pipe_ - 1];
        const std::string label = p.label ? p.label : "";
        if (p.depthOnly || (label != "model" && label != "model depth")) return;   // model passes on the scene target only
        draws.push_back({p.blend != nemi::gfx::BlendMode::Opaque, p.depthWrite, u0_, instances, p.colorWrite});
    }
private:
    nemi::gfx::DeviceInfo info_;
    std::string err_;
    uint32_t next_ = 0, pipe_ = 0;
    std::vector<float> u0_;
};
} // namespace entityfxtest
namespace fogfaulttest {
struct Device : entityfxtest::RecordingDevice {
    size_t shaderAttempts=0,pipelineAttempts=0,bufferAttempts=0,textureAttempts=0,textureUpdates=0;
    size_t failShader=0,failPipeline=0,failBuffer=0,failTexture=0,failTextureUpdate=0;
    size_t destroyedShaders=0,destroyedPipelines=0,destroyedBuffers=0,destroyedTextures=0;
    unsigned idleRequests=0;
    bool idleAllowed=true;
    gfx::ShaderHandle createShader(const gfx::ShaderDesc& desc) override {
        if(++shaderAttempts==failShader)return {};
        return entityfxtest::RecordingDevice::createShader(desc);
    }
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc& desc) override {
        if(++pipelineAttempts==failPipeline)return {};
        return entityfxtest::RecordingDevice::createPipeline(desc);
    }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc& desc) override {
        if(++bufferAttempts==failBuffer)return {};
        return entityfxtest::RecordingDevice::createBuffer(desc);
    }
    gfx::TextureHandle createTexture(const gfx::TextureDesc& desc) override {
        if(++textureAttempts==failTexture)return {};
        return entityfxtest::RecordingDevice::createTexture(desc);
    }
    void updateTexture(gfx::TextureHandle tex,int x,int y,int w,int h,const void* pixels,int pitch) override {
        if(++textureUpdates==failTextureUpdate)
            throw std::runtime_error("injected texture update failure");
        entityfxtest::RecordingDevice::updateTexture(tex,x,y,w,h,pixels,pitch);
    }
    void destroyShader(gfx::ShaderHandle h) override {
        if(h.valid())++destroyedShaders;
        entityfxtest::RecordingDevice::destroyShader(h);
    }
    void destroyPipeline(gfx::PipelineHandle h) override {
        if(h.valid())++destroyedPipelines;
        entityfxtest::RecordingDevice::destroyPipeline(h);
    }
    void destroyBuffer(gfx::BufferHandle h) override {
        if(h.valid())++destroyedBuffers;
        entityfxtest::RecordingDevice::destroyBuffer(h);
    }
    void destroyTexture(gfx::TextureHandle h) override {
        if(h.valid())++destroyedTextures;
        entityfxtest::RecordingDevice::destroyTexture(h);
    }
    bool waitForResourceIdle() override {++idleRequests;return idleAllowed;}
};
}
