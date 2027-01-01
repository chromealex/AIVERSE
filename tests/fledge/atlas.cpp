// Pages and outlines of texture atlases (apps/editor/fledge/Atlas.h). The recorded result is that of the C++ that the Fledge code
// took the place of: it must not change with the platform.
#include "tools/atlas/AtlasMesh.h"
#include "tools/atlas/AtlasPacker.h"
#include <cstdio>
#include <cstring>
using namespace nemi::atlas;

static uint64_t state = 1;
static int below(int n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return int(state % uint64_t(n));
}

static uint32_t hash = 2166136261u;
static void add(int value) {
    for (unsigned shift = 0; shift < 32; shift += 8) hash = (hash ^ ((uint32_t(value) >> shift) & 255u)) * 16777619u;
}
static void add(float value) {
    int bits;
    std::memcpy(&bits, &value, sizeof bits);
    add(bits);
}

static Image picture(int w, int h) {
    Image out;
    out.width = w;
    out.height = h;
    out.rgba.assign(size_t(w) * size_t(h) * 4, 0);
    const int kind = below(3), cx = below(w), cy = below(h), reach = 1 + below(w + h);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            const bool seen = kind == 0 ? x * h <= y * w : kind == 1 ? (x - cx) * (x - cx) + (y - cy) * (y - cy) < reach * reach : below(9) == 0;
            if (seen) out.px(x, y)[3] = 255;
        }
    return out;
}

int main() {
    int refused = 0;
    for (int round = 0; round < 1500; ++round) {
        PackSettings s;
        s.maxPage = 64 << below(3);
        s.padding = below(4);
        s.extrude = below(3);
        s.align = below(3) == 0 ? 4 : 1;
        s.pow2 = below(2) == 0;
        s.tight = below(3) > 0;
        std::vector<PackItem> items;
        const int side = 3 + below(70);
        for (int i = below(25); i > 0; --i) {
            PackItem item{1 + below(side), 1 + below(side), below(2) == 0, "c" + std::to_string(below(4)), "k" + std::to_string(below(30)), {}};
            if (s.tight && below(3) > 0) item.mesh = buildMesh(picture(item.w, item.h), 4 + below(8), 0.05f);
            for (const float at : item.mesh) add(at);
            add(float(polygonArea(item.mesh)));
            const RowMask mask = writtenMask(item, s, item.allowRotate);
            add(mask.y0);
            for (const int column : mask.rows) add(column);
            items.push_back(std::move(item));
        }
        const PackedPages made = packRects(items, s);
        if (!made.ok) {
            ++refused;
            continue;
        }
        for (const auto& page : made.pages) {
            add(page.w);
            add(page.h);
        }
        for (const auto& at : made.placements) {
            add(at.page);
            add(at.x);
            add(at.y);
            add(int(at.rotated));
        }
    }
    std::printf("atlas: %d refused, digest %08x\n", refused, hash);
    return refused == 54 && hash == 0x261e5af0u ? 0 : 1;
}
