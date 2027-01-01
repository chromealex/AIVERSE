// The user interface without a window or a graphics card, for tests of documents
#pragma once
#include <string>
#include "engine/ui/UiLayer.h"

struct NoDevice final : nemi::gfx::Device {
    nemi::gfx::DeviceInfo info_;
    std::string err_;
    const nemi::gfx::DeviceInfo& info() const override { return info_; }
    nemi::gfx::BufferHandle createBuffer(const nemi::gfx::BufferDesc&) override { return {}; }
    void updateBuffer(nemi::gfx::BufferHandle, const void*, size_t, size_t) override {}
    void destroyBuffer(nemi::gfx::BufferHandle) override {}
    nemi::gfx::TextureHandle createTexture(const nemi::gfx::TextureDesc&) override { return {1}; }
    void updateTexture(nemi::gfx::TextureHandle, int, int, int, int, const void*, int) override {}
    void destroyTexture(nemi::gfx::TextureHandle) override {}
    nemi::gfx::ShaderHandle createShader(const nemi::gfx::ShaderDesc&) override { return {1}; }
    void destroyShader(nemi::gfx::ShaderHandle) override {}
    nemi::gfx::PipelineHandle createPipeline(const nemi::gfx::PipelineDesc&) override { return {1}; }
    void destroyPipeline(nemi::gfx::PipelineHandle) override {}
    const std::string& lastError() const override { return err_; }
    void beginFrame(int, int) override {}
    void endFrame() override {}
    void beginPass(const nemi::gfx::PassDesc&) override {}
    void endPass() override {}
    void setViewport(const nemi::gfx::Rect&) override {}
    void setScissor(const nemi::gfx::Rect&) override {}
    void setPipeline(nemi::gfx::PipelineHandle) override {}
    void setVertexBuffer(nemi::gfx::BufferHandle, size_t) override {}
    void setIndexBuffer(nemi::gfx::BufferHandle, size_t) override {}
    void setTexture(int, nemi::gfx::TextureHandle) override {}
    void setUniforms(int, const void*, size_t) override {}
    void draw(uint32_t, uint32_t) override {}
    void drawIndexed(uint32_t, uint32_t, int32_t, uint32_t) override {}
};
namespace nemi::platform {
int framebufferWidth() { return 1920; }
int framebufferHeight() { return 1080; }
float dpiScale() { return 1; }
bool isTouchDevice() { return false; }
bool readContentFile(const std::string&, std::string&) { return false; }
std::string clipboardText() { return {}; }
void setClipboardText(const std::string&) {}
void startTextInput(const TextInputArea&) {}
void stopTextInput() {}
bool textInputActive() { return false; }
}
