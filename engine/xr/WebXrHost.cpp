// Nemi XR · WebXR session host, Emscripten implementation (roadmap xr-ar, stage X9b). See WebXrHost.h.
// engine/platform/web/fledge/web/xr.fdg owns the XRSession and packs frames into the rows given here; this file
// decodes them and runs the platform frame. No action logic here: InputFlow
// resolves bindings from the XrInput this host feeds.
#if defined(__EMSCRIPTEN__) && defined(NEMI_WEB_XR)
#include "WebXrHost.h"

#include "engine/gfx/gl/GlExternalBlit.h"
#include "engine/platform/input/XrInput.h"

#include "engine/platform/web/fledge/Web.h"
#include "engine/platform/web/fledge/generated/nemi_web_fdg.h"

#include <emscripten.h>
#include <emscripten/html5.h>

namespace nemi::platform::detail { void runWebFrame(); }

namespace {
struct HostState {
    bool initialized = false, supportedVr = false, supportedAr = false;
    bool active = false, inFrame = false;
    nemi::platform::webxr::Mode mode = nemi::platform::webxr::Mode::Vr;
    nemi::lib::gameplay::enhanced::XrInput* input = nullptr;
    nemi::xr::ArBackend* ar = nullptr;
    std::vector<nemi::xr::WebXrView> views;
    nemi::xr::WebXrDecoded decoded;
    std::vector<float> frameRow, viewRow;
    unsigned framebuffer = 0;
    void* page = nullptr;   // the browser's side; null without WebXR
};
HostState& host() { static HostState s; return s; }

void supportedIs(void*, bool headset, bool ar) {
    host().supportedVr = headset;
    host().supportedAr = ar;
}
void started(void*, bool ar) {
    auto& h = host();
    h.active = true;
    h.mode = ar ? nemi::platform::webxr::Mode::Ar : nemi::platform::webxr::Mode::Vr;
    emscripten_pause_main_loop();  // the XR session's frame loop drives frames now
}
void ended(void*) {
    auto& h = host();
    h.active = false;
    h.views.clear();
    h.decoded = {};
    if (h.input) h.input->focusLost();
    emscripten_resume_main_loop();
}
void* room(void*, int32_t numbers, bool views) {
    auto& row = views ? host().viewRow : host().frameRow;
    if (row.size() < size_t(numbers)) row.resize(size_t(numbers) * 2);
    return row.data();
}
void frame(void*, int32_t length, int32_t viewLength, int32_t framebuffer) {
    auto& h = host();
    if (!h.active || length <= 0) return;
    nemi::lib::gameplay::enhanced::XrFrame xrFrame;
    nemi::xr::ArFrame arFrame;
    nemi::xr::WebXrDecoded decoded;
    if (!nemi::xr::decodeWebXrFrame({h.frameRow.data(), size_t(length)}, xrFrame, &arFrame, &decoded)) return;
    if (h.input) h.input->submit(xrFrame);
    if (h.ar && decoded.hasAr) h.ar->pending = std::move(arFrame);
    h.views = nemi::xr::decodeWebXrViews({h.viewRow.data(), size_t(viewLength)});
    h.decoded = std::move(decoded);
    h.framebuffer = unsigned(framebuffer);
    h.inFrame = true;
    nemi::platform::detail::runWebFrame();
    h.inFrame = false;
}
} // namespace

namespace nemi::platform::webxr {
namespace {
void ensureInstalled() {
    auto& h = host();
    if (h.initialized) return;
    h.initialized = true;
    nemi::web::hearErrors();
    h.page = nemi_web_fdg_xr_open({supportedIs, nullptr}, {started, nullptr}, {ended, nullptr}, {room, nullptr}, {frame, nullptr});
    nemi_web_fdg_keep();
}
} // namespace

bool available() { ensureInstalled(); return host().page != nullptr; }
bool supported(Mode m) { ensureInstalled(); return m == Mode::Ar ? host().supportedAr : host().supportedVr; }
bool start(Mode m) {
    if (!supported(m) || host().active) return false;
    nemi_web_fdg_xr_start(host().page, m == Mode::Ar);
    return true;
}
void end() { if (host().active) nemi_web_fdg_xr_stop(host().page); }
bool active() { return host().active; }
Mode mode() { return host().mode; }
void attachInput(lib::gameplay::enhanced::XrInput* input) { host().input = input; }
void attachAr(xr::ArBackend* backend) { host().ar = backend; }
bool inXrFrame() { return host().inFrame; }
const std::vector<xr::WebXrView>& views() { return host().views; }
const xr::WebXrDecoded& decoded() { return host().decoded; }
bool present(gfx::Device& device, std::span<const gfx::TextureHandle> targets) {
    auto& h = host();
    if (!h.inFrame || targets.size() != h.views.size()) return false;
    bool ok = true;
    for (std::size_t i = 0; i < targets.size(); ++i) {
        const auto& v = h.views[i];
        ok = gfx::blitGlColorToFramebuffer(device, targets[i], h.framebuffer, v.x, v.y, v.width, v.height) && ok;
    }
    return ok;
}
} // namespace nemi::platform::webxr

#endif
