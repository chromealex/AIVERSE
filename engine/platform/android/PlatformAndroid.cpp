// Android: the loop of a game in a NativeActivity (android_native_app_glue). The screen, the files of the APK and the log are Fledge
// (engine/system/fledge/android_screen.fdg, android_files.fdg, frame_times.fdg). Content is packed into the APK under assets/content.
#include "../PlatformCommon.h"
#include "../../pulse/PlatformTiming.h"
#include "../../pack/ProtectedKey.h"
#include "AndroidGame.h"
#include "GpuExit.h"
#include "StartupTrace.h"
#include "SurfaceRecovery.h"
#include <EGL/egl.h>
#include "../GraphicsSettings.h"
#include "../KeyNames.h"
#include "../../gfx/Gfx.h"
#include "../../gfx/GpuTier.h"
#if defined(NEMI_WITH_VULKAN)
#include "../../gfx/vulkan/Vulkan.h"
#endif
#include <android/input.h>
#include <android_native_app_glue.h>
#include <jni.h>
#include <sys/stat.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace nemi::platform {
using detail::state;

namespace {
android_app* g_app = nullptr;
int64_t g_gles[6] = {};   // OpenGL ES in the window (android_screen.fdg)
std::unique_ptr<gfx::Device> g_device;
bool g_quarantineGpu = false;
bool g_inited = false;
detail::SurfaceRecovery recovery;
bool fatalEgl = false;
bool g_vulkan = false;   // g_device is the Vulkan backend: no EGL, the swapchain follows the native window
// Input during long frames (InputWatchdog.h): the game thread holds g_inputMutex while it polls the looper
// (which reads the input queue); the watchdog finishes queued events itself only when it can take the mutex
// and the game thread has not polled for InputStall::kStallNs. androidHeld: what those dropped events may leave held.
std::mutex g_inputMutex;
std::atomic<int64_t> g_lastPollNs{0};
std::atomic<int> g_inputDropped{0};
float g_density = 1.0f;       // physical px per point (touches, insets and the keyboard arrive in physical px)
int32_t g_buffer[3] = {};    // window buffer size (render resolution); Vulkan reads it, not the window
bool g_weakGpu = false;       // gfx::isWeakMobileGpu: a lower render resolution (540 instead of 720 lines)
float g_scaleFactor = 1.0f;   // setRenderScaleFactor: run-time factor on top of the default render scale
float g_scaleRequest = -1.0f; // pending factor, applied between frames on the game thread

int64_t number(const void* p) { return int64_t(reinterpret_cast<intptr_t>(p)); }
fl_str word(std::string_view s) { return {s.data(), int64_t(s.size())}; }

void say(int kind, const char* format, ...) __attribute__((format(printf, 2, 3)));
void say(int kind, const char* format, ...) {
    char line[1024];
    va_list rest;
    va_start(rest, format);
    std::vsnprintf(line, sizeof line, format, rest);
    va_end(rest);
    const native::Memory memory;
    nemi_system_fdg_android_say(kind, word(line));
}
constexpr int kInfo = 4, kWarning = 5, kError = 6;

// Fewer pixels than the screen has, which the display enlarges for free
void applyRenderScale(ANativeWindow* win) {
    const native::Memory memory;
    const float scale = nemi_system_fdg_android_fit(number(win), g_weakGpu, g_scaleFactor, {g_buffer, 3});
    if (scale > 0) state().scale = g_density * scale;   // framebuffer px per point
}
bool renderScaleAsked() {
    const native::Memory memory;
    return nemi_system_fdg_android_fit_asked();
}
void bufferSize(ANativeWindow* win, int32_t (&size)[2]) {
    size[0] = g_buffer[0];
    size[1] = g_buffer[1];
    if (size[0] > 0 && size[1] > 0) return;
    const native::Memory memory;
    nemi_system_fdg_android_window_size(number(win), {size, 2});
}

// Benchmarks over adb: NEMI_PERF_LOG=<seconds>, NEMI_EXIT_AFTER_FRAMES (frame_times.fdg)
struct PerfLog {
    double window = 0;
    long exitAfter = 0;
    double row[6] = {0, 0, 0, -1, -1, 0};
    std::vector<float> wall, cpu;
    bool frame(double start, double ms) {   // true when the run should end
        if (window <= 0 && exitAfter <= 0) return false;
        if (size_t(row[2]) >= wall.size()) {
            wall.resize(wall.size() * 2 + 1024);
            cpu.resize(wall.size());
        }
        const native::Memory memory;
        return nemi_system_fdg_android_frame({row, 6}, {wall.data(), int64_t(wall.size())}, {cpu.data(), int64_t(cpu.size())}, start, ms, window, exitAfter,
                                             word(g_vulkan ? "vulkan" : "gles"));
    }
} g_perf;

// ---- on-screen keyboard (NemiActivity.java). Java calls arrive on the UI thread; they are queued
// and dispatched on the game thread, which owns the UI and the sim.
struct TextMsg { enum Kind { Text, Backspace, Enter, Keyboard, Ended, SafeArea } kind; std::string text; int px = 0; int inset[4] = {}; };
std::mutex g_textMutex;
std::vector<TextMsg> g_textQueue;
void pushText(TextMsg m) { std::lock_guard<std::mutex> l(g_textMutex); g_textQueue.push_back(std::move(m)); }

void drainTextQueue() {
    std::vector<TextMsg> q;
    { std::lock_guard<std::mutex> l(g_textMutex); q.swap(g_textQueue); }
    for (auto& m : q) {
        switch (m.kind) {
        case TextMsg::Text: detail::dispatchText(m.text); break;
        case TextMsg::Backspace: detail::dispatchKeyPress(Key::Backspace); break;
        case TextMsg::Enter: detail::dispatchKeyPress(Key::Enter); break;
        case TextMsg::Keyboard: detail::setKeyboardHeight(float(m.px) / g_density); break;
        case TextMsg::Ended: detail::textInputEndedByUser(); break;
        case TextMsg::SafeArea: {
            const float s = g_density;
            detail::setSafeArea({float(m.inset[0]) / s, float(m.inset[1]) / s, float(m.inset[2]) / s, float(m.inset[3]) / s});
            break;
        }
        }
    }
}

// The text of a java.lang.String
std::string utf8(jstring s) {
    const native::Memory memory;
    std::string out;
    nemi_system_fdg_java_text(detail::androidGame.vm, s, native::into(out));
    return out;
}
detail::FrameClock g_clock;

#if defined(NEMI_WITH_VULKAN)
// The GPU name is known only once the device exists: a weak one gets the lower resolution right away
// (before the renderer allocates its targets). True when the window buffers changed.
bool lowerResolutionForWeakGpu(ANativeWindow* win) {
    if (g_weakGpu || !g_device || !win) return false;
    if (renderScaleAsked()) return false;
    if (!gfx::isWeakMobileGpu(g_device->info().name)) return false;
    g_weakGpu = true;
    applyRenderScale(win);
    return true;
}
#endif

bool openGles() {
    const native::Memory memory;
    const auto look = [](void*, fl_str gpu) {   // the name of the GPU, before the window has a surface
        g_weakGpu = gfx::isWeakMobileGpu(native::text(gpu));
        if (g_weakGpu) applyRenderScale(g_app->window);
    };
    if (!nemi_system_fdg_gles_begin({g_gles, 6}, {look, nullptr}) || !nemi_system_fdg_gles_open({g_gles, 6}, number(g_app->window))) return false;
    int32_t size[2] = {};
    if (!nemi_system_fdg_gles_size({g_gles, 6}, {size, 2}) || size[0] <= 0 || size[1] <= 0) return false;
    auto& S = state();
    S.fbW = size[0]; S.fbH = size[1];
    S.winW = float(S.fbW) / S.scale; S.winH = float(S.fbH) / S.scale;
    return true;
}

void closeGles() {
    const native::Memory memory;
    nemi_system_fdg_gles_close({g_gles, 6});
}

void surfaceFailure(EGLint error) {
    startup::trace().mark("egl_failed", error);
    say(kError, "[egl] failure 0x%x attempt %d", error, recovery.failures + 1);
    g_inited = false;
    closeGles();
    if (!g_gles[1] && g_gles[0]) {  // no context survived initialization
        const native::Memory memory;
        nemi_system_fdg_gles_end({g_gles, 6});
    }
    // Existing GPU handles cannot be replayed on a new context.
    fatalEgl = !recovery.failed(error == EGL_CONTEXT_LOST || error == EGL_BAD_CONTEXT);
    g_clock.reset();
}

void onCmd(android_app* app, int32_t cmd) {
    auto& S = state();
    switch (cmd) {
    case APP_CMD_INIT_WINDOW:
        if (app->window) applyRenderScale(app->window);   // before the EGL surface / swapchain exist
#if defined(NEMI_WITH_VULKAN)
        if (app->window && (g_vulkan || (!g_device && wantVulkan(S.cfg)))) {   // GraphicsSettings.h
            gfx::VulkanWindow vw;
            vw.kind = gfx::VulkanWindow::Kind::Android;
            vw.window = uint64_t(reinterpret_cast<uintptr_t>(app->window));
            if (app->activity && app->activity->internalDataPath) vw.shaderCacheDir = std::string(app->activity->internalDataPath) + "/vk-shader-cache";
            if (const char* u = std::getenv("NEMI_BENCH_UNCAPPED"); u && *u == '1') vw.vsync = false;   // benchmarks: MAILBOX / IMMEDIATE when offered
            if (g_device) gfx::vulkanSetWindow(*g_device, &vw);
            else {
                std::string err;
                g_device = gfx::createVulkanDevice(vw, &err);
                if (g_device) {
                    g_vulkan = true;
                    if (lowerResolutionForWeakGpu(app->window)) gfx::vulkanSetWindow(*g_device, &vw);   // new swapchain size
                    if (S.cb.init) S.cb.init(*g_device);
                }
                else say(kWarning, "[gfx] %s, using OpenGL ES", err.c_str());
            }
            if (g_vulkan) {
                // the swapchain size is ours (GfxVulkan: Android swapchains take any extent, the compositor scales):
                // the window reports its physical size once a swapchain of that size was made
                int32_t size[2];
                bufferSize(app->window, size);
                S.fbW = size[0]; S.fbH = size[1];
                S.winW = float(S.fbW) / S.scale; S.winH = float(S.fbH) / S.scale;
                g_inited = true;
                Event e; e.type = EventType::Resized; detail::dispatch(e);
                break;
            }
        }
#endif
        if (app->window && openGles()) {
            if (!g_device) {
                // OpenGL program binary cache: linked programs kept in the app's files (an explicit
                // NEMI_GL_PROGRAM_CACHE wins; "0" turns it off).
                if (app->activity && app->activity->internalDataPath) {
                    const std::string dir = std::string(app->activity->internalDataPath) + "/gl-programs";
                    mkdir(dir.c_str(), 0700);
                    setenv("NEMI_GL_PROGRAM_CACHE", dir.c_str(), 0);
                }
                g_device = gfx::createGLDevice(gfx::Backend::GLES3);
                if (S.cb.init) S.cb.init(*g_device);
            }
            recovery.pending = false;
            g_inited = true;
            startup::trace().mark("surface_ready", recovery.failures);
            Event e; e.type = EventType::Resized; detail::dispatch(e);
        } else if (app->window) surfaceFailure(eglGetError());
        break;
    case APP_CMD_TERM_WINDOW:
#if defined(NEMI_WITH_VULKAN)
        if (g_vulkan && g_device) gfx::vulkanSetWindow(*g_device, nullptr);
#endif
        startup::trace().mark("surface_lost");
        recovery = {};
        closeGles(); g_inited = false; g_clock.reset(); break;
    case APP_CMD_PAUSE: startup::trace().mark("paused"); break;
    case APP_CMD_RESUME: startup::trace().mark("resumed"); break;
    case APP_CMD_LOW_MEMORY: startup::trace().mark("low_memory"); break;
    case APP_CMD_GAINED_FOCUS: { Event e; e.type = EventType::FocusGained; detail::dispatch(e); break; }
    case APP_CMD_LOST_FOCUS: { Event e; e.type = EventType::FocusLost; detail::dispatch(e); break; }
    case APP_CMD_DESTROY:
        say(kInfo, "[android] APP_CMD_DESTROY");
        S.quit = true; break;
    default: break;
    }
}

Key mapKeycode(int32_t k) { return keyFromCode(KeyCodes::Android, static_cast<unsigned long>(k)); }   // Back is Escape: pause / close a menu

int32_t onInput(android_app*, AInputEvent* ev) { return detail::androidEvent(ev, g_density); }
} // namespace

const char* name() { return "android"; }
bool setRenderScaleFactor(float factor) {
    if (renderScaleAsked()) return false;
    if (!std::isfinite(factor)) return false;
    factor = std::clamp(factor, 0.5f, 1.0f);
    if (factor == (g_scaleRequest > 0 ? g_scaleRequest : g_scaleFactor)) return true;
    g_scaleRequest = factor;
    return true;
}
float renderScaleFactor() { return g_scaleRequest > 0 ? g_scaleRequest : g_scaleFactor; }

void setTitle(const std::string&) {}

namespace {
// A pack inside the APK (android_files.fdg)
class AssetSource final : public pack::Source {
public:
    ~AssetSource() override {
        const native::Memory memory;
        if (row_[0]) nemi_system_fdg_apk_close({row_, 3});
    }
    bool open(const std::string& path) {
        const native::Memory memory;
        return nemi_system_fdg_apk_open({row_, 3}, number(g_app->activity->assetManager), native::given(path));
    }
    uint64_t size() const override { return uint64_t(row_[1]); }
    bool read(uint64_t off, void* dst, size_t n) override {
        const native::Memory memory;
        return nemi_system_fdg_apk_read({row_, 3}, int64_t(off), dst, int64_t(n));
    }
    const uint8_t* mapped() const override { return reinterpret_cast<const uint8_t*>(intptr_t(row_[2])); }

private:
    int64_t row_[3] = {};
};

std::unique_ptr<pack::Source> openAssetPack(const std::string& path) {
    if (!g_app) return nullptr;
    auto source = std::make_unique<AssetSource>();
    if (!source->open(path)) return nullptr;
    return source;
}
} // namespace

bool mountPack(const std::string& path) {
    detail::ensurePacks(openAssetPack);
    return detail::mountPackWith(openAssetPack, path.rfind("content/", 0) == 0 ? path : "content/" + path);
}

static bool readOwnContentFile(const std::string& rel, std::string& out) {
    if (!state().packs.empty()) {
        if (state().packs.read(rel, out)) return true;
        detail::requestChunkFor(rel);
        if (state().packs.read(rel, out)) return true;
    }
    // Actor and voxel hosts name project files by full path (contentRoot()/file): same file, in the pack or loose.
    if (std::string inside; detail::insideContentRoot(rel, inside) && readOwnContentFile(inside, out)) return true;
    // Protected build: content comes only from its own encrypted pack — no loose files that could replace it.
    if (pack::isProtectedBuild()) return false;
    const native::Memory memory;
    return nemi_system_fdg_apk_whole(number(g_app->activity->assetManager), word("content/" + rel),
                                     {[](void* to, void* data, int64_t n) { static_cast<std::string*>(to)->assign(static_cast<const char*>(data), size_t(n)); }, &out});
}

bool readContentFile(const std::string& rel, std::string& out) {
    if (!g_app) return false;
    detail::ensurePacks(openAssetPack);
    if (detail::overlayRead(rel, out, readOwnContentFile)) return true;   // player mods (docs/mods.md)
    return readOwnContentFile(rel, out);
}

namespace {
int64_t monotonicNs() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}
// Watchdog thread: finishes the input events the game thread cannot read during a long frame. Keys the
// engine does not map (volume, media) go back to the system unhandled, as onKey leaves them; the rest are
// consumed, so Back does not finish the activity behind the game's back.
void inputWatchdog(std::atomic<bool>* stop) {
    while (!stop->load()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(250));
        if (!detail::InputStall::stalled(g_lastPollNs.load(), monotonicNs())) continue;
        std::unique_lock<std::mutex> lock(g_inputMutex, std::try_to_lock);
        if (!lock.owns_lock()) continue;   // the game thread is polling: it reads them itself
        AInputQueue* q = g_app ? g_app->inputQueue : nullptr;
        if (!q) continue;
        const native::Memory memory;
        const int n = nemi_system_fdg_android_drain(number(q), {[](void*, int32_t code) { return mapKeycode(code) != Key::Unknown; }, nullptr});
        if (n) g_inputDropped.fetch_add(n);
    }
}
// Game thread, after a poll: release what dropped events may have left held (touches cancelled where they
// were last seen, keys up) and say once how many events a long frame swallowed.
void releaseDroppedInput() {
    const int n = g_inputDropped.exchange(0);
    if (!n) return;
    startup::trace().mark("input_stall", n);
    say(kWarning, "[android] %d input events arrived during a frame over %.0f s and were finished unread",
                        n, double(detail::InputStall::kStallNs) * 1e-9);
    for (const auto& t : detail::androidHeld.takeTouches()) {
        Event e; e.type = EventType::TouchCancel; e.x = t.x; e.y = t.y; e.touchId = t.id;
        detail::dispatch(e);
    }
    for (int k : detail::androidHeld.takeKeys()) {
        Event e; e.type = EventType::KeyUp; e.key = Key(k);
        detail::dispatch(e);
    }
}
} // namespace

void resolveContentRoot() { state().contentRoot = "content"; }

int run(const AppConfig& cfg, AppCallbacks cb) {
    auto& S = state();
    S.cfg = cfg; S.cb = std::move(cb);
    S.touch = true;
    resolveContentRoot();
    S.userDir = g_app->activity->internalDataPath ? g_app->activity->internalDataPath : ".";
    auto& trace = startup::trace();
    trace.enabled = true;
    if (g_app->activity->internalDataPath) trace.file = S.userDir + "/startup.stage";
    trace.exitReason = [](int pid) {
        const auto code = detail::callActivity("startupExitReason", "(I)I", {}, {pid});
        return code > 0 ? int(code) : 0;
    };
    trace.mark("launch");
    pack::setAndroidJavaVm(g_app->activity->vm);   // HTTP downloads of pack chunks
    int32_t density = 0;
    {
        const native::Memory memory;
        density = nemi_system_fdg_android_density(number(g_app->activity->assetManager));
    }
    S.scale = density > 0 ? float(density) / 160.0f : 1.0f;
    g_density = S.scale;
    // game data: only the RHI backend matters here (game.json "graphics"); the window is the whole screen
    if (S.cb.configure) { AppConfig c = S.cfg; S.cb.configure(c); S.cfg.graphics = c.graphics; }

    if (const char* e = std::getenv("NEMI_PERF_LOG")) g_perf.window = std::atof(e);
    if (const char* e = std::getenv("NEMI_EXIT_AFTER_FRAMES")) g_perf.exitAfter = std::atol(e);
    g_app->onAppCmd = onCmd;
    g_app->onInputEvent = onInput;
    plugins::detail::setBackend(&androidPlugins());
    const char* loopExitReason = "quit requested";
    std::atomic<bool> watchdogStop{false};
    std::thread watchdog(inputWatchdog, &watchdogStop);
    struct WatchdogJoin {
        std::atomic<bool>& stop; std::thread& t;
        ~WatchdogJoin() { stop = true; if (t.joinable()) t.join(); }
    } watchdogJoin{watchdogStop, watchdog};
    while (!S.quit) {
        int events = 0;
        android_poll_source* src = nullptr;
        {
            std::lock_guard<std::mutex> inputLock(g_inputMutex);
            while (!fatalEgl && ALooper_pollOnce(g_inited ? 0 : recovery.delayMs(), nullptr, &events, reinterpret_cast<void**>(&src)) >= 0) {
                if (src) src->process(g_app, src);
                if (g_app->destroyRequested) { loopExitReason = "activity destroyed"; S.quit = true; break; }
            }
            g_lastPollNs = monotonicNs();
        }
        if (fatalEgl) {
            trace.mark("egl_terminal");
            g_quarantineGpu = true;
            return 1;
        }
        if (recovery.pending && !S.quit && g_app->window) {
            onCmd(g_app, APP_CMD_INIT_WINDOW);
            continue;
        }
        releaseDroppedInput();
        if (g_device) drainTextQueue();
        if (!g_inited || S.quit) continue;
        int32_t size[2] = {};
        if (g_vulkan) bufferSize(g_app->window, size);
        else {
            const native::Memory memory;
            if (!nemi_system_fdg_gles_size({g_gles, 6}, {size, 2})) {
                surfaceFailure(eglGetError());
                continue;
            }
        }
        if (g_scaleRequest > 0 && g_app->window) {
            // setRenderScaleFactor: new window buffer size between frames. GLES: the next buffer the surface
            // dequeues has it (the surface reports it after this swap); Vulkan: the swapchain follows g_buffer.
            g_scaleFactor = g_scaleRequest; g_scaleRequest = -1.0f;
            applyRenderScale(g_app->window);
            if (g_vulkan) { size[0] = g_buffer[0]; size[1] = g_buffer[1]; }
        }
        const int w = size[0], h = size[1];
        if (w != S.fbW || h != S.fbH) {
            S.fbW = w; S.fbH = h; S.winW = float(w) / S.scale; S.winH = float(h) / S.scale;
            Event e; e.type = EventType::Resized; detail::dispatch(e);
        }
        const double frameStart = std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
        double dt = g_clock.tick(frameStart);
        nemi::pulse::timed(nemi::pulse::Phase::Begin, [&] { g_device->beginFrame(S.fbW, S.fbH); });
        if (g_vulkan && !g_device->gpuHealthy()) { loopExitReason = "Vulkan beginFrame unhealthy"; break; }
        if (S.cb.frame) S.cb.frame(*g_device, dt);
        nemi::pulse::timed(nemi::pulse::Phase::End, [&] { g_device->endFrame(); });
        // Lost devices submit no work. Do not report empty frames as FPS.
        if (g_vulkan && !g_device->gpuHealthy()) { loopExitReason = "Vulkan endFrame unhealthy"; break; }
        if (S.cb.afterFrame) S.cb.afterFrame(*g_device);
        if (!g_vulkan) {
            bool ok = false;
            nemi::pulse::timed(nemi::pulse::Phase::Present, [&] {
                const native::Memory memory;
                ok = nemi_system_fdg_gles_show({g_gles, 6});
            });
            if (!ok) { surfaceFailure(eglGetError()); continue; }
            recovery.presented();
        }
        trace.presented();
        const double frameEnd = std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
        if (frameEnd - frameStart >= 1.0)
            trace.mark("long_frame", int((frameEnd - frameStart) * 1000.0));
        if (g_perf.frame(frameStart, (frameEnd - frameStart) * 1000.0)) {
            loopExitReason = "benchmark frame limit"; S.quit = true;
        }
    }
    trace.mark(g_vulkan && g_device && !g_device->gpuHealthy() ? "gpu_exit" : "loop_exit");
    // Log directly, not through the detached stdio forwarding thread:
    // startup failures can otherwise exit before its final messages drain.
    say(kInfo,
        "[android] game loop exit: %s; backend=%s initialized=%d destroyRequested=%d gpuError=%s",
        loopExitReason, g_vulkan ? "vulkan" : "gles", int(g_inited),
        int(g_app->destroyRequested), g_device ? g_device->lastError().c_str() : "no device");
    if (!detail::finishAndroidGpu(g_device.get(), [&S] {
            if (S.cb.shutdown) S.cb.shutdown();
        })) {
        say(kError,
            "[gpu] %s idle unavailable at exit; retaining device and owners until process exit",
            g_vulkan ? "vulkan" : "gles");
        g_quarantineGpu = true;
        return 0;
    }
    g_device.reset();
    const native::Memory memory;
    nemi_system_fdg_gles_end({g_gles, 6});
    return 0;
}

} // namespace nemi::platform

// ---- JNI entry points of software.nemi.platform.NemiActivity (UI thread)

extern "C" {
JNIEXPORT void JNICALL Java_software_nemi_platform_NemiActivity_nativeText(JNIEnv*, jclass, jstring s) {
    nemi::platform::pushText({nemi::platform::TextMsg::Text, nemi::platform::utf8(s)});
}
JNIEXPORT void JNICALL Java_software_nemi_platform_NemiActivity_nativeKey(JNIEnv*, jclass, jint key) {
    nemi::platform::pushText({key == 0 ? nemi::platform::TextMsg::Backspace : nemi::platform::TextMsg::Enter, {}});
}
JNIEXPORT void JNICALL Java_software_nemi_platform_NemiActivity_nativeKeyboard(JNIEnv*, jclass, jint px) {
    nemi::platform::TextMsg m{nemi::platform::TextMsg::Keyboard, {}}; m.px = px;
    nemi::platform::pushText(std::move(m));
}
JNIEXPORT void JNICALL Java_software_nemi_platform_NemiActivity_nativeSafeArea(JNIEnv*, jclass, jint l, jint t, jint r, jint b) {
    nemi::platform::TextMsg m{nemi::platform::TextMsg::SafeArea, {}};
    m.inset[0] = l; m.inset[1] = t; m.inset[2] = r; m.inset[3] = b;
    nemi::platform::pushText(std::move(m));
}
JNIEXPORT void JNICALL Java_software_nemi_platform_NemiActivity_nativePluginReply(JNIEnv*, jclass, jlong id, jboolean ok, jstring data) {
    nemi::plugins::detail::completeCall(uint64_t(id), ok != JNI_FALSE, nemi::platform::utf8(data));
}
JNIEXPORT void JNICALL Java_software_nemi_platform_NemiActivity_nativePluginEvent(JNIEnv*, jclass, jstring plugin, jstring event, jstring data) {
    nemi::plugins::emit(nemi::platform::utf8(plugin), nemi::platform::utf8(event), nemi::platform::utf8(data));
}
JNIEXPORT void JNICALL Java_software_nemi_platform_NemiActivity_nativeTextInputEnded(JNIEnv*, jclass) {
    nemi::platform::pushText({nemi::platform::TextMsg::Ended, {}});
}
}

namespace {
// What the engine prints ("[gfx] Vulkan <GPU>", warnings) goes to logcat under the Nemi tag
void redirectStdioToLogcat() {
    int from;
    {
        const nemi::native::Memory memory;
        from = nemi_system_fdg_android_catch_prints();
    }
    if (from < 0) return;
    std::thread([from] {
        std::vector<uint8_t> kept(4000);   // the longest line of logcat
        for (int32_t held = 0;;) {
            const nemi::native::Memory memory;
            if (!nemi_system_fdg_android_next_prints(from, {kept.data(), int64_t(kept.size())}, {&held, 1})) return;
        }
    }).detach();
}
} // namespace

void android_main(android_app* app) {
    nemi::platform::g_app = app;
    nemi::platform::detail::androidGame = {reinterpret_cast<intptr_t>(app->activity->vm), reinterpret_cast<intptr_t>(app->activity->clazz), {}};
    redirectStdioToLogcat();
    std::vector<std::string> args{"nemi"};
    {
        const nemi::native::Memory memory;
        nemi_system_fdg_android_wishes({[](void* to, fl_str one) { static_cast<std::vector<std::string>*>(to)->push_back(nemi::native::text(one)); }, &args});
        nemi_system_fdg_android_fast_cores();
    }
    std::vector<char*> argv;
    for (auto& s : args) argv.push_back(s.data());
    argv.push_back(nullptr);
    const int result = nemiMain(int(args.size()), argv.data());
    nemi::platform::say(nemi::platform::kInfo, "[android] nemiMain returned %d", result);
    {
        const nemi::native::Memory memory;
        nemi_system_fdg_java_leave(nemi::platform::detail::androidGame.vm);
    }
    // NativeActivity may call android_main again in the same process when the activity is
    // recreated, but the engine and the app keep function-level statics (platform state with
    // quit=true, the game client) that are not designed to be re-entered. Ending the process
    // gives the next launch a clean start, which is what players expect after "back".
    if (nemi::platform::g_quarantineGpu) {
        std::fflush(nullptr);
        std::_Exit(0); // bypass static client, device and EGL teardown only on a failed barrier
    }
    std::exit(0);
}
