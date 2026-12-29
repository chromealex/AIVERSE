// What a player feels (engine/fledge/haptics.fdg, haptics_file.fdg): files, effects, rules, the mix and what goes to devices give for random
// cases the digest of the C++ that the Fledge code took the place of. Powers are left out: they differ between C libraries.
#include "engine/platform/HapticSources.h"
#include "engine/platform/Haptics.h"
#include <cstdio>
#include <cstring>
#include <string>
using namespace nemi;
namespace hp = nemi::platform::haptics;

static uint64_t seed, digest = 14695981039346656037ull;
static uint64_t below(uint64_t n) {
    uint64_t z = (seed += 0x9e3779b97f4a7c15ull);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
    return (z ^ (z >> 31)) % n;
}
static float between(float a, float b) { return a + (b - a) * (float(below(4097)) / 4096.f); }
static void add(uint64_t x) { for (int i = 0; i < 8; ++i) { digest ^= x >> (i * 8) & 255; digest *= 1099511628211ull; } }
static void add(float f) { uint32_t bits; f += 0.f; std::memcpy(&bits, &f, 4); add(uint64_t(bits)); }
static void add(const std::string& s) { add(uint64_t(s.size())); for (const char c : s) { digest ^= uint8_t(c); digest *= 1099511628211ull; } }
static void add(const hp::Pattern& p) { for (size_t i = 0; i < p.ms.size(); ++i) add(uint64_t(p.ms[i]) << 16 | uint64_t(p.amplitude[i]) << 8 | p.sharpness[i]); }

static hp::DeviceInfo there[hp::kMaxDevices];
static int many = 0;
static const hp::Backend kFake{"fake", [](hp::DeviceInfo* out, int most) { int n = 0; for (; n < many && n < most; ++n) out[n] = there[n]; return n; },
                               [](int device, float low, float high) { add(uint64_t(device)); add(low); add(high); },
                               [](int device, const hp::Pattern& p) { add(uint64_t(device)); add(p); }, [](int device) { add(uint64_t(device) + 100); }};

static hp::Effect effect() {
    hp::Effect e;
    e.id = "e";
    e.duration = between(0.005f, 1.5f);
    e.intensity = between(-0.2f, 1.3f);
    e.sharpness = between(-0.1f, 1.1f);
    const int n = int(below(8));
    for (int i = 0; i < n; ++i) {
        hp::Key k;
        k.time = e.duration * float(i) / 7;
        k.intensity = between(-0.1f, 1.1f);
        k.sharpness = between(0, 1);
        e.keys.push_back(k);
    }
    return e;
}

static const char* number() {
    static const char* const list[] = {"0", "0.125", "0.5", "1", "0.33337", "-1", "5", "100", "\"x\"", "null"};
    return list[below(3) ? below(5) : below(10)];
}

static std::string file() {
    std::string s = "{\"effects\":{";
    for (uint64_t i = 0, n = below(4); i < n; ++i) {
        s += std::string(i ? "," : "") + "\"e" + std::to_string(i) + "\":{\"duration\":";
        s += below(5) ? "1" : number();
        for (const char* key : {"intensity", "sharpness", "colour"}) if (!below(key[0] == 'c' ? 30 : 3)) s += std::string(",\"") + key + "\":" + number();
        if (below(2)) {
            s += ",\"keys\":[";
            for (uint64_t k = 0, m = below(4); k < m; ++k) {
                s += std::string(k ? ",[" : "[") + std::to_string(double(k) / 4) + ",";
                s += below(4) ? "0.5" : number();
                if (below(2)) { s += ","; s += below(4) ? "0.25" : number(); }
                s += "]";
            }
            s += "]";
        }
        s += "}";
    }
    s += "}";
    if (below(4)) {
        s += ",\"rules\":[";
        for (uint64_t i = 0, n = below(4); i < n; ++i) {
            s += std::string(i ? "," : "") + "{\"event\":\"v" + std::to_string(below(3));
            s += below(4) ? "\",\"effect\":\"tap\"" : "\",\"effect\":\"e1\"";
            for (const char* key : {"min", "max", "gain", "threshold", "cooldown", "priority"}) if (!below(6)) s += std::string(",\"") + key + "\":" + number();
            if (!below(8)) s += below(4) ? ",\"continuous\":true" : ",\"continuous\":1";
            if (!below(4)) { static const char* const t[] = {"auto", "gamepad", "phone", "all", "watch"}; s += std::string(",\"target\":\"") + t[below(5)] + "\""; }
            if (!below(5)) { static const char* const t[] = {"self", "target", "any", "me"}; s += std::string(",\"who\":\"") + t[below(4)] + "\""; }
            if (!below(5)) { static const char* const t[] = {"one", "value", "fixed", "all"}; s += std::string(",\"magnitude\":\"") + t[below(4)] + "\""; }
            s += "}";
        }
        s += "]";
    }
    return s + (below(30) ? "}" : ",\"sounds\":{}}");
}

struct Wheel { bool grounded = false, slipping = false, locked = false; int surface = 0; float compression = 0; };
struct Telemetry { int wheelCount = 0; float speed = 0; struct { float heaveRate = 0; } body; std::array<Wheel, 16> wheels; };
struct Quake { int centerX, centerZ; float radiusCells, magnitude; unsigned startTick, durationTicks; };

static void files() {
    hp::Config c = hp::defaultConfig();
    std::string error;
    const Json j = Json::parse(file());
    const bool ok = hp::parseConfig(j, c, &error, below(2) != 0);
    add(uint64_t(ok));
    add(error);
    add(hp::writeConfig(c).dump(-1));
    hp::RuleSet rules;
    rules.configure(c);
    double now = 0;
    for (int i = 0; i < 20; ++i) {
        now += double(between(0, 0.3f));
        const std::string event = "v" + std::to_string(below(3));
        for (const auto& t : rules.evaluate(event, between(-0.5f, 2), now)) { add(uint64_t(t.rule - rules.config().rules.data())); add(t.level); }
        const size_t one = below(4);
        const auto t = rules.evaluateRule(one, 0.75f, now);
        if (t.rule && t.rule->curve == 1.f) { add(t.effect->id); add(t.level); }
    }
    static const char* const wishes[] = {"{}", R"({"enabled":false,"strength":0.25})", R"({"strength":3})", R"({"phone":1})", R"({"gamepad":false,"phone":false})", R"({"zoom":1})", "[]"};
    hp::Settings s;
    add(uint64_t(hp::parseSettings(Json::parse(wishes[below(7)]), s, &error)));
    add(error);
    add(hp::writeSettings(s).dump(-1));
}

static void mix() {
    const hp::Effect e = effect();
    for (int i = 0; i < 20; ++i) {
        const hp::Sample s = hp::sampleEffect(e, between(-0.1f, e.duration * 1.1f));
        const hp::Motors m = hp::motorsFor(s);
        add(s.intensity); add(s.sharpness); add(m.low); add(m.high);
    }
    const float scale = between(0, 2);
    add(hp::patternFor(e, scale, int(below(30))));
    hp::Mixer mixer;
    for (int i = 0; i < 150; ++i) {
        const auto target = hp::Target(below(4));
        const uint64_t what = below(6);
        if (what < 3) { const hp::Effect x = effect(); const float k = between(-0.1f, 3); add(uint64_t(mixer.play(x, k, target, int(below(4))))); }
        if (what == 3) { const std::string key = std::to_string(below(5)); const float a = between(-0.3f, 3), b = between(-0.1f, 1.1f), c = between(0, 0.3f); mixer.setContinuous(key, a, b, target, c); }
        if (what == 4) mixer.stop(uint32_t(below(100)));
        const float dt = between(-0.01f, 0.05f);
        const auto m = mixer.advance(dt, below(2) != 0);
        add(m.gamepad.low); add(m.gamepad.high); add(m.phone.low); add(m.phone.high);
        add(uint64_t(mixer.voices() << 8 | mixer.channels()));
    }
}

static void devices() {
    hp::System s;
    hp::Config c = hp::defaultConfig();
    for (auto& r : c.rules) r.curve = 1;
    s.configure(c);
    static const char* const events[] = {"physics.contact", "vehicle.road", "quake", "damage", "weapon.fire", "nothing"};
    for (int i = 0; i < 150; ++i) {
        if (i % 40 == 0) {
            many = 0;
            for (int p = int(below(3)); p > 0; --p) { there[many] = {many, hp::DeviceKind::Gamepad, "pad", below(2) != 0, true}; ++many; }
            if (below(2)) there[many++] = {hp::kPhoneDevice, hp::DeviceKind::Phone, "phone", false, true};
        }
        if (!below(25)) {
            hp::Settings wish;
            wish.enabled = below(4) != 0;
            wish.strength = below(9) ? between(0, 3) : NAN;
            wish.gamepad = below(4) != 0;
            wish.phone = below(4) != 0;
            s.setSettings(wish);
        }
        if (!below(3)) { const char* e = events[below(6)]; add(uint64_t(s.trigger(e, between(0, 10)))); }
        if (!below(9)) { const hp::Effect x = effect(); const float k = between(0, 2); const auto t = hp::Target(below(4)); add(uint64_t(s.play(x, k, t, int(below(3))))); }
        if (!below(20)) add(uint64_t(s.triggerRule(below(12), 6)));
        if (!below(60)) s.stopAll();
        s.update(below(50) ? between(0, 0.05f) : NAN);
        const auto& t = s.stats();
        for (uint64_t n : {t.motorCalls, t.patternCalls, t.triggers, t.played, t.suppressed}) add(n);
        add(t.lastGamepad.low); add(t.lastGamepad.high); add(t.lastPhone); add(float(s.clock()));
    }
}

static void sources() {
    hp::VehicleTracker vehicle;
    hp::PlayerTracker player;
    std::vector<hp::SourceEvent> out;
    Telemetry t;
    t.wheelCount = int(below(18));
    int64_t health = 100;
    uint64_t shots = 0, life = 0;
    for (int i = 0; i < 40; ++i) {
        t.speed = between(-30, 30);
        t.body.heaveRate = between(-5, 5);
        const bool air = !below(5);
        for (Wheel& w : t.wheels) {
            w.grounded = !air && below(9);
            w.slipping = !below(3);
            w.locked = !below(9);
            if (!below(9)) w.surface = int(below(4));
            w.compression += between(-0.01f, 0.01f);
        }
        vehicle.update(t, below(20) ? between(0.005f, 0.03f) : 0.f, out);
        health -= int64_t(below(3)) - 1;
        shots += below(2);
        if (!below(15)) { ++life; health = 100; }
        player.update(health, shots, life, out);
        const Quake q{int(below(20)), int(below(20)), 7, 2, 10, 20};
        const float x = between(0, 30), z = between(0, 30);
        out.push_back({"quake", hp::quakeMagnitude(q, below(40), x, z, 1)});
    }
    for (const auto& e : out) { add(e.event); add(e.magnitude); }
}

int main() {
    hp::detail::setBackend(&kFake);
    for (int i = 0; i < 300; ++i) {
        seed = uint64_t(i) * 7919;
        files();
        mix();
        devices();
        sources();
    }
    constexpr uint64_t kBefore = 0xdd9f112767db7c52ull;
    std::printf("fledge haptics: digest %016llx, before %016llx\n", (unsigned long long)digest, (unsigned long long)kBefore);
    return digest == kBefore ? 0 : 1;
}
