// Silhouettes of pictures (engine/fledge/Silhouettes.h). The recorded results are those of the C++ that it took the place of.
#include "engine/fledge/Silhouettes.h"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdio>
#include <string>
using namespace nemi::fledge;

static int failures = 0;
static void check(bool ok, const std::string& what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what.c_str());
        ++failures;
    }
}

struct Picture {
    int width = 0, height = 0;
    std::vector<uint8_t> mask;
    MaskView view() const { return {mask, width, height}; }
    MaskBounds clean(float least = 0, bool largest = false, bool fill = false) { return cleanMask(mask, width, height, least, largest, fill); }
};

static Picture drawn(const std::vector<std::string>& rows, int size = 1) {
    Picture p{int(rows[0].size()) * size, int(rows.size()) * size, {}};
    for (int y = 0; y < p.height; ++y)
        for (int x = 0; x < p.width; ++x) p.mask.push_back(rows[size_t(y / size)][size_t(x / size)] == '#');
    return p;
}

// Rings, bars and dust.
static Picture busy() {
    Picture p{97, 83, {}};
    uint32_t dice = 5;
    for (int y = 0; y < p.height; ++y)
        for (int x = 0; x < p.width; ++x) {
            const int a = (x - 40) * (x - 40) + (y - 45) * (y - 45), b = (x - 75) * (x - 75) + 2 * (y - 20) * (y - 20);
            dice = dice * 1664525u + 1013904223u;
            const bool dust = (dice >> 24) < 9;
            p.mask.push_back(uint8_t(((a < 900 && a > 300) || b < 250 || (x > 20 && x < 26)) != dust));
        }
    return p;
}

struct Hash {
    uint32_t value = 2166136261u;
    void add(uint32_t v) { value = (value ^ v) * 16777619u; }
};

static void recorded(const char* what, Hash hash, uint32_t wanted) {
    if (hash.value != wanted) std::fprintf(stderr, "%s: 0x%08xu\n", what, hash.value);
    check(hash.value == wanted, what);
}

int main() {
    // A frame with a hole and a speck.
    const std::vector<std::string> frame = {"......", ".####.", ".#..#.", ".#..#.", ".####.", ".....#"};
    auto p = drawn(frame, 5);
    auto b = p.clean(.1f);
    check(b.dropped == 25 && b.pixels == 12 * 25 && b.left == 5 && b.top == 5 && b.right == 24 && b.bottom == 24, "a speck goes");
    const auto rings = outlineMask(p.view(), 2, 1);
    check(rings.failure.empty() && rings.ends == std::vector<uint32_t>({4, 8}) && rings.points[0].x == -1 && rings.points[0].y == 2 &&
              rings.points[2].x == 1 && rings.points[2].y == 0,
          "two outlines with four corners each");
    check(maskWidths(p.view(), 4) == std::vector<uint32_t>(4, 20), "widths go over holes");
    b = p.clean(0, false, true);
    check(b.pixels == 16 * 25 && outlineMask(p.view(), 2, 1).ends.size() == 1, "the hole is filled");

    // Two squares that touch at a corner stay two outlines.
    auto touching = drawn({"##..", "##..", "..##", "..##"}, 4);
    const auto apart = outlineMask(touching.view(), 1, 1);
    check(apart.ends == std::vector<uint32_t>({4, 8}), "outlines do not cross where pixels touch at a corner");
    check(touching.clean(0, true).pixels == 64, "only the largest stays");

    const auto cup = turnMask(drawn({"####", ".##.", ".##.", "####"}, 8).view(), 4, 4);
    check(cup.size() == 8 && cup[0].radius == 0 && cup[1].radius == 2 && cup[2].radius == 2 && cup[3].radius == 1 && cup[3].height == 1.5 &&
              cup[7].radius == 0 && cup[7].height == 4,
          "a turned body");

    Picture none{8, 8, std::vector<uint8_t>(64, 0)};
    b = none.clean();
    check(b.pixels == 0 && b.right == -1 && b.dropped == 0, "an empty mask");

    std::vector<uint8_t> picture;
    for (int i = 0; i < 25; ++i)
        for (int v : {i % 5 == 2 ? 0 : 200, i, 7, 255}) picture.push_back(uint8_t(v));
    check(borderColor(picture, 5, 5) == std::array<uint8_t, 3>({200, 14, 7}), "the colour of the border");

    Hash all;
    p = busy();
    b = p.clean(.002f);
    for (int v : {b.left, b.top, b.right, b.bottom, b.pixels, b.dropped}) all.add(uint32_t(v));
    for (uint8_t v : p.mask) all.add(v);
    for (float tolerance : {.25f, 1.f, 3.f}) {
        const auto o = outlineMask(p.view(), 1.7f, tolerance);
        for (const auto& q : o.points) all.add(std::bit_cast<uint32_t>(q.x)), all.add(std::bit_cast<uint32_t>(q.y));
        for (uint32_t e : o.ends) all.add(e);
    }
    recorded("rings, bars and dust", all, 0x3177765bu);

    std::printf("silhouettes: %s\n", failures ? "FAILED" : "OK");
    return failures ? 1 : 0;
}
