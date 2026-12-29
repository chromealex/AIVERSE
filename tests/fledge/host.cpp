// Plugins, settings of the window and the graphics, keys, typed text, laptops with two GPUs, held input and the headset without one: the
// numbers are those of the C++ that these rules had before Fledge.
#include "engine/platform/GraphicsSettings.h"
#include "engine/platform/HostRules.h"
#include "engine/platform/KeyNames.h"
#include "engine/platform/PluginJson.h"
#include "engine/platform/Plugins.h"
#include "engine/platform/WindowPresence.h"
#include "engine/platform/WindowSettings.h"
#include "engine/platform/XrSimulator.h"
#include "engine/platform/android/InputWatchdog.h"
#if defined(__linux__)
#include "engine/platform/linux/GpuOffload.h"
#endif

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

using namespace nemi;
namespace pl = nemi::platform;
namespace pj = nemi::plugins::json;

namespace {

struct Sum {
    uint64_t h = 0xcbf29ce484222325ull, n = 0;
    void bytes(const void* p, size_t size) {
        for (size_t i = 0; i < size; ++i) h = (h ^ static_cast<const unsigned char*>(p)[i]) * 0x100000001b3ull;
        ++n;
    }
    void add(const std::string& s) { add(int64_t(s.size())); bytes(s.data(), s.size()); }
    void add(const char* s) { add(std::string(s ? s : "-")); }
    void add(const std::vector<std::string>& list) { add(int64_t(list.size())); for (const auto& s : list) add(s); }
    void add(float v) { if (v == 0) v = 0; bytes(&v, sizeof v); }
    void add(double v) { if (v == 0) v = 0; bytes(&v, sizeof v); }
    void add(int64_t v) { bytes(&v, sizeof v); }
    void add(int v) { add(int64_t(v)); }
    void add(bool v) { add(int64_t(v)); }
};

struct Random {
    uint64_t s;
    uint32_t operator()() { s = s * 6364136223846793005ull + 1442695040888963407ull; return uint32_t(s >> 33); }
    int below(int n) { return int((*this)() % uint32_t(n)); }
    bool one(int n) { return below(n) == 0; }
    template <class T, size_t N> const T& of(const T (&list)[N]) { return list[size_t(below(int(N)))]; }
    float part() { return float(below(20001) - 10000) / 10000.0f; }
};

const char* const kFields[] = {"android", "ios", "web", "macos", "windows", "linux", "desktop", "default", "id", "price", "a b", "\\u0416", "x\\n"};
const char* const kScalars[] = {"null", "true", "false", "0", "-1.50", "12345678901234567890", "1e-7", "\"\"", "\"A\"", "\"a\\\"b\\\\/\\/\\b\\f\\n\\r\\t\"",
                                "\"\\u00e9\\u20AC\\ud83d\\ude00\"", "\"\\ud800x\"", "\"\\udc00\\ud801\\u0041\"", "\"Ёж // not /* a comment */\"", "\"\x01\x1f\x7f\"", "\"1\"", "\" 12abc\""};

std::string document(Random& r, int depth) {
    if (depth <= 0 || r.one(3)) return r.of(kScalars);
    const bool fields = !r.one(3);
    const bool systems = r.one(2);
    std::string s = fields ? "{" : "[";
    const int n = r.below(5);
    for (int i = 0; i < n; ++i) {
        if (i) s += r.one(4) ? " ,\n" : ",";
        if (fields) {
            const int name = systems ? r.below(8) : r.below(13);
            s += std::string("\"") + kFields[name] + "\"" + (r.one(4) ? " : " : ":");
        }
        s += document(r, depth - 1);
    }
    return s + (fields ? "}" : "]");
}

void keep(Sum& sum, const pj::Value& v) {
    sum.add(int(v.type)); sum.add(v.b); sum.add(v.s);
    sum.add(v.str("?")); sum.add(v.num(-7)); sum.add(v.i64(-7)); sum.add(v.boolean(true));
    for (const auto& x : v.arr) keep(sum, x);
    for (const auto& m : v.obj) { sum.add(m.first); keep(sum, m.second); }
}

Sum texts() {
    Sum sum;
    Random r{1};
    const char* const systems[] = {"android", "ios", "web", "macos", "windows", "linux", "other"};
    for (int i = 0; i < 20000; ++i) {
        std::string s = document(r, 5);
        if (r.one(3)) {   // something is wrong with it
            const int kind = r.below(3);
            const size_t at = size_t(r.below(int(s.size())));
            const char odd = "\"\\{}[],:u0x/*\n"[r.below(14)];
            if (kind == 0) s.resize(at);
            else if (kind == 1) s[at] = odd;
            else s.insert(at, 1, odd);
        }
        pj::Value v;
        std::string error;
        const bool good = pj::parse(s, v, &error);
        sum.add(good); sum.add(error);
        keep(sum, v);
        sum.add(pj::dump(v));
        const char* const system = r.of(systems);
        sum.add(plugins::detail::resolvePlatformValues(s, system));
        sum.add(pj::quote(s));
        for (int k = r.below(4); k > 0; --k) {
            const size_t at = size_t(r.below(int(s.size()) + 1));
            s.insert(at, r.one(2) ? "// x \"\n" : "/* \" * */");
        }
        sum.add(pj::stripComments(s));
    }
    for (int depth : {63, 64, 65, 66}) {
        pj::Value v;
        std::string error;
        const std::string deep = std::string(size_t(depth), '[') + std::string(size_t(depth), ']');
        sum.add(pj::parse(deep, v, &error)); sum.add(error);
    }
    pj::Value built = pj::Value::object();
    built.set("n", pj::Value::number("")).set("s", pj::Value::string("a\"")).set("n", pj::Value::number(int64_t(-5))).set("l", pj::Value::array().push(pj::Value()).push(pj::Value::boolean_(true)));
    sum.add(pj::dump(built));
    return sum;
}

std::string block(Random& r, bool inside) {
    const char* const sizes[] = {"0", "1280", "720", "960.75", "-1", "-0.5", "16384", "16385", "100000000000", "\"big\"", "null", "320", "200"};
    const char* const modes[] = {"\"windowed\"", "\"fixed\"", "\"maximized\"", "\"fullscreen\"", "\"big\"", "3", "null"};
    const char* const flags[] = {"true", "false", "1", "\"true\""};
    std::string s;
    const auto field = [&](const char* name, const std::string& value) { s += (s.empty() ? "\"" : ",\"") + std::string(name) + "\":" + value; };
    if (r.one(2)) { const char* const m = r.of(modes); field("mode", m); }
    for (const char* k : {"width", "height", "minWidth", "minHeight"}) if (r.one(2)) { const char* const v = r.of(sizes); field(k, v); }
    for (const char* k : {"resizable", "keepAspect", "allowFullscreen"}) if (r.one(3)) { const char* const v = r.of(flags); field(k, v); }
    if (inside) for (const char* k : {"macos", "windows", "linux"}) if (r.one(3)) field(k, r.one(8) ? std::string("5") : block(r, false));
    return "{" + s + "}";
}

Sum settings() {
    Sum sum;
    Random r{2};
    const char* const systems[] = {"macos", "windows", "linux", "android", "web"};
    const char* const names[] = {"\"gl\"", "\"vulkan\"", "\"webgpu\"", "\"webgl2\"", "\"metal\"", "7", "null", "\"high-performance\"", "\"low-power\"", "\"system\"", "\"fast\""};
    for (int i = 0; i < 20000; ++i) {
        const std::string text = r.one(40) ? "[1]" : r.one(40) ? "null" : block(r, true);
        const Json window = Json::parse(text);
        sum.add(pl::windowSettingsProblems(window));
        pl::AppConfig cfg;
        cfg.width = 100 + r.below(2000); cfg.height = 100 + r.below(2000);
        const char* const system = r.of(systems);
        const bool keepSize = r.one(2);
        pl::applyWindowSettings(cfg, window, system, keepSize);
        for (const int v : {cfg.width, cfg.height, cfg.minWidth, cfg.minHeight, int(cfg.windowMode), int(cfg.resizable), int(cfg.keepAspect), int(cfg.allowFullscreen)}) sum.add(v);
        sum.add(pl::windowModeId(cfg.windowMode, cfg.resizable));

        std::string choice = r.of(names);
        if (r.one(2)) {
            choice = "{";
            for (const char* s : systems) if (r.one(2)) choice += (choice.size() > 1 ? ",\"" : "\"") + std::string(s) + "\":" + r.of(names);
            choice += "}";
        }
        const Json value = Json::parse(choice);
        Json game = Json::object();
        game.set("gpu", value);
        sum.add(pl::graphicsSettingsProblems(value));
        sum.add(pl::gpuSettingsProblems(value));
        pl::AppConfig own;
        if (r.one(8)) own.graphics = "gl";
        if (r.one(8)) own.gpu = "system";
        pl::applyGraphicsSettings(own, value, system);
        pl::applyGpuSettings(own, game, system);
        sum.add(own.graphics); sum.add(own.gpu);
        sum.add(int(pl::gpuPreferenceFor(game, system)));
        const auto wish = gfx::GpuPreference(r.below(3));
        sum.add(pl::withGpuPreference(game, r.one(3) ? "" : system, wish).dump(-1));
        sum.add(pl::gpuPlatformValid(system));
    }
    for (const char* name : {"", "gl", "vulkan", "webgpu", "webgl2"})
        for (const char* asked : {"", "gl", "gles", "webgl", "webgl2", "webgpu", "metal"}) {
            pl::AppConfig cfg;
            cfg.graphics = name;
            sum.add(pl::wantWebGPU(cfg, asked)); sum.add(pl::webGPUAskedExplicitly(cfg, asked)); sum.add(pl::graphicsNameValid(asked));
        }
    for (const char* vendor : {"", "Qualcomm", "apple"})
        for (const char* kind : {"", "adreno-6xx", "Adreno-7xx", "adreno-x1", "metal-3"})
            for (const char* about : {"", "Adreno (TM) 610", "adreno 830", "Adreno X1-85", "adreno", "Mali 610", "adreno         7", "adreno 1 9"})
                sum.add(pl::webGPUAutoPrefersWebGL2(vendor, kind, about));
    for (const char* a : {static_cast<const char*>(nullptr), "", "0", "1", "yes", "false"})
        for (const char* b : {static_cast<const char*>(nullptr), "", "0", "1", "yes"}) {
            for (const bool agent : {false, true}) sum.add(int(pl::windowPresenceFrom(a, b, agent)));
            sum.add(pl::agentRunFrom([&](const char* n) -> const char* { return !std::strcmp(n, "CI") ? a : !std::strcmp(n, "CLAUDECODE") ? b : nullptr; }));
        }
    for (const char* a : {static_cast<const char*>(nullptr), "", "--no-focus", "--background", "--project"}) sum.add(int(pl::windowPresenceArgument(a)));
    return sum;
}

Sum keys() {
    Sum sum;
    for (int i = 0; i < 90; ++i) sum.add(pl::keyName(pl::Key(i)));
    for (int s = 0; s < 5; ++s) {
        for (unsigned long c = 0; c < 700; ++c) sum.add(int(pl::keyFromCode(pl::KeyCodes(s), c)));
        for (unsigned long c = 0xFE00; c < 0x10000; ++c) sum.add(int(pl::keyFromCode(pl::KeyCodes(s), c)));
    }
    for (int i = 0; i < 83; ++i) {
        const std::string name = pl::keyName(pl::Key(i));
        for (const std::string& s : {name, "Key" + name, name + " ", name.size() > 1 ? name.substr(1) : name}) {
            sum.add(int(pl::keyFromName(s)));
            if (s.back() != ' ') sum.add(int(pl::keyFromBrowser(s)));   // no browser sends a space; the old rules read "F1 " as F1
        }
    }
    for (const char* s : {"", "a", "z", "5", "Shift", "Ctrl", "Alt", "Super", "shift", "ArrowLeft", "ArrowRight", "ArrowUp", "ArrowDown", "ShiftLeft", "ShiftRight", "ControlLeft",
                          "ControlRight", "AltLeft", "AltRight", "MetaLeft", "MetaRight", "F0", "F13", "F19", "F1", "F10", "KeyAB", "Digit12", "Key", "Digit", "Numpad1"}) {
        sum.add(int(pl::keyFromName(s))); sum.add(int(pl::keyFromBrowser(s)));
    }
    return sum;
}

Sum host() {
    using namespace pl::detail;
    Sum sum;
    Random r{3};
    const char* const pieces[] = {"a", "/", "\\", "..", ".", ":", "Ж", "€", "😀", "\n", "\r", "\t", "\b", "\x7f", "\x80", "\xc3", "\xe2\x82", "\xf0\x9f", "content", "engine/", "root", "https://", "mailto:"};
    const auto text = [&](int most) { std::string s; for (int n = r.below(most); n > 0; --n) s += r.of(pieces); return s; };
    for (int i = 0; i < 40000; ++i) {
        const std::string a = text(9);
        const std::string b = r.one(2) ? "/home/root" : text(3);
        for (const int32_t c : typedText(a)) sum.add(int(c));
        sum.add(contentNameInside(a));
        sum.add(contentNameBelow(b + (r.one(2) ? "/" : "") + a, b));
        sum.add(contentFullPath(a, b));
        const char* const hosted = r.one(2) ? "" : "hosted";
        sum.add(contentPlaces(a, b, hosted, r.one(2) ? "" : "own"));
        sum.add(urlAllowed(a)); sum.add(urlAllowed("http://" + a));
    }
    const char* const packs[] = {"", "null", "{}", "{\"sources\":[\"https://a\",\"\",5],\"waitSeconds\":7}", "{\"autoDownload\":false,\"waitSeconds\":\"x\"}", "{\"autoDownload\":1,\"waitSeconds\":0}"};
    for (const char* p : packs)
        for (const char* more : {"", ";", "x;y", ";;z;"}) {
            const ContentSources s = contentSources(p, more);
            sum.add(s.urls); sum.add(s.autoDownload); sum.add(s.waitSeconds);
        }
    for (const double now : {0.5, 1.0, 1.01, 3.0})
        for (const double last : {-1.0, 0.0, 0.99, 1.0, 2.0})
            for (const bool fixed : {false, true}) sum.add(frameTime(now, last, fixed));
    for (int i = 0; i < 60; ++i) {
        const int w = 1 + r.below(40);
        const int h = 1 + r.below(40);
        std::vector<uint8_t> px(size_t(w * h * 4));
        for (auto& c : px) c = uint8_t(r.below(256));
        for (const bool up : {false, true}) { const auto rgb = pictureColours(px.data(), w, h, up); sum.bytes(rgb.data(), rgb.size()); }
        std::vector<uint8_t> out(px.size());
        pointerPixels(px.data(), out.data(), w, h);
        sum.bytes(out.data(), out.size());
        for (const int x : {-1, 0, 5, 39}) sum.add(pointerFits(w * (r.one(4) ? 9 : 1), h - 1, x, 0));
    }
    for (int i = 0; i < 4000; ++i) {
        const int left = r.below(400), top = r.below(400);
        const int width = 50 + r.below(1500), height = 50 + r.below(1500);
        int32_t rect[4] = {left, top, left + width, top + height};
        const int edge = 1 + r.below(8);
        const float aspect = 0.5f + float(r.below(200)) / 100.0f;
        keepWindowShape(rect, edge, 16, 39, aspect);
        for (const int32_t v : rect) sum.add(int(v));
    }
    const std::string info = "MemTotal:       16384256 kB\nMemFree:          123 kB\nMemAvailable:    8000001 kB\nEmpty:\n";
    for (const char* n : {"MemTotal", "MemFree", "MemAvailable", "Mem", "Empty", "Cached"}) sum.add(memoryLine(info, n));
    for (int s = -2; s < 9; ++s) { sum.add(heatLevel(s, true)); sum.add(heatLevel(s, false)); }

    HeldInput held;
    for (int i = 0; i < 20000; ++i) {
        const int id = r.below(12);
        const int kind = r.below(5);
        if (kind < 2) held.touchMove(id, r.part(), 1);
        else if (kind == 2) held.touchEnd(id);
        else if (kind == 3) held.keyDown(id);
        else held.keyUp(id);
        if (r.one(50)) {
            for (const auto& t : held.takeTouches()) { sum.add(int(t.id)); sum.add(t.x); sum.add(t.y); }
            for (const int k : held.takeKeys()) sum.add(k);
        }
        sum.add(int(held.touches() * 100 + held.keys()));
    }
    for (const int64_t now : {int64_t(0), int64_t(1), InputStall::kStallNs, InputStall::kStallNs + 1})
        for (const int64_t last : {int64_t(-1), int64_t(0), int64_t(1)}) sum.add(InputStall::stalled(last, now));
    return sum;
}

#if defined(__linux__)
Sum laptops() {
    Sum sum;
    Random r{4};
    const char* const addresses[] = {"0000:00:02.0", "0000:01:00.0", "0000:05:00.0", "0000:03:00.1"};
    const char* const drivers[] = {"i915", "amdgpu", "nvidia", "nouveau", "vfio-pci", ""};
    const unsigned vendors[] = {0x10de, 0x8086, 0x1002, 0x1234};
    const uint64_t sizes[] = {0, 512ull << 20, 3ull << 30, 8ull << 30, (3ull << 30) - 1};
    for (int i = 0; i < 20000; ++i) {
        std::vector<pl::LinuxGpu> gpus(size_t(r.below(4)));
        for (auto& g : gpus) {
            g.address = r.of(addresses); g.driver = r.of(drivers); g.vendor = r.of(vendors); g.vramBytes = r.of(sizes); g.boot = r.one(2);
            sum.add(int(pl::linuxGpuKind(g)));
        }
        const auto o = pl::chooseGpuOffload(gpus, gfx::GpuPreference(r.one(8) ? r.below(3) : 0));
        sum.add(o.variable); sum.add(o.value); sum.add(o.address);
    }
    return sum;
}
#endif

void keep(Sum& sum, const pl::XrSimulator& sim, const lib::gameplay::inputflow::XrFrame& f) {
    const auto pose = [&](const lib::gameplay::inputflow::XrPose& p) {
        for (const float v : {p.position.x, p.position.y, p.position.z, p.orientation.x, p.orientation.y, p.orientation.z, p.orientation.w}) sum.add(v);
        sum.add(p.valid);
    };
    sum.add(f.time); sum.add(sim.handMode()); sum.add(int(sim.activeHand()));
    pose(f.head);
    for (const auto& pad : f.controllers) {
        sum.add(pad.active); sum.add(pad.profile);
        pose(pad.grip); pose(pad.aim);
        for (const float v : pad.buttons) sum.add(v);
        for (const float v : pad.axes) sum.add(v);
    }
    for (const auto& hand : f.hands) {
        sum.add(hand.tracked);
        for (const auto& j : hand.joints) { pose(j.pose); sum.add(j.radius); }
    }
}

Sum headset() {
    namespace fl = lib::gameplay::inputflow;
    using pl::Key;
    Sum sum;
    Random r{5};
    const Key keys[] = {Key::W, Key::A, Key::S, Key::D, Key::Q, Key::E, Key::I, Key::J, Key::K, Key::L, Key::U, Key::O, Key::Tab, Key::H, Key::G, Key::P, Key::Z, Key::X, Key::M,
                        Key::Left, Key::Right, Key::Up, Key::Down};
    for (int round = 0; round < 20; ++round) {
        pl::XrSimulatorOptions o;
        if (round % 2) o = {1.1f, 2.0f, 0.9f, 0.01f};
        pl::XrSimulator sim(o);
        sim.setHandMode(round % 3 == 0);
        if (round == 7) sim.setHead({1, 2, 3}, 0.4f, -0.2f);
        if (round == 8) sim.setActiveHand(pl::XrSimulator::ActiveHand::Both);
        for (int i = 0; i < 150; ++i) {
            for (int n = r.below(3); n > 0; --n) {
                const Key key = r.of(keys);
                sim.input().setControl({fl::Device::Keyboard, int(key), 0}, r.one(2) ? 1.0f : 0.0f);
            }
            if (r.one(6)) {
                const int button = r.below(3);
                sim.input().setControl({fl::Device::MouseButton, button, 0}, r.one(2) ? 1.0f : 0.0f);
            }
            const float dx = 40 * r.part();
            const float dy = 40 * r.part();
            sim.input().addDelta({fl::Device::MouseAxis, 0, 0}, dx);
            sim.input().addDelta({fl::Device::MouseAxis, 1, 0}, dy);
            if (r.one(60)) sim.focusLost();
            keep(sum, sim, sim.step(r.one(50) ? -1.0f : 0.005f + 0.0001f * float(r.below(200))));
        }
    }
    for (int i = 0; i < 3000; ++i) {
        fl::XrPose palm{{r.part(), r.part(), r.part()}, {r.part(), r.part(), r.part(), r.part()}, !r.one(9)};
        const float pinch = r.one(3) ? 0.0f : 1.2f * r.part();
        const float grab = r.one(3) ? 0.0f : r.part();
        const float point = r.one(2) ? 0.0f : r.part();
        const auto hand = pl::XrSimulator::syntheticHand(palm, r.one(2), pinch, grab, point);
        sum.add(hand.tracked);
        for (const auto& j : hand.joints) { sum.add(j.pose.position.x); sum.add(j.pose.position.y); sum.add(j.pose.position.z); sum.add(j.pose.orientation.y); sum.add(j.pose.valid); sum.add(j.radius); }
    }
    const auto context = pl::XrSimulator::defaultContext();
    sum.add(context.name);
    for (const auto& m : context.mappings) {
        sum.add(int(m.id)); sum.add(m.action); sum.add(int(m.control.device)); sum.add(m.control.code); sum.add(m.control.deviceIndex); sum.add(m.consume);
        for (const auto& x : m.modifiers) { sum.add(int(x.kind)); sum.add(x.scalar.x); sum.add(x.scalar.y); sum.add(x.scalar.z); for (const int s : x.swizzle) sum.add(s); }
        for (const auto& t : m.triggers) sum.add(int(t.kind));
    }
    return sum;
}

} // namespace

int main(int argc, char**) {
    struct { const char* name; Sum (*run)(); uint64_t want; } const all[] = {
        {"plugins", texts, 0x6b417b39dbe13adf}, {"settings", settings, 0x30b1e82cb823db3f}, {"keys", keys, 0xb33657f63c5e9638}, {"host", host, 0xafd641438ca88a87},
#if defined(__linux__)
        {"laptops", laptops, 0x3eec4b8d50b08704},
#endif
        {"headset", headset, 0xbbcd38dafcc8eb2c},
    };
    int wrong = 0;
    for (const auto& part : all) {
        const Sum s = part.run();
        if (argc > 1 || s.h != part.want) std::printf("%s 0x%016llx %llu\n", part.name, static_cast<unsigned long long>(s.h), static_cast<unsigned long long>(s.n));
        if (s.h != part.want) ++wrong;
    }
    return argc > 1 ? 0 : wrong;
}
