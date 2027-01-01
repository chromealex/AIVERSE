// The files about input (engine/fledge/input_file.fdg): what they mean, what is written back and what is said about mistakes give for random
// files the digest of the C++ that the Fledge code took the place of.
#include "engine/platform/EnhancedInputConfig.h"
#include <cstdio>
#include <initializer_list>
#include <iterator>
#include <string>
using namespace nemi;
namespace c = nemi::platform::enhanced_config;
using S = std::string;

static uint64_t seed;
// Unlike with +, the parts are made from left to right by every compiler, so that the files are the same.
static S cat(std::initializer_list<S> parts) {
    S s;
    for (const S& p : parts) s += p;
    return s;
}
static uint64_t R(uint64_t n) {
    uint64_t z = (seed += 0x9e3779b97f4a7c15ull);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
    return (z ^ (z >> 31)) % n;
}
static int bad;  // 1 of `bad` values is a wrong one
template <size_t N>
static S pick(const char* const (&l)[N]) {
    return l[R(N)];
}
static S junk() {
    static const char* const l[] = {"null",  "true",        "-1",     "0",       "1.5",  "[]",  "{}",   "\"\"",      "\"x\"",
                                    "[1,2]", "99999999999", "0.0004", "\"a b\"", "-0.5", "2.0", "4096", "1000000000"};
    return pick(l);
}
static S v(S good) { return R(uint64_t(bad)) ? good : junk(); }
static S q(S s) { return cat({"\"", s, "\""}); }
static S num() {
    static const char* const l[] = {"0",   "1",       "-1",      "0.5",       "0.1",   "0.333",   "0.0005", "0.0015",
                                    "2.5", "12.3456", "-0.0625", "9999.9995", "0.999", "0.12345", "3"};
    return pick(l);
}
static S act() {
    static const char* const l[] = {"Move", "Look", "Jump", "Fire", "Aim", "\\u00e9", "Q\\\"q"};
    return pick(l);
}
static S extra() { return R(uint64_t(bad) * 3) ? S() : S(",\"zz\":1"); }
static S mods() {
    S s = "[";
    for (uint64_t i = 0, n = R(R(40) ? 3 : 19); i < n; ++i) {
        if (i) s += ",";
        static const char* const k[] = {"scale", "negate", "deadzone", "swizzle", "normalize"};
        S t = pick(k);
        s += cat({"{\"type\":", v(q(t))});
        if (R(2)) s += cat({",\"x\":", v(num())});
        if (R(2)) s += cat({",\"y\":", v(num())});
        if (!R(3)) s += cat({",\"z\":", v(num())});
        if (!R(2)) s += cat({",\"threshold\":", v(R(2) ? "0.25" : num())});
        if (t == "swizzle" || !R(6)) s += cat({",\"order\":", v(cat({"[", v(std::to_string(R(3))), ",", v(std::to_string(R(3))), ",2]"}))});
        s += cat({extra(), "}"});
    }
    return cat({s, "]"});
}
static S trigs() {
    S s = "[";
    for (uint64_t i = 0, n = R(R(40) ? 3 : 19); i < n; ++i) {
        if (i) s += ",";
        static const char* const k[] = {"down", "pressed", "released", "hold", "tap", "chord", "doubleTap", "holdAndRelease", "pulse", "notChord"};
        S t = pick(k);
        s += cat({"{\"type\":", v(q(t))});
        if (R(12)) s += cat({",\"seconds\":", v(R(8) ? "0.25" : num())});
        if (t == "chord" || t == "notChord" || !R(5)) s += cat({",\"action\":", v(q(act()))});
        s += cat({extra(), "}"});
    }
    return cat({s, "]"});
}
static S control() {
    static const char* const d[] = {"keyboard",    "mouseButton", "mouseAxis", "mouseWheel", "gamepadButton",
                                    "gamepadAxis", "touch",       "voice",     "xrButton",   "xrAxis"};
    int i = int(R(10));
    static const char* const n[] = {"W", "left", "x", "y", "LB", "LX", "A", "A", "grip", "grab"};
    static const char* const m[] = {"GraveAccent", "x2", "y", "x", "Guide", "RT", "x", "y", "point", "trigger"};
    static const int last[] = {90, 5, 2, 2, 16, 7, 17, 4097, 16, 9};
    S s = cat({"{\"device\":", v(q(d[i]))});
    if (R(50))
        s += cat({",\"code\":", (R(3) && i != 6 && i != 7 ? v(q(R(2) ? n[i] : m[i]))
                                 : R(30)                  ? std::to_string(1 + R(uint64_t(i == 0        ? 70
                                                                                          : last[i] > 2 ? last[i] - 2
                                                                                                        : 1)))
                                                          : std::to_string(R(uint64_t(last[i] + 3))))});
    if (!R(3)) s += cat({",\"deviceIndex\":", v(std::to_string(R(20) ? R(2) * (i > 3 && i != 6) : R(34)))});
    return cat({s, extra(), "}"});
}
static S name() {
    static const char* const l[] = {"FPS", "RTS.TopDown", "RTS.TopDownAbilities", "RTS.x", "Menu", "Walk", "RTS", "Vehicle", "RTS."};
    return pick(l);
}
static S asset() {
    S s = cat({"{\"version\":", v("1"), ",\"actions\":["});
    static const char* const names[] = {"Move", "Look", "Jump", "Fire", "Aim", "\\u00e9", "Q\\\"q"};
    static const char* const ty[] = {"bool", "axis1D", "axis2D", "axis3D"};
    uint64_t n = R(6) ? 7 : R(8);
    for (uint64_t i = 0; i < n; ++i) {
        if (i) s += ",";
        s += cat({"{\"name\":", v(q(R(uint64_t(bad)) ? names[i] : names[R(7)])), ",\"type\":", v(q(pick(ty)))});
        if (R(2)) s += cat({",\"modifiers\":", v(mods())});
        if (!R(3)) s += cat({",\"triggers\":", v(trigs())});
        s += cat({extra(), "}"});
    }
    s += "],\"contexts\":[";
    n = R(4);
    for (uint64_t i = 0; i < n; ++i) {
        if (i) s += ",";
        s += cat({"{\"name\":", v(q(cat({name(), (R(3) ? std::to_string(i) : S())})))});
        if (R(2)) s += cat({",\"priority\":", v(std::to_string(int(R(200)) - 100))});
        if (R(2)) s += cat({",\"active\":", v(R(2) ? "true" : "false")});
        s += cat({",\"mappings\":", v([&] {
                      S m = "[";
                      for (uint64_t k = 0, z = R(6); k < z; ++k) {
                          if (k) m += ",";
                          m += "{";
                          if (R(2)) m += cat({"\"id\":", v(std::to_string(R(20) ? k + 1 : R(3))), ","});
                          m += cat({"\"action\":", v(q(act())), ",\"control\":", v(control())});
                          if (R(2)) m += cat({",\"modifiers\":", v(mods())});
                          if (!R(3)) m += cat({",\"triggers\":", v(trigs())});
                          if (R(2)) m += cat({",\"consume\":", v(R(2) ? "true" : "false")});
                          m += cat({extra(), "}"});
                      }
                      return cat({m, "]"});
                  }()),
                  extra(), "}"});
    }
    return cat({s, "]", extra(), "}"});
}
static S profile() {
    S s = cat({"{\"version\":", v("1"), ",\"rebindings\":"});
    S l = "[";
    for (uint64_t i = 0, n = R(5); i < n; ++i) {
        if (i) l += ",";
        l += cat({"{\"context\":", v(q(name())), ",\"id\":", v(std::to_string(1 + R(R(5) ? 100000 : 3))), ",\"control\":", v(control()), extra(), "}"});
    }
    s += v(cat({l, "]"}));
    if (R(2)) {
        s += cat({",\"haptics\":", v(cat({"{\"enabled\":", v("true"), ",\"strength\":", v("1.25"), ",\"phone\":", v("false"), "}"}))});
    }
    return cat({s, extra(), "}"});
}
int main() {
    uint64_t digest = 14695981039346656037ull;
    const auto add = [&](const S& s) {
        for (const char x : s) {
            digest ^= uint8_t(x);
            digest *= 1099511628211ull;
        }
        digest ^= s.size();
    };
    int good = 0;
    for (uint64_t i = 0; i < 4000; ++i) {
        seed = i * 7919;
        bad = int(8 + R(4) * 400);
        const S text = R(3) ? asset() : profile();
        S fault, out;
        if (text.find("\"actions\"") != S::npos) {
            c::Asset a, b;
            if (c::readAssetText(text, a, &fault)) {
                out = c::writeAsset(a).dump(-1);
                if (!c::readAsset(Json::parse(out), b, &fault) || c::writeAsset(b).dump(-1) != out)
                    return std::puts("written file reads otherwise"), 1;
            }
        } else {
            c::Profile p, q;
            if (c::readProfileText(text, p, &fault)) {
                out = c::writeProfile(p).dump(-1);
                if (!c::readProfile(Json::parse(out), q, &fault) || c::writeProfile(q).dump(-1) != out)
                    return std::puts("written file reads otherwise"), 1;
            }
        }
        good += !out.empty();
        add(out);
        add(fault);
    }
    // the names of the keys, one table with the rest of the engine
    const auto keys = c::detail::controlNames(c::ei::Device::Keyboard);
    if (keys.size() != size_t(platform::Key::Count)) return std::puts("keys"), 1;
    for (size_t i = 0; i < keys.size(); ++i)
        if (keys[i] != platform::keyName(platform::Key(i))) return std::puts("key names"), 1;
    bool thrown = false;
    try {
        c::Asset a;
        c::readAssetText("{\"version\":", a);
    } catch (const std::exception&) {
        thrown = true;
    }
    std::printf("input files %016llx, %d good\n", static_cast<unsigned long long>(digest), good);
    constexpr uint64_t kBefore = 0x40c949781787e5afull;
    return digest == kBefore && thrown ? 0 : 1;
}
