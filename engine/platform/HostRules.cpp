// The host side of engine/fledge/game_settings.fdg and engine/fledge/host_rules.fdg.
#include "HostRules.h"

#include "GraphicsSettings.h"
#include "WindowPresence.h"
#include "WindowSettings.h"
#include "android/InputWatchdog.h"
#include "engine/fledge/Call.h"

#include <cstddef>
#include <cstdlib>

namespace nemi::platform {
using namespace fledge::detail;

namespace {
std::string_view word(const char* s) { return s ? std::string_view(s) : std::string_view(); }
} // namespace

const char* windowModeId(AppConfig::WindowMode mode, bool resizable) {
    return mode == AppConfig::WindowMode::Maximized    ? "maximized"
           : mode == AppConfig::WindowMode::Fullscreen ? "fullscreen"
           : resizable                                 ? "windowed"
                                                       : "fixed";
}

std::vector<std::string> windowSettingsProblems(const Json& window) {
    const std::string json = window.dump(-1);
    const SmallMemory memory;
    return texts(nemi_fdg_window_problems(given(json)));
}

void applyWindowSettings(AppConfig& cfg, const Json& window, const std::string& platform, bool keepSize) {
    if (!window.isObject()) return;
    const std::string json = window.dump(-1);
    const SmallMemory memory;
    const WindowPlan p = nemi_fdg_window_plan(given(json), given(platform), cfg.width, cfg.height, keepSize);
    cfg.width = p.width;
    cfg.height = p.height;
    cfg.minWidth = p.min_width;
    cfg.minHeight = p.min_height;
    cfg.windowMode = p.mode == 1 ? AppConfig::WindowMode::Maximized : p.mode == 2 ? AppConfig::WindowMode::Fullscreen : AppConfig::WindowMode::Windowed;
    cfg.resizable = p.resizable;
    cfg.keepAspect = p.keep_aspect;
    cfg.allowFullscreen = p.allow_fullscreen;
}

bool graphicsNameValid(const std::string& name) { return nemi_fdg_graphics_known(given(name)); }

std::vector<std::string> graphicsSettingsProblems(const Json& value) {
    const std::string json = value.dump(-1);
    const SmallMemory memory;
    return texts(nemi_fdg_graphics_problems(given(json)));
}

void applyGraphicsSettings(AppConfig& cfg, const Json& value, const std::string& platform) {
    if (!cfg.graphics.empty()) return;
    const std::string json = value.dump(-1);
    const SmallMemory memory;
    cfg.graphics = text(nemi_fdg_graphics_name(given(json), given(platform)));
}

void applyGpuSettings(AppConfig& cfg, const Json& game, const std::string& platform) {
    if (!cfg.gpu.empty() || game["gpu"].isNull()) return;
    cfg.gpu = gfx::gpuPreferenceName(gpuPreferenceFor(game, platform));
}

bool wantWebGPU(const AppConfig& cfg, const std::string& urlOverride, bool byDefault) {
    return nemi_fdg_web_gpu(given(cfg.graphics), given(urlOverride), byDefault);
}

std::string webGPUAutoPrefersWebGL2(const std::string& vendor, const std::string& architecture, const std::string& description) {
    const SmallMemory memory;
    return text(nemi_fdg_web_gpu_slow(given(vendor), given(architecture), given(description)));
}

bool gpuPlatformValid(const std::string& platform) { return nemi_fdg_two_gpus(given(platform)); }

std::vector<std::string> gpuSettingsProblems(const Json& value) {
    const std::string json = value.dump(-1);
    const SmallMemory memory;
    return texts(nemi_fdg_gpu_problems(given(json)));
}

gfx::GpuPreference gpuPreferenceFor(const Json& game, const std::string& platform) {
    const std::string json = game["gpu"].dump(-1);
    const SmallMemory memory;
    return gfx::GpuPreference(nemi_fdg_gpu_choice(given(json), given(platform)));
}

Json withGpuPreference(const Json& game, const std::string& platform, gfx::GpuPreference pref) {
    const std::string json = game["gpu"].dump(-1);
    const SmallMemory memory;
    return Json::parse(text(nemi_fdg_gpu_with(given(json), given(platform), int32_t(pref))));
}

WindowPresence windowPresenceFrom(const char* background, const char* noFocus, bool agentRun) {
    return WindowPresence(nemi_fdg_window_presence(given(word(background)), given(word(noFocus)), agentRun));
}

bool agentRunFrom(const std::function<const char*(const char*)>& get) {
    GivenTexts flags;
    for (const char* name : kAgentRunEnv) flags.list.push_back(given(word(get(name))));
    return nemi_fdg_window_agent(flags);
}

WindowPresence windowPresenceArgument(const char* arg) { return WindowPresence(nemi_fdg_window_asked(given(word(arg)))); }

namespace detail {

static_assert(sizeof(HeldInput::Touch) == sizeof(HeldTouch) && offsetof(HeldInput::Touch, y) == offsetof(HeldTouch, y));

bool InputStall::stalled(int64_t lastPollNs, int64_t nowNs) { return nemi_fdg_input_stalled(lastPollNs, nowNs, kStallNs); }

void HeldInput::touchMove(int32_t id, float x, float y) {
    const size_t n = touches_.size();
    touches_.resize(n + 1);
    touches_.resize(size_t(nemi_fdg_held_touch(items(std::span(touches_)), int32_t(n), HeldTouch{id, x, y})));
}
void HeldInput::touchEnd(int32_t id) {
    touches_.resize(size_t(nemi_fdg_held_touch_gone(items(std::span(touches_)), int32_t(touches_.size()), id)));
}
void HeldInput::keyDown(int key) {
    const size_t n = keys_.size();
    keys_.resize(n + 1);
    keys_.resize(size_t(nemi_fdg_held_key(items(std::span(keys_)), int32_t(n), key)));
}
void HeldInput::keyUp(int key) { keys_.resize(size_t(nemi_fdg_held_key_gone(items(std::span(keys_)), int32_t(keys_.size()), key))); }

std::vector<int32_t> typedText(const std::string& utf8) {
    const SmallMemory memory;
    return copiedAs<int32_t>(nemi_fdg_typed(given(utf8)));
}

bool urlAllowed(const std::string& url) { return nemi_fdg_may_open(given(url)); }

bool contentNameInside(const std::string& name) { return nemi_fdg_content_inside(given(name)); }

std::string contentNameBelow(const std::string& path, const std::string& root) {
    const SmallMemory memory;
    return text(nemi_fdg_content_below(given(path), given(root)));
}

std::string contentFullPath(const std::string& path, const std::string& root) {
    const SmallMemory memory;
    return text(nemi_fdg_content_whole(given(path), given(root)));
}

std::vector<std::string> contentPlaces(const std::string& name, const std::string& root, const std::string& hosted, const std::string& own) {
    const SmallMemory memory;
    return texts(nemi_fdg_content_places(given(name), given(root), given(hosted), given(own)));
}

ContentSources contentSources(const std::string& packagingJson, const std::string& more) {
    const SmallMemory memory;
    std::vector<std::string> said = texts(nemi_fdg_content_sources(given(packagingJson), given(more)));
    ContentSources out;
    out.autoDownload = said[0] == "1";
    out.waitSeconds = std::atof(said[1].c_str());
    out.urls.assign(said.begin() + 2, said.end());
    return out;
}

double frameTime(double now, double last, bool fixed) { return nemi_fdg_frame_time(now, last, fixed); }

std::vector<uint8_t> pictureColours(const uint8_t* rgba, int width, int height, bool upward) {
    const size_t n = size_t(width) * size_t(height);
    std::vector<uint8_t> out(n * 3);
    nemi_fdg_host_picture(items(std::span(rgba, n * 4)), width, height, upward, items(std::span(out)));
    return out;
}

bool pointerFits(int width, int height, int x, int y) { return nemi_fdg_host_pointer_fits(width, height, x, y); }

void pointerPixels(const uint8_t* rgba, uint8_t* out, int width, int height) {
    const size_t n = size_t(width) * size_t(height);
    nemi_fdg_host_pointer(items(std::span(rgba, n * 4)), items(std::span(out, n * 4)), int32_t(n));
}

void keepWindowShape(int32_t (&rect)[4], int edge, int borderX, int borderY, float aspect) {
    nemi_fdg_window_shape(items(std::span(rect)), edge, borderX, borderY, aspect);
}

double memoryLine(const std::string& meminfo, const std::string& name) {
    const SmallMemory memory;
    return nemi_fdg_host_memory(given(meminfo), given(name));
}

int heatLevel(int status, bool android) { return nemi_fdg_host_heat(status, android); }

} // namespace detail
} // namespace nemi::platform
