// Pictures of icons (apps/editor/fledge/Pictures.h). The recorded result is that of the C++ that the Fledge code took the place of:
// it must not change with the platform.
#include "by_order.h"
#include "apps/editor/fledge/Pictures.h"
#include "tools/branding/BrandImage.h"
#include "tools/branding/Icons.h"
#include "tools/branding/ProjectIcon.h"
#include <cstdio>
using namespace nemi::branding;

static uint64_t state = 1;
static int below(int n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return int(state % uint64_t(n));
}

static uint32_t hash = 2166136261u;
template <class Bytes> static void add(const Bytes& bytes) {
    for (const auto b : bytes) hash = (hash ^ uint8_t(b)) * 16777619u;
}

static Image picture(int w, int h) {
    Image out = makeImage(w, h);
    const int kind = below(3);
    for (size_t i = 0; i < out.rgba.size(); ++i) {
        const bool alpha = i % 4 == 3;
        out.rgba[i] = uint8_t(kind == 0 ? below(256) : kind == 1 ? (alpha ? 255 : below(3)) : (alpha && below(2) ? 0 : 200));
    }
    return out;
}

int main() {
    for (int round = 0; round < 300; ++round) {
        Image a = picture(1 + below(40), 1 + below(40));
        const Image b = picture(1 + below(40), 1 + below(40));
        add(resize(a, 1 + below(60), 1 + below(60)).rgba);
        blit(a, b, below(40) - 20, below(40) - 20, float(below(5)) / 4);
        fillRect(a, below(40) - 10, below(40) - 10, below(20), below(20), {0.25f, 0.5f, 1, float(below(5)) / 4});
        drawText(a, below(20) - 5, below(20) - 5, below(2) ? "Icon 16x16" : "axe (50%)", {1, 0, 0, 1}, 1 + below(2));
        maskRoundedRect(a, float(below(20)));
        drawQuad(a, b, float(below(40)), float(below(40)), float(1 + below(50)), float(1 + below(50)), 0, 0.75f);
        add(a.rgba);
        if (cornersTransparent(a)) add("corners");
        const Color edge = edgeColor(a);
        add(encodeIco({picture(16, 16), picture(1 + below(40), 5)}));
        // One type of the oldest and no PNG: those bytes are of another library.
        add(encodeIcns({{"is32", picture(16, 16)}, {"il32", picture(32, 32)}}));
        flatten(a, edge);
        add(a.rgba);
    }
    bool good = hash == BY_ORDER(0x57ba72b7u, 0xcf36493au);
    if (!good) std::printf("the pictures differ: %08x\n", hash);
    // The icons of the engine and of a project, with the numbers of the C++ before.
    hash = 2166136261u;
    for (int size : {16, 33, 64}) add(defaultIcon(size).rgba);
    add(projectDocumentIcon(48).rgba);
    const Image logo = picture(40, 30);
    add(projectDocumentIcon(64, &logo).rgba);
    if (hash != 0x8095f3a9u) {
        std::printf("the icons differ: %08x\n", hash);
        good = false;
    }
    // Another size: a mean, or the first pixel.
    const std::vector<uint8_t> four = {10, 0, 0, 255, 20, 0, 0, 255, 30, 0, 0, 255, 41, 0, 0, 255};
    if (nemi::fledge::averagedPicture({four, 2, 2}, 1, 1, true)[0] != 25 || nemi::fledge::averagedPicture({four, 2, 2}, 1, 1, false)[0] != 10) {
        std::printf("another size is wrong\n");
        good = false;
    }
    // The curves of these come from the C library, so only what is far from their edge is the same everywhere.
    for (auto* mask : {maskCircle, maskSquircle}) {
        Image a = makeImage(64, 64, {1, 1, 1, 1});
        mask(a);
        if (a.px(0, 0)[3] != 0 || a.px(32, 32)[3] != 255 || a.px(32, 1)[3] != 255 || !cornersTransparent(a)) {
            std::printf("a mask has another shape\n");
            good = false;
        }
    }
    if (good) std::printf("pictures: ok\n");
    return good ? 0 : 1;
}
