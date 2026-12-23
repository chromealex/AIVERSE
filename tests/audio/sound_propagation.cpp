// Sound through a level (docs/sound-propagation.md): ways against a plain search on random maps, walls and doors, the room,
// the mix that comes out, and slices against one run.
#include "engine/audio/Audio.h"
#include "engine/audio/propagation/SoundPropagation.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <numbers>
#include <queue>
#include <random>
using namespace aiverse;
using namespace aiverse::audio;

static int failed = 0;
#define CHECK(x, ...) do { if (!(x)) { ++failed; std::printf("FAIL line %d: %s ", __LINE__, #x); std::printf(__VA_ARGS__); std::puts(""); } } while (0)

static float far(SoundPoint a, SoundPoint b) { return std::hypot(a[0] - b[0], a[1] - b[1], a[2] - b[2]); }
static std::shared_ptr<const SoundField> solve(const SoundSpace& s, SoundPoint ear, int slice = 1 << 30, float reach = 1000) {
    SoundFieldSolver v;
    v.begin(s, ear, reach);
    while (!v.advance(slice)) {}
    return v.field();
}
// Shortest ways in steps to the 26 neighbours: the free ways are never longer than these.
static std::vector<float> plain(const SoundSpace& s, int start) {
    const auto n = s.size();
    std::vector<float> d(s.cells(), 1e30f);
    std::priority_queue<std::pair<float, int>, std::vector<std::pair<float, int>>, std::greater<>> q;
    d[size_t(start)] = 0; q.push({0, start});
    while (!q.empty()) {
        const auto [l, c] = q.top(); q.pop();
        if (l > d[size_t(c)]) continue;
        const int x = c % n[0], y = c / n[0] % n[1], z = c / n[0] / n[1];
        for (int dz = -1; dz <= 1; ++dz) for (int dy = -1; dy <= 1; ++dy) for (int dx = -1; dx <= 1; ++dx) {
            bool free = true;
            for (int k = 0; k < 8; ++k) { const int a = x + (k & 1 ? dx : 0), b = y + (k & 2 ? dy : 0), e = z + (k & 4 ? dz : 0); free = free && s.inside(a, b, e) && !s.at(a, b, e); }
            if (!free) continue;
            const size_t j = s.index(x + dx, y + dy, z + dz);
            const float w = l + s.cell() * std::sqrt(float(dx * dx + dy * dy + dz * dz));
            if (w < d[j] - 1e-5f) { d[j] = w; q.push({w, int(j)}); }
        }
    }
    return d;
}
static void ways() {
    std::mt19937 rng(11);
    int hidden = 0, buried = 0;
    for (int map = 0; map < 60; ++map) {
        SoundSpace s({-5, 0, 3}, .5f, 14 + map % 9, 1 + map % 5, 16);
        const int solid = int(rng() % 45);
        for (int z = 0; z < s.size()[2]; ++z) for (int y = 0; y < s.size()[1]; ++y) for (int x = 0; x < s.size()[0]; ++x) if (int(rng() % 100) < solid) s.set(x, y, z, uint8_t(1 + rng() % 12));
        const int cx = s.size()[0] / 2, cy = s.size()[1] / 2;
        s.set(cx, cy, 8, 0);
        const SoundPoint ear = s.centre(cx, cy, 8);
        const auto f = solve(s, ear);
        const auto reference = plain(s, int(s.index(cx, cy, 8)));
        for (int z = 0; z < 16; ++z) for (int y = 0; y < s.size()[1]; ++y) for (int x = 0; x < s.size()[0]; ++x) {
            if (s.at(x, y, z)) continue;
            const SoundPoint p = s.centre(x, y, z);
            const float want = reference[s.index(x, y, z)];
            const auto way = f->way(p);
            CHECK(way.empty() == (want > 1e29f), "map %d: reached %d", map, int(!way.empty()));
            const auto sound = f->path(p);
            CHECK(sound.gain >= 0 && sound.gain <= 1 && std::isfinite(sound.cutoff) && std::isfinite(sound.from[0]), "map %d", map);
            if (way.empty()) { ++buried; continue; }
            float l = 0;
            for (size_t i = 1; i < way.size(); ++i) {
                l += far(way[i - 1], way[i]);
                bool clear = true;                           // samples along the way never enter a wall
                for (int k = 1; k < 40; ++k) { SoundPoint m; for (size_t a = 0; a < 3; ++a) m[a] = way[i - 1][a] + (way[i][a] - way[i - 1][a]) * float(k) / 40; const auto c = s.cellOf(m); clear = clear && !s.at(c[0], c[1], c[2]); }
                CHECK(clear || far(way[i - 1], way[i]) < 1e-3f, "map %d: a way goes through a wall", map);
            }
            CHECK(l <= want * 1.001f + 1e-3f && l >= far(ear, p) - 1e-3f, "map %d: %.3f m, plain search %.3f m", map, l, want);
            if (way.size() > 2) { ++hidden; CHECK(sound.gain < 1 || l < far(ear, p) + .01f, "map %d: hidden and not quieter", map); }
            else CHECK(sound.gain == 1 && sound.cutoff == 0, "map %d: in sight and changed", map);
        }
        if (map % 6 == 0) {                                  // slices give the same field
            const auto g = solve(s, ear, 7);
            for (int i = 0; i < 60; ++i) { const SoundPoint p = s.centre(int(rng() % 14), int(rng()) & 0, int(rng() % 16)); CHECK(f->path(p).gain == g->path(p).gain && f->path(p).from == g->path(p).from, "sliced"); }
        }
    }
    CHECK(hidden > 5000 && buried > 500, "%d hidden, %d buried", hidden, buried);
}
static SoundSpace house() {                                  // two rooms and a yard: a door between the rooms, one outside
    SoundSpace s({-10, 0, -10}, .5f, 40, 8, 40);
    s.box({0, 0, 0}, {20, .4f, 20}, 0, "earth");
    s.box({0, 3.2f, 0}, {12, .3f, 6}, 0, "concrete");
    for (float z : {-3.f, 3.f}) s.box({0, 1.6f, z}, {12, 3.2f, .3f}, 0, "brick");
    for (float x : {-6.f, 0.f, 6.f}) s.box({x, 1.6f, 0}, {.3f, 3.2f, 6}, 0, "brick");
    return s;
}
constexpr SoundPoint kInnerDoor{0, 1.2f, 1}, kInnerSize{.3f, 2, 1.1f};
static float db(float g) { return 20 * std::log10(std::max(g, 1e-9f)); }
static void doors() {
    SoundSpace s = house();
    const SoundPoint ear{-3, 1.6f, -1}, next{3, 1.2f, -1}, yard{0, 1, 8};
    const auto shut = solve(s, ear);
    CHECK(shut->path({-4, 1, 1}).gain == 1, "the same room");
    CHECK(db(shut->path(next).gain) < -38 && shut->path(next).cutoff < 600, "through brick %.0f dB, %.0f Hz", db(shut->path(next).gain), shut->path(next).cutoff);
    const uint64_t before = s.version();
    s.open(kInnerDoor, kInnerSize);
    CHECK(s.version() > before, "a door is a change");
    const auto open = solve(s, ear);
    const auto p = open->path(next);
    CHECK(db(p.gain) > -20 && db(p.gain) < -4 && p.cutoff > 900, "through the door %.0f dB, %.0f Hz", db(p.gain), p.cutoff);
    CHECK(p.from[2] > ear[2] + 1 && p.from[0] > ear[0], "it comes from the door: %.1f %.1f", p.from[0], p.from[2]);
    CHECK(p.distance > far(ear, next) + .3f, "%.2f m", p.distance);
    CHECK(shut->path(next).from[2] < p.from[2], "through the wall it comes straight");
    CHECK(shut->room().enclosed > .95f && solve(s, {0, 1.6f, 8})->room().enclosed < .5f, "room and yard");
    CHECK(shut->room().seconds > 5 * solve(s, {0, 1.6f, 8})->room().seconds, "%.2f s", shut->room().seconds);
    SoundSpace soft = house();
    soft.box({-3, .5f, 0}, {5.4f, .3f, 5.4f}, 0, "carpet"); soft.box({-5.6f, 1.6f, 0}, {.3f, 3, 5}, 0, "curtain");
    CHECK(solve(soft, ear)->room().seconds < .7f * shut->room().seconds, "carpet and curtain make it drier");
    CHECK(db(open->path(yard).gain) < -30, "the yard stays shut out: %.0f dB", db(open->path(yard).gain));
    CHECK(open->path({200, 1, 0}).gain < .2f && std::isfinite(open->path({200, 1, 0}).from[0]), "outside of the space");
    // a thin turned wall has no holes
    for (int i = 0; i < 24; ++i) {
        SoundSpace t({-10, 0, -10}, .5f, 40, 1, 40);
        t.box({0, 0, 0}, {60, 2, .05f}, float(i) * .13f, "glass");
        const float a = float(i) * .13f;
        CHECK(solve(t, {4 * std::sin(a), .2f, 4 * std::cos(a)})->way({-4 * std::sin(a), .2f, -4 * std::cos(a)}).empty(), "a wall turned by %.2f leaks", a);
    }
}
struct Mix {
    AudioEngine engine;
    std::vector<float> out = std::vector<float>(1600);
    Mix() { AudioConfig c; c.openDevice = false; c.sampleRate = 48000; engine.init(c); engine.loadBank(Json::parse("{}"), {}); }
    float jump = 0, last = 0;
    double energy(int frames) {
        double e = 0;
        for (int i = 0; i < frames; ++i) { engine.update(1 / 60.); engine.render(out.data(), 800); for (size_t k = 0; k < 800; ++k) { const float v = out[k * 2] + out[k * 2 + 1]; e += double(v) * v; jump = std::max(jump, std::abs(v - last)); last = v; } }
        return e / frames;
    }
};
static std::shared_ptr<const Clip> tone(float hz, float seconds) {
    auto c = std::make_shared<Clip>(); c->channels = 1; c->sampleRate = 48000;
    for (int i = 0; i < int(48000 * seconds); ++i) c->pcm.push_back(int16_t(12000 * std::sin(2 * std::numbers::pi * hz * i / 48000)));
    return c;
}
static void mix() {
    double low[2]{}, high[2]{};
    for (int door = 0; door < 2; ++door) for (float hz : {200.f, 4000.f}) {
        Mix m;
        m.engine.setListener(ListenerPose{{-3, 1.6f, -1}, {1, 0, 0}, {0, 1, 0}, 1});
        SoundPropagation travel(m.engine, {{-10, 0, -10}, .5f, {40, 8, 40}, 60, 500});
        travel.space() = house();
        if (door) travel.space().open(kInnerDoor, kInnerSize);
        travel.finish();
        CHECK(travel.ready(), "ready after finish()");
        PlayParams p; p.positional = true; p.x = 3; p.y = 1.2f; p.z = -1; p.loop = 1;
        m.engine.playClip(tone(hz, 1), p, Bus::Sfx, DistanceDef{Rolloff::Inverse, 2, 60, 1, 0, 0});
        m.energy(20);
        (hz < 1000 ? low : high)[door] = m.energy(20);
    }
    CHECK(low[1] > 50 * low[0], "an open door lets the sound in: %g %g", low[0], low[1]);
    CHECK(high[1] / low[1] < .5 && high[0] < high[1] * .01, "and keeps the highs out: %g %g, shut %g", high[1], low[1], high[0]);

    // the door opens and the listener walks around the corner while a tone plays: no click
    Mix m;
    SoundPropagation travel(m.engine, {{-10, 0, -10}, .5f, {40, 8, 40}, 60, 700});
    travel.space() = house();
    m.engine.setListener(ListenerPose{{-3, 1.6f, -1}, {1, 0, 0}, {0, 1, 0}, 1});
    travel.finish();
    PlayParams p; p.positional = true; p.x = 3; p.y = 1.2f; p.z = -1; p.loop = 1;
    const auto voice = m.engine.playClip(tone(200, 1), p, Bus::Sfx, DistanceDef{Rolloff::Inverse, 2, 60, 1, 0, 0});
    const double quiet = m.energy(30);
    m.jump = 0;
    travel.space().open(kInnerDoor, kInnerSize);
    int fields = 0;
    for (int i = 0; i < 240; ++i) {
        const float t = float(i) / 240;
        m.engine.setListener(ListenerPose{{-3 + 2.6f * t, 1.6f, -1 + 2 * t}, {1, 0, 0}, {0, 1, 0}, 1});
        fields += travel.update();
        m.energy(1);
    }
    CHECK(fields > 3, "%d fields while walking", fields);
    CHECK(m.energy(10) > 50 * quiet, "louder at the door");
    CHECK(m.jump < .06f, "a step of %.3f in the signal", m.jump);
    CHECK(m.engine.audibility(kNoSound, 3, 1.2f, -1) > 0, "audibility");
    m.engine.stop(voice);

    // the tail of the room: a click in the shut room rings, in the yard it does not
    const auto tail = [&](SoundPoint at) {
        Mix r;
        SoundPropagation t(r.engine, {{-10, 0, -10}, .5f, {40, 8, 40}, 60, 700});
        t.space() = house();
        r.engine.setListener(ListenerPose{{at[0], at[1], at[2]}, {1, 0, 0}, {0, 1, 0}, 1});
        t.finish();
        PlayParams q; q.positional = true; q.x = at[0] + 1; q.y = at[1]; q.z = at[2];
        r.engine.playClip(tone(700, .05f), q, Bus::Sfx, DistanceDef{Rolloff::Inverse, 2, 60, 1, 0, 1});
        const double first = r.energy(6);
        r.energy(12);
        return r.energy(6) / first;
    };
    const double room = tail({-3, 1.6f, -1}), yard = tail({0, 1.6f, 8});
    CHECK(room > 1e-5 && yard < .01 * room, "tail in the room %g, in the yard %g", room, yard);
}
static void json() {
    const Json j = Json::parse(R"({"corner":[-5,0,-5],"size":[10,3,10],"cell":0.5,"boxes":[{"at":[0,1.5,0],"size":[0.2,3,10],"surface":"wood"}],"openings":[{"at":[0,1,2],"size":[0.2,2,1]}]})");
    const auto c = soundSpaceConfig(j, "acoustics");
    CHECK(c.size[0] == 20 && c.size[1] == 6, "%d %d", c.size[0], c.size[1]);
    SoundSpace s(c.corner, c.cell, c.size[0], c.size[1], c.size[2]);
    paintSoundSpace(s, j, "acoustics");
    CHECK(solve(s, {-3, 1, 0})->way({3, 1, 0}).size() > 2, "around through the opening");
    for (const char* bad : {R"({"corner":[0,0,0],"size":[1,1,1],"boxes":[{"at":[0,0,0],"size":[1,1,1],"surface":"jelly"}]})", R"({"corner":[0,0,0],"size":[1,1,1],"wals":[]})",
                            R"({"corner":[0,0],"size":[1,1,1]})", R"({"corner":[0,0,0],"size":[4000,4000,4000]})"}) {
        std::string error;
        try { const Json b = Json::parse(bad); const auto k = soundSpaceConfig(b, "acoustics"); SoundSpace t(k.corner, k.cell, k.size[0], k.size[1], k.size[2]); paintSoundSpace(t, b, "acoustics"); } catch (const std::exception& e) { error = e.what(); }
        CHECK(error.starts_with("acoustics"), "%s -> '%s'", bad, error.c_str());
    }
}
int main() {
    ways(); doors(); mix(); json();
    std::puts(failed ? "sound propagation: FAILED" : "sound propagation: OK");
    return failed != 0;
}
