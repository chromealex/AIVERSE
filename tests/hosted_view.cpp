// platform::HostedView (the editor hosting the game client, apps/editor/ClientHost.h): while set, window /
// content queries answer for the hosted view, requestQuit is recorded, "engine/..." maps to the engine
// assets; clearing it restores the app's. Its own executable: the platform layer (aiverse_runtime) owns main().
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include "engine/platform/Platform.h"
#include "engine/pack/PackWriter.h"
#include "engine/ui/TouchControls.h"
#ifdef AIVERSE_TEST_HOSTED_CLIENT
#include "apps/client/HostedClient.h"
#include "apps/editor/ClientHost.h"
#include <type_traits>
#include <stdexcept>
#include <vector>
#include <utility>
#include "imgui.h"
class HostedFakeDevice final : public aiverse::gfx::Device {
public:
    std::vector<std::pair<int, int>> created;
    int alive = 0;
    aiverse::gfx::DeviceInfo info_;
    std::string err_;
    const aiverse::gfx::DeviceInfo& info() const override { return info_; }
    aiverse::gfx::BufferHandle createBuffer(const aiverse::gfx::BufferDesc&) override { return {1}; }
    void updateBuffer(aiverse::gfx::BufferHandle, const void*, size_t, size_t) override {}
    void destroyBuffer(aiverse::gfx::BufferHandle) override {}
    aiverse::gfx::TextureHandle createTexture(const aiverse::gfx::TextureDesc& d) override { created.push_back({d.width, d.height}); ++alive; return {uint32_t(created.size())}; }
    void updateTexture(aiverse::gfx::TextureHandle, int, int, int, int, const void*, int) override {}
    void destroyTexture(aiverse::gfx::TextureHandle) override { --alive; }
    aiverse::gfx::ShaderHandle createShader(const aiverse::gfx::ShaderDesc&) override { return {1}; }
    void destroyShader(aiverse::gfx::ShaderHandle) override {}
    aiverse::gfx::PipelineHandle createPipeline(const aiverse::gfx::PipelineDesc&) override { return {1}; }
    void destroyPipeline(aiverse::gfx::PipelineHandle) override {}
    const std::string& lastError() const override { return err_; }
    // The fake device executes all commands synchronously and queues no GPU
    // work, so every submitted operation is already idle on return.
    bool waitForResourceIdle() override { return true; }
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
static_assert(std::is_same_v<aiverse::client::HostedClient, aiverse::editor::ClientHost>);
#endif

using namespace aiverse;

static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FAILED %s:%d: %s\n", __FILE__, __LINE__, #c); ++g_failed; } } while (0)

// On-screen controls (engine/ui/TouchControls.h) on the hosted phone: stick, buttons, pedals, dragging to look.
static void touchControls() {
    namespace in = lib::gameplay::inputflow;
    // Only the touches count: a virtual machine can show its mouse as a joystick whose axes never rest at zero.
    platform::detail::setGamepadBackend([](platform::GamepadState (&)[platform::kMaxGamepads]) {});
    in::InputFlow flow;
    for (const char* name : {"Fire", "Aim"}) flow.defineAction({name, in::ValueType::Boolean});
    for (const char* name : {"MoveX", "MoveY", "LookX"}) flow.defineAction({name, in::ValueType::Axis1D});
    in::MappingContext game{"Game"};
    game.bind("Fire", {in::Device::MouseButton, 0});
    game.bind("Aim", {in::Device::MouseButton, 1});
    game.bind("MoveX", {in::Device::GamepadAxis, int(platform::PadAxis::LX)});
    game.bind("MoveY", {in::Device::GamepadAxis, int(platform::PadAxis::LY)});
    game.bind("LookX", {in::Device::MouseAxis, 0});
    CHECK(flow.registerContext(game) && flow.activateContext("Game"));
    platform::InputFlowAdapter input(flow);
    ui::TouchControls touch;
    touch.configure(Json::parse("{\"show\": \"never\"}"));
    CHECK(!touch.active());
    touch.configure(Json::parse("{\"lookSpeed\": 2}"));
    CHECK(touch.active());   // the hosted view is a touch device
    const std::vector<ui::TouchControlButton> buttons{{.action = "Fire", .label = "Fire", .x = -60, .y = -60, .radius = 30, .look = true},
                                                      {.action = "Aim", .label = "Aim", .x = -60, .y = -160, .radius = 30, .toggle = true},
                                                      {.action = "", .label = "Gas", .x = -60, .y = -260, .radius = 30, .throttle = 1}};
    touch.setButtons(buttons, false, input);
    const float w = platform::windowWidth(), h = platform::windowHeight(), k = touch.scale();
    const auto finger = [&](platform::EventType type, int64_t id, float x, float y) {
        platform::Event e; e.type = type; e.touchId = id; e.x = x; e.y = y;
        CHECK(touch.event(e));
    };
    const auto step = [&] { touch.apply(flow, input, 0.016f); input.pollGamepads(); flow.update(0.016f); };
    using E = platform::EventType;
    // The stick floats to the finger; up is forward (gamepad Y points down).
    finger(E::TouchBegin, 1, 80, h - 200); step();
    finger(E::TouchMove, 1, 80, h - 200 - 62 * k); step();
    CHECK(flow.state("MoveY")->value.x < -0.95f && std::abs(flow.state("MoveX")->value.x) < 0.05f);
    // Fire with a second finger and look with the same one; the stick keeps its value.
    finger(E::TouchBegin, 2, w - 60 * k, h - 60 * k); step();
    CHECK(flow.state("Fire")->active);
    finger(E::TouchMove, 2, w - 60 * k - 10, h - 60 * k); step();
    CHECK(flow.state("Fire")->active && std::abs(flow.state("LookX")->value.x + 20) < 0.01f && flow.state("MoveY")->value.x < -0.95f);
    finger(E::TouchEnd, 2, w - 60 * k - 10, h - 60 * k); step();
    CHECK(!flow.state("Fire")->active);
    finger(E::TouchEnd, 1, 80, h - 200); step();
    CHECK(std::abs(flow.state("MoveY")->value.x) < 0.01f);
    // A tap that begins and ends between two frames still presses for one frame.
    finger(E::TouchBegin, 3, w - 60 * k, h - 60 * k); finger(E::TouchEnd, 3, w - 60 * k, h - 60 * k); step();
    CHECK(flow.state("Fire")->active);
    step();
    CHECK(!flow.state("Fire")->active);
    // A toggle stays on until the next tap, a pedal drives the move axis, another set of buttons releases everything.
    finger(E::TouchBegin, 4, w - 60 * k, h - 160 * k); step(); finger(E::TouchEnd, 4, w - 60 * k, h - 160 * k); step();
    CHECK(flow.state("Aim")->active);
    finger(E::TouchBegin, 5, w - 60 * k, h - 260 * k); step();
    CHECK(flow.state("MoveY")->value.x < -0.95f);
    touch.setButtons({}, false, input); step();
    CHECK(!flow.state("Aim")->active && std::abs(flow.state("MoveY")->value.x) < 0.01f);
    // A finger that was down before (loading screen, other buttons) counts from its next move.
    finger(E::TouchMove, 6, 80, h - 200); step();
    finger(E::TouchMove, 6, 80 + 62 * k, h - 200); step();
    CHECK(flow.state("MoveX")->value.x > 0.95f);
    touch.cancel(input); step();
    CHECK(std::abs(flow.state("MoveX")->value.x) < 0.01f);
    platform::detail::setGamepadBackend(nullptr);
}

int aiverseMain(int, char**) {
#ifdef AIVERSE_TEST_HOSTED_CLIENT
    // Both shells share the same implementation. A stopped host must ignore
    // queued focus/input/frame callbacks without a graphics device or client.
    {
        client::HostedClient host;
        platform::Event event; event.type=platform::EventType::KeyDown;
        event.key=platform::Key::Space;
        host.place(0,0,1,true);
        host.event(event);
        host.suspendInput();
        host.frame(0.016,{}, {},800,600,800,600,false,{});
        host.stop();
        CHECK(!host.active() && !host.loading() && !host.inMatch());
        CHECK(host.simulation()==nullptr && !host.capturing());
        CHECK(!host.canControl() && !host.canStep() && !host.paused());
        CHECK(!host.setPaused(true) && !host.stepOnce());
        CHECK(host.canShutdown());
        CHECK(host.pendingRetiredClients()==0);
        CHECK(host.collectGpuRetirements()==0 && host.drainAfterGpuIdle()==0);
    }
    // Archive clients before the first init step; no real GPU or game
    // assets needed. The normal idle drain restores both caller contexts.
    {
        HostedFakeDevice device,otherDevice;
        client::HostedClient host;
        platform::HostedView outer;
        auto* previousView=platform::hostedView();
        auto* previousImgui=ImGui::GetCurrentContext();
        auto* outerImgui=ImGui::CreateContext();
        ImGui::SetCurrentContext(outerImgui);
        platform::setHostedView(&outer);
        host.start(device,"game","assets");
        host.stop();
        host.start(device,"game2","assets");
        host.stop();
        CHECK(host.pendingRetiredClients()==2 && host.canShutdown());
        CHECK(host.retirementDiagnostics().pending==2 && host.retirementDiagnostics().staleEpoch==0);
        bool refused=false;
        try { host.start(otherDevice,"foreign","assets"); }
        catch(const std::logic_error&) { refused=true; }
        CHECK(refused && host.pendingRetiredClients()==2);
        CHECK(host.drainAfterGpuIdle()==2 && host.pendingRetiredClients()==0);
        CHECK(platform::hostedView()==&outer && ImGui::GetCurrentContext()==outerImgui);
        CHECK(host.drainAfterGpuIdle()==0);
        host.start(otherDevice,"new","assets");
        host.stop();
        CHECK(host.drainAfterGpuIdle()==1);
        {
            render::RenderDeviceLifetime first(device),second(device);
            host.start(device,"epoch1","assets",first.lease());
            host.stop();
            bool epochRefused=false;
            try { host.start(device,"epoch2","assets",second.lease()); }
            catch(const std::logic_error&) { epochRefused=true; }
            CHECK(epochRefused && host.pendingRetiredClients()==1);
            CHECK(host.drainAfterGpuIdle()==1);
            host.start(device,"epoch2","assets",second.lease());
            host.stop();
            CHECK(host.drainAfterGpuIdle()==1);
        }
        CHECK(platform::hostedView()==&outer && ImGui::GetCurrentContext()==outerImgui);
        platform::setHostedView(previousView);
        ImGui::DestroyContext(outerImgui);
        ImGui::SetCurrentContext(previousImgui);
    }
#endif
    namespace fs = std::filesystem;
    const fs::path root = fs::temp_directory_path() / "aiverse_hosted_view_test";
    std::error_code ec;
    fs::remove_all(root, ec);
    fs::create_directories(root / "game", ec);
    fs::create_directories(root / "assets" / "ui", ec);
    { std::ofstream(root / "game" / "game.json") << "{\"name\": \"hosted\"}"; }
    { std::ofstream(root / "assets" / "ui" / "x.rml") << "engine asset"; }
    const float w0 = platform::windowWidth();
    const int fb0 = platform::framebufferWidth();
    platform::HostedView v;
    v.width = 375; v.height = 667; v.fbWidth = 750; v.fbHeight = 1334; v.scale = 2; v.touch = true;
    v.safe.top = 20;
    v.contentRoot = (root / "game").string();
    v.engineAssets = (root / "assets").string();
    platform::setHostedView(&v);
    CHECK(platform::windowWidth() == 375 && platform::windowHeight() == 667);
    CHECK(platform::framebufferWidth() == 750 && platform::framebufferHeight() == 1334 && platform::dpiScale() == 2);
    CHECK(platform::isTouchDevice() && platform::safeAreaInsets().top == 20 && !platform::isFullscreen());
    CHECK(platform::contentRoot() == v.contentRoot);
    std::string text;
    CHECK(platform::readContentFile("game.json", text) && text.find("hosted") != std::string::npos);
    CHECK(platform::readContentFile("engine/ui/x.rml", text) && text == "engine asset");
    platform::requestQuit();
    CHECK(v.quitRequested);
    touchControls();
    platform::setHostedView(nullptr);
    CHECK(platform::hostedView() == nullptr && platform::windowWidth() == w0 && platform::framebufferWidth() == fb0);
    CHECK(!platform::readContentFile("engine/ui/x.rml", text));
    // An exported actor or voxel game: the client reads game.json before run() and names project files by full path;
    // both are in content.rpak.
    fs::create_directories(root / "export", ec);
    pack::PackWriter packed;
    CHECK(packed.addData("game.json", "{\"module\": \"actor\"}") && packed.addData("maps/a.json", "map"));
    CHECK(packed.write((root / "export" / "content.rpak").string(), {}));
    setenv("AIVERSE_CONTENT", (root / "export").string().c_str(), 1);
    platform::resolveContentRoot();
    CHECK(platform::contentRoot() == (root / "export").string());
    CHECK(platform::readContentFile("game.json", text) && text.find("actor") != std::string::npos);
    CHECK(platform::readContentFile(platform::contentRoot() + "/maps/a.json", text) && text == "map");
    CHECK(!platform::readContentFile(platform::contentRoot() + "/maps/b.json", text));
    fs::remove_all(root, ec);
    std::printf(g_failed ? "hosted view: %d FAILED\n" : "hosted view: all passed\n", g_failed);
    return g_failed ? 1 : 0;
}
