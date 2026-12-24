// The shared loading screen for host clients that load in one call (actor and voxel projects; the game
// client uses ClientBoot with its own steps). Same rules as every client: game.json "splash" decides
// (splash::resolveBlock - engine screen, changed, own or none), AIVERSE_SPLASH=off|full, and screenshot /
// CI runs (AIVERSE_EXIT_AFTER_FRAMES) leave as soon as loading is done.
#pragma once
#include <cstdlib>
#include <cstdio>
#include <filesystem>
#include <memory>
#include <string>
#include <utility>

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

#include "engine/platform/EngineDir.h"
#include "engine/platform/GpuSettings.h"
#include "engine/platform/GraphicsSettings.h"
#include "engine/platform/Platform.h"
#include "engine/splash/SplashBoot.h"

namespace aiverse::client {

inline splash::Boot::Mode hostBootMode() {
    if (const char* s = std::getenv("AIVERSE_SPLASH")) {
        if (std::string(s) == "off") return splash::Boot::Mode::Off;
        if (std::string(s) == "full") return splash::Boot::Mode::Full;
    }
    return std::getenv("AIVERSE_EXIT_AFTER_FRAMES") ? splash::Boot::Mode::LoadingOnly : splash::Boot::Mode::Full;
}

// Engine assets for "engine/x" content paths when the client runs straight on a project folder.
// Only a fallback: files under the content root (a package's content/engine) still win.
// Studio's player package has no engine folder: its copy is content/engine, which --project hides as content root.
inline void useEngineAssets(const std::string& engineRoot, const std::filesystem::path& executable) {
    if (!platform::engineAssetsDir().empty()) return;
    namespace fs = std::filesystem;
    const fs::path bin = executable.parent_path();
    for (const fs::path& dir : {fs::path(engineRoot) / "engine/assets", bin / "content/engine",
                                bin.parent_path() / "Resources/content/engine"}) {   // the last one: a macOS bundle
        std::error_code ec;
        if (!fs::is_directory(dir / "branding", ec)) continue;
        platform::setEngineAssetsDir(dir.string());
        return;
    }
}

// Wires an app with init(dev) / frame(dev, dt) / event(e) / shutdown(dev) into the platform callbacks:
// the first frames show the loading screen, the next one runs init, then the game fades in under it.
struct HostBoot {
    splash::Boot boot;
    bool started = false;
    gfx::Device* device = nullptr;
    template<class App> void install(platform::AppCallbacks& cb, App& app, const Json& splashValue, const std::string& project) {
        cb.init = [this, &app, splashValue, project](gfx::Device& d) {
            device = &d;
            splash::Boot::Hooks h;
            h.steps = 1;
            h.step = [this, &app](gfx::Device& dev, int) { app.init(dev); started = true; };
            h.frame = [&app](gfx::Device& dev, double dt) { app.frame(dev, dt); };
            h.pixelScale = [] { return platform::dpiScale(); };
            // Project files are relative to the project folder; "engine/x" is the engine's own art.
            auto read = [project](const std::string& path, std::string& out) {
                if (path.rfind("engine/", 0) == 0 && platform::readContentFile(path, out)) return true;
                return platform::readContentFile(project + "/" + path, out);
            };
            boot.init(d, splashValue, hostBootMode(), read, std::move(h));
        };
        cb.frame = [this](gfx::Device& d, double dt) { boot.frame(d, dt); };
        cb.event = [this, &app](const platform::Event& e) {
            if (!boot.loading()) { app.event(e); return; }
            using E = platform::EventType;
            if (e.type == E::MouseDown || e.type == E::TouchBegin || (e.type == E::KeyDown && !e.repeat)) boot.skip();
        };
        cb.shutdown = [this, &app] { boot.shutdown(); if (std::exchange(started, false)) app.shutdown(*device); };
    }
};

// Phones and browsers pass arguments the hosts do not define (Xcode, adb, the page's query): only a desktop
// command line is checked strictly.
inline constexpr bool kStrictArguments =
#if defined(__ANDROID__) || defined(__EMSCRIPTEN__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
    false;
#else
    true;
#endif

// Runs a host app until it ends. The app may start again on the same object after its GPU device was lost.
template<class App> int runHost(platform::AppConfig cfg, std::unique_ptr<App> app, const Json& manifest, const std::string& project,
                                const char* argv0) {
#if defined(AIVERSE_SOURCE_DIR)
    useEngineAssets(platform::resolveEngineDir(AIVERSE_SOURCE_DIR, argv0), platform::hostExecutablePath(argv0));
#else
    (void)argv0;   // web and Android: the engine files are in the app's own content
#endif
    auto boot = std::make_unique<HostBoot>();
    platform::AppCallbacks cb;
    boot->install(cb, *app, manifest["splash"], project);
    platform::applyGraphicsSettings(cfg, manifest["graphics"], platform::name());
    platform::applyGpuSettings(cfg, manifest, platform::name());
    std::fprintf(stderr, "[client] project host: %s\n", manifest.getStr("module").c_str());
    const int result = platform::run(cfg, cb);
#if defined(__EMSCRIPTEN__)
    // run() returns at once there and the page keeps calling the callbacks: the app lives as long as the page.
    (void)app.release();
    (void)boot.release();
#endif
    return result;
}

} // namespace aiverse::client
