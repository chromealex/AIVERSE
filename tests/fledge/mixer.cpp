// The mixer (engine/fledge/mixer.fdg) and the ways of sound through a level (sound_space.fdg) against sums of the C++ that they took the
// place of. The numbers go through the mathematics of the C library of the platform, so they are compared with a tolerance.
// `--print` writes the rows of a build.
#include "engine/audio/AudioMixer.h"
#include "engine/audio/gen/NoteRender.h"
#include <cmath>
#include <cstdio>
#include <iterator>
#include <span>
#include <string>
#include <vector>
using namespace nemi::audio;

static uint32_t state;
static uint32_t next() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static uint32_t below(uint32_t n) { return (next() >> 4) % n; }
static float in(float a, float b) { return a + (b - a) * (float(next() >> 8) / 16777216.f); }
static SoundPoint point(float x, float low, float high) {
    SoundPoint p;
    p[0] = in(-x, x); p[1] = in(low, high); p[2] = in(-x, x);
    return p;
}

struct MixRow { double a, b, c; };
constexpr MixRow kWays[] = {
    {200, 4258.24249, -5724.22329},
    {200, 2906.16353, -2072.48651},
    {200, 2295.94978, 943.650206},
    {200, 2000.77428, -512.622396},
    {200, 2654.39524, -2927.89877},
    {200, 2390.58039, 1822.28098},
    {200, 2487.40287, -3645.58029},
    {200, 2497.93765, -1454.68006},
    {200, 1909.69307, 271.238257},
    {200, 2776.37001, -1059.73808},
    {200, 2096.73917, 89.2507873},
    {200, 2396.49618, 843.404773},
    {200, 2577.87059, 449.63389},
    {200, 2348.53976, -1706.16726},
    {200, 2572.99682, 1319.41992},
    {200, 2804.48508, 2885.6629},
    {200, 2398.0474, 1685.96222},
    {200, 2802.46883, -3214.76115},
    {200, 2394.99937, 193.699444},
    {200, 2292.82436, 83.7271867},
    {200, 2168.54189, -825.139501},
    {200, 3214.83001, 2985.20966},
    {200, 2487.53235, -1797.75932},
    {200, 3031.90666, 3447.59938},
};
constexpr MixRow kScenes[] = {
    {10982.5364, 2308.83013, 65274.4941},
    {15268.6903, 3568.37441, 55173.056},
    {11402.8949, 2325.14445, 9156.44077},
    {10983.9703, 2319.04079, 12312.9317},
    {13455.6114, 3433.51618, 35641.8418},
    {22954.7853, 6439.83899, 29530.9105},
    {12125.7652, 2458.13772, 40146.9057},
    {9713.60833, 1838.3904, 13644.1504},
    {8258.45171, 1636.68282, 19500.0998},
    {12684.0539, 2719.37716, 55317.8937},
    {7674.62567, 1403.35876, 27117.494},
    {17798.665, 4437.82366, 34575.1434},
    {12774.0623, 2708.27885, 95508.6365},
    {13108.5532, 2712.33872, 33390.8166},
    {19653.84, 5211.87887, 22093.6424},
    {10539.601, 2056.22962, 79355.1003},
    {9718.99282, 2123.03201, 8039.96583},
    {7309.6693, 1084.22986, 58712.484},
    {8591.08971, 1587.23512, 52903.4939},
    {14713.8495, 3472.08864, 56597.573},
    {11790.4898, 2202.0415, 87301.741},
    {15243.1268, 3521.41898, 103855.507},
    {17161.7451, 4053.06527, 125151.759},
    {9568.2189, 2195.20452, 15071.3865},
};

static SoundSpace level(int walls) {
    SoundSpace s({-10, 0, -10}, .5f, 40, 6, 40);
    for (int i = 0; i < walls; ++i) {
        const SoundPoint at = point(10, 0, 3);
        SoundPoint size;
        size[0] = in(.1f, 9); size[1] = 6; size[2] = in(.1f, .6f);
        const float yaw = below(2) ? 0 : in(-3, 3);
        s.box(at, size, yaw, soundSurfaces()[below(12)].name);
    }
    return s;
}
static std::shared_ptr<const SoundField> field(const SoundSpace& s, SoundPoint ear, int slice) {
    SoundFieldSolver v;
    v.begin(s, ear);
    while (!v.advance(slice)) {}
    return v.field();
}

static MixRow ways(uint32_t seed) {
    state = seed * 7919 + 1;
    const SoundSpace s = level(4 + int(below(14)));
    const SoundPoint ear = point(9, .3f, 2.7f);
    const auto f = field(s, ear, below(2) ? 1 << 30 : 200);
    MixRow r{0, 0, f->room().seconds + f->room().enclosed + f->room().size};
    for (int i = 0; i < 200; ++i) {
        const SoundPoint from = point(12, 0, 3);
        const SoundPath p = f->path(from);
        r.a += p.gain + p.hidden;
        r.b += p.distance + p.cutoff * .001f + p.from[0] * .1f;
        for (const SoundPoint& w : f->way(from)) r.c += w[0] + w[2];
    }
    return r;
}

static std::shared_ptr<const Clip> noise(int frames, int channels, int rate) {
    auto c = std::make_shared<Clip>();
    c->channels = channels;
    c->sampleRate = rate;
    c->rms = in(.1f, 1);
    for (int i = 0; i < frames * channels; ++i) c->pcm.push_back(int16_t(next() >> 16));
    return c;
}
static MusicTrack track() {
    MusicTrack t;
    const auto c = noise(int(300 + below(9000)), 2, 48000);
    t.bytes = std::make_shared<const std::string>(below(7) ? gen::encodeWav(c->pcm, 2, 48000) : "not a sound");
    if (below(3) == 0) { t.loopStart = in(0, .05f); t.loopEnd = below(2) ? in(.06f, .15f) : 0; }
    t.intensity = below(2) ? in(0, 1) : 0;
    return t;
}
static std::shared_ptr<const Playlist> playlist() {
    auto p = std::make_shared<Playlist>();
    p->name = std::string(1, char('a' + below(3)));
    for (uint32_t k = below(5); k > 0; --k) p->tracks.push_back(track());
    if (below(3) == 0) for (uint32_t k = 1 + below(3); k > 0; --k) p->layers.push_back(track());
    p->layerLoopEnd = below(2) ? in(.02f, .15f) : 0;
    p->shuffle = below(2) != 0;
    p->loop = below(4) != 0;
    p->volume = in(.2f, 1);
    p->bpm = below(2) ? in(60, 900) : 0;
    p->offset = below(2) ? in(0, .1f) : 0;
    p->transition = Quantize(below(3));
    return p;
}

struct Scene {
    Mixer mixer;
    std::vector<std::shared_ptr<const Clip>> clips;
    std::vector<std::shared_ptr<PcmFeed>> feeds;
    std::vector<std::shared_ptr<const Playlist>> lists;
    std::shared_ptr<const SoundField> fields[2];
    VoiceId last = 0;

    static MixDistance distance() {
        MixDistance d{.least = 0, .most = 0, .rolloff = 1, .air = 1, .reverb = 1, .model = int32_t(below(3))};
        d.least = in(.5f, 5);
        d.most = in(10, 40);
        return d;
    }
    void sound() {
        MixPlay c{};
        std::shared_ptr<const Clip> clip;
        std::shared_ptr<PcmFeed> feed;
        c.id = ++last;
        c.sound = int(below(5));
        if (below(8)) clip = clips[below(6)]; else feed = feeds[below(2)];
        c.volume = in(.2f, 1.5f);
        c.own = in(.2f, 1);
        c.pitch = in(.3f, 2.5f);
        c.x = in(-9, 9); c.y = in(0, 3); c.z = in(-9, 9);
        c.fade = below(3) ? 0 : in(0, .1f);
        c.bus = int(below(5));
        c.priority = int(below(3));
        c.most = int(below(5));
        c.steal = int(below(4));
        for (int32_t* g : {&c.g0, &c.g1, &c.g2, &c.g3}) *g = int(below(5)) - 1;
        c.loop = below(3) == 0;
        c.spatial = below(4) != 0;
        c.distance = c.pair = distance();
        c.pair_from = .3f;
        c.duck = below(3) ? 0 : in(0, 1);
        c.sync = int(below(4) ? 0 : below(3));
        c.delay = below(3) ? 0 : below(1500);
        c.pan = below(2) ? 0 : in(-1, 1);
        const auto play = [&](int role) {
            mixer.play(clip, feed, [&](MixPlay& row) {
                const MixPlay own = row;
                row = c;
                row.frames = own.frames, row.rate = own.rate, row.rms = own.rms, row.stereo = own.stereo, row.fed = own.fed;
                row.role = role;
            });
        };
        if (below(4) != 0 || !clip) { play(0); return; }
        const auto far = clips[below(6)];
        play(1);
        clip = far;
        play(2);
    }
    void order() {
        const VoiceId id = last ? 1 + below(last) : 0;
        const float fade = in(0, .1f);
        const auto send = [&](SoundOrder what, auto fill) {
            mixer.push(what, [&](MixOrder& o) { o.play.id = id, o.play.fade = fade; fill(o); });
        };
        switch (below(14)) {
        case 0: send(SoundOrder_STOP, [](MixOrder&) {}); break;
        case 1: { const float x = in(-9, 9), z = in(-9, 9); send(SoundOrder_MOVE, [&](MixOrder& o) { o.play.x = x, o.play.y = 1, o.play.z = z; }); break; }
        case 2: case 3: {
            ListenerPose l;
            l.pos[0] = in(-3, 3); l.pos[1] = 1.5f; l.pos[2] = in(-3, 3);
            l.forward[0] = in(-1, 1); l.forward[2] = in(-1, 1);
            send(SoundOrder_EAR, [&](MixOrder& o) { o.ear = earRow(l); });
            break;
        }
        case 4: {
            Environment e;
            e.rear = below(2) ? in(0, 1) : 0;
            e.binaural = below(2) != 0;
            e.doppler = below(2) ? in(0, 2) : 0;
            e.reverb = below(4) != 0;
            e.reverbSize = below(2) ? .5f : in(0, 1);
            send(SoundOrder_AIR, [&](MixOrder& o) { o.air = airRow(e); });
            break;
        }
        case 5: {
            float g[6];
            for (float& x : std::span(g, 5)) x = in(.2f, 1);
            g[5] = in(.3f, 1);
            send(SoundOrder_GAINS, [&](MixOrder& o) { o.gains = {g[0], g[1], g[2], g[3], g[4], g[5]}; });
            break;
        }
        case 6: case 7: mixer.music(lists[below(4)], fade); break;
        case 8: { const bool gain = below(3) != 0; const float v = in(.3f, 1); send(gain ? SoundOrder_MUSIC_GAIN : SoundOrder_STOP_MUSIC, [&](MixOrder& o) { o.value = v; }); break; }
        case 9: { const float v = in(0, 1); send(SoundOrder_INTENSITY, [&](MixOrder& o) { o.value = v; }); break; }
        case 10:
            send(SoundOrder_NO_GROUPS, [](MixOrder&) {});
            for (int i = 0; i < 3; ++i) {
                const int most = int(below(4)), steal = int(below(4));
                send(SoundOrder_GROUP, [&](MixOrder& o) { o.play.most = most, o.play.steal = steal; });
            }
            break;
        case 11: {
            const int what = int(below(8));
            const float volume = in(0, 1), pan = in(-1, 1), pitch = in(.5f, 2);
            send(SoundOrder_CHANGE, [&](MixOrder& o) { o.play.sound = what, o.play.volume = volume, o.play.pan = pan, o.play.pitch = pitch; });
            break;
        }
        case 12: {
            const bool pause = below(2) != 0, on = below(2) != 0;
            const float at = in(0, .1f);
            send(pause ? SoundOrder_PAUSE : SoundOrder_SEEK, [&](MixOrder& o) { o.on = on, o.play.start = at; });
            break;
        }
        default: { const uint32_t k = below(3); mixer.field(k ? fields[k - 1] : nullptr); break; }
        }
    }
};

static MixRow scene(uint32_t seed) {
    state = seed * 104729 + 3;
    Scene s;
    const int voices = int(2 + below(10));
    s.mixer.configure(48000, voices, below(4) != 0);
    for (int i = 0; i < 6; ++i) {
        const int frames = int(1 + below(9000)), channels = int(1 + below(2));
        s.clips.push_back(noise(frames, channels, below(2) ? 48000 : int(11025 + below(40000))));
    }
    for (int i = 0; i < 2; ++i) s.feeds.push_back(std::make_shared<PcmFeed>(i ? 48000 : 24000, 1024));
    for (int i = 0; i < 4; ++i) s.lists.push_back(playlist());
    const SoundSpace space = level(6);
    for (auto& f : s.fields) f = field(space, point(8, 1, 2), 1 << 30);
    std::vector<float> out(2 * 2048);
    std::vector<MixSeen> status;
    MixRow r{0, 0, 0};
    for (int step = 0; step < 60; ++step) {
        for (auto& f : s.feeds) for (uint32_t i = below(600); i > 0; --i) { const float x = in(-1, 1); f->write(&x, 1); }
        for (uint32_t i = below(3); i > 0; --i) s.sound();
        for (uint32_t i = below(3); i > 0; --i) s.order();
        const int frames = int(1 + below(2047));
        s.mixer.render(out.data(), frames);
        for (int i = 0; i < frames * 2; ++i) { r.a += std::abs(double(out[size_t(i)])); r.b += double(out[size_t(i)]) * double(out[size_t(i)]); }
        uint64_t applied = 0;
        s.mixer.status(status, applied);
        for (const auto& v : status) r.c += 1 + double(v.time) + v.id * .01;
    }
    for (const auto& f : s.feeds) r.c += double(f->underruns());
    return r;
}

static int failed = 0;
static void check(const char* what, size_t row, double got, double want) {
    if (std::abs(got - want) <= 1e-3 * std::abs(want) + 1e-3) return;
    ++failed;
    std::printf("FAIL %s %zu: %.9g, wanted %.9g\n", what, row, got, want);
}

int main(int argc, char**) {
    if (argc > 1) {
        for (uint32_t i = 0; i < 24; ++i) { const MixRow r = ways(i); std::printf("    {%.9g, %.9g, %.9g},\n", r.a, r.b, r.c); }
        std::puts("--");
        for (uint32_t i = 0; i < 24; ++i) { const MixRow r = scene(i); std::printf("    {%.9g, %.9g, %.9g},\n", r.a, r.b, r.c); }
        return 0;
    }
    for (size_t i = 0; i < std::size(kWays); ++i) {
        const MixRow r = ways(uint32_t(i));
        check("gains of way", i, r.a, kWays[i].a);
        check("lengths of way", i, r.b, kWays[i].b);
        check("room and corners of way", i, r.c, kWays[i].c);
    }
    for (size_t i = 0; i < std::size(kScenes); ++i) {
        const MixRow r = scene(uint32_t(i));
        check("loudness of scene", i, r.a, kScenes[i].a);
        check("energy of scene", i, r.b, kScenes[i].b);
        check("voices of scene", i, r.c, kScenes[i].c);
    }
    std::puts(failed ? "mixer: FAILED" : "mixer: OK");
    return failed != 0;
}
