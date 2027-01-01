// Noise (engine/fledge/Noise.h). The recorded results are those of the C++ that the package took the place of: they must
// not change with the platform.
#include "engine/fledge/Noise.h"
#include <cstdio>
#include <initializer_list>
using namespace nemi::fledge;

static uint64_t state = 1;
static uint64_t next() {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}

static NoiseFractalOptions octaves() {
    NoiseFractalOptions o;
    o.octaves = unsigned(next() % 8 ? 1 + next() % 6 : next() % 19);
    o.lacunarity = unsigned(next() % 8 ? 1 + next() % 3 : next() % 11);
    o.gainQ16 = int32_t(next() % 16 ? next() % 65537 : next() % 100000) - (next() % 32 ? 0 : 1);
    o.basis = NoiseBasis(next() % 3);
    o.mode = NoiseFractalMode(next() % 4);
    return o;
}

static int64_t position() {
    const int64_t edge = int64_t(1) << 46;
    const int64_t near = int64_t(next() % (400 * kNoiseOne)) - 200 * kNoiseOne;
    switch (next() % 16) {
        case 0: return edge + near / 100;
        case 1: return -edge + near / 100;
        case 2:
        case 3: return near / kNoiseOne * kNoiseOne + int64_t(next() % 3) - 1;
        default: return near;
    }
}

int main() {
    constexpr int kKinds = 9;
    const uint32_t recorded[kKinds + 1] = {0x607e0f14, 0x60a807ed, 0x1d8fd0db, 0x56fe1f84, 0x7760901a,
                                             0xc9aaf56b, 0x4dbe3505, 0xa265bf0d, 0x449ce1aa, 0x45ee2f72};
    int failures = 0;
    for (int kind = 0; kind <= kKinds; ++kind) {
        uint32_t hash = 2166136261u;
        const auto add = [&](int64_t v) {
            hash = (hash ^ uint32_t(uint64_t(v))) * 16777619u;
            hash = (hash ^ uint32_t(uint64_t(v) >> 32u)) * 16777619u;
            hash ^= hash >> 15u;
        };
        int found = 0;
        for (int round = 0; round < 300; ++round) {
            NoiseRequest r;
            r.kind = NoiseKind(kind);
            r.dimensions = 2 + uint32_t(next() % 2);
            r.seed = next();
            if (next() % 2)
                for (int32_t& p : r.period) p = int32_t(next() % 16 ? next() % 200 : next() % 200000000) - (next() % 64 ? 0 : 5);
            r.fractal = octaves();
            r.warp.carrier = octaves();
            r.warp.displacement = octaves();
            r.warp.strengthQ16 = next() % 8 ? int32_t(next() % (17 * 65536)) - 17 * 32768 : 0;
            std::array<std::array<int64_t, 3>, 24> points;
            for (auto& p : points)
                for (int64_t& v : p) v = position();
            if (kind == kKinds) {
                for (const auto& p : points) {
                    const auto v = valueNoise(p, r.seed);
                    found += v.has_value();
                    add(v ? *v : INT64_MIN);
                }
                continue;
            }
            for (const NoiseResult& s : noise(r, points)) {
                found += s.ok;
                for (const int64_t v : {int64_t(s.ok), s.value, s.v[0], s.v[1], s.v[2]}) add(v);
            }
        }
        if (hash == recorded[kind] && found) continue;
        ++failures;
        std::printf("%d: 0x%08x with %d results\n", kind, hash, found);
    }
    if (!failures) std::puts("noise: as recorded");
    return failures != 0;
}
