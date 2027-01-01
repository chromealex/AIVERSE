// The relief of a surface from its map of normals (engine/render/MacroNormal.h). The recorded result is that of the C++ that
// the Fledge code took the place of: it must not change with the platform.
#include "by_order.h"
#include "engine/render/MacroNormal.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
using namespace nemi::render;
using namespace nemi::render::macro;

static uint64_t state = 1;
static uint64_t next() {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}
static float part(float from, float to) { return from + (to - from) * float(next() % 4097) / 4096; }

static uint32_t hash = 2166136261u;
template <class T> static void add(const T& v) {
    const auto* bytes = reinterpret_cast<const uint8_t*>(&v);
    for (size_t i = 0; i < sizeof v; ++i) hash = (hash ^ bytes[i]) * 16777619u;
}

static std::vector<uint8_t> normals(uint32_t w, uint32_t h, int tilt, bool wild) {
    std::vector<uint8_t> out(size_t(w) * h * 4);
    const int a = int(1 + next() % 3), b = int(next() % 4);
    for (uint32_t y = 0; y < h; ++y)
        for (uint32_t x = 0; x < w; ++x) {
            auto* p = &out[(size_t(y) * w + x) * 4];
            // A triangle wave: sines differ between platforms.
            const int wave = std::abs(int((x * uint32_t(a) * 64 / w + y * uint32_t(b) * 64 / h) % 64) - 32) - 16;
            p[0] = uint8_t(128 + wave * tilt / 16 + int(next() % 5));
            p[1] = uint8_t(128 - wave * tilt / 20 + int(next() % 5));
            p[2] = uint8_t(wild ? next() >> 9u : 200 + next() % 56);
            p[3] = 255;
        }
    return out;
}

int main(int argc, char**) {
    int made = 0, refused = 0;
    for (int i = 0; i < 1200; ++i) {
        if (argc > 1) hash = 2166136261u;
        NormalTileInput in;
        in.width = uint32_t(1 + next() % 40);
        in.height = uint32_t(1 + next() % 40);
        const auto pixels = normals(in.width, in.height, int(next() % 90), next() % 20 == 0);
        const auto relief = normals(in.width, next() % 30 == 0 ? 1 : in.height, 90, true);
        in.normalRgba = pixels;
        if (next() % 4 == 0) in.heightRgba = relief;
        in.normalXY = next() % 3 == 0;
        if (next() % 2) in.normalScale = part(-2, next() % 9 ? 4 : 20);
        in.tileMetresU = next() % 30 ? part(.01f, 4) : 0;
        in.tileMetresV = next() % 3 ? in.tileMetresU : part(.01f, 4);
        in.maxDisplacementMetres = next() % 2 ? part(0, .02f) : part(0, 11);
        if (next() % 4 == 0) in.maxIterations = uint32_t(next() % 60);
        if (next() % 3 == 0) in.relativeTolerance = double(part(0, .012f));
        NormalHeightTile tile;
        std::string error;
        if (buildNormalHeightTile(in, tile, &error)) {
            ++made;
            add(tile.iterations), add(tile.relativeResidual), add(tile.appliedHeightScale), add(tile.explicitHeight);
            for (const float v : tile.heights) add(v);
            for (const auto& v : tile.normals) add(v.x), add(v.y), add(v.z);
            for (int k = 0; k < 8; ++k) {
                ReliefSample s;
                add(sampleNormalHeight(tile, {part(-3, 3), part(0, 1)}, s));
                add(s.heightMetres), add(s.tangentNormal.x), add(s.tangentNormal.y), add(s.tangentNormal.z);
            }
        } else {
            ++refused;
            for (const char c : error) add(c);
        }
        if (argc > 1) std::printf("%d %08x %ux%u %u %s\n", i, hash, in.width, in.height, tile.iterations, error.c_str());
    }
    std::printf("%d made, %d refused, hash %08x\n", made, refused, hash);
    if (std::getenv("NEMI_TIME")) {
        const auto pixels = normals(512, 512, 40, false);
        NormalTileInput in;
        in.width = in.height = 512;
        in.normalRgba = pixels;
        in.maxIterations = 2048;
        auto start = std::chrono::steady_clock::now();
        const auto spent = [&] {
            const auto now = std::chrono::steady_clock::now();
            const double ms = std::chrono::duration<double, std::milli>(now - start).count();
            start = now;
            return ms;
        };
        NormalHeightTile tile;
        const bool done = buildNormalHeightTile(in, tile);
        std::printf("512 x 512: %d, %u rounds, %.0f ms\n", done, tile.iterations, spent());
        float sum = 0;
        for (int i = 0; i < 1000000; ++i) {
            ReliefSample s;
            sampleNormalHeight(tile, {float(i % 997) / 997, float(i % 1009) / 1009}, s);
            sum += s.heightMetres;
        }
        std::printf("1000000 samples: %.0f ms (%g)\n", spent(), double(sum));
    }
    return argc > 1 || hash == BY_ORDER(0x509065d4u, 0x80d60c11u) ? 0 : 1;
}
