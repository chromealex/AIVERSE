// Files with measured light (.hdr, .exr), the light of the sky and flat mirrors: the numbers of the old C++. NEMI_TIME=1 prints how long it takes.
#include "engine/render/CameraExr.h"
#include "engine/render/ExrTexture.h"
#include "engine/render/EnvironmentIbl.h"
#include "engine/render/PlanarMirror.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>

using nemi::Json;
using namespace nemi::render;
static uint32_t gState = 1, gHash = 2166136261u;
static int gFailed = 0;
static uint32_t next() { return gState = gState * 1664525u + 1013904223u, gState >> 8; }
static int upTo(int n) { return int(next() % uint32_t(n)); }
static float some(float lo, float hi) { return lo + (hi - lo) * float(next() % 65536) / 65535.f; }
template <class T> static void put(T v) {
    uint8_t b[sizeof v];
    std::memcpy(b, &v, sizeof v);
    for (uint8_t x : b) gHash = (gHash ^ x) * 16777619u;
}
static void expect(const char* what, uint32_t want) {
    if (gHash != want) ++gFailed, std::printf("FAIL %s: %08x, want %08x\n", what, gHash, want);
    gHash = 2166136261u;
}
template <class F> static void timed(const char* what, int n, F f) {
    if (!std::getenv("NEMI_TIME")) return;
    double best = 1e30;
    for (int k = 0; k < 7; ++k) {
        const auto t = std::chrono::steady_clock::now();
        for (int i = 0; i < n; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count() / n);
    }
    std::printf("%s %.3f us\n", what, best);
}
static volatile double gKeep;


static void put(const std::string& s) { for (char c : s) put(c); }
static void put(const RadianceImage& i) { put(i.width), put(i.height); for (uint16_t v : i.rgba16f) put(v); }
static void close(float v) { put(std::isfinite(v) ? int32_t(std::lround(std::clamp(v, -1e4f, 1e4f) * 1e4f)) : 1 << 30); }

static std::string hdrFile(int kind) {
    const int w = kind % 3 ? 8 + upTo(200) : 1 + upTo(9), h = 1 + upTo(6);
    std::string s = kind % 7 ? "#?RADIANCE\n" : "#?RGBE\r\n";
    if (kind % 4 == 0) s += "EXPOSURE=2\n";
    s += "FORMAT=32-bit_rle_rgbe\n\n";
    s += kind % 5 == 1 ? "+Y " : "-Y ";
    s += std::to_string(h) + (kind % 6 == 1 ? "  -X " : " +X ") + std::to_string(w) + "\n";
    for (int y = 0; y < h; ++y) {
        if (w < 8 || kind % 2) {
            for (int i = 0; i < w * 4; ++i) s += char(next());
            continue;
        }
        s += char(2), s += char(2), s += char(w >> 8), s += char(w);
        for (int c = 0; c < 4; ++c)
            for (int x = 0; x < w;) {
                const int n = 1 + upTo(std::min(w - x, 127));
                const bool same = upTo(2);
                s += char(same ? n + 128 : n);
                for (int i = 0; i < (same ? 1 : n); ++i) s += char(next());
                x += n;
            }
    }
    return s;
}
static void spoil(std::string& s) {
    const int what = upTo(5);
    if (what == 0) return s.resize(size_t(upTo(int(s.size()))));
    const size_t at = size_t(upTo(what == 1 ? int(s.size()) : std::min(int(s.size()), 70)));
    if (what == 1 || what == 2) s[at] = char(next());
    if (what == 3) s.insert(at, 1, " 9-\n+"[upTo(5)]);
}

static void files() {
    int good = 0;
    for (int i = 0; i < 6000; ++i) {
        std::string s = hdrFile(i);
        if (i % 3) spoil(s);
        RadianceImage image;
        std::string error;
        good += parseRadianceHdr(s, image, error, i % 50 ? size_t(1) << 30 : 400);
        put(image), put(error);
    }
    std::printf("hdr %d good\n", good);
    expect("hdr", 0x881433e8);
    good = 0;
    for (int i = 0; i < 6000; ++i) {
        const int w = 1 + upTo(20), h = 1 + upTo(8);
        std::vector<float> from(size_t(w * h * 4));
        for (float& v : from) v = some(-2, 9) * (upTo(20) ? 1.f : 1e-6f);
        std::vector<uint8_t> file;
        put(cameraEncodeExrFloat(w, h, from, file));
        std::string s(file.begin(), file.end());
        for (char c : s) put(c);
        if (i % 4 == 1) { // red in numbers of 32 bits: turn the four planes into two
            const size_t at = s.find(std::string("A\0\1", 3));
            s[at + 2] = 2;
        }
        if (i % 3) spoil(s);
        if (i % 7 == 3) s[size_t(upTo(int(s.size())))] = char(255);
        RadianceImage image;
        std::string error;
        good += parseOpenExr(s, image, error, i % 50 ? size_t(1) << 30 : 400);
        put(image), put(error);
    }
    std::printf("exr %d good\n", good);
    expect("exr", 0xcff23da2);
    { // whole numbers of 32 bits as colours
        for (int i = 0; i < 400; ++i) {
            std::string s;
            const auto number = [&](uint32_t v) { for (int k = 0; k < 4; ++k) s += char(v >> (8 * k)); };
            const auto word = [&](const char* t) { s += t, s += char(0); };
            const int w = 1 + upTo(6), h = 1 + upTo(4), low = upTo(9) - 4;
            number(20000630), number(2);
            word("channels"), word("chlist"), number(4 * 18 + 1);
            const int kinds[4]{1 + upTo(2), 1 + upTo(2), 1 + upTo(2), i % 9 ? upTo(3) : 1};
            for (int c = 0; c < 4; ++c) s += "BGRZ"[c], s += char(0), number(uint32_t(kinds[c])), number(0), number(1), number(1);
            s += char(0);
            word("compression"), word("compression"), number(1), s += char(0);
            word("dataWindow"), word("box2i"), number(16), number(uint32_t(low)), number(uint32_t(-low)), number(uint32_t(low + w - 1)), number(uint32_t(-low + h - 1));
            s += char(0);
            int row = 0;
            for (int k : kinds) row += w * (k == 1 ? 2 : 4);
            const uint32_t first = uint32_t(s.size()) + uint32_t(h) * 8;
            for (int y = 0; y < h; ++y) number(first + uint32_t((h - 1 - y) * (row + 8))), number(0);
            for (int y = 0; y < h; ++y) {
                number(uint32_t(-low + (upTo(60) ? y : 0))), number(uint32_t(row));
                for (int k : kinds)
                    for (int x = 0; x < w; ++x) {
                        if (k == 1) { const int v = next() & 0xffff; s += char(v), s += char((v >> 8) & (upTo(40) ? 0xbf : 0xff)); }
                        else { float v = some(-3, 70) * (upTo(30) ? 1.f : 3000.f); if (!upTo(300)) v = NAN; number(std::bit_cast<uint32_t>(v)); }
                    }
            }
            RadianceImage image;
            std::string error;
            parseOpenExr(s, image, error);
            put(image), put(error);
        }
        expect("exr rows", 0x916460e7);
    }
    for (int i = 0; i < 300000; ++i) {
        const uint32_t bits = uint32_t(next()) << 8 ^ uint32_t(next());
        const float v = std::bit_cast<float>(i % 2 ? bits : (bits & 0x87ffffffu) + 0x30000000u);
        put(std::isnan(v) ? uint16_t(1) : cameraFloatToHalf(v)), put(hdr_detail::toHalf(v)), put(exr_detail::signedHalf(v));
    }
    for (int i = 0; i < 65536; ++i) {
        const float a = cameraHalfToFloat(uint16_t(i));
        if (!std::isnan(a)) put(a);
        put(environment_ibl::halfValue(uint16_t(i)));
    }
    expect("halves", 0xf3ecb435);
}

static void sky() {
    using namespace environment_ibl;
    for (int i = 0; i < 40000; ++i) {
        put(radicalInverse(uint32_t(next()) << 8 ^ uint32_t(next())));
        const float r = some(0, 1), u = some(0, .999f), v = some(0, 1);
        const auto a = ggxDirection(r, u, v), b = diffuseDirection(u, v);
        close(a.direction.x), close(a.direction.y), close(a.direction.z), close(a.weight), close(b.direction.x), close(b.direction.z);
    }
    for (int i = 0; i < 300; ++i) {
        const float n = some(-.1f, 1.1f), r = i % 9 ? some(-.1f, 1.1f) : 0;
        const auto t = integrateBrdf(n, r);
        close(t[0]), close(t[1]);
    }
    expect("ways", 0xf652cf00);
    int wrong = 0, bad = 0;
    for (int i = 0; i < 400; ++i) {
        const int side = i % 10 ? 8 + 2 * upTo(12) : 3 + upTo(8);
        std::vector<float> from(size_t(side * side * 4 + (i % 31 ? 0 : 1)));
        for (float& v : from) v = some(-1, 20);
        if (i % 13 == 0) from[size_t(upTo(int(from.size())))] = upTo(2) ? NAN : 70000.f;
        try { put(fromGraphLatLong(side, from)); } catch (const std::invalid_argument& e) { put(std::string(e.what())), ++wrong; }
    }
    expect("squares", 0xf82676f2);
    RadianceImage image{64, 32, {}};
    for (int i = 0; i < 64 * 32 * 4; ++i) image.rgba16f.push_back(uint16_t(i % 3 ? 14000 + upTo(4000) : upTo(30000)));
    const auto atlas = convolveWithBrdf(image);
    put(atlas.width), put(atlas.height);
    FILE* keep = std::getenv("NEMI_ATLAS") ? std::fopen(std::getenv("NEMI_ATLAS"), "wb") : nullptr;
    if (keep) std::fwrite(atlas.rgba16f.data(), 2, atlas.rgba16f.size(), keep), std::fclose(keep);
    for (int i = 0; i < 8; ++i) {
        RadianceImage no{i, i / 2 + (i == 5), std::vector<uint16_t>(size_t(i * 9))};
        try { convolve(no); } catch (const std::invalid_argument&) { ++bad; }
    }
    std::printf("%d squares and %d skies refused\n", wrong, bad);
    put(bad);
    expect("sky", 0x2d577a68);
    timed("a sky", 1, [&](int) { gKeep = convolve(image).rgba16f[900]; });
    timed("thrown back", 100, [&](int i) { gKeep = integrateBrdf(.3f, float(i) / 100)[0]; });
}

static float3 point(float r) {
    float3 p;
    p.x = some(-r, r), p.y = some(-r, r), p.z = some(-r, r);
    return p;
}
static void put(const mat4& m) { for (float v : m.m) close(v); }

static void mirrors() {
    int seen = 0;
    for (int i = 0; i < 40000; ++i) {
        PlanarMirror m;
        m.center = point(4), m.normal = point(1), m.up = i % 5 ? point(1) : i % 10 ? m.normal : float3{0, 1, 0};
        if (i % 20 == 0) m.normal = {0, 1, 0};
        m.halfWidth = some(.1f, 4), m.halfHeight = some(.1f, 3);
        const float4 p = planar_mirror::plane(m);
        close(p.x), close(p.y), close(p.z), close(p.w);
        put(planar_mirror::reflection(p));
        float3 q[4];
        planar_mirror::corners(m, q);
        for (float3 v : q) close(v.x), close(v.y), close(v.z);
        close(planar_mirror::distanceTo(m, point(9)));
        mat4 view;
        const float zoom = some(.6f, 3), turn = some(-.5f, .5f);
        view.at(0, 0) = zoom, view.at(1, 1) = zoom * 1.6f, view.at(0, 2) = turn;
        view.at(2, 2) = 1.001f, view.at(2, 3) = some(5, 9), view.at(3, 2) = 1, view.at(3, 3) = some(6, 12);
        const bool zero = i & 1;
        const auto f = planar_mirror::footprint(view, q, zero);
        seen += f.visible;
        put(f.visible), close(f.x0), close(f.y0), close(f.x1), close(f.y1), close(f.fraction());
        const float4 far{p.x, p.y, p.z, p.w + 3};
        const mat4 near = planar_mirror::obliqueNearPlane(view, far, zero);
        for (int c = 0; c < 4; ++c) close(near.at(0, c)), close(near.at(3, c));
        const float size = std::max({std::abs(near.at(2, 0)), std::abs(near.at(2, 1)), std::abs(near.at(2, 2)), std::abs(near.at(2, 3))});
        for (int c = 0; c < 4; ++c) put(int32_t(std::lround(near.at(2, c) / size * 100)));
    }
    std::printf("%d mirrors seen\n", seen);
    expect("mirrors", 0xb6f7a825);
    int wrong = 0;
    const char* parts[] = {"\"id\":\"hall\"", "\"center\":[1.25,2,-3.5]", "\"normal\":[0,0.3,2]", "\"size\":[4,3.5]", "\"up\":[0,1,0.1]",
                           "\"tint\":[0.5,0.8,2]", "\"resolutionScale\":0.75", "\"maxDistance\":40", "\"minScreenFraction\":0.01", "\"enabled\":false",
                           "\"mask\":\"wet.png\"", "\"enabled\":3", "\"center\":[1,2]", "\"normal\":[0,0,0]", "\"size\":[0,1]", "\"size\":7", "\"tint\":null",
                           "\"up\":\"x\"", "\"resolutionScale\":2", "\"maxDistance\":\"a\"", "\"wrong\":1", "\"minScreenFraction\":null", "\"id\":5"};
    for (int i = 0; i < 6000; ++i) {
        std::string s = "[";
        const int n = upTo(4);
        for (int k = 0; k < n; ++k) {
            s += k ? ",{" : "{";
            const size_t from = s.size();
            bool first = true;
            for (int k2 = 0; k2 < 23; ++k2) {
                const int p = (k2 + 11) % 23; // the wrong ones first
                const bool need = p >= 1 && p <= 3, bad = p >= 11;
                if (bad ? upTo(90) : need ? !upTo(40) : upTo(2)) continue;
                const std::string key(parts[p], std::strchr(parts[p], ':'));
                if (s.find(key, from) != s.npos) continue; // one that is there twice: the last one counts now
                if (!first) s += ",";
                s += parts[p], first = false;
            }
            s += "}";
        }
        s += i % 200 == 7 ? ",4]" : "]";
        if (i % 500 == 3) s = "{}";
        if (i % 500 == 4) s = "null";
        if (s == "[,4]") s = "[4]";
        try {
            for (const auto& m : planar_mirror::parse(Json::parse(s))) {
                put(m.id), put(m.mask), put(m.enabled);
                for (float v : {m.center.x, m.center.z, m.normal.y, m.normal.z, m.up.y, m.up.z, m.halfWidth, m.halfHeight, m.tint.x, m.tint.z, m.resolutionScale, m.maxDistance, m.minScreenFraction}) put(v);
            }
        } catch (const std::exception& e) { put(std::string(e.what())), ++wrong; }
    }
    std::printf("%d files of mirrors refused\n", wrong);
    expect("files of mirrors", 0x1cab69a2);
    PlanarMirror m;
    m.center = {0, 1, 5};
    float3 q[4];
    planar_mirror::corners(m, q);
    mat4 view;
    view.at(2, 3) = 1, view.at(3, 2) = 1, view.at(3, 3) = 5;
    timed("a mirror seen", 1000, [&](int) { gKeep = planar_mirror::footprint(view, q, true).x0; });
    timed("near side", 1000, [&](int) { gKeep = planar_mirror::obliqueNearPlane(view, {0, 0, 1, 2}, true).m[2]; });
}

int main() {
    files(), sky(), mirrors();
    return gFailed != 0;
}
