// Pictures packed in BC1, BC3, BC4 and BC5, their smaller levels and DDS files (engine/render/TextureBcEncode.h). The recorded
// result is that of the C++ that the Fledge code took the place of. Smaller levels of colours use powers, which may differ in
// the last bit from one platform to another: they are compared with exact ones and may be off by 1.
#include "engine/render/TextureBcEncode.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <stdexcept>
using namespace nemi::render::bc_encode;

static uint64_t state = 1;
static uint64_t next() {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}

static uint32_t hash = 2166136261u;
static uint32_t colours = 2166136261u; // not checked: see above
static void add(const void* data, size_t size, uint32_t& to = hash) {
    const auto* bytes = static_cast<const uint8_t*>(data);
    for (size_t i = 0; i < size; ++i) to = (to ^ bytes[i]) * 16777619u;
}
static void add(int64_t v) { add(&v, sizeof v); }

// Noise, a few colours, or a slope.
static std::vector<uint8_t> picture(int w, int h, bool opaque) {
    const uint64_t kind = next() % 3, base = next(), step = next();
    std::vector<uint8_t> out(size_t(w) * size_t(h) * 4);
    for (size_t i = 0; i < out.size(); ++i) {
        const size_t pixel = i / 4, c = i % 4;
        out[i] = uint8_t(kind == 0 ? next() >> 20u : kind == 1 ? base >> (next() % 2 * 32 + c * 8) : (base >> (c * 8)) + pixel * (step >> (c * 2) & 3u));
        if (opaque && c == 3) out[i] = 255;
    }
    return out;
}

static double light(double x) { return x <= 0.04045 ? x / 12.92 : std::pow((x + .055) / 1.055, 2.4); }
static double screen(double x) { return x <= .0031308 ? x * 12.92 : 1.055 * std::pow(x, 1 / 2.4) - .055; }

static bool near(const std::vector<uint8_t>& from, int w, int h, const std::vector<uint8_t>& made) {
    const int nw = std::max(1, w / 2), nh = std::max(1, h / 2);
    if (made.size() != size_t(nw) * size_t(nh) * 4) return false;
    for (int y = 0; y < nh; ++y)
        for (int x = 0; x < nw; ++x) {
            double sum[3]{}, alpha = 0;
            for (int yy = y * h / nh; yy < (y + 1) * h / nh; ++yy)
                for (int xx = x * w / nw; xx < (x + 1) * w / nw; ++xx) {
                    const uint8_t* p = &from[(size_t(yy) * size_t(w) + size_t(xx)) * 4];
                    alpha += p[3] / 255.0;
                    for (int c = 0; c < 3; ++c) sum[c] += light(p[c] / 255.0) * p[3] / 255.0;
                }
            for (int c = 0; c < 3; ++c)
                if (std::abs(screen(sum[c] / std::max(alpha, 1e-6)) * 255 - made[(size_t(y) * size_t(nw) + size_t(x)) * 4 + size_t(c)]) > 1.0) return false;
        }
    return true;
}

int main() {
    const Format formats[] = {Format::BC1, Format::BC3, Format::BC4, Format::BC5};
    int files = 0, refused = 0;
    for (int i = 0; i < 6000; ++i) {
        const int w = int(1 + next() % 21), h = int(1 + next() % 21);
        const Format f = formats[next() % 4];
        const auto rgba = picture(w, h, next() % 4 != 0);
        const auto blocks = encodeLevel(rgba, w, h, f);
        add(blocks.data(), blocks.size());
        for (const bool normal : {false, true}) {
            const auto level = nextMip(rgba, w, h, false, normal);
            add(level.data(), level.size());
        }
        const auto level = nextMip(rgba, w, h, true, false);
        add(level.data(), level.size(), colours);
        if (!near(rgba, w, h, level)) {
            std::printf("texture_pack: a smaller level of colours is wrong\n");
            return 1;
        }
        const uint64_t kind = next() % 3;
        const bool mips = next() % 2;
        try {
            const Encoded file = encodeDds(rgba, w, h, f, kind == 1, kind == 2, mips);
            uint32_t& to = kind == 1 && mips ? colours : hash;
            add(file.dds.data(), file.dds.size(), to);
            for (const int64_t v : {int64_t(file.payload), int64_t(file.rgbaBytes), int64_t(file.levels)}) add(v);
            ++files;
        } catch (const std::invalid_argument&) {
            add(-1);
            ++refused;
        }
    }
    int wrong = 0;
    const std::vector<uint8_t> data(64, 7);
    for (const auto& [w, h, levels, size] : {std::array<int, 4>{8, 8, 5, 64}, {8, 8, 1, 31}, {0, 8, 1, 0}, {1025, 4, 1, 64}, {8, 8, 0, 0}}) {
        try {
            (void)wrapDds(w, h, Format::BC1, false, levels, std::span(data).first(size_t(size)));
        } catch (const std::invalid_argument&) { ++wrong; }
    }
    try {
        (void)parseFormat("bc7");
    } catch (const std::invalid_argument&) { ++wrong; }
    std::printf("texture_pack: %d files, %d refused, %08x, colours %08x\n", files, refused, hash, colours);
    return hash == 0xd2384091u && wrong == 6 && parseFormat("bc4") == Format::BC4 ? 0 : 1;
}
