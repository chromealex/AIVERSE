// The list of an atlas, its pages and the pictures taken out of them (engine/atlas/AtlasFormat.h). The recorded result is that of the C++
// that engine/fledge/atlas_pages.fdg took the place of: it must not change with the platform.
#include "engine/atlas/AtlasFormat.h"
#include <algorithm>
#include <cstdio>
using namespace nemi::atlas;

static uint64_t state = 88172645463325252u;
static int below(int n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return int(state % uint64_t(n));
}

static uint64_t hash = 14695981039346656037u;
static void add(const void* from, size_t size) {
    const auto* bytes = static_cast<const uint8_t*>(from);
    for (size_t i = 0; i < size; ++i) hash = (hash ^ bytes[i]) * 1099511628211u;
}
static void add(bool yes) {
    const char byte = yes ? 1 : 0;
    add(&byte, 1);
}

static int failures = 0;
static void check(const char* what, uint64_t recorded) {
    std::printf("%s %016llx\n", what, static_cast<unsigned long long>(hash));
    if (hash != recorded) ++failures;
}

static std::vector<float> outline(int w, int h) {
    static const int corner[8][2] = {{16, 0}, {11, 11}, {0, 16}, {-11, 11}, {-16, 0}, {-11, -11}, {0, -16}, {11, -11}};
    const int step = 1 + below(3);
    const float x = float(below(w * 16)) / 16.0f, y = float(below(h * 16)) / 16.0f, across = float(below(w * 8)) / 256.0f, down = float(below(h * 8)) / 256.0f;
    std::vector<float> out;
    for (int i = 0; i < 8; i += step) {
        out.push_back(std::clamp(x + across * float(corner[i][0]), 0.0f, float(w)));
        out.push_back(std::clamp(y + down * float(corner[i][1]), 0.0f, float(h)));
    }
    return out;
}

static Region region(int w, int h) {
    Region r{below(2), below(400), below(400), 1 + below(w), 1 + below(h), below(9), below(9), 80, 80, below(2) == 1, {}};
    if (below(2)) r.mesh = {float(r.w) / 2, 0, float(r.w), float(r.h) / 2, float(r.w) / 2, float(r.h), 0, float(r.h) / 2};
    return r;
}

int main() {
    std::vector<int> rows;
    for (int round = 0; round < 4000; ++round) {
        const int w = 1 + below(80), h = 1 + below(80);
        meshRows(outline(w, h), w, h, rows);
        add(rows.data(), rows.size() * sizeof(int));
    }
    check("rows", 0x577df8de2cf2ab6au);

    Image picture{253, 97, {}}, back;
    for (int i = 0; i < 253 * 97 * 4; ++i) picture.rgba.push_back(uint8_t(below(256)));
    for (int kind = 0; kind < 8; ++kind) {
        std::string page = encodeRtex(picture, (kind & 1) != 0, (kind & 2) != 0, (kind & 4) != 0);
        add(page.data(), page.size());
        uint32_t flags = 0;
        add(decodeRtex(page, back, &flags) && flags == uint32_t(kind) && back.rgba == picture.rgba);
        page.pop_back();
        add(decodeRtex(page, back));
    }
    check("pages", 0x69e861cae9f67b22u);

    for (int round = 0; round < 5000; ++round) {
        Region r = region(40, 40);
        r.x = below(256) - 3;
        r.y = below(100) - 3;
        r.sourceW = r.w + r.offsetX + below(5) - int(round % 11 == 0);
        r.sourceH = r.h + r.offsetY + below(5);
        const bool made = extractRegion(picture, r, back);
        add(made);
        if (made) add(back.rgba.data(), back.rgba.size());
    }
    check("pictures", 0x25e0caae8d6cf01bu);

    Manifest list, read;
    list.pagesMut() = {{"_atlas/a\"b.rtex", "ui", 2048, 2048, true, false}, {"_atlas/ü.rtex", "units", 1024, 512, false, true}};
    for (int i = 0; i < 300; ++i) {
        const std::string path = "tex/unit" + std::to_string(below(100000)) + ".png";
        list.add(path, region(60, 60));
    }
    for (int i = 0; i < 6; ++i) list.add(sheetFramePath("walk.png", i), Region{0, i, 0, 8, 8, 0, 0, 16, 16, false, {}});
    list.addSheet("walk.png", {3, 2, 48, 32});
    const std::string text = list.serialize();
    add(text.data(), text.size());
    std::string why;
    if (!read.parse(text, &why) || read.serialize() != text) ++failures;
    check("list", 0x988c1e2a35be7653u);

    Manifest small;
    small.pagesMut() = {{"p", "g", 64, 64, true, false}};
    small.add("a", Region{0, 1, 2, 8, 8, 0, 0, 16, 16, true, {0, 0, 8, 0, 8, 8}});
    for (int i = 0; i < 4; ++i) small.add(sheetFramePath("s", i), Region{0, 0, 0, 8, 8, 0, 0, 16, 16, false, {}});
    small.addSheet("s", {2, 2, 32, 32});
    const std::string right = small.serialize();
    for (int round = 0; round < 6000; ++round) {
        std::string damaged = right;
        for (int left = 1 + below(2); left > 0; --left) damaged[size_t(below(int(damaged.size())))] = "0123456789-,[]{}\":# ap"[below(22)];
        Manifest maybe;
        const bool taken = maybe.parse(damaged);
        add(taken);
        const std::string again = taken ? maybe.serialize() : std::string();
        add(again.data(), again.size());
    }
    check("damaged lists", 0x9adbda4b68e3ee25u);
    return failures ? 1 : 0;
}
