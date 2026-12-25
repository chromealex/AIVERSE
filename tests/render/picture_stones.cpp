// engine/render/PictureStones.h: finding the stones of a picture, the file, and their places on the ground against the
// lookup of the terrain shader (render/StochasticTileSampling.h).
#include "engine/render/PictureStones.h"
#include "tests/TestCheck.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <random>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;

namespace {

double apart(double a, double b) { const double d = a - b; return d - std::round(d); }

struct Bed { int side = 512; std::vector<PictureStone> stones; std::vector<float> heights; std::vector<uint8_t> color; };

// A periodic bed: swells and cracks that are no stones, fine noise, and half-ellipsoids of known size, place and direction.
Bed strewn(uint32_t seed, int count) {
    Bed b;
    std::mt19937 rng(seed);
    const auto dice = [&] { return float(rng() >> 8) / 16777216.f; };
    const int n = b.side;
    b.heights.resize(size_t(n * n));
    b.color.assign(size_t(n * n * 4), 255);
    for (int y = 0; y < n; ++y)
        for (int x = 0; x < n; ++x) {
            const float u = float(x) / float(n) * 6.2831853f, v = float(y) / float(n) * 6.2831853f;
            float h = .012f * std::sin(2 * u + std::sin(v)) + .010f * std::cos(3 * v - u) + .0008f * dice();
            const float crack = std::fabs(std::sin(u * .5f + .8f * std::sin(v)));
            if (crack < .02f) h -= .02f;
            b.heights[size_t(y * n + x)] = h;
            for (size_t c = 0; c < 3; ++c) b.color[size_t(y * n + x) * 4 + c] = 60;
        }
    for (int tries = 0; int(b.stones.size()) < count && tries < 100000; ++tries) {
        PictureStone s;
        s.u = dice(); s.v = dice();
        s.size = .018f * std::pow(6.f, dice() * dice());
        s.wide = .6f + .4f * dice();
        s.high = .4f * s.wide;
        s.turn = (dice() - .5f) * 3.1415927f;
        const float grey = .1f + .6f * dice();
        s.color = {grey, grey, grey};
        if (std::any_of(b.stones.begin(), b.stones.end(), [&](const auto& o) { return std::hypot(apart(s.u, o.u), apart(s.v, o.v)) < .62 * double(s.size + o.size); })) continue;
        b.stones.push_back(s);
        const int reach = int(s.size * float(n)) + 2, cx = int(s.u * float(n)), cy = int(s.v * float(n));
        for (int y = cy - reach; y <= cy + reach; ++y)
            for (int x = cx - reach; x <= cx + reach; ++x) {
                const float du = (float(x) + .5f) / float(n) - s.u, dv = (float(y) + .5f) / float(n) - s.v;
                const float p = (du * std::cos(s.turn) + dv * std::sin(s.turn)) / (s.size / 2), q = (dv * std::cos(s.turn) - du * std::sin(s.turn)) / (s.size * s.wide / 2);
                const float r = p * p + q * q;
                if (r >= 1) continue;
                const size_t i = size_t(((y % n) + n) % n) * size_t(n) + size_t(((x % n) + n) % n);
                b.heights[i] += s.high * s.size * std::sqrt(1 - r);
                const float e = grey <= .0031308f ? 12.92f * grey : 1.055f * std::pow(grey, 1 / 2.4f) - .055f;
                for (size_t c = 0; c < 3; ++c) b.color[i * 4 + c] = uint8_t(e * 255 + .5f);
            }
    }
    return b;
}

void finder() {
    const Bed bed = strewn(5, 90);
    AIVERSE_TEST_CHECK(bed.stones.size() == 90);
    PictureStoneSearch search;
    search.depth = 1;                                            // the heights are in tile units already
    search.minSize = .014f;
    const auto found = findPictureStones(512, 512, bed.heights, bed.color, search);
    int known = 0;
    double place = 0, size = 0, turn = 0, colour = 0;
    int long_ = 0;
    for (const auto& t : bed.stones) {
        const auto it = std::min_element(found.begin(), found.end(), [&](const auto& a, const auto& b) {
            return std::hypot(apart(a.u, t.u), apart(a.v, t.v)) < std::hypot(apart(b.u, t.u), apart(b.v, t.v)); });
        if (it == found.end() || std::hypot(apart(it->u, t.u), apart(it->v, t.v)) > .3 * double(t.size)) continue;
        ++known;
        place = std::max(place, std::hypot(apart(it->u, t.u), apart(it->v, t.v)) / double(t.size));
        size += std::fabs(double(it->size / t.size) - 1);
        colour += std::fabs(double(it->color.x - t.color.x));
        if (t.wide < .8f) { turn += std::fabs(std::sin(double(it->turn - t.turn))); ++long_; }
    }
    std::printf("found %zu, of 90 known %d, place %.3f of a size, size %.3f, turn %.3f, colour %.3f\n", found.size(), known, place, size / known, turn / long_, colour / known);
    AIVERSE_TEST_CHECK(known >= 84);                             // most stones, and hardly anything that is none
    AIVERSE_TEST_CHECK(int(found.size()) <= known + 4);
    AIVERSE_TEST_CHECK(place < .15 && size / known < .15 && turn / long_ < .2 && colour / known < .06);
    AIVERSE_TEST_CHECK(std::is_sorted(found.begin(), found.end(), [](const auto& a, const auto& b) { return a.size > b.size; }));

    const auto again = findPictureStones(512, 512, bed.heights, bed.color, search);
    AIVERSE_TEST_CHECK(pictureStonesToJson(again).dump() == pictureStonesToJson(found).dump());

    const Bed bare = strewn(6, 0);                               // swells, cracks and noise alone
    AIVERSE_TEST_CHECK(findPictureStones(512, 512, bare.heights, {}, search).size() <= 3);
    AIVERSE_TEST_CHECK(findPictureStones(512, 512, std::vector<float>(512 * 512, .5f), {}, search).empty());
    AIVERSE_TEST_CHECK(findPictureStones(512, 256, bed.heights, {}, search).empty());                       // wrong size
    std::vector<float> broken = bed.heights;
    broken[7] = NAN;
    AIVERSE_TEST_CHECK(findPictureStones(512, 512, broken, {}, search).empty());
}

void file() {
    const auto stones = strewn(9, 20).stones;
    std::vector<PictureStone> back;
    std::string error;
    AIVERSE_TEST_CHECK(pictureStonesFromJson(Json::parse(pictureStonesToJson(stones).dump()), back, &error));
    AIVERSE_TEST_CHECK(back.size() == stones.size());
    for (size_t i = 0; i < back.size(); ++i)
        AIVERSE_TEST_CHECK(std::fabs(back[i].u - stones[i].u) < 1e-4f && std::fabs(back[i].size - stones[i].size) < 1e-4f && std::fabs(back[i].turn - stones[i].turn) < 1e-4f);
    for (const char* bad : {"{}", R"({"version": 2, "stones": []})", R"({"version": 1, "stones": [[0.1, 0.2]]})",
                            R"({"version": 1, "stones": [[0.1, 0.2, 9, 1, 0.5, 0, 1, 1, 1]]})", R"({"version": 1, "stones": [["a", 0.2, 0.1, 1, 0.5, 0, 1, 1, 1]]})"}) {
        error.clear();
        AIVERSE_TEST_CHECK(!pictureStonesFromJson(Json::parse(bad), back, &error) && !error.empty() && back.size() == stones.size());
    }
}

// Which place of the picture the shader shows most of at (x, z), and how that copy is turned.
struct Shown { double u, v; uint32_t turn; double weight; };
Shown shown(double x, double z, double scale, bool stochastic, uint32_t seed) {
    if (!stochastic) return {x / scale, z / scale, 0, 1};
    const auto c = stochasticTileChart({0, 0}, x / scale, z / scale, 0, seed);
    const size_t k = size_t(std::max_element(c.weight.begin(), c.weight.end()) - c.weight.begin());
    return {c.uv[k][0], c.uv[k][1], c.turn[k], c.weight[k]};
}

void places(bool stochastic) {
    const auto stones = strewn(11, 60).stones;
    const double scale = 2.5;
    const uint32_t seed = 2;
    for (const auto& [ox, oz] : {std::pair{0., 0.}, {37.25, 811.5}, {-13.1, -90.7}}) {
        std::vector<PlacedPictureStone> all, parts;
        placePictureStones(stones, scale, stochastic, seed, ox, oz, ox + 8, oz + 6, all);
        AIVERSE_TEST_CHECK(all.size() > 200);
        for (const auto& p : all) {
            const Shown s = shown(p.x, p.z, scale, stochastic, seed);
            const PictureStone& stone = stones[p.stone];
            AIVERSE_TEST_CHECK(std::hypot(apart(s.u, stone.u), apart(s.v, stone.v)) < 1e-4);
            // A step along the body on the ground is a step along the stone in the picture.
            const double e = 1e-4;
            const Shown t = shown(p.x + std::cos(p.turn) * e, p.z + std::sin(p.turn) * e, scale, stochastic, seed);
            if (t.turn == s.turn && std::fabs(t.u - s.u) < .001 && std::fabs(t.v - s.v) < .001)
                AIVERSE_TEST_CHECK((t.u - s.u) * std::cos(double(stone.turn)) + (t.v - s.v) * std::sin(double(stone.turn)) > .99 * e / scale);
        }
        // Patches side by side share no stone and miss none.
        for (int j = 0; j < 6; ++j)
            for (int i = 0; i < 8; ++i) placePictureStones(stones, scale, stochastic, seed, ox + i, oz + j, ox + i + 1, oz + j + 1, parts);
        AIVERSE_TEST_CHECK(parts.size() == all.size());
        const auto order = [](const auto& a, const auto& b) { return a.x != b.x ? a.x < b.x : a.z < b.z; };
        std::sort(parts.begin(), parts.end(), order);
        std::sort(all.begin(), all.end(), order);
        for (size_t i = 0; i < all.size(); ++i) AIVERSE_TEST_CHECK(std::fabs(all[i].x - parts[i].x) < 1e-9 && std::fabs(all[i].z - parts[i].z) < 1e-9 && all[i].stone == parts[i].stone);
        // Where the shader clearly shows the middle of a stone, a body stands.
        int seen = 0;
        for (int j = 0; j < 600; ++j)
            for (int i = 0; i < 800; ++i) {
                const double x = ox + (i + .5) * .01, z = oz + (j + .5) * .01;
                const Shown s = shown(x, z, scale, stochastic, seed);
                if (s.weight < .6) continue;
                for (uint32_t k = 0; k < stones.size(); ++k)
                    if (std::hypot(apart(s.u, stones[k].u), apart(s.v, stones[k].v)) < .002) {
                        ++seen;
                        AIVERSE_TEST_CHECK(x < ox + .02 || z < oz + .02 || x > ox + 7.98 || z > oz + 5.98 ||
                            std::any_of(all.begin(), all.end(), [&](const auto& p) { return p.stone == k && std::hypot(p.x - x, p.z - z) < .01; }));
                    }
            }
        AIVERSE_TEST_CHECK(seen > 50);
    }
    std::vector<PlacedPictureStone> none;
    placePictureStones(stones, 0, stochastic, 1, 0, 0, 1, 1, none);
    placePictureStones({}, 1, stochastic, 1, 0, 0, 1, 1, none);
    placePictureStones(stones, 1, stochastic, 1, 1, 1, 1, 1, none);
    AIVERSE_TEST_CHECK(none.empty());
}

} // namespace

int main() {
    finder();
    file();
    places(false);
    places(true);
    return 0;
}
