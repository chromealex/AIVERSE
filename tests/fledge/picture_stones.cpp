// Stones of pictures of ground and their places (engine/render/PictureStones.h). The recorded result is that of the C++ that the Fledge code
// took the place of.
#include "by_order.h"
#include "engine/render/PictureStones.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
using namespace nemi::render;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}
static float unit() { return float(below(4097)) / 4096; }

static uint32_t hash = 2166136261u;
static void add(int64_t v) {
    for (int i = 0; i < 8; ++i) hash = (hash ^ uint8_t(v >> (i * 8))) * 16777619u;
}
// Sines, powers and square roots may differ in the last bits from one platform to another.
static void add(double v, double steps) { add(int64_t(std::floor(v * steps + .37))); }

struct Picture {
    uint32_t w = 0, h = 0;
    std::vector<float> heights;
    std::vector<uint8_t> color;
};

// Half balls that are long, flat or lie over each other, on ground with waves and noise.
static Picture picture(uint32_t w, uint32_t h, int stones, float noise) {
    Picture p{w, h, std::vector<float>(size_t(w) * h), {}};
    const float swell = unit() * .05f;
    for (uint32_t y = 0; y < h; ++y)
        for (uint32_t x = 0; x < w; ++x) {
            const float u = float(x) / float(w), v = float(y) / float(h);
            p.heights[size_t(y) * w + x] = swell * 16 * u * (1 - u) * v * (1 - v) + noise * unit();
        }
    if (below(3)) p.color.assign(size_t(w) * h * 4, uint8_t(below(256)));
    for (int s = 0; s < stones; ++s) {
        const float big = (.01f + .12f * unit() * unit()) * float(w), wide = .3f + .7f * unit(), c = unit() * 2 - 1, d = std::sqrt(1 - c * c);
        const float high = (.05f + .5f * unit()) * big / float(w);
        const int cx = int(below(w)), cy = int(below(h)), reach = int(big) + 1;
        const auto shade = uint8_t(below(256));
        for (int y = -reach; y <= reach; ++y)
            for (int x = -reach; x <= reach; ++x) {
                const float a = (float(x) * c + float(y) * d) / big, b = (float(y) * c - float(x) * d) / (big * wide), r = a * a + b * b;
                if (r >= 1) continue;
                const size_t i = size_t((cy + y + int(h) * 4) % int(h)) * w + size_t((cx + x + int(w) * 4) % int(w));
                p.heights[i] += high * std::sqrt(1 - r);
                if (!p.color.empty()) p.color[i * 4] = shade, p.color[i * 4 + 1] = uint8_t(shade / 2);
            }
    }
    return p;
}

template <class F> static void time(const char* name, F&& f) {
    double best = 1e9;
    for (int round = 0; round < 7; ++round) {
        const auto start = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());
    }
    std::printf("%-10s %8.3f ms\n", name, best);
}

int main(int argc, char** argv) {
    PictureStoneSearch search;
    search.depth = 1;
    if (std::getenv("NEMI_TIME")) {
        const auto p = picture(1024, 1024, 300, .001f);
        std::vector<PictureStone> stones;
        time("find", [&] { stones = findPictureStones(p.w, p.h, p.heights, p.color, search); });
        std::vector<PlacedPictureStone> out;
        time("place", [&] { out.clear(), placePictureStones(stones, 2.5, true, 7, 100, 100, 108, 108, out); });
        time("repeat", [&] { out.clear(), placePictureStones(stones, 2.5, false, 7, 100, 100, 108, 108, out); });
        return std::printf("%zu stones, %zu places\n", stones.size(), out.size()), 0;
    }
    size_t found = 0, placed = 0;
    const int rounds = argc > 1 ? std::atoi(argv[1]) : 150;
    for (int round = 0; round < rounds; ++round) {
        const auto p = picture(16 + below(180), 16 + below(180), int(below(40)), below(2) ? .002f * unit() : 0);
        PictureStoneSearch s = search;
        if (below(2)) s.minSize = .01f + .05f * unit(), s.maxSize = s.minSize + .4f * unit(), s.depth = .5f + unit();
        if (below(3) == 0) s.minHigh = .3f * unit(), s.minWide = .7f * unit(), s.minFill = unit();
        const auto stones = findPictureStones(p.w, p.h, p.heights, p.color, s);
        found += stones.size();
        add(int64_t(stones.size()));
        for (const auto& t : stones) {
            for (const float v : {t.u, t.v, t.size, t.wide, t.high}) add(double(v), 1e4);
            add(std::sin(double(t.turn)) * std::sin(double(t.turn)) * double(1 - t.wide), 1e3); // a round one has no direction
            for (const float v : {t.color.x, t.color.y, t.color.z}) add(double(v), 1e4);
        }
        std::vector<PlacedPictureStone> out;
        const double scale = .5 + 4 * double(unit()), x = (double(unit()) - .5) * 5000, z = (double(unit()) - .5) * 5000;
        placePictureStones(stones, scale, below(4) != 0, below(100), x, z, x + 5 * double(unit()), z + 5 * double(unit()), out);
        placed += out.size();
        for (const auto& t : out) add(t.x, 1e4), add(t.z, 1e4), add(int64_t(t.stone));
    }
    std::printf("%08x, %zu stones, %zu places\n", hash, found, placed);
    if (argc < 2 && hash != BY_ORDER(0x2a14ef2au, 0xc9941001u)) return std::printf("not what the C++ gave\n"), 1;
}
