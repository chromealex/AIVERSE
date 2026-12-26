#include "NeuralSurface.h"
#include "engine/core/WorkerPool.h"
#include "engine/core/simd/StrictFp.h"
#include "engine/data/Base64.h"
#include "engine/render/Model.h"
#include "engine/render/TextureBcEncode.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <stdexcept>

namespace aiverse::render::neural {
namespace {
constexpr int kWide = 16;                             // texels side by side in one pass
constexpr int kGroups = 128;                          // passes in one training step
constexpr float kLeak = .125f, kPi = 3.14159265358979f;
constexpr size_t kLayer1 = 0, kLayer2 = (kInputs + 1) * kHidden, kLayer3 = kLayer2 + (kHidden + 1) * kHidden;

AIVERSE_SIMD_NO_CONTRACT void forwardScalar(const float* w, const float* x, float* y, int nOut, int nIn) {
    AIVERSE_SIMD_STRICT_FP
    for (int o = 0; o < nOut; ++o, w += nIn + 1, y += kWide) for (int l = 0; l < kWide; ++l) {
        float sum = w[nIn];
        for (int i = 0; i < nIn; ++i) sum = sum + w[i] * x[i * kWide + l];
        y[l] = sum;
    }
}
AIVERSE_SIMD_NO_CONTRACT void backwardScalar(const float* w, const float* x, const float* dy, float* dx, float* gw, int nOut, int nIn) {
    AIVERSE_SIMD_STRICT_FP
    for (int o = 0; o < nOut; ++o, w += nIn + 1, gw += (nIn + 1) * kWide, dy += kWide) for (int l = 0; l < kWide; ++l) {
        for (int i = 0; i < nIn; ++i) {
            dx[i * kWide + l] = dx[i * kWide + l] + w[i] * dy[l];
            gw[i * kWide + l] = gw[i * kWide + l] + dy[l] * x[i * kWide + l];
        }
        gw[nIn * kWide + l] = gw[nIn * kWide + l] + dy[l];
    }
}
#define AIVERSE_KERNELS "engine/render/neural/NeuralSurfaceKernels.inl"
#include "engine/core/simd/Float32Kernels.inl"

struct Kernels { decltype(&forwardScalar) forward = forwardScalar; decltype(&backwardScalar) backward = backwardScalar; };
Kernels kernels(simd::SimdBackend backend) {
    switch (simd::simdResolve(backend)) {
#if defined(AIVERSE_SIMD_SSE2)
    case simd::SimdBackend::Sse2: return {sse2::forward, sse2::backward};
#endif
#if defined(AIVERSE_SIMD_AVX2)
    case simd::SimdBackend::Avx2: return {avx2::forward, avx2::backward};
#endif
#if defined(AIVERSE_SIMD_NEON) || defined(AIVERSE_SIMD_WASM128)
    case simd::SimdBackend::Neon: case simd::SimdBackend::Wasm128: return {wide::forward, wide::backward};
#endif
    default: return {};
    }
}

struct Values { float h1[kHidden][kWide], h2[kHidden][kWide], y[kOutputs][kWide]; };
void bend(float (&v)[kHidden][kWide]) { for (auto& row : v) for (float& x : row) x = std::max(x, x * kLeak); }
void run(const Kernels& k, const float* w, const float (&x)[kInputs][kWide], Values& v) {
    k.forward(w + kLayer1, x[0], v.h1[0], kHidden, kInputs); bend(v.h1);
    k.forward(w + kLayer2, v.h1[0], v.h2[0], kHidden, kHidden); bend(v.h2);
    k.forward(w + kLayer3, v.h2[0], v.y[0], kOutputs, kHidden);
}

struct Random {
    uint64_t state;
    uint32_t next() {
        const uint64_t s = state; state = s * 6364136223846793005ull + 1442695040888963407ull;
        const uint32_t x = uint32_t(((s >> 18) ^ s) >> 27), r = uint32_t(s >> 59);
        return (x >> r) | (x << ((32 - r) & 31));
    }
    uint32_t below(uint32_t n) { return uint32_t((uint64_t(next()) * n) >> 32); }
    float unit() { return float(next() >> 8) * (1.f / 16777216.f); }
};

// Level `level` of the source as eight values per texel: colour as stored, normal xy, roughness, metalness, occlusion.
struct Level { int w = 0, h = 0; std::vector<float> v; };
void check(const SurfaceMaps& m) {
    const auto fits = [](int n) { return n >= 32 && n <= 4096 && n % 32 == 0; };
    if (!fits(m.width) || !fits(m.height)) throw std::invalid_argument("neural surface: sides must be multiples of 32 up to 4096, got " + std::to_string(m.width) + "x" + std::to_string(m.height));
    const size_t n = size_t(m.width) * size_t(m.height) * 4;
    if (m.color.empty() && m.normal.empty() && m.orm.empty()) throw std::invalid_argument("neural surface: no maps");
    for (auto* p : {&m.color, &m.normal, &m.orm}) if (!p->empty() && p->size() != n) throw std::invalid_argument("neural surface: the maps must have the same size");
}
Level values(const SurfaceMaps& m) {
    Level r{m.width, m.height, std::vector<float>(size_t(m.width) * size_t(m.height) * kOutputs, 0.f)};
    for (size_t i = 0, n = size_t(m.width) * size_t(m.height); i < n; ++i) {
        float* v = &r.v[i * kOutputs];
        if (!m.color.empty()) for (size_t c = 0; c < 3; ++c) v[c] = float(m.color[i * 4 + c]) / 255.f;
        if (!m.normal.empty()) {
            const float x = float(m.normal[i * 4]) / 127.5f - 1, y = float(m.normal[i * 4 + 1]) / 127.5f - 1, z = float(m.normal[i * 4 + 2]) / 127.5f - 1;
            const float l = std::max(std::sqrt(x * x + y * y + z * z), 1e-4f);
            v[3] = .5f + .5f * x / l; v[4] = .5f + .5f * y / l;
        } else v[3] = v[4] = .5f;
        if (!m.orm.empty()) { v[5] = float(m.orm[i * 4 + 1]) / 255.f; v[6] = float(m.orm[i * 4 + 2]) / 255.f; v[7] = float(m.orm[i * 4]) / 255.f; }
    }
    return r;
}
uint8_t byte(float v) { return uint8_t(std::clamp(v, 0.f, 1.f) * 255.f + .5f); }

// A feature texture under training: value, its two running moments and the step it was last touched.
struct Features {
    int w = 0, h = 0, shift = 0;                      // side = side of the source >> shift
    std::vector<float> v, m, s, g;
    std::vector<uint32_t> touched;
    std::vector<uint8_t> dirty;
};
// Which feature texels a source texel of a level reads: four around a point, or a square that the mip averaged.
struct Footprint { int x0 = 0, x1 = 0, y0 = 0, y1 = 0, side = 0; float fx = 0, fy = 0; };
Footprint footprint(int fw, int fh, int shift, int level, int x, int y) {
    Footprint f;
    if (level >= shift) { f.side = 1 << (level - shift); f.x0 = x * f.side; f.y0 = y * f.side; return f; }
    const float scale = 1.f / float(1 << (shift - level)), u = (float(x) + .5f) * scale - .5f, v = (float(y) + .5f) * scale - .5f;
    const int ix = int(std::floor(u)), iy = int(std::floor(v));
    f.fx = u - float(ix); f.fy = v - float(iy);
    f.x0 = (ix + fw) % fw; f.x1 = (ix + 1) % fw; f.y0 = (iy + fh) % fh; f.y1 = (iy + 1) % fh;
    return f;
}
template <class F> void visit(const Footprint& f, int fw, F&& each) {   // each(texel, weight)
    if (f.side) {
        const float w = 1.f / float(f.side * f.side);
        for (int y = 0; y < f.side; ++y) for (int x = 0; x < f.side; ++x) each(size_t(f.y0 + y) * size_t(fw) + size_t(f.x0 + x), w);
        return;
    }
    each(size_t(f.y0) * size_t(fw) + size_t(f.x0), (1 - f.fx) * (1 - f.fy)); each(size_t(f.y0) * size_t(fw) + size_t(f.x1), f.fx * (1 - f.fy));
    each(size_t(f.y1) * size_t(fw) + size_t(f.x0), (1 - f.fx) * f.fy); each(size_t(f.y1) * size_t(fw) + size_t(f.x1), f.fx * f.fy);
}
// Where the texel lies inside a feature texel; fades out as the surface moves away.
void place(int shift, int level, int x, int y, float* out) {
    const float period = float(1 << (shift + 1)), fade = std::clamp(1.f - float(level) / float(shift), 0.f, 1.f), to = 2 * kPi / period;
    const float side = float(1 << level);
    const float a = std::fmod((float(x) + .5f) * side, period) * to, b = std::fmod((float(y) + .5f) * side, period) * to;
    out[0] = std::sin(a) * fade; out[1] = std::cos(a) * fade; out[2] = std::sin(b) * fade; out[3] = std::cos(b) * fade;
}
size_t chainBytes(int w, int h, int texel, int block) {   // block: bytes of a 4x4 block, 0 = plain texels
    size_t n = 0;
    for (;;) {
        n += block ? size_t((w + 3) / 4) * size_t((h + 3) / 4) * size_t(block) : size_t(w) * size_t(h) * size_t(texel);
        if (w == 1 && h == 1) return n;
        w = std::max(1, w / 2); h = std::max(1, h / 2);
    }
}
} // namespace

size_t NeuralSurface::bytes() const { return chainBytes(featureWidth(0), featureHeight(0), 4, 0) + chainBytes(featureWidth(1), featureHeight(1), 4, 0); }

uint64_t sourceHash(const SurfaceMaps& m) {
    uint64_t h = 14695981039346656037ull;
    const auto mix = [&](uint8_t b) { h = (h ^ b) * 1099511628211ull; };
    for (int v : {m.width, m.height}) for (int i = 0; i < 4; ++i) mix(uint8_t(v >> (i * 8)));
    for (auto* p : {&m.color, &m.normal, &m.orm}) { mix(p->empty() ? 0 : 1); for (uint8_t b : *p) mix(b); }
    return h;
}

SurfaceMaps mip(const SurfaceMaps& m, int level) {
    if (level <= 0) return m;
    SurfaceMaps r;
    r.width = std::max(1, m.width / 2); r.height = std::max(1, m.height / 2);
    const auto half = [&](const std::vector<uint8_t>& from, std::vector<uint8_t>& to) {
        if (from.empty()) return;
        to.resize(size_t(r.width) * size_t(r.height) * 4);
        for (int y = 0; y < r.height; ++y) for (int x = 0; x < r.width; ++x) for (int c = 0; c < 4; ++c) {
            const auto at = [&](int i, int j) { return int(from[(size_t(std::min(y * 2 + j, m.height - 1)) * size_t(m.width) + size_t(std::min(x * 2 + i, m.width - 1))) * 4 + size_t(c)]); };
            to[(size_t(y) * size_t(r.width) + size_t(x)) * 4 + size_t(c)] = uint8_t((at(0, 0) + at(1, 0) + at(0, 1) + at(1, 1) + 2) / 4);
        }
    };
    half(m.color, r.color); half(m.normal, r.normal); half(m.orm, r.orm);
    return level == 1 ? r : mip(r, level - 1);
}

NeuralSurface compress(const SurfaceMaps& maps, const CompressOptions& options) {
    check(maps);
    if (options.steps < 1 || options.steps > 200000) throw std::invalid_argument("neural surface: steps must be 1..200000");
    const Kernels k = kernels(options.backend);
    NeuralSurface out;
    out.width = maps.width; out.height = maps.height; out.tier = options.tier; out.source = sourceHash(maps);
    out.color = !maps.color.empty(); out.normal = !maps.normal.empty(); out.orm = !maps.orm.empty();
    const int shift = int(options.tier) + 1, deepest = shift + 3;
    std::vector<Level> levels;
    { SurfaceMaps at = maps; for (int l = 0; l <= deepest; ++l) { if (l) at = mip(at, 1); levels.push_back(values(at)); } }
    if (out.color) {
        double sum[3]{};
        for (size_t i = 0; i < maps.color.size(); i += 4) for (size_t c = 0; c < 3; ++c) sum[c] += bc_encode::linear(float(maps.color[i + c]) / 255.f);
        for (size_t c = 0; c < 3; ++c) out.average[c] = std::max(.002f, float(sum[c] * 4 / double(maps.color.size())));
    }
    const float matter[kOutputs]{out.color ? 1.f : 0, out.color ? 1.f : 0, out.color ? 1.f : 0, out.normal ? 1.f : 0, out.normal ? 1.f : 0,
                                 out.orm ? .6f : 0, out.orm ? .4f : 0, out.orm ? .5f : 0};

    // The features start as the maps themselves, made small: brightness, normal and roughness in the finer one.
    std::array<Features, 2> f;
    for (int i = 0; i < 2; ++i) {
        const Level& from = levels[size_t(shift + i)];
        f[size_t(i)].w = from.w; f[size_t(i)].h = from.h; f[size_t(i)].shift = shift + i;
        const size_t n = size_t(from.w) * size_t(from.h);
        for (auto* p : {&f[size_t(i)].v, &f[size_t(i)].m, &f[size_t(i)].s, &f[size_t(i)].g}) p->assign(n * 4, 0.f);
        f[size_t(i)].dirty.assign(n, 0);
        for (size_t t = 0; t < n; ++t) {
            const float* v = &from.v[t * kOutputs];
            float* to = &f[size_t(i)].v[t * 4];
            if (i == 0) { to[0] = (v[0] + v[1] * 2 + v[2]) * .25f; to[1] = v[3]; to[2] = v[4]; to[3] = v[5]; }
            else { to[0] = .5f + .5f * (v[0] - v[2]); to[1] = .5f + .5f * (v[1] - .5f * (v[0] + v[2])); to[2] = v[6]; to[3] = v[7]; }
        }
    }
    Random random{0x9E3779B97F4A7C15ull * (uint64_t(options.seed) + 1)};
    std::vector<float> w(kWeights), wm(kWeights, 0.f), ws(kWeights, 0.f);
    for (int layer = 0; layer < 3; ++layer) {
        const int in = layer == 0 ? kInputs : kHidden, to = layer == 2 ? kOutputs : kHidden;
        float* p = &w[layer == 0 ? kLayer1 : layer == 1 ? kLayer2 : kLayer3];
        const float reach = std::sqrt(6.f / float(in + to));
        for (int o = 0; o < to; ++o) { for (int i = 0; i < in; ++i) *p++ = (random.unit() * 2 - 1) * reach; *p++ = layer == 2 ? .5f : 0.f; }
    }

    struct Group {
        float x[kInputs][kWide], aim[kOutputs][kWide], dx[kInputs][kWide], dw[kWeights], error;
        std::array<std::array<Footprint, 2>, kWide> at;
    };
    std::vector<Group> groups(kGroups);
    const int learn = std::max(1, options.steps * 17 / 20);   // then the features are rounded to bytes and the network settles on them
    double wm1 = 1, wm2 = 1, shown = 0;
    int seen = 0;
    for (int step = 0; step < options.steps; ++step) {
        const bool settled = step >= learn;
        if (step == learn) for (auto& t : f) for (float& v : t.v) v = float(byte(v)) / 255.f;
        for (auto& g : groups) for (int l = 0; l < kWide; ++l) {
            const uint32_t pick = random.below(100);          // most texels are seen close, some at every distance
            const int level = pick < 62 ? 0 : pick < 78 ? 1 : pick < 88 ? 2 : pick < 95 ? 3 : std::min(4 + int(pick & 1), deepest);
            const Level& from = levels[size_t(std::min(level, deepest))];
            const int use = std::min(level, deepest), x = int(random.below(uint32_t(from.w))), y = int(random.below(uint32_t(from.h)));
            const float* v = &from.v[(size_t(y) * size_t(from.w) + size_t(x)) * kOutputs];
            for (int c = 0; c < kOutputs; ++c) g.aim[c][l] = v[c];
            for (int i = 0; i < 2; ++i) {
                const Features& t = f[size_t(i)];
                g.at[size_t(l)][size_t(i)] = footprint(t.w, t.h, t.shift, use, x, y);
                float sum[4]{};
                visit(g.at[size_t(l)][size_t(i)], t.w, [&](size_t texel, float weight) { for (size_t c = 0; c < 4; ++c) sum[c] += t.v[texel * 4 + c] * weight; });
                for (int c = 0; c < 4; ++c) g.x[i * 4 + c][l] = (sum[c] + (settled ? 0.f : (random.unit() - .5f) * (.6f / 255.f))) * 2 - 1;
            }
            float where[4]; place(shift, use, x, y, where);
            for (int c = 0; c < 4; ++c) g.x[8 + c][l] = where[c];
        }
        const auto work = [&](size_t index) {
            Group& g = groups[index];
            Values v; run(k, w.data(), g.x, v);
            float d3[kOutputs][kWide], d2[kHidden][kWide]{}, d1[kHidden][kWide]{};
            float dw[kWeights * kWide]{};
            std::memset(g.dx, 0, sizeof g.dx);
            g.error = 0;
            for (int c = 0; c < kOutputs; ++c) for (int l = 0; l < kWide; ++l) {
                const float e = v.y[c][l] - g.aim[c][l];
                d3[c][l] = e * matter[c]; g.error += e * e * matter[c];
            }
            const auto unbend = [](float (&d)[kHidden][kWide], const float (&h)[kHidden][kWide]) { for (int i = 0; i < kHidden; ++i) for (int l = 0; l < kWide; ++l) if (h[i][l] <= 0) d[i][l] *= kLeak; };
            k.backward(&w[kLayer3], v.h2[0], d3[0], d2[0], dw + kLayer3 * kWide, kOutputs, kHidden); unbend(d2, v.h2);
            k.backward(&w[kLayer2], v.h1[0], d2[0], d1[0], dw + kLayer2 * kWide, kHidden, kHidden); unbend(d1, v.h1);
            k.backward(&w[kLayer1], g.x[0], d1[0], g.dx[0], dw + kLayer1 * kWide, kHidden, kInputs);
            for (size_t i = 0; i < kWeights; ++i) { float sum = 0; for (int l = 0; l < kWide; ++l) sum += dw[i * kWide + size_t(l)]; g.dw[i] = sum; }
        };
        if (options.pool) options.pool->parallelFor(size_t(kGroups), work); else for (size_t i = 0; i < size_t(kGroups); ++i) work(i);

        // Adam: weights together, features only where this step has looked
        const float along = settled ? float(step - learn) / float(std::max(1, options.steps - learn)) : float(step) / float(learn);
        const float rate = settled ? .001f * (1 - along) + .00005f : .005f * (1 - along) * (1 - along) + .0005f, featureRate = .012f * (1 - along) * (1 - along) + .0007f;
        wm1 *= .9; wm2 *= .99;
        const float grow1 = float(1 / (1 - wm1)), grow2 = float(1 / (1 - wm2));
        for (size_t i = 0; i < kWeights; ++i) {
            float d = 0;
            for (auto& g : groups) d += g.dw[i];
            d /= float(kGroups * kWide);
            wm[i] = wm[i] * .9f + d * .1f; ws[i] = ws[i] * .99f + d * d * .01f;
            w[i] = std::clamp(w[i] - rate * wm[i] * grow1 / (std::sqrt(ws[i] * grow2) + 1e-7f), -15.9f, 15.9f);
        }
        if (!settled) for (size_t i = 0; i < 2; ++i) {
            Features& t = f[i];
            for (auto& g : groups) for (size_t l = 0; l < size_t(kWide); ++l) visit(g.at[l][i], t.w, [&](size_t texel, float weight) {
                if (!t.dirty[texel]) { t.dirty[texel] = 1; t.touched.push_back(uint32_t(texel)); }
                for (size_t c = 0; c < 4; ++c) t.g[texel * 4 + c] += g.dx[i * 4 + c][l] * weight * 2;
            });
            for (uint32_t texel : t.touched) {
                t.dirty[texel] = 0;
                for (size_t c = size_t(texel) * 4, end = c + 4; c < end; ++c) {
                    const float d = t.g[c]; t.g[c] = 0;
                    // a texel is met rarely: no correction for a cold start, the first steps are simply shorter
                    t.m[c] = t.m[c] * .7f + d * .3f; t.s[c] = std::max(t.s[c] * .95f, d * d);
                    t.v[c] = std::clamp(t.v[c] - featureRate * t.m[c] / (std::sqrt(t.s[c]) + 1e-6f), 0.f, 1.f);
                }
            }
            t.touched.clear();
        }
        for (auto& g : groups) shown += g.error;
        ++seen;
        if (options.progress && (step % 100 == 99 || step + 1 == options.steps)) {
            if (!options.progress(float(step + 1) / float(options.steps), float(std::sqrt(shown / double(seen * kGroups * kWide * kOutputs))))) throw std::runtime_error("neural surface: stopped");
            shown = 0; seen = 0;
        }
    }
    for (size_t i = 0; i < kWeights; ++i) out.weights[i] = int16_t(std::lround(w[i] * 2048.f));
    for (size_t i = 0; i < 2; ++i) { out.features[i].resize(f[i].v.size()); for (size_t c = 0; c < f[i].v.size(); ++c) out.features[i][c] = byte(f[i].v[c]); }
    return out;
}

SurfaceMaps decode(const NeuralSurface& s, int level, simd::SimdBackend backend) {
    const int shift = int(s.tier) + 1;
    for (int i = 0; i < 2; ++i) if (s.features[size_t(i)].size() != size_t(s.featureWidth(i)) * size_t(s.featureHeight(i)) * 4) throw std::invalid_argument("neural surface: features are missing");
    if (level < 0 || (s.width >> level) < 1 || (s.height >> level) < 1 || (level > shift + 1 && ((s.featureWidth(1) >> (level - shift - 1)) < 1 || (s.featureHeight(1) >> (level - shift - 1)) < 1)))
        throw std::invalid_argument("neural surface: no level " + std::to_string(level));
    const Kernels k = kernels(backend);
    std::vector<float> w(kWeights);
    for (size_t i = 0; i < kWeights; ++i) w[i] = float(s.weights[i]) / 2048.f;
    SurfaceMaps r; r.width = s.width >> level; r.height = s.height >> level;
    const size_t n = size_t(r.width) * size_t(r.height);
    if (s.color) r.color.assign(n * 4, 255);
    if (s.normal) r.normal.assign(n * 4, 255);
    if (s.orm) r.orm.assign(n * 4, 255);
    for (size_t from = 0; from < n; from += kWide) {
        float x[kInputs][kWide]{};
        const int count = int(std::min<size_t>(kWide, n - from));
        for (int l = 0; l < count; ++l) {
            const int px = int((from + size_t(l)) % size_t(r.width)), py = int((from + size_t(l)) / size_t(r.width));
            for (int i = 0; i < 2; ++i) {
                float sum[4]{};
                visit(footprint(s.featureWidth(i), s.featureHeight(i), shift + i, level, px, py), s.featureWidth(i),
                      [&](size_t t, float weight) { for (size_t c = 0; c < 4; ++c) sum[c] += float(s.features[size_t(i)][t * 4 + c]) * weight; });
                for (int c = 0; c < 4; ++c) x[i * 4 + c][l] = sum[c] / 127.5f - 1;
            }
            float where[4]; place(shift, level, px, py, where);
            for (int c = 0; c < 4; ++c) x[8 + c][l] = where[c];
        }
        Values v; run(k, w.data(), x, v);
        for (int l = 0; l < count; ++l) {
            const size_t at = (from + size_t(l)) * 4;
            if (s.color) for (size_t c = 0; c < 3; ++c) r.color[at + c] = byte(v.y[c][l]);
            if (s.normal) {
                const float nx = v.y[3][l] * 2 - 1, ny = v.y[4][l] * 2 - 1, nz = std::sqrt(std::max(0.f, 1 - nx * nx - ny * ny));
                r.normal[at] = byte(v.y[3][l]); r.normal[at + 1] = byte(v.y[4][l]); r.normal[at + 2] = byte(.5f + .5f * nz);
            }
            if (s.orm) { r.orm[at] = byte(v.y[7][l]); r.orm[at + 1] = byte(v.y[5][l]); r.orm[at + 2] = byte(v.y[6][l]); }
        }
    }
    return r;
}

Quality measure(const SurfaceMaps& a, const SurfaceMaps& b) {
    if (a.width != b.width || a.height != b.height) throw std::invalid_argument("neural surface: the sizes differ");
    Quality q;
    const size_t n = size_t(a.width) * size_t(a.height);
    const auto level = [&](const std::vector<uint8_t>& x, const std::vector<uint8_t>& y, size_t first, size_t count) {
        if (x.empty() || y.empty()) return 99.;
        double sum = 0;
        for (size_t i = 0; i < n; ++i) for (size_t c = first; c < first + count; ++c) { const double d = double(x[i * 4 + c]) - double(y[i * 4 + c]); sum += d * d; }
        return sum == 0 ? 99. : std::min(99., 10 * std::log10(255. * 255. * double(n * count) / sum));
    };
    q.color = level(a.color, b.color, 0, 3); q.normal = level(a.normal, b.normal, 0, 2);
    q.occlusion = level(a.orm, b.orm, 0, 1); q.roughness = level(a.orm, b.orm, 1, 1); q.metalness = level(a.orm, b.orm, 2, 1);
    if (!a.normal.empty() && !b.normal.empty()) {
        double sum = 0;
        for (size_t i = 0; i < n; ++i) {
            double p[3], r[3], pp = 0, rr = 0, pr = 0;
            for (size_t c = 0; c < 3; ++c) { p[c] = a.normal[i * 4 + c] / 127.5 - 1; r[c] = b.normal[i * 4 + c] / 127.5 - 1; pp += p[c] * p[c]; rr += r[c] * r[c]; pr += p[c] * r[c]; }
            sum += std::acos(std::clamp(pr / std::sqrt(std::max(pp * rr, 1e-9)), -1., 1.));
        }
        q.normalDegrees = sum / double(n) * 57.29577951308232;
    }
    return q;
}

Comparison compare(const SurfaceMaps& source, const NeuralSurface& s) {
    check(source);
    if (source.width != s.width || source.height != s.height) throw std::invalid_argument("neural surface: the sizes differ");
    Comparison r;
    r.neural = measure(source, decode(s)); r.neural.bytes = s.bytes();
    r.distant = measure(mip(source, 2), decode(s, 2)); r.distant.bytes = s.bytes();
    SurfaceMaps blocks; blocks.width = source.width; blocks.height = source.height;
    const auto pass = [&](const std::vector<uint8_t>& from, std::vector<uint8_t>& to, bool normal) {
        if (from.empty()) return;
        to.resize(from.size());
        r.sourceBytes += chainBytes(source.width, source.height, 4, 0); r.blocks.bytes += chainBytes(source.width, source.height, 0, normal ? 16 : 8);
        for (int y = 0; y < source.height; y += 4) for (int x = 0; x < source.width; x += 4) {
            bc_encode::Block block{}; uint8_t packed[16]{}, back[64]{};
            const auto at = [&](int i) { return (size_t(y + i / 4) * size_t(source.width) + size_t(x + i % 4)) * 4; };
            for (int i = 0; i < 16; ++i) for (size_t c = 0; c < 4; ++c) block[size_t(i)][c] = from[at(i) + c];
            if (normal) { bc_encode::encodeChannel(block, 0, packed); bc_encode::encodeChannel(block, 1, packed + 8); } else bc_encode::encodeColor(block, packed);
            decodeBlock(normal ? BlockFormat::BC5 : BlockFormat::BC1, packed, back);
            for (int i = 0; i < 16; ++i) {
                uint8_t* p = &to[at(i)];
                std::copy_n(back + i * 4, 4, p);
                if (normal) { const float nx = float(p[0]) / 127.5f - 1, ny = float(p[1]) / 127.5f - 1; p[2] = byte(.5f + .5f * std::sqrt(std::max(0.f, 1 - nx * nx - ny * ny))); }
            }
        }
    };
    pass(source.color, blocks.color, false); pass(source.normal, blocks.normal, true); pass(source.orm, blocks.orm, false);
    const size_t bytes = r.blocks.bytes;
    r.blocks = measure(source, blocks); r.blocks.bytes = bytes;
    return r;
}

Json comparisonJson(const Comparison& c) {
    const auto one = [&](const Quality& q) {
        Json j = Json::object();
        j.set("bytes", Json::number(int64_t(q.bytes)));
        j.set("timesSmaller", Json::number(double(c.sourceBytes) / double(std::max<size_t>(1, q.bytes)), 1));
        const std::pair<const char*, double> rows[]{{"color", q.color}, {"normal", q.normal}, {"roughness", q.roughness}, {"metalness", q.metalness}, {"occlusion", q.occlusion}};
        Json d = Json::object();
        for (auto& [name, v] : rows) d.set(name, Json::number(v, 1));
        j.set("db", std::move(d)); j.set("normalDegrees", Json::number(q.normalDegrees, 2));
        return j;
    };
    Json j = Json::object();
    j.set("sourceBytes", Json::number(int64_t(c.sourceBytes)));
    j.set("neural", one(c.neural)); j.set("neuralFar", one(c.distant)); j.set("blocks", one(c.blocks));
    return j;
}

Json toJson(const NeuralSurface& s, const std::string& a, const std::string& b) {
    Json j = Json::object(), size = Json::array(), maps = Json::array(), files = Json::array(), average = Json::array();
    size.push(Json::number(int64_t(s.width))); size.push(Json::number(int64_t(s.height)));
    if (s.color) maps.push(Json::string("color"));
    if (s.normal) maps.push(Json::string("normal"));
    if (s.orm) maps.push(Json::string("orm"));
    files.push(Json::string(a)); files.push(Json::string(b));
    for (float v : s.average) average.push(Json::number(double(v), 4));
    std::vector<uint8_t> packed;
    for (int16_t w : s.weights) { packed.push_back(uint8_t(uint16_t(w) & 255)); packed.push_back(uint8_t(uint16_t(w) >> 8)); }
    char hash[17]; std::snprintf(hash, sizeof hash, "%016llx", (unsigned long long)s.source);
    j.set("size", std::move(size)); j.set("tier", Json::string(s.tier == Tier::Small ? "small" : "detail")); j.set("maps", std::move(maps));
    j.set("features", std::move(files)); j.set("average", std::move(average)); j.set("source", Json::string(hash)); j.set("weights", Json::string(data::base64Encode(packed.data(), packed.size())));
    return j;
}

NeuralSurface fromJson(const Json& j) {
    const auto bad = [](const std::string& why) -> void { throw std::invalid_argument("neural material: " + why); };
    if (!j.isObject()) bad("an object is expected");
    NeuralSurface s;
    s.width = int(j["size"][size_t(0)].integer(0)); s.height = int(j["size"][size_t(1)].integer(0));
    for (int n : {s.width, s.height}) if (n < 32 || n > 4096 || n % 32) bad("'size' must be two multiples of 32 up to 4096");
    const std::string tier = j.getStr("tier", "detail");
    if (tier != "detail" && tier != "small") bad("'tier' is detail or small");
    s.tier = tier == "small" ? Tier::Small : Tier::Detail;
    for (auto& m : j["maps"].items()) { const std::string n = m.str(); (n == "color" ? s.color : n == "normal" ? s.normal : n == "orm" ? s.orm : (bad("unknown map '" + n + "'"), s.orm)) = true; }
    if (!s.color && !s.normal && !s.orm) bad("'maps' is empty");
    if (j["features"].size() != 2) bad("'features' must name two images");
    const auto packed = data::base64DecodeStrict(j.getStr("weights"));
    if (!packed || packed->size() != kWeights * 2) bad("'weights' is damaged");
    for (size_t i = 0; i < kWeights; ++i) s.weights[i] = int16_t(uint16_t((*packed)[i * 2] | (*packed)[i * 2 + 1] << 8));
    for (size_t c = 0; c < 3; ++c) s.average[c] = std::clamp(float(j["average"][c].toDouble(1)), .001f, 1.f);
    s.source = std::strtoull(j.getStr("source", "0").c_str(), nullptr, 16);
    return s;
}

void setNeural(Material& m, const NeuralSurface& s, const std::array<std::string, 2>& names, const std::array<int, 2>& images, float4 tint) {
    m.shaderGraph = neuralProgram(s, names[0], names[1]);
    m.graphSourcePins = {};
    for (size_t i = 0; i < 4; ++i) m.graphTextures[i] = i < 2 ? images[i] : -1;
    if (s.color) { m.baseTex = -1; m.baseColor = {tint.x * s.average[0], tint.y * s.average[1], tint.z * s.average[2], tint.w}; }
    if (s.normal) m.normalTex = -1;
    if (s.orm) m.mrTex = m.occlusionTex = -1;
}

std::shared_ptr<const graph::Program> neuralProgram(const NeuralSurface& s, const std::string& a, const std::string& b) {
    const auto number = [](float v) { char t[32]; std::snprintf(t, sizeof t, "%.5f", double(v)); return std::string(t); };
    const int shift = int(s.tier) + 1;
    // Four values at a time: v[to] = sum of mat4 * v[from] + bias. Column-major, so column i holds the weights of input i.
    const auto layer = [&](size_t first, int in, int out, const char* from, const char* to, bool leak) {
        std::string code;
        const auto weight = [&](int o, int i) { return number(float(s.weights[first + size_t(o * (in + 1) + i)]) / 2048.f); };
        for (int o = 0; o < out; o += 4) {
            const std::string name = to + std::to_string(o / 4);
            code += "%VEC4% " + name + "=%VEC4%(" + weight(o, in) + "," + weight(o + 1, in) + "," + weight(o + 2, in) + "," + weight(o + 3, in) + ")";
            for (int i = 0; i < in; i += 4) {
                code += "\n+%MAT4%(";
                for (int c = 0; c < 16; ++c) code += (c ? "," : "") + weight(o + c % 4, i + c / 4);
                code += ")*" + std::string(from) + std::to_string(i / 4);
            }
            code += ";\n";
            if (leak) code += name + "=max(" + name + "," + name + "*" + number(kLeak) + ");\n";
        }
        return code;
    };
    const std::string w = number(float(s.width)), h = number(float(s.height)), period = number(float(2 << shift));
    std::string code =
        "%VEC2% ns_px=sg_uv*%VEC2%(" + w + "," + h + ");\n"
        "%VEC2% ns_dx=%DDX%(sg_uv),ns_dy=%DDY%(sg_uv),ns_size=%VEC2%(" + w + "," + h + "),ns_t=%VEC2%(0.0);\n"
        "float ns_foot=max(dot(ns_dx*ns_size,ns_dx*ns_size),dot(ns_dy*ns_size,ns_dy*ns_size));\n"
        "%VEC2% ns_at=fract(ns_px/" + period + ")*6.2831853;\n%VEC4% ns_y0,ns_y1;\n";
    // The renderer reads normal maps up to four times wider than the other maps once their texels are smaller than a pixel (`normalFilter`
    // in ModelShaders.h). The decoded normal has to do the same, or seams turn black and grain glitters: a wide pass for it, then the
    // ordinary one. Close up they are one pass.
    const bool twice = s.normal && (s.color || s.orm);
    code += s.normal ? "float ns_wide=1.0+3.0*clamp((ns_foot-1.0)/3.0,0.0,1.0);\n" : "const float ns_wide=1.0;\n";
    code += twice ? "for(int ns_pass=0;ns_pass<2;++ns_pass){\nfloat ns_scale=ns_pass==0?ns_wide:1.0;\n" : "{\nfloat ns_scale=ns_wide;\n";
    code += "float ns_lod=0.5*log2(max(ns_foot*ns_scale*ns_scale,1e-8));\n"
        "float ns_near=clamp(1.0-ns_lod*" + number(1.f / float(shift)) + ",0.0,1.0);\n"
        "%VEC4% ns_x0=SG_TEXTURE_GRAD0(sg_uv,ns_dx*ns_scale,ns_dy*ns_scale)*2.0-1.0;\n%VEC4% ns_x1=SG_TEXTURE_GRAD1(sg_uv,ns_dx*ns_scale,ns_dy*ns_scale)*2.0-1.0;\n"
        "%VEC4% ns_x2=%VEC4%(sin(ns_at.x),cos(ns_at.x),sin(ns_at.y),cos(ns_at.y))*ns_near;\n";
    code += layer(kLayer1, kInputs, kHidden, "ns_x", "ns_a", true) + layer(kLayer2, kHidden, kHidden, "ns_a", "ns_b", true) + layer(kLayer3, kHidden, kOutputs, "ns_b", "ns_o", false);
    code += "ns_y0=clamp(ns_o0,0.0,1.0);ns_y1=clamp(ns_o1,0.0,1.0);\n";
    if (twice) code += "if(ns_pass==0)ns_t=%VEC2%(ns_y0.w,ns_y1.x)*2.0-1.0;\nif(ns_wide<1.01)break;\n}\n";
    else code += "ns_t=%VEC2%(ns_y0.w,ns_y1.x)*2.0-1.0;\n}\n";
    if (s.color)
        code += "%VEC3% ns_c=ns_y0.rgb;\n%VEC4% ns_color=%VEC4%(mix(ns_c/12.92,pow((ns_c+0.055)/1.055,%VEC3%(2.4)),step(%VEC3%(0.04045),ns_c))*sg_input.rgb*%VEC3%(" + number(1 / s.average[0]) + "," + number(1 / s.average[1]) + "," + number(1 / s.average[2]) + "),sg_input.a);\n";
    if (s.normal)
        code +=                                                   // macros: tangents and `n` exist only where the surface is lit
                "#define NS_U normalize(%TAN%.xyz-n*dot(n,%TAN%.xyz)+%VEC3%(1e-7,0.0,0.0))\n"
                "#define NS_NORMAL %VEC4%(normalize(NS_U*ns_t.x+cross(n,NS_U)*(%TAN%.w*ns_t.y)+n*sqrt(max(1.0-dot(ns_t,ns_t),0.0025))),0.0)\n";
    if (s.orm) code += "%VEC4% ns_rough=%VEC4%(ns_y1.y),ns_metal=%VEC4%(ns_y1.z),ns_ao=%VEC4%(ns_y1.w);\n";
    const auto translate = [&](bool metal) {
        std::string t = code;
        const std::pair<const char*, const char*> words[]{{"%VEC4%", metal ? "float4" : "vec4"}, {"%VEC3%", metal ? "float3" : "vec3"}, {"%VEC2%", metal ? "float2" : "vec2"}, {"%MAT4%", metal ? "float4x4" : "mat4"},
            {"%DDX%", metal ? "dfdx" : "dFdx"}, {"%DDY%", metal ? "dfdy" : "dFdy"}, {"%TAN%", metal ? "in.tan" : "v_tan"}};
        for (auto& [from, to] : words) for (size_t at = 0; (at = t.find(from, at)) != std::string::npos; at += std::strlen(to)) t.replace(at, std::strlen(from), to);
        return t;
    };
    auto p = std::make_shared<graph::Program>();
    p->domain = "material"; p->textures = {a, b}; p->samples = s.normal && (s.color || s.orm) ? 4 : 2;
    p->glsl = translate(false);
#if !defined(__EMSCRIPTEN__)
    p->msl = translate(true);
#endif
    p->outputs["color"] = s.color ? "ns_color" : "sg_input";
    if (s.normal) p->outputs["normal"] = "NS_NORMAL";
    if (s.orm) { p->outputs["roughness"] = "ns_rough"; p->outputs["metallic"] = "ns_metal"; p->outputs["occlusion"] = "ns_ao"; }
    return p;
}
} // namespace aiverse::render::neural
