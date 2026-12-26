// Contact sound (docs/contact-sound.md): vibrations against theory, the blow, friction, the SIMD path, the bank and a physics scene.
#if AIVERSE_CONTACT_SOUND_SCENE
#include "engine/audio/contact/PhysicsSound.h"
#endif
#include "engine/audio/Audio.h"
#include "engine/audio/contact/ContactSound.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <numbers>
#include <random>
using namespace aiverse;
using namespace aiverse::audio;
using namespace aiverse::audio::contact;

static int failed = 0;
#define CHECK(x, ...) do { if (!(x)) { ++failed; std::printf("FAIL line %d: %s ", __LINE__, #x); std::printf(__VA_ARGS__); std::puts(""); } } while (0)

static Body box(const char* m, float x, float y, float z) { Shape s; s.size = {x, y, z}; return Body::make(*findMaterial(m), s); }
static bool near(float a, float b, float part) { return std::abs(a - b) <= part * std::abs(b); }
// The centre of the spectrum: how bright a sound is.
static double brightness(const Sound& s) {
    double sum = 0, weighted = 0;
    const size_t n = std::min<size_t>(s.pressure.size(), 4096);
    for (int f = 100; f < 16000; f += 100) {
        double re = 0, im = 0;
        for (size_t i = 0; i < n; ++i) { const double a = 2 * std::numbers::pi * f * double(i) / s.sampleRate; re += s.pressure[i] * std::cos(a); im += s.pressure[i] * std::sin(a); }
        const double p = re * re + im * im;
        sum += p; weighted += p * f;
    }
    return sum > 0 ? weighted / sum : 0;
}

static void vibrations() {
    // Free bar, Euler-Bernoulli: f1 = 1.0279 h / l^2 sqrt(E / rho); Timoshenko lowers it a little.
    const Body bar = box("steel", 1.f, .02f, .03f);
    const float euler = 1.0279f * .02f * std::sqrt(2e11f / 7850);
    CHECK(near(bar.frequency(0), euler, .03f), "%.1f against %.1f Hz", bar.frequency(0), euler);
    // Free square plate, nu = 0.3: lambda^2 = 13.47 (Leissa).
    Material m = *findMaterial("steel"); m.poisson = .3f;
    Shape s; s.size = {.4f, .004f, .4f};
    const Body plate = Body::make(m, s);
    const float leissa = 13.47f / (2 * std::numbers::pi_v<float> * .16f) * std::sqrt(m.young * .004f * .004f / (12 * .91f * m.density));
    CHECK(near(plate.frequency(0), leissa, .03f), "%.1f against %.1f Hz", plate.frequency(0), leissa);
    // A solid ball, Lamb: 2.501 c_s / (2 pi r).
    s = {}; s.kind = Shape::Kind::Sphere; s.radius = .05f;
    const Body ball = Body::make(m, s);
    const float lamb = 2.501f * std::sqrt(m.young / (2.6f * m.density)) / (2 * std::numbers::pi_v<float> * .05f);
    CHECK(ball.modes() == 0 || near(ball.frequency(0), lamb, .02f), "%.1f against %.1f Hz", ball.frequency(0), lamb);
    // Twice the size: half the pitch. Softer: lower.
    CHECK(near(box("steel", 2.f, .04f, .06f).frequency(0) * 2, bar.frequency(0), .005f), " ");
    CHECK(box("wood", 1.f, .02f, .03f).frequency(0) < bar.frequency(0), " ");
    CHECK(bar.ring(0) > 3 * box("wood", 1.f, .02f, .03f).ring(0), "steel %.2f s", bar.ring(0));
    CHECK(near(bar.mass(), 1.f * .02f * .03f * 7850, .001f), "%.3f kg", bar.mass());
    // A push on a node of the first mode does not excite it, a push in the middle does.
    float middle[kPadded], node[kPadded];
    bar.drive({0, .01f, 0}, {0, -1, 0}, middle); bar.drive({.5f - .2242f, .01f, 0}, {0, -1, 0}, node);
    CHECK(std::abs(node[0]) < .12f * std::abs(middle[0]), "%g %g", node[0], middle[0]);
}
static void blow() {
    const Body floor = Body::ground(*findMaterial("concrete"));
    const Body steel = box("steel", .3f, .03f, .1f), rubber = box("rubber", .3f, .03f, .1f), wood = box("wood", .3f, .03f, .1f);
    Touch slow, fast;
    slow.point = fast.point = {.14f, -.015f, .04f};
    slow.speed = .3f; fast.speed = 6;
    const Sound a = impact(steel, floor, slow), b = impact(steel, floor, fast), c = impact(rubber, floor, fast), d = impact(wood, floor, fast);
    CHECK(b.decibels() > a.decibels() + 15, "%.1f %.1f dB", a.decibels(), b.decibels());
    CHECK(brightness(b) > brightness(a) * 1.05, "%.0f %.0f Hz", brightness(a), brightness(b));
    CHECK(brightness(c) < .5 * brightness(b), "rubber %.0f Hz, steel %.0f Hz", brightness(c), brightness(b));
    CHECK(d.pressure.size() < b.pressure.size() / 2, "wood %zu steel %zu", d.pressure.size(), b.pressure.size());
    CHECK(b.decibels() > 90 && b.decibels() < 135, "%.1f dB", b.decibels());
    for (const Sound* s : {&a, &b, &c, &d}) for (float v : s->pressure) if (!std::isfinite(v)) { CHECK(false, "not finite"); break; }
    CHECK(impact(steel, floor, fast).pressure == b.pressure, "the same blow sounds the same");
    Touch grip = fast; grip.held = 1;
    CHECK(impact(steel, floor, grip).pressure.size() < b.pressure.size(), "a held object rings shorter");
    float v1 = 0, v2 = 0;
    const auto clip = toClip(a, &v1); toClip(b, &v2);
    CHECK(clip->pcm.size() == a.pressure.size() && v1 < v2 && v2 <= 1, "%g %g", v1, v2);
}
static void friction() {
    const Body floor = Body::ground(*findMaterial("stone")), crate = box("wood", .6f, .4f, .5f);
    Touch t; t.point = {0, -.2f, 0};
    std::vector<float> out(48000);
    const auto level = [&](float v, float n, bool roll) { Friction f(crate, floor, t); f.set(v, n, roll); f.render(out.data(), 4800); f.render(out.data(), 48000); return f.level(); };
    const float gentle = level(.5f, 50, false), quick = level(3, 50, false), heavy = level(.5f, 200, false), roll = level(3, 50, true);
    CHECK(quick > 1.5f * gentle && heavy > 3 * gentle && roll < .5f * quick, "%g %g %g %g", gentle, quick, heavy, roll);
    Friction f(crate, floor, t), g(crate, floor, t);
    std::vector<float> x(9600), y(9600);
    f.set(1, 80); f.render(x.data(), 9600);
    g.set(1, 80); g.render(y.data(), 9600);
    CHECK(x == y, "repeatable");
    f.set(0, 0);
    for (int i = 0; i < 40; ++i) f.render(x.data(), 4800);
    CHECK(f.level() < 1e-6f, "silent after a stop: %g", f.level());
}
static void parity() {
    std::mt19937 rng(7);
    std::uniform_real_distribution<float> u(-1, 1);
    for (int n = 0; n < 200; ++n) {
        std::vector<double> a(size_t(n) + 1), b(a.size()), c, d;
        for (size_t i = 0; i < a.size(); ++i) { a[i] = double(u(rng)) * 1.1; b[i] = double(u(rng)) / 3; }
        c = d = a;
        const double x = dot(a.data() + 1, b.data(), n, simd::SimdBackend::Scalar), y = dot(a.data() + 1, b.data(), n);
        add(c.data() + 1, .7, b.data(), n, simd::SimdBackend::Scalar); add(d.data() + 1, .7, b.data(), n);
        CHECK(!std::memcmp(&x, &y, sizeof x) && c == d, "length %d differs", n);
    }
    for (int round = 0; round < 500; ++round) {
        alignas(16) float c[kPadded], s[kPadded], g[kPadded], o[kPadded], x[kPadded], y[kPadded], x2[kPadded], y2[kPadded];
        const int padded = 4 * (1 + round % (kPadded / 4));
        for (int k = 0; k < kPadded; ++k) { const float r = .99f + .0099f * u(rng), w = 3 * u(rng); c[k] = r * std::cos(w); s[k] = r * std::sin(w); g[k] = u(rng); o[k] = u(rng); x[k] = x2[k] = u(rng); y[k] = y2[k] = u(rng); }
        std::vector<float> f(1 + size_t(round) % 97), a(f.size(), .5f), b(a);
        for (auto& v : f) v = u(rng);
        resonatorBank(x, y, c, s, g, o, padded, f.data(), a.data(), int(f.size()), simd::SimdBackend::Scalar);
        resonatorBank(x2, y2, c, s, g, o, padded, f.data(), b.data(), int(f.size()), simd::SimdBackend::Auto);
        if (std::memcmp(a.data(), b.data(), a.size() * 4) || std::memcmp(x, x2, sizeof x) || std::memcmp(y, y2, sizeof y)) { CHECK(false, "round %d differs", round); return; }
    }
}
static void bank() {
    AudioEngine e;
    AudioConfig cfg; cfg.openDevice = false; cfg.sampleRate = 48000;
    e.init(cfg);
    std::string error;
    const auto load = [&](const char* sound) { return e.loadBank(Json::parse(std::string(R"({"sounds":{"x":)") + sound + "}}"), {}, &error); };
    CHECK(load(R"({"contact":{"material":"glass","shape":{"cylinder":[0.035,0.1],"wall":0.002},"speed":[0.5,4],"variations":4}})"), "%s", error.c_str());
    const auto* d = e.sound(e.find("x"));
    CHECK(d && d->clips.size() == 4 && d->clips[0]->pcm.size() > 1000, "four variations");
    CHECK(load(R"({"contact":{"material":{"base":"wood","loss":0.03},"shape":{"box":[0.5,0.4,0.5],"wall":0.02},"motion":"scrape","speed":1},"loop":true})"), "%s", error.c_str());
    for (const char* bad : {R"({"contact":{"material":"mithril","shape":{"sphere":0.1}}})", R"({"contact":{"material":"steel","shape":{"cone":1}}})", R"({"contact":{"material":"steel","shape":{"sphere":0.1},"spede":2}})",
                            R"({"contact":{"material":"steel","shape":{"sphere":0.1},"speed":-2}})", R"({"contact":{"material":"steel","shape":{"sphere":0.1}},"file":"a.wav"})"})
        CHECK(!load(bad) && error.find("contact") != std::string::npos, "%s -> %s", bad, error.c_str());
}
#if AIVERSE_CONTACT_SOUND_SCENE
static void scene() {
    const char* json = R"({"bodies":[
        {"id":"floor","motion":"static","size":[20,1,20],"position":[0,-0.5,0],"sound":"stone"},
        {"id":"crate","size":[0.5,0.4,0.5],"position":[0,2,0],"angle":0.3,"axis":[1,0,1],"density":120,"sound":{"material":"wood","wall":0.02}},
        {"id":"ball","shape":"sphere","radius":0.15,"position":[3,0.15,0],"velocity":[4,0,0],"density":2700,"sound":"aluminium"},
        {"id":"brick","size":[0.25,0.1,0.12],"position":[-3,0.05,0],"velocity":[5,0,0],"density":1800,"sound":"brick"},
        {"id":"silent","size":[0.3,0.3,0.3],"position":[0,3,4]}]})";
    const Json j = Json::parse(json);
    auto s = physics::Scene::fromJson(j), plain = physics::Scene::fromJson(Json::parse([&] { std::string t = json; for (size_t p; (p = t.find("\"sound\"")) != std::string::npos;) t.replace(p, 7, "\"mute_\""); return t; }()));
    AudioEngine e;
    AudioConfig cfg; cfg.openDevice = false; cfg.sampleRate = 48000;
    e.init(cfg);
    e.loadBank(Json::parse("{}"), {});
    e.setListener(ListenerPose{{0, 1.6f, 6}, {0, 0, -1}, {0, 1, 0}, 1});
    PhysicsSound sound(e);
    CHECK(sound.bind(*s, j) == 4, "bound bodies");
    bool crate = false, streams = false, mute = false;
    float peak = 0, late = 0;
    std::vector<float> out(1600);
    for (int tick = 0; tick < 480; ++tick) {
        s->step(); plain->step();
        sound.update(*s);
        for (const auto& p : sound.played()) { crate |= p.body == s->find("crate") && p.speed > 3; mute |= p.body == s->find("silent"); }
        streams |= sound.stats().streams >= 2;
        e.update(1 / 60.f);
        e.render(out.data(), 800);
        for (float v : out) { peak = std::max(peak, std::abs(v)); if (tick > 460) late = std::max(late, std::abs(v)); }
    }
    CHECK(crate, "the crate was heard when it landed");
    CHECK(streams, "the ball rolls and the brick slides");
    CHECK(!mute, "a body without a material is silent");
    CHECK(peak > .02f && peak <= 1, "peak %g", peak);
    CHECK(late < .02f * peak, "at rest it is quiet: %g", late);
    for (const char* id : {"crate", "ball", "brick", "silent"}) {
        const auto a = s->position(s->find(id)), b = plain->position(plain->find(id));
        CHECK(!std::memcmp(&a, &b, sizeof a), "%s moves the same with and without sound", id);
    }
    std::printf("scene: %zu blows played, %zu computed, %zu from the cache, peak %.2f\n", sound.stats().impacts, sound.stats().computed, sound.stats().cached, peak);
    s->destroy(s->find("crate"));
    sound.update(*s);
    CHECK(sound.stats().bodies == 3, "a destroyed body is forgotten");
}
#endif

int main() {
    vibrations(); blow(); friction(); parity(); bank();
#if AIVERSE_CONTACT_SOUND_SCENE
    scene();
#endif
    std::puts(failed ? "contact sound: FAILED" : "contact sound: OK");
    return failed != 0;
}
