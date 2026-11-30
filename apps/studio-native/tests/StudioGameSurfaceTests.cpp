// Play / Stop / Play of the in-process game. Studio stops outside a GPU frame, so the stopped client gets no
// completion fence; it must still be released before the next client starts (each GameClient owns RmlUi,
// a process-wide singleton) instead of living on until Studio closes. No GPU or game assets needed.
#include "apps/studio-native/StudioGameSurface.h"
#include "tests/TestCheck.h"

namespace {
class IdleFakeDevice final : public aiverse::gfx::Device {
public:
    aiverse::gfx::DeviceInfo info_;
    std::string err_;
    const aiverse::gfx::DeviceInfo& info() const override { return info_; }
    aiverse::gfx::BufferHandle createBuffer(const aiverse::gfx::BufferDesc&) override { return {1}; }
    void updateBuffer(aiverse::gfx::BufferHandle, const void*, size_t, size_t) override {}
    void destroyBuffer(aiverse::gfx::BufferHandle) override {}
    aiverse::gfx::TextureHandle createTexture(const aiverse::gfx::TextureDesc&) override { return {1}; }
    void updateTexture(aiverse::gfx::TextureHandle, int, int, int, int, const void*, int) override {}
    void destroyTexture(aiverse::gfx::TextureHandle) override {}
    aiverse::gfx::ShaderHandle createShader(const aiverse::gfx::ShaderDesc&) override { return {1}; }
    void destroyShader(aiverse::gfx::ShaderHandle) override {}
    aiverse::gfx::PipelineHandle createPipeline(const aiverse::gfx::PipelineDesc&) override { return {1}; }
    void destroyPipeline(aiverse::gfx::PipelineHandle) override {}
    const std::string& lastError() const override { return err_; }
    // Synchronous fake: nothing is ever in flight, but it reports no completion fence, like a stop outside a frame.
    bool waitForResourceIdle() override { return true; }
    bool waitForSubmittedGpuWork() override { return true; }
    void beginFrame(int, int) override {}
    void endFrame() override {}
    void beginPass(const aiverse::gfx::PassDesc&) override {}
    void endPass() override {}
    void setViewport(const aiverse::gfx::Rect&) override {}
    void setScissor(const aiverse::gfx::Rect&) override {}
    void setPipeline(aiverse::gfx::PipelineHandle) override {}
    void setVertexBuffer(aiverse::gfx::BufferHandle, size_t) override {}
    void setIndexBuffer(aiverse::gfx::BufferHandle, size_t) override {}
    void setTexture(int, aiverse::gfx::TextureHandle) override {}
    void setUniforms(int, const void*, size_t) override {}
    void draw(uint32_t, uint32_t) override {}
    void drawIndexed(uint32_t, uint32_t, int32_t, uint32_t) override {}
};
}

int aiverseMain(int, char**) {
    using namespace aiverse::studio;
    StudioGameSurface game(std::make_unique<IdleFakeDevice>());
    StudioGameLaunch plan;
    plan.project = "game";
    game.start(plan, "assets");
    AIVERSE_TEST_CHECK(game.active() && game.retiredClients() == 0);
    game.stop();
    AIVERSE_TEST_CHECK(!game.active() && game.retiredClients() == 0);
    game.start(plan, "assets");
    game.control("restart"); // restarts without a Stop in between
    AIVERSE_TEST_CHECK(game.active() && game.retiredClients() == 0);
    game.stop();
    AIVERSE_TEST_CHECK(!game.active() && game.retiredClients() == 0);
    return 0;
}
