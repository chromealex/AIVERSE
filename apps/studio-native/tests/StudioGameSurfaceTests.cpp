// Play / Stop / Play of the in-process game. Studio stops outside a GPU frame, so the stopped client gets no
// completion fence; it must still be released before the next client starts (each GameClient owns RmlUi,
// a process-wide singleton) instead of living on until Studio closes. No GPU or game assets needed.
#include "apps/studio-native/StudioGameSurface.h"
#include "apps/studio-native/StudioMarkupDraft.h"
#include "tests/TestCheck.h"
#include "apps/client/HostBoot.h"
#include "engine/platform/EngineDir.h"
#include <filesystem>
#include <fstream>
#include <stdexcept>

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
    // Native browser draft validation and redaction use the real shared MARKUP model.
    const StudioMarkupFrame frame{{4,12,8,4},40,std::vector<std::uint8_t>(8*4*4,17)};
    auto request=aiverse::Json::parse(R"({"epoch":"4","serial":"12","strokes":[{"tool":"arrow","points":[[0,0],[1,1]]}],"comment":"Check secret","redactions":[[[0,0],[0.5,0.5]]],"terms":"secret"})");
    const auto draft=studioMarkupDraft(frame,request);
    AIVERSE_TEST_CHECK(draft.annotation.frame==frame.key&&draft.annotation.strokes.size()==1);
    auto text=aiverse::markup::agentClipboardText(draft.annotation,{frame.key,frame.tick,{}});
    AIVERSE_TEST_CHECK(text.has_value());
    AIVERSE_TEST_CHECK(aiverse::markup::scrubText(*text,draft.redactions.terms()).find("secret")==std::string::npos);
    auto image=aiverse::markup::attachmentImage(frame.key,frame.rgba,draft.annotation.strokes);
    AIVERSE_TEST_CHECK(image.has_value());
    aiverse::markup::applyRedactions(*image,draft.redactions.rects());
    AIVERSE_TEST_CHECK(image->rgba[0]==0&&image->rgba[3]==255&&frame.rgba[0]==17);
    const auto rejects=[&](const aiverse::Json& p) {
        try{(void)studioMarkupDraft(frame,p);}catch(const std::exception&){return true;}return false;
    };
    auto stale=request;stale.set("serial",aiverse::Json::string("13"));
    AIVERSE_TEST_CHECK(rejects(stale));
    auto empty=request;empty.set("comment",aiverse::Json::string(""));
    AIVERSE_TEST_CHECK(rejects(empty));
    // Per-mark notes reach the export and may stand in for a blank comment.
    auto noted=request;noted.set("comment",aiverse::Json::string(""));
    noted.set("strokes",aiverse::Json::parse(R"([{"tool":"arrow","points":[[0,0],[1,1]],"note":"Move secret tower"},{"tool":"rectangle","points":[[0.1,0.1],[0.4,0.4]]}])"));
    const auto notedDraft=studioMarkupDraft(frame,noted);
    AIVERSE_TEST_CHECK(notedDraft.annotation.strokes.size()==2&&notedDraft.annotation.strokes[0].note=="Move secret tower"&&notedDraft.annotation.strokes[1].note.empty());
    auto notedText=aiverse::markup::agentClipboardText(notedDraft.annotation,{frame.key,frame.tick,{}});
    AIVERSE_TEST_CHECK(notedText.has_value()&&notedText->find("note: Move secret tower")!=std::string::npos);
    AIVERSE_TEST_CHECK(aiverse::markup::scrubText(*notedText,notedDraft.redactions.terms()).find("secret")==std::string::npos);
    auto badNote=noted;badNote.set("strokes",aiverse::Json::parse(R"([{"tool":"arrow","points":[[0,0],[1,1]],"note":7}])"));
    AIVERSE_TEST_CHECK(rejects(badNote));
    auto ctrlNote=noted;ctrlNote.set("strokes",aiverse::Json::parse(R"([{"tool":"arrow","points":[[0,0],[1,1]],"note":"a\u0001b"}])"));
    AIVERSE_TEST_CHECK(rejects(ctrlNote));
    auto longNote=noted;longNote.set("strokes",aiverse::Json::parse(std::string(R"([{"tool":"arrow","points":[[0,0],[1,1]],"note":")")+std::string(513,'x')+R"("}])"));
    AIVERSE_TEST_CHECK(rejects(longNote));
    auto blankNote=noted;blankNote.set("strokes",aiverse::Json::parse(R"([{"tool":"arrow","points":[[0,0],[1,1]],"note":"   "}])"));
    AIVERSE_TEST_CHECK(rejects(blankNote));
    auto outside=request;outside.set("strokes",aiverse::Json::parse(R"([{"tool":"pen","points":[[0,0],[1.5,1]]}])"));
    AIVERSE_TEST_CHECK(rejects(outside));
    auto invalid=request;invalid.set("redactions",aiverse::Json::parse(R"([[[0,0],[0,1]]])"));
    AIVERSE_TEST_CHECK(rejects(invalid));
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
    // An actor project reads the engine texts from the folder Studio passes, which has the package layout
    // (lang/en.json, no "assets" level). A broken table proves the read: the loader names the file it could not parse.
    namespace fs = std::filesystem;
    const fs::path root = fs::temp_directory_path() / "aiverse-studio-actor-assets";
    fs::remove_all(root);
    const auto write = [&](const char* file, const char* text) {
        fs::create_directories((root / file).parent_path());
        std::ofstream(root / file) << text;
    };
    write("game/game.json", R"({"module":"actor","rules":"rules.json","maps":[{"file":"map.json"}]})");
    write("game/rules.json", R"({"actor":{"weapons":[{}]}})");
    write("game/map.json", R"({"players":[{"team":1}],"spawns":[[0,0,0]],"colliders":[{"id":1,"min":[-8,-1,-8],"max":[8,0,8]}]})");
    write("assets/lang/en.json", "{");
    std::string error;
    {
        IdleFakeDevice device;
        const auto actor = aiverse::client::HostedActorClient::open(device, (root / "game").string(), (root / "assets").string(), 0);
        try { actor->frame(64, 64, 64, 64, 0.0); } catch (const std::exception& e) { error = e.what(); }
    }
    fs::remove_all(root);
    AIVERSE_TEST_CHECK(error.find("engine/lang/en.json") != std::string::npos);
    // The standalone player finds the engine files in its own package when there is no engine folder around it.
    const fs::path player = aiverse::platform::hostExecutablePath(nullptr), packaged = player.parent_path() / "content/engine";
    fs::create_directories(packaged / "branding");
    aiverse::client::useEngineAssets("", player);
    AIVERSE_TEST_CHECK(fs::equivalent(aiverse::platform::engineAssetsDir(), packaged));
    return 0;
}
