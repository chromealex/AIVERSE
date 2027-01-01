// iOS: the view, its scene, touches and keyboards are Fledge (engine/platform/apple/fledge/apple/phone.fdg); here are the device and the program's
// callbacks.
#include "engine/platform/apple/AppleCalls.h"

#include <algorithm>
#include <memory>

namespace nemi::platform {
using detail::state;

namespace {
int g_argc = 0;
char** g_argv = nullptr;
std::unique_ptr<gfx::Device> g_device;
void* g_view = nullptr;
bool g_closing = false;   // stopTextInput() closes the keyboard, not the person
double g_last = 0;

double renderScale() {
    const char* setting = std::getenv("NEMI_RENDER_SCALE");
    if (!setting) return 1;
    char* end = nullptr;
    const double v = std::strtod(setting, &end);
    return end != setting && *end == '\0' && v > 0 ? std::clamp(v, 0.25, 1.0) : 1;
}

void edges(void*, double l, double t, double r, double b) { detail::setSafeArea({float(l), float(t), float(r), float(b)}); }

void happened(void*, int32_t kind, float x, float y, float a, float b, int64_t code, int32_t mods) {
    const Event e = apple::event(kind, x, y, a, b, code, mods, KeyCodes::IOS);
    if (e.type == EventType::KeyDown || e.type == EventType::KeyUp) {
        if (e.key == Key::Unknown) return;
        // The view has given the text already, Backspace and Return with it.
        if (state().textInput && (e.key == Key::Backspace || e.key == Key::Enter || e.key == Key::Space || (e.key >= Key::A && e.key <= Key::Num9))) return;
    }
    detail::dispatch(e);
}

void made(void*, void* view, void* layer) {
    g_view = view;
    g_device = gfx::createMetalDevice(layer);
    if (state().cb.init) state().cb.init(*g_device);
}

void turn(void*) {
    auto& S = state();
    if (S.fbW <= 0 || S.fbH <= 0) return;
    const double now = apple::now(), dt = detail::frameTime(now, g_last, false);
    apple::beforeFrame();
    g_last = now;
    pulse::timed(pulse::Phase::Begin, [&] { g_device->beginFrame(S.fbW, S.fbH); });
    if (S.cb.frame) S.cb.frame(*g_device, dt);
    pulse::timed(pulse::Phase::End, [&] { g_device->endFrame(); });
    if (S.cb.afterFrame) S.cb.afterFrame(*g_device);
}

void closed(void*) {
    if (state().cb.shutdown) state().cb.shutdown();
    g_device.reset();
}
} // namespace

void detail::showSoftKeyboard(bool show, const TextInputArea&) {
    if (!g_view) return;
    g_closing = !show;
    nemi_apple_fdg_phone_keyboard(g_view, show);
    g_closing = false;
}

const char* name() { return "ios"; }
void setTitle(const std::string&) {}
void resolveContentRoot() { state().contentRoot = apple::text(nemi_apple_fdg_content()); }

int run(const AppConfig& cfg, AppCallbacks cb) {
    auto& S = state();
    S.cfg = cfg; S.cb = std::move(cb);
    S.touch = true;
    resolveContentRoot();
    if (const std::string documents = apple::text(nemi_apple_fdg_folder(9)); !documents.empty()) S.userDir = documents;
    return nemi_apple_fdg_phone_run(
        g_argc, g_argv, renderScale(), {apple::sized, nullptr}, {edges, nullptr}, {happened, nullptr},
        {[](void*, fl_str t) { detail::dispatchText(apple::text(t)); }, nullptr}, {[](void*) { detail::dispatchKeyPress(Key::Backspace); }, nullptr},
        {[](void*) { return state().textInput; }, nullptr}, {[](void*) { if (!g_closing) detail::textInputEndedByUser(); }, nullptr},
        {[](void*, double height) { detail::setKeyboardHeight(float(height)); }, nullptr}, {made, nullptr}, {turn, nullptr},
        {[](void*) { g_last = apple::now(); }, nullptr}, {closed, nullptr});
}
} // namespace nemi::platform

int main(int argc, char** argv) { nemi::platform::g_argc = argc; nemi::platform::g_argv = argv; return nemiMain(argc, argv); }
