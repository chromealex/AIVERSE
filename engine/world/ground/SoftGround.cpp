#include "SoftGround.h"
#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>

namespace aiverse::ground {
using simd::SimdBackend;
namespace {
// Chosen so that a person of 80 kg on one boot sinks as in life: powder to the knee, settled snow over the ankle, wet mud a hand, sand two fingers.
constexpr GroundMaterial kMaterials[]{
    //         soft    stiff   aside slope wall  lazy  colour    packed
    {"powder",  500,   60000,  .05f, .9f,  .10f, 1,  0xf7fbff, 0xcfe0f0},
    {"snow",   3000,  250000,  .10f, 1.2f, .25f, 1,  0xf3f8ff, 0xbfd3e8},
    {"mud",    2000,  240000,  .85f, .10f, .015f, 3, 0x6b4a30, 0x4a3120},
    {"sand",   3000,  900000,  .75f, .62f, 0,    1,  0xdcbf86, 0xb99a62},
    {"soil",  25000, 2500000,  .45f, .9f,  .03f, 2,  0x6f5238, 0x523a26},
    {"clay",  15000,  900000,  .90f, 1.5f, .15f, 2,  0xa9694a, 0x8a5138},
    {"ash",     800,  120000,  .10f, .7f,  .02f, 1,  0x8d8a88, 0x66625f},
};
constexpr int kPad = 1 << 29;                                 // a bottom that touches nothing

int32_t fixed(double metres) { return int32_t(std::clamp(std::llround(metres * kMetre), -(1ll << 30), 1ll << 30)); }
int64_t root(int64_t v) {                                     // whole part of the square root
    if (v <= 0) return 0;
    int64_t r = int64_t(std::sqrt(double(v)));
    while (r * r > v) --r;
    while ((r + 1) * (r + 1) <= v) ++r;
    return r;
}
inline int32_t slideCell(const int32_t* c, const ptrdiff_t* next, int32_t straight, int32_t corner, int32_t& h, int32_t& top) {
    int32_t sum = 0;
    for (int d = 0; d < 8; ++d) {
        const int32_t up = c[next[d]] - c[0], limit = d < 4 ? straight : corner;
        sum += (std::max(up - limit, 0) >> (d < 4 ? 3 : 4)) - (std::max(-up - limit, 0) >> (d < 4 ? 3 : 4));
    }
    h = c[0] + sum;
    top = std::max(top + std::min(sum, 0), h);                // matter that comes is loose, matter that goes was on top
    return sum != 0;
}
inline void carryCell(int32_t h, int32_t top, int32_t bottom, int32_t& cells, int64_t& depth) {
    if (h <= bottom) return;
    ++cells;
    depth += (top - bottom) >> 4;
}
void slideScalar(const int32_t* c, ptrdiff_t wide, int32_t straight, int32_t corner, int32_t* h, int32_t* top, int n, int32_t& changed) {
    const ptrdiff_t next[]{-1, 1, -wide, wide, -wide - 1, -wide + 1, wide - 1, wide + 1};
    for (int x = 0; x < n; ++x) changed += slideCell(c + x, next, straight, corner, h[x], top[x]);
}
void carryScalar(const int32_t* h, const int32_t* top, const int32_t* bottom, int n, int32_t& cells, int64_t& depth) {
    for (int x = 0; x < n; ++x) carryCell(h[x], top[x], bottom[x], cells, depth);
}
#define AIVERSE_KERNELS "engine/world/ground/GroundKernels.inl"
#include "engine/core/simd/Int32Kernels.inl"

#if defined(AIVERSE_SIMD_SSE2)
#define GROUND_SSE2(name) case SimdBackend::Sse2: return sse2::name;
#else
#define GROUND_SSE2(name)
#endif
#if defined(AIVERSE_SIMD_AVX2)
#define GROUND_AVX2(name) case SimdBackend::Avx2: return avx2::name;
#else
#define GROUND_AVX2(name)
#endif
#if defined(AIVERSE_SIMD_NEON) || defined(AIVERSE_SIMD_WASM128)
#define GROUND_WIDE(name) case SimdBackend::Neon: case SimdBackend::Wasm128: return wide::name;
#else
#define GROUND_WIDE(name)
#endif
auto slideFor(SimdBackend b) -> decltype(&slideScalar) { switch (simd::simdResolve(b)) { GROUND_SSE2(slide) GROUND_AVX2(slide) GROUND_WIDE(slide) default: return slideScalar; } }
auto carryFor(SimdBackend b) -> decltype(&carryScalar) { switch (simd::simdResolve(b)) { GROUND_SSE2(carry) GROUND_AVX2(carry) GROUND_WIDE(carry) default: return carryScalar; } }
} // namespace

std::span<const GroundMaterial> materials() { return kMaterials; }
int findMaterial(std::string_view name) {
    for (size_t i = 0; i < std::size(kMaterials); ++i) if (name == kMaterials[i].name) return int(i);
    return -1;
}

GroundField::GroundField(const GroundConfig& config) : config_(config) {
    const auto [w, d] = config.size;
    if (w < 1 || d < 1 || w > 4096 || d > 4096 || size_t(w) * size_t(d) > kMaxCells) throw std::invalid_argument("soft ground needs 1.." + std::to_string(kMaxCells) + " cells");
    if (!(config.cell >= .01f && config.cell <= 1)) throw std::invalid_argument("cell: 0.01 to 1 m");
    if (!(config.depth >= 0 && config.depth <= kMaxDepth)) throw std::invalid_argument("depth: 0 to 4 m");
    if (findMaterial(config.material) < 0) throw std::invalid_argument("unknown ground '" + config.material + "'");
    height_.assign(size_t(w) * size_t(d), fixed(config.depth));
    top_ = height_;
    tile_.assign(size_t(tiles()[0]) * size_t(tiles()[1]), 1);
    prepare();
}
void GroundField::prepare() {
    material_ = &kMaterials[size_t(findMaterial(config_.material))];
    straight_ = fixed(double(material_->slope) * double(config_.cell) + double(material_->wall));
    corner_ = fixed(double(material_->slope) * double(config_.cell) * 1.41421356 + double(material_->wall));
}
bool GroundField::restore() {
    const auto [w, d] = config_.size;
    if (w < 1 || d < 1 || w > 4096 || d > 4096 || size_t(w) * size_t(d) > kMaxCells || !(config_.cell >= .01f && config_.cell <= 1) || findMaterial(config_.material) < 0) return false;
    const size_t n = size_t(w) * size_t(d);
    if (height_.size() != n || top_.size() != n || tile_.size() != size_t(tiles()[0]) * size_t(tiles()[1])) return false;
    for (size_t i = 0; i < n; ++i) if (height_[i] < 0 || top_[i] < height_[i] || top_[i] > (1 << 28)) return false;
    if (busy_[0] < 0 || busy_[1] < 0 || busy_[2] > w || busy_[3] > d) return false;
    prepare();
    return true;
}
void GroundField::touch(int x0, int z0, int x1, int z1) {
    x0 = std::max(x0, 0); z0 = std::max(z0, 0); x1 = std::min(x1, config_.size[0]); z1 = std::min(z1, config_.size[1]);
    if (x0 >= x1 || z0 >= z1) return;
    ++version_;
    for (int z = z0 / kTile; z <= (z1 - 1) / kTile; ++z) for (int x = x0 / kTile; x <= (x1 - 1) / kTile; ++x) tile_[size_t(x) + size_t(tiles()[0]) * size_t(z)] = version_;
    if (busy_[0] >= busy_[2]) busy_ = {x0, z0, x1, z1};
    else busy_ = {std::min(busy_[0], x0), std::min(busy_[1], z0), std::max(busy_[2], x1), std::max(busy_[3], z1)};
}
void GroundField::heap(float x, float z, float radius, float height) {
    const float r = radius / config_.cell, cx = x / config_.cell, cz = z / config_.cell;
    const int x0 = std::max(0, int(cx - r)), x1 = std::min(config_.size[0], int(cx + r) + 2), z0 = std::max(0, int(cz - r)), z1 = std::min(config_.size[1], int(cz + r) + 2);
    for (int k = z0; k < z1; ++k) for (int i = x0; i < x1; ++i) {
        const float dx = (float(i) + .5f - cx) / r, dz = (float(k) + .5f - cz) / r, q = 1 - dx * dx - dz * dz;
        if (q <= 0) continue;
        auto& h = height_[size_t(i) + size_t(config_.size[0]) * size_t(k)];
        const int32_t now = std::clamp(h + fixed(double(height * q * q)), 0, fixed(double(kMaxDepth)));
        top_[size_t(i) + size_t(config_.size[0]) * size_t(k)] = now;
        h = now;
    }
    touch(x0, z0, x1, z1);
}
void GroundField::fall(float height) {
    const int32_t add = fixed(double(std::max(height, 0.f))), most = fixed(double(kMaxDepth));
    if (!add) return;
    for (size_t i = 0; i < height_.size(); ++i) { height_[i] = std::max(height_[i], std::min(height_[i] + add, most)); top_[i] = std::max(top_[i], height_[i]); }
    touch(0, 0, config_.size[0], config_.size[1]);
}
float GroundField::heightAt(float x, float z) const {
    const float fx = std::clamp(x / config_.cell - .5f, 0.f, float(config_.size[0] - 1)), fz = std::clamp(z / config_.cell - .5f, 0.f, float(config_.size[1] - 1));
    const int ix = std::min(int(fx), std::max(0, config_.size[0] - 2)), iz = std::min(int(fz), std::max(0, config_.size[1] - 2));
    const float u = fx - float(ix), v = fz - float(iz);
    const auto h = [&](int i, int k) { return float(at(std::min(i, config_.size[0] - 1), std::min(k, config_.size[1] - 1))) / float(kMetre); };
    return (h(ix, iz) * (1 - u) + h(ix + 1, iz) * u) * (1 - v) + (h(ix, iz + 1) * (1 - u) + h(ix + 1, iz + 1) * u) * v;
}
float GroundField::pressed(int x, int z) const {
    if (!inside(x, z)) return 0;
    const size_t i = size_t(x) + size_t(config_.size[0]) * size_t(z);
    return float(top_[i] - height_[i]) / float(kMetre);
}
int64_t GroundField::volume() const { return std::accumulate(height_.begin(), height_.end(), int64_t(0)); }

GroundTrack GroundField::press(const GroundTool& tool, SimdBackend backend) {
    GroundTrack track;
    const bool round = tool.shape == GroundTool::Ball, wheel = tool.shape == GroundTool::Wheel;
    const double cell = double(config_.cell);
    const double halfW = round ? double(tool.radius) : double(tool.width) / 2, halfL = round || wheel ? double(tool.radius) : double(tool.length) / 2;
    if (!(tool.load > 0) || !(halfW > 0) || !(halfL > 0) || halfW > 20 || halfL > 20 || !(std::abs(double(tool.at[0])) < 1e5) || !(std::abs(double(tool.at[1])) < 1e5)) return track;
    double ax = double(tool.along[0]), az = double(tool.along[1]);
    const double len = std::sqrt(ax * ax + az * az);
    if (len > 1e-6) { ax /= len; az /= len; } else { ax = 0; az = 1; }
    const double least = cell * .7072;                        // a circle of this radius always holds the middle of a cell: a narrow foot is never lost
    const double reach = std::sqrt(halfW * halfW + halfL * halfL) + least;
    const auto [w, d] = config_.size;
    const int x0 = std::max(0, int(std::floor((double(tool.at[0]) - reach) / cell))), x1 = std::min(w, int(std::ceil((double(tool.at[0]) + reach) / cell)) + 1);
    const int z0 = std::max(0, int(std::floor((double(tool.at[1]) - reach) / cell))), z1 = std::min(d, int(std::ceil((double(tool.at[1]) + reach) / cell)) + 1);
    if (x0 >= x1 || z0 >= z1) return track;

    // height of the tool above its lowest point over every cell of the patch
    const int n = x1 - x0;
    const size_t area = size_t(n) * size_t(z1 - z0);
    std::vector<int32_t> shape(area, kPad), bottom(area);
    const int64_t radius = fixed(double(tool.radius)), w1 = std::max(1, fixed(std::max(halfW, least))), l1 = std::max(1, fixed(std::max(halfL, least)));
    int32_t highest = 0;
    bool any = false;
    for (int z = z0; z < z1; ++z) for (int x = x0; x < x1; ++x) {
        const double dx = (double(x) + .5) * cell - double(tool.at[0]), dz = (double(z) + .5) * cell - double(tool.at[1]);
        const int64_t l = fixed(dx * ax + dz * az), s = fixed(dx * az - dz * ax);
        int64_t up = -1;
        if (round) { const int64_t q = radius * radius - l * l - s * s; if (q >= 0) up = radius - root(q); }
        else if (wheel) { const int64_t q = radius * radius - l * l; if (q >= 0 && std::abs(s) <= w1) up = radius - root(q); }
        else if (tool.shape == GroundTool::Foot) { if ((l * l >> 16) * w1 / l1 * w1 / l1 + (s * s >> 16) <= (w1 * w1 >> 16)) up = 0; }
        else if (std::abs(l) <= l1 && std::abs(s) <= w1) up = 0;
        if (up < 0) continue;
        shape[size_t(x - x0) + size_t(n) * size_t(z - z0)] = int32_t(up);
        highest = std::max(highest, at(x, z) - int32_t(up));
        any = true;
    }
    if (!any) return track;

    // the lowest place where the ground still pushes back less than the load
    const auto carry = carryFor(backend);
    const int64_t soft = std::llround(double(material_->soft)), stiff = std::llround(double(material_->stiff));
    const int64_t load = std::llround(std::min(double(tool.load), 1e9) / (cell * cell) * (kMetre / 16));
    const auto push = [&](int32_t low) {
        int32_t cells = 0;
        int64_t deep = 0;
        for (size_t i = 0; i < area; ++i) bottom[i] = std::max(shape[i] + low, 0);
        for (int z = z0; z < z1; ++z) {
            const size_t row = size_t(x0) + size_t(w) * size_t(z), i = size_t(n) * size_t(z - z0);
            carry(&height_[row], &top_[row], &bottom[i], n, cells, deep);
        }
        return soft * cells * (kMetre / 16) + stiff * deep;
    };
    const int32_t floor = std::clamp(fixed(double(tool.lowest)), 0, highest);
    int32_t low = floor, high = highest;                      // the ground carries at `low` (or that is the floor), not at `high`
    track.carried = push(floor) >= load;
    if (track.carried) while (high - low > 1) { const int32_t mid = low + (high - low) / 2; (push(mid) >= load ? low : high) = mid; }
    push(low);

    int64_t gone = 0;
    std::vector<uint8_t> hit(area, 0);
    for (size_t i = 0; i < area; ++i) {
        auto& h = height_[size_t(x0) + i % size_t(n) + size_t(w) * (size_t(z0) + i / size_t(n))];
        if (h <= bottom[i]) continue;
        gone += h - bottom[i];
        h = bottom[i];
        hit[i] = 1;
        ++track.cells;
    }
    track.height = float(low) / float(kMetre);
    track.sink = float(highest - low) / float(kMetre);
    if (!track.cells) return track;

    // the rim: cells around the tool that did not give way
    const int rim = std::max(1, int(std::lround(.06 / cell)));
    const int rx0 = std::max(0, x0 - rim), rx1 = std::min(w, x1 + rim), rz0 = std::max(0, z0 - rim), rz1 = std::min(d, z1 + rim);
    std::vector<size_t> ring;
    for (int z = rz0; z < rz1; ++z) for (int x = rx0; x < rx1; ++x) {
        const auto was = [&](int i, int k) { return i >= x0 && i < x1 && k >= z0 && k < z1 && hit[size_t(i - x0) + size_t(n) * size_t(k - z0)]; };
        if (was(x, z)) continue;
        bool near = false;
        for (int k = -rim; k <= rim && !near; ++k) for (int i = -rim; i <= rim && !near; ++i) near = was(x + i, z + k);
        const bool under = x >= x0 && x < x1 && z >= z0 && z < z1 && shape[size_t(x - x0) + size_t(n) * size_t(z - z0)] != kPad;
        if (near && !under) ring.push_back(size_t(x) + size_t(w) * size_t(z));
    }
    int64_t aside = ring.empty() ? 0 : gone * std::llround(double(material_->aside) * 1024) / 1024;
    packed_ += gone - aside;
    const int64_t each = ring.empty() ? 0 : aside / int64_t(ring.size());
    aside -= each * int64_t(ring.size());
    for (const size_t i : ring) {
        height_[i] += int32_t(each) + (aside > 0);
        if (aside > 0) --aside;
        top_[i] = std::max(top_[i], height_[i]);
    }
    touch(rx0, rz0, rx1, rz1);
    return track;
}

bool groundSlide(std::span<const int32_t> old, std::array<int, 2> size, std::array<int32_t, 4> area, int32_t straight, int32_t corner,
                 std::span<int32_t> height, std::span<int32_t> top, SimdBackend backend, std::vector<uint8_t>* rows) {
    const auto run = slideFor(backend);
    const size_t wide = size_t(size[0]) + 2;
    bool changed = false;
    if (rows) rows->assign(size_t(size[1]), 0);
    for (int z = area[1]; z < area[3]; ++z) {
        const size_t i = size_t(area[0]) + size_t(size[0]) * size_t(z);
        int32_t moved = 0;
        run(&old[1 + size_t(area[0]) + wide * (size_t(z) + 1)], ptrdiff_t(wide), straight, corner, &height[i], &top[i], area[2] - area[0], moved);
        changed |= moved != 0;
        if (rows) (*rows)[size_t(z)] = moved != 0;
    }
    return changed;
}
bool GroundField::step(SimdBackend backend) {
    ++tick_;
    if (busy_[0] >= busy_[2]) return false;
    if (tick_ % uint32_t(material_->lazy)) return true;
    const auto [w, d] = config_.size;
    const std::array<int32_t, 4> area{std::max(0, busy_[0] - 1), std::max(0, busy_[1] - 1), std::min(w, busy_[2] + 1), std::min(d, busy_[3] + 1)};
    const size_t wide = size_t(w) + 2;
    old_.resize(wide * (size_t(d) + 2));
    for (int z = std::max(-1, area[1] - 1); z <= std::min(d, area[3]); ++z) {
        const int32_t* from = &height_[size_t(w) * size_t(std::clamp(z, 0, d - 1))];
        int32_t* to = &old_[wide * size_t(z + 1)];
        to[0] = from[0];
        std::copy(from, from + w, to + 1);
        to[w + 1] = from[w - 1];
    }
    std::vector<uint8_t> rows;
    busy_ = {};
    if (!groundSlide(old_, config_.size, area, straight_, corner_, height_, top_, backend, &rows)) return false;
    int first = area[3], last = area[1];
    for (int z = area[1]; z < area[3]; ++z) if (rows[size_t(z)]) { first = std::min(first, z); last = z + 1; }
    touch(area[0], first, area[2], last);
    return true;
}
uint64_t GroundField::checksum() const {
    uint64_t h = 1469598103934665603ull;
    for (const auto* v : {&height_, &top_}) for (const int32_t x : *v) { h ^= uint32_t(x); h *= 1099511628211ull; }
    return h ^ uint64_t(packed_);
}

} // namespace aiverse::ground
