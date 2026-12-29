// Web (Emscripten): canvas + WebGL2 (GLES3 backend). Content is preloaded into the virtual FS at /content.
#include "../PlatformCommon.h"
#include "../../pulse/PlatformTiming.h"
#include "../Plugins.h"
#include "../../gfx/Gfx.h"
#include "../../gfx/GpuTier.h"
#include "../../gfx/webgpu/WebGPU.h"
#include "../GraphicsSettings.h"
#include "../KeyNames.h"
#include <algorithm>

#include "fledge/Page.h"

#include <emscripten.h>
#include <emscripten/html5.h>

#include <cstdlib>
#include <memory>

namespace nemi::platform {
namespace page = web::page;

bool setCursorImage(const uint8_t* pixels, int w, int h, int x, int y) {
    if (pixels && (w < 1 || h < 1 || w > 256 || h > 256 || x < 0 || y < 0 || x >= w || y >= h)) return false;
    page::setPointer(pixels, w, h, x, y);
    return true;
}
bool pointerLocked() { return page::pointerLocked(); }
bool setPointerLock(bool enabled) { return page::lockPointer(enabled); }

using detail::state;

namespace {
std::unique_ptr<gfx::Device> g_device;
EMSCRIPTEN_WEBGL_CONTEXT_HANDLE g_ctx = 0;
bool g_contextLost = false;
bool g_contextRestorePending = false;
bool g_initialized = false;
// WebGPU (docs/webgpu.md): chosen in run(), device created asynchronously in startAfterStorage().
bool g_wantWebGPU = false, g_webGPUExplicit = false;
bool g_webgpuRequestPending = false;
bool g_canvasHasWebGPU = false;  // a canvas holds one context type: WebGL2 after WebGPU needs a fresh canvas
// A lost context that is never restored (the browser's GPU process crashed and
// WebGL is blocked until restart) would leave a blank canvas: after a grace
// period, tell the player what happened.
double g_contextLostAt = 0.0;
bool g_contextLostNotice = false;
constexpr double kContextLostNoticeMs = 4000.0;
void showContextLostNotice(bool show) {
    if (g_contextLostNotice == show) return;
    g_contextLostNotice = show;
    page::showTrouble(show);
}
#if defined(NEMI_WEBGL_CONTEXT_ACCEPTANCE)
// Read-only counters for the opt-in browser recovery probe.
uint32_t g_testDeviceGeneration = 0;
uint32_t g_testRenderedFrames = 0;
uint32_t g_testContextLosses = 0;
#endif
EM_BOOL onWebGLContextLost(int, const void*, void*) {
    // Returning true prevents browser default handling and permits restoration.
    // Invalidate all GPU handles; rendering resumes only after reinitialization.
    g_contextLost = true;
    g_contextRestorePending = false;
    g_contextLostAt = emscripten_get_now();
#if defined(NEMI_WEBGL_CONTEXT_ACCEPTANCE)
    ++g_testContextLosses;
#endif
    emscripten_log(EM_LOG_WARN,"Nemi WebGL2 context lost; frames suspended");
    return EM_TRUE;
}
EM_BOOL onWebGLContextRestored(int, const void*, void*) {
    g_contextRestorePending = true;
    emscripten_log(EM_LOG_CONSOLE,"Nemi WebGL2 context restored; rebuilding GPU resources");
    return EM_TRUE;
}

detail::FrameClock g_clock; // rAF stops in hidden tabs; the clamp keeps the first frame back sane
const char* kCanvas = "#canvas";

bool mobileCanvas = false;
double setting(const char* name) {
    const char* value = std::getenv(name);
    return value ? std::atof(value) : 0;
}
void updateSize() {
    auto& S = state();
    // CSS coordinates stay unchanged. Explicit scale overrides the automatic
    // mobile short-side limit, while the host pixel budget remains an upper bound.
    const bool weak = mobileCanvas && g_device && gfx::isWeakMobileGpu(g_device->info().name);
    const page::Picture p = page::picture(S.cfg.highDpi, setting("NEMI_RENDER_SCALE"), mobileCanvas, weak, setting("NEMI_WEB_MAX_PIXELS"));
    S.winW = float(p.width); S.winH = float(p.height); S.scale = float(p.scale);
    S.fbW = int(p.width * p.scale); S.fbH = int(p.height * p.scale);
    page::setPixels(S.fbW, S.fbH);
    detail::setSafeArea(page::safeArea());
}
void resized() {
    updateSize();
    Event e; e.type = EventType::Resized; detail::dispatch(e);
}

} // namespace
void startAfterStorage();
namespace {
// What the page hears, for the game.
struct Heard final : page::Ear {
    void event(const Event& e) override {
        if (e.type == EventType::Resized) return resized();
        if (e.type >= EventType::TouchBegin && e.type <= EventType::TouchCancel) state().touch = true;
        detail::dispatch(e);
    }
    void toggleFullscreen() override { detail::applyFullscreen(!state().fullscreen); }
    void backspace() override { detail::dispatchKeyPress(Key::Backspace); }
    void keyboardClosed() override { detail::textInputEndedByUser(); }
    void keyboardHeight(float points) override { detail::setKeyboardHeight(points); }
    void pasted(const std::string& text, uint8_t mods) override {
        state().clipboard = text;
        Event e; e.type = EventType::KeyDown; e.key = Key::V; e.mods = mods; detail::dispatch(e);
        e.type = EventType::KeyUp; detail::dispatch(e);
    }
    void fullscreenChanged(bool on) override {
        state().fullscreen = on;
        Event e; e.type = EventType::Resized; detail::dispatch(e);
    }
    void filesLoaded() override { startAfterStorage(); }
    void pluginAnswer(uint64_t id, bool ok, const std::string& text) override { plugins::detail::completeCall(id, ok, text); }
    void pluginEvent(const std::string& plugin, const std::string& event, const std::string& data) override { plugins::emit(plugin, event, data); }
} g_heard;

void requestWebGPUThen(bool startLoop);  // below: WebGPU device request with WebGL2 fallback
void frame(void*) {
    auto& S = state();
    web::breathe();
    double dt = g_clock.tick(emscripten_get_now() / 1000.0);
    if (g_webgpuRequestPending) return;
    // A lost WebGPU device, or a program the WGSL pack lacks (stale pack: re-record it with
    // tools/webgpu/record_pack.sh): reload the page on WebGL2 instead of drawing without it. A reload,
    // not an in-place restart: the game client's init is not re-entrant after a shutdown (an exception
    // aborts the page, exception catching is off on the web). ?gfx=webgl2 stays in the URL, so a
    // session switches at most once.
    const bool lost = g_device && g_initialized && gfx::webGPUDeviceLost(*g_device);
    if (lost || (g_device && g_initialized && gfx::webGPUWantsWebGL2(*g_device))) {
        emscripten_log(EM_LOG_WARN, lost ? "Nemi: WebGPU device lost; reloading on WebGL2"
                                         : "Nemi: WGSL pack misses a program (stale pack); reloading on WebGL2");
        g_initialized = false;
        emscripten_cancel_main_loop();
        page::restartWithWebGL2();
        return;
    }
    // Browser-owned objects are already invalid during loss. Release the
    // old generation on the main loop before its deletes can reach a new
    // context. A hidden tab may receive both events between two frames.
    if (g_contextLost && !g_contextRestorePending && g_initialized) {
        g_initialized = false;
        if (S.cb.shutdown) S.cb.shutdown();
        g_device.reset();
    }
    if(g_contextRestorePending) {
        // Run callbacks on the main loop, not in a browser event callback.
        // Legacy GPU handles and textures must not survive context recovery.
        g_contextRestorePending = false;
        if(emscripten_webgl_make_context_current(g_ctx)!=EMSCRIPTEN_RESULT_SUCCESS) {
            g_contextLost = true;
            emscripten_log(EM_LOG_ERROR,"Nemi WebGL2 restore: make-current failed");
            return;
        }
        if (g_initialized && S.cb.shutdown) S.cb.shutdown();
        g_initialized = false;
        g_device.reset();
        g_device = gfx::createGLDevice(gfx::Backend::GLES3);
        if(!g_device) {
            g_contextLost = true;
            emscripten_log(EM_LOG_ERROR,"Nemi WebGL2 restore: device recreation failed");
            return;
        }
        updateSize();
        if(S.cb.init) S.cb.init(*g_device);
        g_initialized = true;
        g_contextLost = false;
        showContextLostNotice(false);
#if defined(NEMI_WEBGL_CONTEXT_ACCEPTANCE)
        ++g_testDeviceGeneration;
#endif
        // Never render using stale dt or scene state from the lost context.
        return;
    }
    if(g_contextLost && !g_contextLostNotice &&
       emscripten_get_now() - g_contextLostAt > kContextLostNoticeMs)
        showContextLostNotice(true);
    if(g_contextLost || !g_device) return;
    if (!page::sizeIs(int(S.winW), int(S.winH))) resized();
    nemi::pulse::timed(nemi::pulse::Phase::Begin, [&] { g_device->beginFrame(S.fbW, S.fbH); });
    if (S.cb.frame) S.cb.frame(*g_device, dt);
    nemi::pulse::timed(nemi::pulse::Phase::End, [&] { g_device->endFrame(); });
#if defined(NEMI_WEBGL_CONTEXT_ACCEPTANCE)
    ++g_testRenderedFrames;
#endif
    if (S.cb.afterFrame) S.cb.afterFrame(*g_device);
}
} // namespace

namespace detail {
// One frame of the window loop's work, for hosts that drive frames themselves (WebXR session loop, X9b).
void runWebFrame() { frame(nullptr); }
void applyFullscreen(bool on) { page::setFullscreen(on, state().cfg.orientation); }
void showSoftKeyboard(bool show, const TextInputArea& a) {
    page::showKeyboard(show, a, state().touch);
}
} // namespace detail

const char* name() { return "web"; }
void setTitle(const std::string& t) { page::setTitle(t); }

struct WebPluginBackend : plugins::detail::Backend {
    bool available(const std::string& n) override { return page::hasPlugin(n); }
    void call(const std::string& n, const std::string& m, const std::string& a, uint64_t id) override {
        page::callPlugin(n, m, a, id);   // ids stay far below 2^53
    }
} g_pluginBackend;

namespace {
// WebGL2 context on #canvas. After a WebGPU attempt that already took the canvas, the element is
// replaced by a clone (same id, size, classes) first; input callbacks are then registered again.
bool createWebGLContext() {
    if (g_canvasHasWebGPU) {
        page::freshCanvas();
        g_canvasHasWebGPU = false;
        page::listen();
    }
    EmscriptenWebGLContextAttributes a;
    emscripten_webgl_init_context_attributes(&a);
    a.majorVersion = 2; a.minorVersion = 0;
    // Single-sample backbuffer, as on native platforms and the WebGPU canvas: with an active PRISMA the scene
    // is drawn offscreen and only the final composite reaches the canvas, so a 4x MSAA canvas smoothed no
    // 3D edge and cost GPU time on GPU-bound devices (PowerVR GE8320, Apple A16 on WebGL2).
    a.depth = EM_TRUE; a.antialias = EM_FALSE; a.alpha = EM_FALSE;
    a.powerPreference = gfx::gpuPreference() == gfx::GpuPreference::LowPower ? EM_WEBGL_POWER_PREFERENCE_LOW_POWER
                      : gfx::gpuPreference() == gfx::GpuPreference::System ? EM_WEBGL_POWER_PREFERENCE_DEFAULT
                                                                           : EM_WEBGL_POWER_PREFERENCE_HIGH_PERFORMANCE;
    g_ctx = emscripten_webgl_create_context(kCanvas, &a);
    if (g_ctx <= 0) { emscripten_log(EM_LOG_ERROR, "WebGL2 is not available"); return false; }
    emscripten_webgl_make_context_current(g_ctx);
    emscripten_set_webglcontextlost_callback(kCanvas,nullptr,EM_TRUE,onWebGLContextLost);
    emscripten_set_webglcontextrestored_callback(kCanvas,nullptr,EM_TRUE,onWebGLContextRestored);
    return true;
}
} // namespace

void resolveContentRoot() { state().contentRoot = "/content"; }

int run(const AppConfig& cfg, AppCallbacks cb) {
    auto& S = state();
    // Never dispatch input into a client between shutdown and re-init.
    if (cb.event) {
        cb.event = [event = std::move(cb.event)](const Event& e) {
            if (g_initialized && !g_contextLost) event(e);
        };
    }
    S.cfg = cfg; S.cb = std::move(cb);
    resolveContentRoot();
    S.userDir = "/user";
    // Phones and tablets are known before init, so the first quality defaults already use the mobile
    // tiers. A touch laptop has a fine primary pointer: it stays a desktop until its first touch event.
    page::open(g_heard);
    if (page::isMobile()) S.touch = true;
    mobileCanvas = S.touch;
    updateSize();
    plugins::detail::setBackend(&g_pluginBackend);

    resolveGpuPreference(cfg);
    g_wantWebGPU = wantWebGPU(cfg, page::graphicsWish());
    g_webGPUExplicit = webGPUAskedExplicitly(cfg, page::graphicsWish());
    if (!g_wantWebGPU && !createWebGLContext()) return 1;
    page::listen();

    // userDataDir lives in IndexedDB (IDBFS). The game starts after the saved files are loaded, so
    // init() sees settings from the last visit; writes are flushed every few seconds and when the
    // page is hidden or closed (syncUserData() flushes right away).
    page::openStorage(S.userDir);
    return 0; // main returns; the runtime stays alive (EXIT_RUNTIME=0) and startAfterStorage runs the loop
}

namespace {
// Device is ready (WebGPU or WebGL2): initialise the app once and start the loop.
void startWithDevice(std::unique_ptr<gfx::Device> device) {
    auto& S = state();
    g_device = std::move(device);
    if (!g_device) {
        emscripten_log(EM_LOG_ERROR,"Nemi: unable to initialize graphics device");
        return;
    }
    if (mobileCanvas) updateSize();
    if (S.cb.init) S.cb.init(*g_device);
    g_initialized = true;
#if defined(NEMI_WEBGL_CONTEXT_ACCEPTANCE)
    ++g_testDeviceGeneration;
#endif
}
std::unique_ptr<gfx::Device> webGLFallbackDevice() {
    if (!g_ctx || g_canvasHasWebGPU) { if (!createWebGLContext()) return nullptr; }
    emscripten_webgl_make_context_current(g_ctx);
    return gfx::createGLDevice(gfx::Backend::GLES3);
}
// Asks the browser for a WebGPU device; on refusal falls back to WebGL2 on the same (or a fresh) canvas.
void requestWebGPUThen(bool startLoop) {
    g_webgpuRequestPending = true;
    const bool asked = gfx::requestWebGPUDevice(kCanvas, [startLoop](std::unique_ptr<gfx::Device> device, const std::string& error) {
        g_webgpuRequestPending = false;
        if (device) {
            g_canvasHasWebGPU = true;
            startWithDevice(std::move(device));
        } else {
            emscripten_log(EM_LOG_WARN, "Nemi: %s; using WebGL2", error.c_str());
            startWithDevice(webGLFallbackDevice());
        }
        if (startLoop) emscripten_set_main_loop_arg(frame, nullptr, 0, EM_FALSE);
    }, g_webGPUExplicit ? gfx::WebGPUAdapterFilter{} : gfx::WebGPUAdapterFilter{&webGPUAutoPrefersWebGL2});
    if (!asked) {
        g_webgpuRequestPending = false;
        emscripten_log(EM_LOG_WARN, "Nemi: WebGPU is not available in this browser; using WebGL2");
        startWithDevice(webGLFallbackDevice());
        if (startLoop) emscripten_set_main_loop_arg(frame, nullptr, 0, EM_FALSE);
    }
}
} // namespace

void startAfterStorage() {
    if (g_wantWebGPU) { requestWebGPUThen(true); return; }
    // Storage may finish while the initial context is unavailable. Let
    // the restore path create the first device and initialise the app once.
    if (g_contextLost || g_contextRestorePending) {
        emscripten_set_main_loop_arg(frame, nullptr, 0, EM_FALSE);
        return;
    }
    startWithDevice(gfx::createGLDevice(gfx::Backend::GLES3));
    if (!g_device) return;
    emscripten_set_main_loop_arg(frame, nullptr, 0, EM_FALSE);
}

void syncUserData() { page::save(); }

std::string clipboardText() { return state().clipboard; }
bool openUrl(const std::string& url) {
    if (!detail::urlAllowed(url)) return false;
    page::openAddress(url);
    return true;
}
void setClipboardText(const std::string& s) {
    state().clipboard = s;
    page::copy(s);
}

} // namespace nemi::platform

#if defined(NEMI_WEBGL_CONTEXT_ACCEPTANCE)
extern "C" {
EMSCRIPTEN_KEEPALIVE int nemi_web_test_generation() {
    return int(nemi::platform::g_testDeviceGeneration);
}
EMSCRIPTEN_KEEPALIVE int nemi_web_test_frames() {
    return int(nemi::platform::g_testRenderedFrames);
}
EMSCRIPTEN_KEEPALIVE int nemi_web_test_losses() {
    return int(nemi::platform::g_testContextLosses);
}
EMSCRIPTEN_KEEPALIVE int nemi_web_test_suspended() {
    return nemi::platform::g_contextLost ? 1 : 0;
}
}
#endif

int main(int argc, char** argv) { return nemiMain(argc, argv); }
