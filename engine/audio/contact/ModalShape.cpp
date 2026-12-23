#include "ModalShape.h"
#include "engine/core/simd/Simd.h"
#include "engine/core/simd/StrictFp.h"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <stdexcept>

namespace aiverse::audio::contact {
namespace {
constexpr double kPi = std::numbers::pi;
using Mat24 = std::array<double, 24 * 24>;

// ------------------------------------------------------------------ element
// Eight-node brick a x b x c, E = 1, with nine internal bending modes (Wilson) condensed out. Without them a brick is far
// too stiff in bending and thin plates would ring several octaves too high.
Mat24 brickStiffness(double a, double b, double c, double nu) {
    const double lame = nu / ((1 + nu) * (1 - 2 * nu)), mu = .5 / (1 + nu);
    double k[33][33] = {};
    const double half[3]{a / 2, b / 2, c / 2}, g = 1 / std::sqrt(3.0), det = half[0] * half[1] * half[2];
    for (int q = 0; q < 8; ++q) {
        const double r[3]{q & 1 ? g : -g, q & 2 ? g : -g, q & 4 ? g : -g};
        double d[11][3] = {};                                   // gradients of 8 corner functions and 3 internal ones
        for (int n = 0; n < 8; ++n) {
            const double s[3]{n & 1 ? 1. : -1., n & 2 ? 1. : -1., n & 4 ? 1. : -1.};
            for (int i = 0; i < 3; ++i) {
                double v = s[i] / 8 / half[i];
                for (int j = 0; j < 3; ++j) if (j != i) v *= 1 + s[j] * r[j];
                d[n][i] = v;
            }
        }
        for (int i = 0; i < 3; ++i) d[8 + i][i] = -2 * r[i] / half[i];
        for (int m = 0; m < 11; ++m) for (int n = 0; n < 11; ++n) {
            const double dot = d[m][0] * d[n][0] + d[m][1] * d[n][1] + d[m][2] * d[n][2];
            for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j)
                k[m * 3 + i][n * 3 + j] += det * (lame * d[m][i] * d[n][j] + mu * d[m][j] * d[n][i] + (i == j ? mu * dot : 0));
        }
    }
    for (int p = 32; p >= 24; --p) for (int i = 0; i < p; ++i) {     // static condensation
        const double f = k[i][p] / k[p][p];
        for (int j = 0; j < p; ++j) k[i][j] -= f * k[p][j];
    }
    Mat24 out{};
    for (int i = 0; i < 24; ++i) for (int j = 0; j < 24; ++j) out[size_t(i * 24 + j)] = .5 * (k[i][j] + k[j][i]);
    return out;
}

// ------------------------------------------------------------------ which cells are solid
struct Grid { std::array<int, 3> n{}; std::array<double, 3> h{}; std::vector<uint8_t> solid; int at(int x, int y, int z) const { return x + n[0] * (y + n[1] * z); } };

bool insideMesh(const Shape& s, const Vec& centre, double x, double y, double z) {   // parity along +x
    bool in = false;
    for (size_t i = 0; i + 2 < s.indices.size(); i += 3) {
        double v[3][3];
        for (int c = 0; c < 3; ++c) for (int a = 0; a < 3; ++a) v[c][a] = double(s.vertices[s.indices[i + size_t(c)]][size_t(a)]) - centre[size_t(a)];
        const auto side = [&](int p, int q) { return (v[q][1] - v[p][1]) * (z - v[p][2]) - (v[q][2] - v[p][2]) * (y - v[p][1]); };
        const double a = side(1, 2), b = side(2, 0), c = side(0, 1), sum = a + b + c;
        if (sum == 0 || !((a >= 0 && b >= 0 && c >= 0) || (a <= 0 && b <= 0 && c <= 0))) continue;
        if ((a * v[0][0] + b * v[1][0] + c * v[2][0]) / sum > x) in = !in;
    }
    return in;
}
// A long rod is a square bar with the same bending radius: a few square cells cannot follow a circle.
Shape solid(const Shape& s) {
    const bool rod = s.kind == Shape::Kind::Cylinder || s.kind == Shape::Kind::Capsule;
    if (!rod || s.wall > 0 || s.height < 3 * s.radius) return s;
    Shape b;
    const float side = std::sqrt(3.f) * s.radius;
    b.size = {side, s.height + (s.kind == Shape::Kind::Capsule ? 4.f / 3 * s.radius : 0.f), side};
    return b;
}
Grid fill(const Shape& s) {
    const Vec e = s.extents(), centre = s.centre();
    const double longest = std::max({e[0], e[1], e[2]});
    if (!(longest > 0) || !std::isfinite(longest)) throw std::runtime_error("contact shape: empty");
    const bool box = s.kind == Shape::Kind::Box, hollow = s.wall > 0;
    Grid g;
    for (int most = 14; most >= 6; --most) {                    // as fine as a budget of cells allows
        for (size_t i = 0; i < 3; ++i) {
            const double part = std::max(double(e[i]) / longest, 1e-3);
            g.n[i] = std::clamp(int(std::lround(part * most)), box && !hollow ? 1 : hollow ? 3 : 2, most);
            g.h[i] = part / g.n[i];
        }
        if (g.n[0] * g.n[1] * g.n[2] <= 420) break;
    }
    // A thick box in one element cannot shear freely; two are enough.
    for (size_t i = 0; box && !hollow && i < 3; ++i) if (g.n[i] == 1 && double(e[i]) / longest > .08) { g.n[i] = 2; g.h[i] /= 2; }
    g.solid.assign(size_t(g.n[0] * g.n[1] * g.n[2]), 0);
    const auto inside = [&](double x, double y, double z) {
        switch (s.kind) {
            case Shape::Kind::Box: return true;
            case Shape::Kind::Sphere: return x * x + y * y + z * z <= double(s.radius) * s.radius;
            case Shape::Kind::Capsule: { const double d = std::max(0.0, std::abs(y) - double(s.height) / 2); return x * x + d * d + z * z <= double(s.radius) * s.radius; }
            case Shape::Kind::Cylinder: return x * x + z * z <= double(s.radius) * s.radius;
            case Shape::Kind::Mesh: return insideMesh(s, centre, x, y, z);
        }
        return false;
    };
    size_t count = 0;
    for (int z = 0; z < g.n[2]; ++z) for (int y = 0; y < g.n[1]; ++y) for (int x = 0; x < g.n[0]; ++x) {
        int hits = 0;                                           // half of the eight sample points
        for (int q = 0; q < 8; ++q) {
            const auto p = [&](int c, size_t i, int bit) { return ((c + (q >> bit & 1 ? .77 : .23)) / g.n[i] - .5) * double(e[i]) + 1e-7 * double(e[i]); };
            hits += inside(p(x, 0, 0), p(y, 1, 1), p(z, 2, 2));
        }
        count += g.solid[size_t(g.at(x, y, z))] = hits >= 4;
    }
    if (!count) throw std::runtime_error("contact shape: nothing solid inside (is the mesh closed?)");
    if (hollow) {                                               // keep the outer layer of cells
        const auto filled = g.solid;
        for (int z = 0; z < g.n[2]; ++z) for (int y = 0; y < g.n[1]; ++y) for (int x = 0; x < g.n[0]; ++x) {
            bool deep = true;
            for (int d = 0; d < 27 && deep; ++d) {
                const int a = x + d % 3 - 1, b = y + d / 3 % 3 - 1, c = z + d / 9 - 1;
                deep = a >= 0 && b >= 0 && c >= 0 && a < g.n[0] && b < g.n[1] && c < g.n[2] && filled[size_t(g.at(a, b, c))];
            }
            if (deep) g.solid[size_t(g.at(x, y, z))] = 0;
        }
    }
    return g;
}

// ------------------------------------------------------------------ eigenproblem
// Cyclic Jacobi for a small symmetric matrix; columns of `v` are the vectors.
void jacobi(std::vector<double>& a, std::vector<double>& v, int n) {
    v.assign(size_t(n * n), 0);
    for (int i = 0; i < n; ++i) v[size_t(i * n + i)] = 1;
    for (int sweep = 0; sweep < 40; ++sweep) {
        double off = 0, all = 0;
        for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) { const double x = a[size_t(i * n + j)]; all += x * x; if (i != j) off += x * x; }
        if (off <= 1e-24 * all) return;
        for (int p = 0; p < n; ++p) for (int q = p + 1; q < n; ++q) {
            const double apq = a[size_t(p * n + q)];
            if (apq == 0) continue;
            const double t0 = (a[size_t(q * n + q)] - a[size_t(p * n + p)]) / (2 * apq);
            const double t = (t0 >= 0 ? 1 : -1) / (std::abs(t0) + std::sqrt(t0 * t0 + 1)), c = 1 / std::sqrt(t * t + 1), s = t * c;
            for (int k = 0; k < n; ++k) { double& x = a[size_t(k * n + p)]; double& y = a[size_t(k * n + q)]; const double u = x, w = y; x = c * u - s * w; y = s * u + c * w; }
            for (int k = 0; k < n; ++k) { double& x = a[size_t(p * n + k)]; double& y = a[size_t(q * n + k)]; const double u = x, w = y; x = c * u - s * w; y = s * u + c * w; }
            for (int k = 0; k < n; ++k) { double& x = v[size_t(k * n + p)]; double& y = v[size_t(k * n + q)]; const double u = x, w = y; x = c * u - s * w; y = s * u + c * w; }
        }
    }
}
} // namespace

// The two loops where the analysis spends its time. Four sums side by side in every backend: the same bits everywhere.
AIVERSE_SIMD_NO_CONTRACT double dot(const double* a, const double* b, int n, simd::SimdBackend backend) {
    AIVERSE_SIMD_STRICT_FP
    [[maybe_unused]] const bool vector = simd::simdResolve(backend) != simd::SimdBackend::Scalar;
    int i = 0;
    double l[4]{};
#if defined(AIVERSE_SIMD_SSE2)
    __m128d p = _mm_setzero_pd(), q = p;
    for (; vector && i + 4 <= n; i += 4) {
        p = _mm_add_pd(p, _mm_mul_pd(_mm_loadu_pd(a + i), _mm_loadu_pd(b + i)));
        q = _mm_add_pd(q, _mm_mul_pd(_mm_loadu_pd(a + i + 2), _mm_loadu_pd(b + i + 2)));
    }
    _mm_storeu_pd(l, p); _mm_storeu_pd(l + 2, q);
#elif defined(AIVERSE_SIMD_NEON) && defined(__aarch64__)
    float64x2_t p = vdupq_n_f64(0), q = p;
    for (; vector && i + 4 <= n; i += 4) {
        p = vaddq_f64(p, vmulq_f64(vld1q_f64(a + i), vld1q_f64(b + i)));
        q = vaddq_f64(q, vmulq_f64(vld1q_f64(a + i + 2), vld1q_f64(b + i + 2)));
    }
    vst1q_f64(l, p); vst1q_f64(l + 2, q);
#elif defined(AIVERSE_SIMD_WASM128)
    v128_t p = wasm_f64x2_splat(0), q = p;
    for (; vector && i + 4 <= n; i += 4) {
        p = wasm_f64x2_add(p, wasm_f64x2_mul(wasm_v128_load(a + i), wasm_v128_load(b + i)));
        q = wasm_f64x2_add(q, wasm_f64x2_mul(wasm_v128_load(a + i + 2), wasm_v128_load(b + i + 2)));
    }
    wasm_v128_store(l, p); wasm_v128_store(l + 2, q);
#endif
    for (; i + 4 <= n; i += 4) for (int k = 0; k < 4; ++k) l[k] += a[i + k] * b[i + k];
    double sum = (l[0] + l[1]) + (l[2] + l[3]);
    for (; i < n; ++i) sum += a[i] * b[i];
    return sum;
}
AIVERSE_SIMD_NO_CONTRACT void add(double* y, double w, const double* x, int n, simd::SimdBackend backend) {
    AIVERSE_SIMD_STRICT_FP
    [[maybe_unused]] const bool vector = simd::simdResolve(backend) != simd::SimdBackend::Scalar;
    int i = 0;
#if defined(AIVERSE_SIMD_SSE2)
    const __m128d v = _mm_set1_pd(w);
    for (; vector && i + 2 <= n; i += 2) _mm_storeu_pd(y + i, _mm_add_pd(_mm_loadu_pd(y + i), _mm_mul_pd(v, _mm_loadu_pd(x + i))));
#elif defined(AIVERSE_SIMD_NEON) && defined(__aarch64__)
    const float64x2_t v = vdupq_n_f64(w);
    for (; vector && i + 2 <= n; i += 2) vst1q_f64(y + i, vaddq_f64(vld1q_f64(y + i), vmulq_f64(v, vld1q_f64(x + i))));
#elif defined(AIVERSE_SIMD_WASM128)
    const v128_t v = wasm_f64x2_splat(w);
    for (; vector && i + 2 <= n; i += 2) wasm_v128_store(y + i, wasm_f64x2_add(wasm_v128_load(y + i), wasm_f64x2_mul(v, wasm_v128_load(x + i))));
#endif
    for (; i < n; ++i) y[i] += w * x[i];
}

Vec Shape::extents() const {
    switch (kind) {
        case Kind::Box: return size;
        case Kind::Sphere: return {2 * radius, 2 * radius, 2 * radius};
        case Kind::Capsule: return {2 * radius, height + 2 * radius, 2 * radius};
        case Kind::Cylinder: return {2 * radius, height, 2 * radius};
        case Kind::Mesh: break;
    }
    if (vertices.empty()) return {0, 0, 0};
    Vec lo = vertices[0], hi = lo;
    for (const auto& v : vertices) for (size_t i = 0; i < 3; ++i) { lo[i] = std::min(lo[i], v[i]); hi[i] = std::max(hi[i], v[i]); }
    return {hi[0] - lo[0], hi[1] - lo[1], hi[2] - lo[2]};
}
Vec Shape::centre() const {
    if (kind != Kind::Mesh || vertices.empty()) return {0, 0, 0};
    Vec lo = vertices[0], hi = lo;
    for (const auto& v : vertices) for (size_t i = 0; i < 3; ++i) { lo[i] = std::min(lo[i], v[i]); hi[i] = std::max(hi[i], v[i]); }
    return {(lo[0] + hi[0]) / 2, (lo[1] + hi[1]) / 2, (lo[2] + hi[2]) / 2};
}
float Shape::area() const {
    const float pi = float(kPi);
    switch (kind) {
        case Kind::Box: return 2 * (size[0] * size[1] + size[1] * size[2] + size[2] * size[0]);
        case Kind::Sphere: return 4 * pi * radius * radius;
        case Kind::Capsule: return 4 * pi * radius * radius + 2 * pi * radius * height;
        case Kind::Cylinder: return 2 * pi * radius * (radius + height);
        case Kind::Mesh: break;
    }
    double sum = 0;
    for (size_t i = 0; i + 2 < indices.size(); i += 3) {
        const auto &a = vertices[indices[i]], &b = vertices[indices[i + 1]], &c = vertices[indices[i + 2]];
        double u[3], v[3];
        for (size_t k = 0; k < 3; ++k) { u[k] = b[k] - a[k]; v[k] = c[k] - a[k]; }
        sum += .5 * std::hypot(u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]);
    }
    return float(sum);
}
float Shape::volume() const {
    const float pi = float(kPi);
    float full = 0;
    switch (kind) {
        case Kind::Box: full = size[0] * size[1] * size[2]; break;
        case Kind::Sphere: full = 4.f / 3 * pi * radius * radius * radius; break;
        case Kind::Capsule: full = pi * radius * radius * (4.f / 3 * radius + height); break;
        case Kind::Cylinder: full = pi * radius * radius * height; break;
        case Kind::Mesh: {
            double sum = 0;
            for (size_t i = 0; i + 2 < indices.size(); i += 3) {
                const auto &a = vertices[indices[i]], &b = vertices[indices[i + 1]], &c = vertices[indices[i + 2]];
                sum += double(a[0]) * (double(b[1]) * c[2] - double(b[2]) * c[1]) + double(a[1]) * (double(b[2]) * c[0] - double(b[0]) * c[2]) + double(a[2]) * (double(b[0]) * c[1] - double(b[1]) * c[0]);
            }
            full = float(std::abs(sum) / 6);
            break;
        }
    }
    return wall > 0 ? std::min(full, area() * wall) : full;
}

float ModalModel::at(int k, Vec p, Vec direction) const {
    const int cx = cells[0] + 1, cy = cells[1] + 1;
    int base[3];
    float f[3];
    for (size_t i = 0; i < 3; ++i) {
        const float g = std::clamp(p[i] / cell[i] + float(cells[i]) / 2, 0.f, float(cells[i]));
        base[i] = std::min(int(g), cells[i] - 1);
        f[i] = g - float(base[i]);
    }
    float sum = 0, total = 0;
    const float* shape = phi.data() + size_t(k) * (phi.size() / size_t(std::max(1, modes)));
    const auto corner = [&](int x, int y, int z, float w) {
        const int32_t n = node[size_t(x + cx * (y + cy * z))];
        if (n < 0 || w <= 0) return;
        const float* v = shape + size_t(n) * 3;
        sum += w * (v[0] * direction[0] + v[1] * direction[1] + v[2] * direction[2]);
        total += w;
    };
    for (int q = 0; q < 8; ++q) corner(base[0] + (q & 1), base[1] + (q >> 1 & 1), base[2] + (q >> 2), (q & 1 ? f[0] : 1 - f[0]) * (q & 2 ? f[1] : 1 - f[1]) * (q & 4 ? f[2] : 1 - f[2]));
    if (total > 1e-4f) return sum / total;
    float best = 1e30f;                                          // outside the filled cells (a corner of a round shape): the nearest node
    int bx = 0, by = 0, bz = 0;
    for (int z = 0; z <= cells[2]; ++z) for (int y = 0; y <= cells[1]; ++y) for (int x = 0; x <= cells[0]; ++x) {
        if (node[size_t(x + cx * (y + cy * z))] < 0) continue;
        const float dx = float(x) - float(base[0]) - f[0], dy = float(y) - float(base[1]) - f[1], dz = float(z) - float(base[2]) - f[2], d = dx * dx + dy * dy + dz * dz;
        if (d < best) { best = d; bx = x; by = y; bz = z; }
    }
    sum = total = 0;
    corner(bx, by, bz, 1);
    return sum;
}

std::shared_ptr<const ModalModel> analyse(const Shape& given, float poisson) {
    const Shape shape = solid(given);
    const Grid g = fill(shape);
    auto out = std::make_shared<ModalModel>();
    // Corners are numbered along the longest axis last: that keeps the band narrow.
    std::array<int, 3> order{0, 1, 2};
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return g.n[size_t(a)] < g.n[size_t(b)]; });
    const int cx = g.n[0] + 1, cy = g.n[1] + 1, cz = g.n[2] + 1;
    out->cells = g.n;
    for (size_t i = 0; i < 3; ++i) out->cell[i] = float(g.h[i]);
    out->node.assign(size_t(cx * cy * cz), -1);
    std::vector<uint8_t> used(out->node.size(), 0);
    const auto corner = [&](int x, int y, int z) { return size_t(x + cx * (y + cy * z)); };
    size_t elements = 0;
    for (int z = 0; z < g.n[2]; ++z) for (int y = 0; y < g.n[1]; ++y) for (int x = 0; x < g.n[0]; ++x)
        if (g.solid[size_t(g.at(x, y, z))]) { ++elements; for (int q = 0; q < 8; ++q) used[corner(x + (q & 1), y + (q >> 1 & 1), z + (q >> 2))] = 1; }
    int nodes = 0;
    {
        std::array<int, 3> i{};
        const auto n = [&](int a) { return g.n[size_t(order[size_t(a)])] + 1; };
        for (i[2] = 0; i[2] < n(2); ++i[2]) for (i[1] = 0; i[1] < n(1); ++i[1]) for (i[0] = 0; i[0] < n(0); ++i[0]) {
            std::array<int, 3> p{};
            for (size_t a = 0; a < 3; ++a) p[size_t(order[a])] = i[a];
            const size_t c = corner(p[0], p[1], p[2]);
            if (used[c]) out->node[c] = nodes++;
        }
    }
    const int n = nodes * 3;
    const Vec outer = shape.extents();
    const double e = double(std::max({outer[0], outer[1], outer[2]})), cellVolume = g.h[0] * g.h[1] * g.h[2];
    // The cells have the mass of the real object: a staircase around a sphere is a little too big or too small, and walls are
    // much thinner than a cell. Bending of a wall scales with its thickness in frequency.
    const double trueVolume = double(shape.volume()) / (e * e * e), filled = double(elements) * cellVolume;
    const bool hollow = shape.wall > 0;
    const double thin = hollow ? std::min(1.0, trueVolume / filled) : 1, density = hollow ? 1 : trueVolume > 0 ? trueVolume / filled : 1;

    const Mat24 ke = brickStiffness(g.h[0], g.h[1], g.h[2], std::clamp(double(poisson), 0.0, .45));
    std::vector<double> mass(size_t(n), 0);
    int band = 0;
    std::vector<std::array<int, 8>> element;
    element.reserve(elements);
    for (int z = 0; z < g.n[2]; ++z) for (int y = 0; y < g.n[1]; ++y) for (int x = 0; x < g.n[0]; ++x) {
        if (!g.solid[size_t(g.at(x, y, z))]) continue;
        std::array<int, 8> t{};
        for (int q = 0; q < 8; ++q) t[size_t(q)] = out->node[corner(x + (q & 1), y + (q >> 1 & 1), z + (q >> 2))];
        const auto [lo, hi] = std::minmax_element(t.begin(), t.end());
        band = std::max(band, (*hi - *lo) * 3 + 2);
        for (int v : t) for (int a = 0; a < 3; ++a) mass[size_t(v * 3 + a)] += density * cellVolume / 8;
        element.push_back(t);
    }
    // A = M^-1/2 K M^-1/2 + shift, lower band, row by row: a(i, j) at [i * width + j - i + band].
    const int width = band + 1;
    std::vector<double> scale(size_t(n), 0), a(size_t(n) * size_t(width), 0);
    for (int i = 0; i < n; ++i) scale[size_t(i)] = 1 / std::sqrt(mass[size_t(i)]);
    for (const auto& t : element) for (int p = 0; p < 24; ++p) for (int q = 0; q < 24; ++q) {
        const int i = t[size_t(p / 3)] * 3 + p % 3, j = t[size_t(q / 3)] * 3 + q % 3;
        if (j <= i) a[size_t(i) * size_t(width) + size_t(j - i + band)] += ke[size_t(p * 24 + q)] * scale[size_t(i)] * scale[size_t(j)];
    }
    const std::vector<double> plain = a;
    constexpr double kShift = 1e-3;
    for (int i = 0; i < n; ++i) a[size_t(i) * size_t(width) + size_t(band)] += kShift;
    for (int i = 0; i < n; ++i) {                                // band Cholesky
        double* ri = a.data() + size_t(i) * size_t(width);
        for (int j = std::max(0, i - band); j <= i; ++j) {
            const double* rj = a.data() + size_t(j) * size_t(width);
            const int k = std::max({0, i - band, j - band});
            const double s = ri[j - i + band] - dot(ri + (k - i + band), rj + (k - j + band), j - k);
            if (j < i) ri[j - i + band] = s / rj[band];
            else if (s > 0) ri[band] = std::sqrt(s);
            else throw std::runtime_error("contact shape: the analysis failed");
        }
    }
    const int want = std::min(kModes + 6, n), p = std::min(n, want + 10);
    std::vector<double> x(size_t(n) * size_t(p)), y(x.size()), s, v, value(size_t(p), 0);   // columns one after another
    uint32_t seed = 0x9E3779B9u;
    for (auto& r : x) { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; r = double(seed) / 4294967296.0 - .5; }
    const auto col = [&](std::vector<double>& m, int c) { return m.data() + size_t(c) * size_t(n); };
    for (int round = 0; round < 24; ++round) {
        for (int c = 0; c < p; ++c) {                            // orthonormal start, then one step of inverse iteration
            double* xc = col(x, c);
            for (int pass = 0; pass < 2; ++pass) for (int d = 0; d < c; ++d) {
                const double* xd = col(x, d);
                add(xc, -dot(xc, xd, n), xd, n);
            }
            const double norm = 1 / std::sqrt(std::max(dot(xc, xc, n), 1e-300));
            for (int i = 0; i < n; ++i) xc[i] *= norm;
        }
        // Rayleigh-Ritz on K
        s.assign(size_t(p * p), 0);
        for (int c = 0; c < p; ++c) {
            const double* xc = col(x, c);
            double* yc = col(y, c);
            std::fill(yc, yc + n, 0.0);
            for (int i = 0; i < n; ++i) {
                const double* r = plain.data() + size_t(i) * size_t(width);
                const int j = std::max(0, i - band);
                yc[i] += r[band] * xc[i] + dot(r + (j - i + band), xc + j, i - j);
                add(yc + j, xc[i], r + (j - i + band), i - j);
            }
        }
        for (int c = 0; c < p; ++c) for (int d = 0; d <= c; ++d) {
            s[size_t(c * p + d)] = s[size_t(d * p + c)] = dot(col(x, d), col(y, c), n);
        }
        jacobi(s, v, p);
        std::vector<int> rank(size_t(p), 0);
        for (int i = 0; i < p; ++i) rank[size_t(i)] = i;
        std::stable_sort(rank.begin(), rank.end(), [&](int l, int r) { return s[size_t(l * p + l)] < s[size_t(r * p + r)]; });
        for (int c = 0; c < p; ++c) {
            double* yc = col(y, c);
            std::fill(yc, yc + n, 0.0);
            for (int d = 0; d < p; ++d) add(yc, v[size_t(d * p + rank[size_t(c)])], col(x, d), n);
        }
        double change = 0;
        for (int c = 0; c < p; ++c) {
            const double l = s[size_t(rank[size_t(c)] * p + rank[size_t(c)])];
            if (c < want) change = std::max(change, std::abs(l - value[size_t(c)]) / std::max(std::abs(l), kShift));
            value[size_t(c)] = l;
        }
        x.swap(y);
        if (change < 1e-3 || round == 23) break;           // 0.05 % in frequency
        for (int c = 0; c < p; ++c) {                            // solve L L^T x = x
            double* xc = col(x, c);
            for (int i = 0; i < n; ++i) { const double* r = a.data() + size_t(i) * size_t(width); const int j = std::max(0, i - band); xc[i] = (xc[i] - dot(r + (j - i + band), xc + j, i - j)) / r[band]; }
            for (int i = n - 1; i >= 0; --i) { const double* r = a.data() + size_t(i) * size_t(width); const int j = std::max(0, i - band); xc[i] /= r[band]; add(xc + j, -xc[i], r + (j - i + band), i - j); }
        }
    }
    // Outer faces of the cells, for how well a mode moves the air.
    struct Face { std::array<int, 4> v; int axis; double area; };
    std::vector<Face> faces;
    for (int z = 0; z < g.n[2]; ++z) for (int y0 = 0; y0 < g.n[1]; ++y0) for (int x0 = 0; x0 < g.n[0]; ++x0) {
        if (!g.solid[size_t(g.at(x0, y0, z))]) continue;
        for (int axis = 0; axis < 3; ++axis) for (int side = 0; side < 2; ++side) {
            std::array<int, 3> c{x0, y0, z};
            c[size_t(axis)] += side ? 1 : -1;
            if (c[size_t(axis)] >= 0 && c[size_t(axis)] < g.n[size_t(axis)] && g.solid[size_t(g.at(c[0], c[1], c[2]))]) continue;
            Face f{{}, axis, cellVolume / g.h[size_t(axis)]};
            int k = 0;
            for (int q = 0; q < 8; ++q) if ((q >> axis & 1) == side) f.v[size_t(k++)] = out->node[corner(x0 + (q & 1), y0 + (q >> 1 & 1), z + (q >> 2))];
            faces.push_back(f);
        }
    }
    double surface = 0;
    for (const auto& f : faces) surface += f.area;
    const Vec asked = given.extents();                            // the unit of the result: a capsule's bar is a little shorter
    const double unit = e / double(std::max({asked[0], asked[1], asked[2]}));
    for (float& c : out->cell) c *= float(unit);
    const double shapeScale = 1 / std::sqrt(thin * unit * unit * unit);   // thin walls weigh less, so they move more
    for (int c = 0; c < p && out->modes < kModes; ++c) {
        if (value[size_t(c)] < 1e-6) continue;                   // free flight, not vibration
        const double* xc = col(x, c);
        const size_t from = out->phi.size();
        for (int i = 0; i < n; ++i) out->phi.push_back(float(xc[i] * scale[size_t(i)] * shapeScale));
        double moved = 0;
        for (const auto& f : faces) { double u = 0; for (int k : f.v) u += out->phi[from + size_t(k * 3 + f.axis)] / 4; moved += f.area * u * u; }
        out->omega[size_t(out->modes)] = float(std::sqrt(value[size_t(c)]) * thin / unit);
        out->radiate[size_t(out->modes)] = float(std::sqrt(moved / surface));
        ++out->modes;
    }
    if (!out->modes) throw std::runtime_error("contact shape: no vibration found");
    if (given.kind == Shape::Kind::Sphere && !hollow) {          // the exact lowest mode of a ball (Lamb): 2.501 c_s / radius
        const float exact = 5.002f * std::sqrt(.5f / (1 + std::clamp(poisson, 0.f, .45f))), fit = exact / out->omega[0];
        for (int k = 0; k < out->modes; ++k) out->omega[size_t(k)] *= fit;
    }
    return out;
}

} // namespace aiverse::audio::contact
