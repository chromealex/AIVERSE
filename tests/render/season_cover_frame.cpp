// Native readbacks from the production terrain shader. Keep the two threshold
// fields fixed so a season change must reach the GPU through PHYSIS levels.
#include "engine/platform/Platform.h"
#include "engine/render/CameraPng.h"
#include "engine/render/RenderTargetPool.h"
#include "engine/view/game/GameTerrainRender.h"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <stdexcept>

using namespace aiverse;
using namespace aiverse::render;

namespace {
constexpr int W = 640, H = 360, N = 64;
void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}
using SeasonPixels = std::vector<uint8_t>;
int changes(const SeasonPixels& a, const SeasonPixels& b, int start) {
    int count = 0;
    for (int y = H/4; y < 3*H/4; ++y) {
        for (int x = start; x < start + W/4; ++x) {
            const size_t k = size_t(y*W + x)*4;
            int delta = 0;
            for (int c = 0; c < 3; ++c) delta += std::abs(int(a[k+c]) - b[k+c]);
            count += delta > 32;
        }
    }
    return count;
}
}

int aiverseMain(int, char**) {
    const auto folder = std::getenv("AIVERSE_SEASON_CAPTURE");
    if (!folder) return 77;
    std::filesystem::create_directories(folder);
    Renderer3D renderer;
    CameraRenderTargetPool targets;
    game::TerrainRenderer terrain;
    game::MapGrid grid;
    grid.init(N, N);
    grid.corner.assign((N+1)*(N+1), 0);
    for (int y = 0; y < N; ++y)
        for (int x = 0; x < N; ++x)
            grid.flags[grid.index(x,y)] = x < N/2 ? game::kCellGround : game::kCellWater;
    std::vector<game::GridFieldDef> defs(2);
    defs[0].id = "snow";
    defs[1].id = "ice";
    for (auto& field : defs) { field.min = 0; field.max = 1000; }
    std::vector<int32_t> threshold(N*N, 500);
    std::vector<game::FieldSceneLayer> layers = {
        {0, N, N, 1, 1, threshold.data(), 1}, {1, N, N, 1, 1, threshold.data(), 1}};
    game::SeasonSurface surface;
    surface.width = surface.height = 1;
    surface.cellSize = N;
    std::array<SeasonPixels, 4> frames;
    const char* names[] = {"bare", "snow", "frozen", "thaw"};
    gfx::Device* device = nullptr;
    int submitted = 0, captured = 0, ticks = 0;
    bool failed = false, done = false;
    platform::AppConfig app;
    app.title = "Seasonal terrain";
    app.width = W;
    app.height = H;
    platform::AppCallbacks callbacks;
    callbacks.init = [&](gfx::Device& gpu) {
        device = &gpu;
        try {
            check(renderer.init(gpu) && targets.init(gpu), "renderer init");
            renderer.setShadowQuality(ShadowQuality::Off);
            renderer.lighting.fogDensity = 0;
            check(targets.acquire(1, W, H), "render target");
            terrain.init(gpu, game::Rules{}, [](const std::string& path, std::string& text) {
                if (path != "game.json") return false;
                text = R"({"terrain":{"cover":{"field":"snow","level":"physis",
                    "ice":{"field":"ice","level":"physis","top":0.2}}}})";
                return true;
            }, "");
            check(terrain.build(gpu, grid, false), "terrain build");
        } catch (const std::exception& e) { std::cerr << e.what() << '\n'; failed = true; }
    };
    callbacks.frame = [&](gfx::Device& gpu, double) {
        try {
            if (failed || done) { platform::requestQuit(); return; }
            check(++ticks < 240, "readback timeout");
            if (captured < submitted) return;
            if (captured == 4) {
                for (int i = 0; i < 4; ++i) {
                    check(frames[i].size() == W*H*4, "capture size");
                    auto path = std::filesystem::path(folder) / (std::string(names[i]) + ".png");
                    check(cameraWritePngRgba8(path.string(), W, H, frames[i]), "write PNG");
                }
                for (int i = 1; i <= 2; ++i) {
                    int land = changes(frames[i-1], frames[i], W/8);
                    int lake = changes(frames[i-1], frames[i], 5*W/8);
                    std::cout << names[i] << " changes land=" << land << " lake=" << lake << '\n';
                    if (i == 1) check(land > W*H/12 && lake < 100, "snow region");
                    else check(lake > W*H/12 && land < 100, "ice region");
                }
                check(frames[0] == frames[3], "thaw should restore the baseline");
                done = true;
                std::puts("PASS season cover");
                platform::requestQuit();
                return;
            }
            int i = submitted++;
            surface.snowpack = {i == 1 || i == 2 ? 1.f : 0.f};
            surface.ice = {i == 2 ? 1.f : 0.f};
            terrain.setSeasonCover(grid, &defs, layers, surface);
            Camera camera;
            camera.ortho = true;
            camera.orthoHalfHeightOverride = 14.f;
            camera.target = {N/2, 0, N/2};
            camera.distance = 48;
            camera.pitch = 1.2f;
            camera.yaw = 0;
            renderer.beginScene(camera, W, H);
            terrain.draw(renderer, grid, nullptr, false);
            auto* target = targets.find(1);
            gfx::PassDesc pass;
            pass.colorTarget = target->color;
            pass.depthTarget = target->depth;
            renderer.render(pass);
            gpu.endPass();
            check(gpu.captureTexture(target->color, [&, i](int w, int h, SeasonPixels pixels) {
                if (w != W || h != H) failed = true;
                frames[i] = std::move(pixels);
                ++captured;
            }), "capture submission");
        } catch (const std::exception& e) {
            std::cerr << "FAIL " << e.what() << '\n';
            failed = true;
            platform::requestQuit();
        }
    };
    callbacks.shutdown = [&] {
        if (device && device->waitForResourceIdle()) {
            terrain.shutdownAfterGpuIdle(*device);
            targets.shutdownAfterGpuIdle();
            renderer.shutdown();
        } else failed = true;
        if (failed || !done) { std::fflush(nullptr); std::exit(1); }
    };
    platform::run(app, callbacks);
    return failed || !done;
}
