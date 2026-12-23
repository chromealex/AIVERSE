#include "HeatField.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace aiverse::heat {
using simd::SimdBackend;
namespace {
constexpr HeatMaterial kMaterials[]{
    //          solid liquid  melts  latent boils  vapour  conduct       stiff
    {"ice",      1.93f, 4.18f, 273,  306,  373,  2257, 2.2f, 3.5f,  1, 0xcfeeff, 0x3f9fd0},   // liquid water is stirred by its own flow
    {"snow",      .60f, 4.18f, 273,  100,  373,   700, .25f, 3.5f,  1, 0xf6fbff, 0x3f9fd0},
    {"wax",      1.90f, 1.75f, 330,  180,    0,     0, .35f, .6f,   4, 0xf3dfae, 0xffc861},
    {"chocolate",2.00f, 2.10f, 306,   60,    0,     0, .30f, .5f,   6, 0x5a3220, 0x74432a},
    {"lead",     1.45f, 1.50f, 601,  260,    0,     0, 35,   16,    1, 0x7f8790, 0xb9c4cc},
    {"aluminium",2.43f, 2.60f, 933, 1070,    0,     0, 235,  90,    1, 0xc4ccd4, 0xffb27a},
    {"gold",     2.49f, 2.60f, 1337,1220,    0,     0, 315,  105,   1, 0xf2c14e, 0xffd27a},
    {"iron",     3.54f, 5.50f, 1811,1940,    0,     0, 60,   35,    2, 0x6d747c, 0xffb050},
    {"glass",    2.10f, 2.90f, 1400, 300,    0,     0, 1.1f, 4,    10, 0xbfe6ea, 0xff9a55},
    {"basalt",   2.70f, 3.30f, 1450,1100,    0,     0, 1.7f, 5,    12, 0x3a3634, 0xff5a1f},
    {"stone",    2.10f, 2.10f,    0,    0,   0,     0, 2.5f, 2.5f,  1, 0x8e8a84, 0x8e8a84},   // melts 0: never here
    {"sand",     1.30f, 1.30f,    0,    0,   0,     0, .4f,  .4f,   1, 0xd9c08a, 0xd9c08a},
    {"wood",     1.10f, 1.10f,    0,    0,   0,     0, .15f, .15f,  1, 0xa9743f, 0xa9743f},
};
static_assert(std::size(kMaterials) <= 32);
constexpr float kJoules = 100, kHottest = 4000;

inline void cellState(uint8_t m, int32_t h, const HeatLaw* laws, int32_t airT, int32_t airG, int32_t& t, int32_t& g) {
    if (!m) { t = airT; g = airG; return; }
    const HeatLaw& l = laws[m];
    t = std::min(((h >> 6) * l.solidRate) >> 11, l.melts) + std::min(((std::max(h - l.meltTo, 0) >> 6) * l.liquidRate) >> 11, l.boils ? l.boils - l.melts : 1 << 20);
    g = h > l.meltFrom + (l.meltTo - l.meltFrom) / 2 - 1 ? l.liquidFlow : l.solidFlow;
}
inline void cellExchange(uint8_t m, const int32_t* t, const int32_t* g, const ptrdiff_t* next, int32_t& e) {
    if (!m) return;
    int32_t sum = 0;
    for (int d = 0; d < 6; ++d) sum += (t[next[d]] - t[0]) * std::min(g[next[d]], g[0]) / 256;
    e += sum;
}
void temperaturesScalar(const uint8_t* m, const int32_t* e, const HeatLaw* laws, const int32_t* airT, const int32_t* airG, int32_t* t, int32_t* g, int n) {
    for (int x = 0; x < n; ++x) cellState(m[x], e[x], laws, airT[x], airG[x], t[x], g[x]);
}
void exchangeScalar(const uint8_t* m, const int32_t* t, const int32_t* g, const ptrdiff_t* next, int32_t* e, int n) {
    for (int x = 0; x < n; ++x) cellExchange(m[x], t + x, g + x, next, e[x]);
}

#if defined(AIVERSE_SIMD_SSE2)
namespace sse2 {
constexpr int kLanes = 4;
using V = __m128i;
inline V mul(V a, V b) {            // low 32 bits: the same for signed and unsigned
    const V even = _mm_mul_epu32(a, b), odd = _mm_mul_epu32(_mm_srli_si128(a, 4), _mm_srli_si128(b, 4));
    return _mm_unpacklo_epi32(_mm_shuffle_epi32(even, 0x08), _mm_shuffle_epi32(odd, 0x08));
}
inline V pick(V mask, V a, V b) { return _mm_or_si128(_mm_and_si128(mask, a), _mm_andnot_si128(mask, b)); }
#define HEAT_FN static
#define HEAT_NAME(x) x
#define LOAD(p) _mm_loadu_si128(reinterpret_cast<const __m128i*>(p))
#define STORE(p, v) _mm_storeu_si128(reinterpret_cast<__m128i*>(p), v)
#define SET(v) _mm_set1_epi32(v)
#define ADD _mm_add_epi32
#define SUB _mm_sub_epi32
#define MUL mul
#define SRA _mm_srai_epi32
#define AND _mm_and_si128
#define GREATER _mm_cmpgt_epi32
#define PICK pick
#define MIN(a, b) pick(_mm_cmpgt_epi32(a, b), b, a)
#define MAX(a, b) pick(_mm_cmpgt_epi32(a, b), a, b)
#include "HeatKernels.inl"
#undef HEAT_FN
#undef LOAD
#undef STORE
#undef SET
#undef ADD
#undef SUB
#undef MUL
#undef SRA
#undef AND
#undef GREATER
#undef PICK
#undef MIN
#undef MAX
}
#endif
#if defined(AIVERSE_SIMD_AVX2)
namespace avx2 {
constexpr int kLanes = 8;
using V = __m256i;
#define HEAT_FN AIVERSE_SIMD_TARGET_AVX2 static
#define LOAD(p) _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p))
#define STORE(p, v) _mm256_storeu_si256(reinterpret_cast<__m256i*>(p), v)
#define SET(v) _mm256_set1_epi32(v)
#define ADD _mm256_add_epi32
#define SUB _mm256_sub_epi32
#define MUL _mm256_mullo_epi32
#define SRA _mm256_srai_epi32
#define AND _mm256_and_si256
#define GREATER _mm256_cmpgt_epi32
#define PICK(m, a, b) _mm256_blendv_epi8(b, a, m)
#define MIN _mm256_min_epi32
#define MAX _mm256_max_epi32
#include "HeatKernels.inl"
#undef HEAT_FN
#undef LOAD
#undef STORE
#undef SET
#undef ADD
#undef SUB
#undef MUL
#undef SRA
#undef AND
#undef GREATER
#undef PICK
#undef MIN
#undef MAX
}
#endif
#if defined(AIVERSE_SIMD_NEON) || defined(AIVERSE_SIMD_WASM128)
namespace wide {
constexpr int kLanes = 4;
#define HEAT_FN static
#undef HEAT_NAME
#define HEAT_NAME(x) x
#if defined(AIVERSE_SIMD_NEON)
using V = int32x4_t;
#define LOAD vld1q_s32
#define STORE vst1q_s32
#define SET vdupq_n_s32
#define ADD vaddq_s32
#define SUB vsubq_s32
#define MUL vmulq_s32
#define SRA vshrq_n_s32
#define AND vandq_s32
#define GREATER(a, b) vreinterpretq_s32_u32(vcgtq_s32(a, b))
#define PICK(m, a, b) vbslq_s32(vreinterpretq_u32_s32(m), a, b)
#define MIN vminq_s32
#define MAX vmaxq_s32
#else
using V = v128_t;
#define LOAD wasm_v128_load
#define STORE wasm_v128_store
#define SET wasm_i32x4_splat
#define ADD wasm_i32x4_add
#define SUB wasm_i32x4_sub
#define MUL wasm_i32x4_mul
#define SRA wasm_i32x4_shr
#define AND wasm_v128_and
#define GREATER wasm_i32x4_gt
#define PICK(m, a, b) wasm_v128_bitselect(a, b, m)
#define MIN wasm_i32x4_min
#define MAX wasm_i32x4_max
#endif
#include "HeatKernels.inl"
}
#endif

int32_t rounded(double v, int32_t low, int32_t high) { return int32_t(std::clamp(std::llround(v), (long long)low, (long long)high)); }
} // namespace

std::span<const HeatMaterial> materials() { return kMaterials; }
int findMaterial(std::string_view name) {
    for (size_t i = 0; i < std::size(kMaterials); ++i) if (name == kMaterials[i].name) return int(i);
    return name == "water" ? 0 : -1;                          // liquid ice: give it more than 273 K
}

void heatTemperatures(std::span<const uint8_t> matter, std::span<const int32_t> energy, std::span<const HeatLaw> laws, std::array<int, 3> n,
                      std::span<const int32_t> airT, std::span<const int32_t> airG, std::span<int32_t> temperature, std::span<int32_t> flow, SimdBackend backend) {
    auto run = temperaturesScalar;
    switch (simd::simdResolve(backend)) {
#if defined(AIVERSE_SIMD_SSE2)
    case SimdBackend::Sse2: run = sse2::temperatures; break;
#endif
#if defined(AIVERSE_SIMD_AVX2)
    case SimdBackend::Avx2: run = avx2::temperatures; break;
#endif
#if defined(AIVERSE_SIMD_NEON) || defined(AIVERSE_SIMD_WASM128)
    case SimdBackend::Neon: case SimdBackend::Wasm128: run = wide::temperatures; break;
#endif
    default: break;
    }
    const size_t wx = size_t(n[0]) + 2, wy = size_t(n[1]) + 2;
    for (int z = 0; z < n[2]; ++z) for (int y = 0; y < n[1]; ++y) {
        const size_t i = size_t(n[0]) * (size_t(y) + size_t(n[1]) * size_t(z)), o = 1 + wx * (size_t(y) + 1 + wy * (size_t(z) + 1));
        run(&matter[i], &energy[i], laws.data(), &airT[i], &airG[i], &temperature[o], &flow[o], n[0]);
    }
}
void heatExchange(std::span<const uint8_t> matter, std::array<int, 3> n, std::span<const int32_t> temperature, std::span<const int32_t> flow,
                  std::span<int32_t> energy, SimdBackend backend) {
    auto run = exchangeScalar;
    switch (simd::simdResolve(backend)) {
#if defined(AIVERSE_SIMD_SSE2)
    case SimdBackend::Sse2: run = sse2::exchange; break;
#endif
#if defined(AIVERSE_SIMD_AVX2)
    case SimdBackend::Avx2: run = avx2::exchange; break;
#endif
#if defined(AIVERSE_SIMD_NEON) || defined(AIVERSE_SIMD_WASM128)
    case SimdBackend::Neon: case SimdBackend::Wasm128: run = wide::exchange; break;
#endif
    default: break;
    }
    const ptrdiff_t wx = n[0] + 2, wy = n[1] + 2, next[]{-1, 1, -wx, wx, -wx * wy, wx * wy};
    for (int z = 0; z < n[2]; ++z) for (int y = 0; y < n[1]; ++y) {
        const size_t i = size_t(n[0]) * (size_t(y) + size_t(n[1]) * size_t(z)), o = 1 + size_t(wx) * (size_t(y) + 1 + size_t(wy) * (size_t(z) + 1));
        run(&matter[i], &temperature[o], &flow[o], next, &energy[i], n[0]);
    }
}

HeatField::HeatField(const HeatConfig& c) : config_(c) {
    for (int v : c.size) if (v < 1 || v > 1024) throw std::invalid_argument("heat: size of 1 to 1024 cells in every direction");
    if (size_t(c.size[0]) * size_t(c.size[1]) * size_t(c.size[2]) > kMaxCells) throw std::invalid_argument("heat: more than 1048576 cells");
    if (!(c.cell >= .01f && c.cell <= 10)) throw std::invalid_argument("heat: cell of 0.01 to 10 metres");
    if (!(c.seconds > 0 && c.seconds <= 1 && c.speed > 0 && c.speed <= 100000)) throw std::invalid_argument("heat: step of 0 to 1 second, speed of 0 to 100000");
    if (!(c.ambient >= 0 && c.ambient <= kHottest && c.airExchange >= 0 && c.airExchange <= 1000)) throw std::invalid_argument("heat: ambient of 0 to 4000 K, airExchange of 0 to 1000");
    const size_t n = size_t(c.size[0]) * size_t(c.size[1]) * size_t(c.size[2]);
    matter_.assign(n, 0); was_.assign(n, 0); energy_.assign(n, 0);
    rates();
    calm();
}
void HeatField::prepare() { rates(); calm(); }
void HeatField::rates() {
    laws_.assign(std::size(kMaterials) + 1, {});
    const double step = double(config_.seconds) * config_.speed / kJoules / kKelvin * 256, area = double(config_.cell) * config_.cell;
    double most = double(config_.airExchange) * 20 / config_.cell * step;
    for (size_t i = 0; i < std::size(kMaterials); ++i) if (used_ >> i & 1) most = std::max(most, double(std::max(kMaterials[i].conducts, kMaterials[i].liquidConducts)) / area * step);
    passes_ = std::clamp(int(std::ceil(most / kMaxFlow)), 1, 16);     // beyond that metals simply conduct less
    for (size_t i = 0; i < std::size(kMaterials); ++i) {
        const HeatMaterial& m = kMaterials[i];
        HeatLaw& l = laws_[i + 1];
        const auto rate = [](float megajoules) { return rounded(double(1 << 17) * kKelvin * kJoules / (megajoules * 1e6), 1, 1 << 12); };
        const auto flow = [&](float w, int32_t r) { return rounded(w / area * step / passes_, 1, int32_t(std::min<int64_t>(kMaxFlow, (int64_t(256) << 17) / (6 * r)))); };
        l.solidRate = rate(m.capacity); l.liquidRate = rate(m.liquidCapacity);
        l.solidFlow = flow(m.conducts, l.solidRate); l.liquidFlow = flow(m.liquidConducts, l.liquidRate);
        const auto energyFor = [](int32_t t, int32_t r) { return int32_t((((int64_t(t) << 11) + r - 1) / r) << 6); };
        const bool melts = m.melts > 0;
        l.melts = melts ? int32_t(m.melts) * kKelvin : 1 << 20;
        l.meltFrom = melts ? energyFor(l.melts, l.solidRate) : kMaxEnergy;
        l.meltTo = l.meltFrom + int32_t(m.latent * 1e6 / kJoules);
        l.boils = m.boils > 0 ? int32_t(m.boils) * kKelvin : 0;
        l.boilFrom = l.boils ? l.meltTo + energyFor(l.boils - l.melts, l.liquidRate) : 0;
        l.boilTo = l.boils ? l.boilFrom + int32_t(m.vapour * 1e6 / kJoules) : 0;
    }
    stillFlow_ = rounded(double(config_.airExchange) / config_.cell * step / passes_, 0, kMaxFlow);
}
bool HeatField::restore() {
    try {
        HeatField checked(config_);
        const size_t n = checked.matter_.size();
        if (matter_.size() != n || was_.size() != n || energy_.size() != n) return false;
        for (size_t i = 0; i < n; ++i) if (matter_[i] > std::size(kMaterials) || energy_[i] < 0 || energy_[i] > kMaxEnergy) return false;
    } catch (const std::exception&) { return false; }
    prepare();
    return true;
}
int32_t HeatField::energyAt(uint8_t m, float kelvin) const {
    const HeatLaw& l = laws_[m];
    const int32_t t = rounded(double(kelvin) * kKelvin, 0, int32_t(kHottest) * kKelvin);
    const auto energy = [](int32_t v, int32_t r) { return int32_t((((int64_t(v) << 11) + r - 1) / r) << 6); };
    if (t <= l.melts) return std::min(energy(t, l.solidRate), l.meltFrom);
    return l.meltTo + energy(l.boils ? std::min(t, l.boils) - l.melts : t - l.melts, l.liquidRate);
}
void HeatField::set(int x, int y, int z, uint8_t m, float kelvin) {
    if (!inside(x, y, z) || m > std::size(kMaterials)) return;
    if (m && !(used_ >> (m - 1) & 1)) { used_ |= 1u << (m - 1); if (const int before = passes_; rates(), passes_ != before) calm(); }
    const size_t i = index(x, y, z);
    matter_[i] = m;
    energy_[i] = m ? energyAt(m, kelvin) : 0;
    was_[i] = liquid(i);
    ++version_;
}
bool HeatField::box(std::array<int, 3> from, std::array<int, 3> size, std::string_view material, float kelvin) {
    const int m = material == "air" ? -1 : findMaterial(material);
    if (m < 0 && material != "air") return false;
    const auto low = [&](int a) { return std::max(0, from[size_t(a)]); };
    const auto high = [&](int a) { return int(std::min<int64_t>(config_.size[size_t(a)], int64_t(from[size_t(a)]) + size[size_t(a)])); };
    for (int z = low(2); z < high(2); ++z) for (int y = low(1); y < high(1); ++y) for (int x = low(0); x < high(0); ++x) set(x, y, z, uint8_t(m + 1), kelvin);
    return true;
}
void HeatField::calm() {
    airT_.assign(matter_.size(), outsideTemperature());
    airG_.assign(matter_.size(), stillFlow_);
}
void HeatField::setAmbient(float k) { config_.ambient = std::clamp(k, 0.f, kHottest); calm(); }
void HeatField::air(const HeatAir& a) {
    const float r = std::max(a.radius, .5f);
    const auto low = [&](int k) { return std::max(0, int(std::floor(a.at[size_t(k)] - r))); };
    const auto high = [&](int k) { return std::min(config_.size[size_t(k)] - 1, int(std::ceil(a.at[size_t(k)] + r))); };
    for (int z = low(2); z <= high(2); ++z) for (int y = low(1); y <= high(1); ++y) for (int x = low(0); x <= high(0); ++x) {
        const float dx = float(x) + .5f - a.at[0], dy = float(y) + .5f - a.at[1], dz = float(z) + .5f - a.at[2], d = std::sqrt(dx * dx + dy * dy + dz * dz) / r;
        if (d >= 1) continue;
        const size_t i = index(x, y, z);
        const float part = std::min(1.f, 1.5f * (1 - d));
        airT_[i] += rounded((double(std::clamp(a.kelvin, 0.f, kHottest)) * kKelvin - airT_[i]) * part, -(1 << 20), 1 << 20);
        airG_[i] = std::max(airG_[i], rounded(stillFlow_ * (1 + double(a.wind - 1) * part), 0, kMaxFlow));
    }
}
float HeatField::kelvin(int x, int y, int z) const {
    if (!inside(x, y, z)) return config_.ambient;
    const size_t i = index(x, y, z);
    int32_t t, g;
    cellState(matter_[i], energy_[i], laws_.data(), airT_[i], airG_[i], t, g);
    return float(t) / kKelvin;
}
float HeatField::melted(size_t i) const {
    if (!matter_[i]) return 0;
    const HeatLaw& l = laws_[matter_[i]];
    if (l.meltTo <= l.meltFrom) return energy_[i] >= l.meltTo ? 1.f : 0.f;
    return std::clamp(float(energy_[i] - l.meltFrom) / float(l.meltTo - l.meltFrom), 0.f, 1.f);
}
int64_t HeatField::energy() const { int64_t e = 0; for (int32_t v : energy_) e += v; return e; }
void HeatField::takeEnergies(std::span<const int32_t> e) { if (e.size() == energy_.size()) std::copy(e.begin(), e.end(), energy_.begin()); }
uint64_t HeatField::checksum() const {
    uint64_t h = 1469598103934665603ull;
    for (size_t i = 0; i < matter_.size(); ++i) { h = (h ^ matter_[i]) * 1099511628211ull; h = (h ^ uint32_t(energy_[i])) * 1099511628211ull; }
    return h;
}

void HeatField::conduct(SimdBackend backend) {
    const auto& n = config_.size;
    const size_t wx = size_t(n[0]) + 2, wy = size_t(n[1]) + 2, wide = wx * wy * (size_t(n[2]) + 2);
    std::vector<int32_t> t(wide, outsideTemperature()), g(wide, stillFlow_);
    if (!config_.warmGround) for (size_t z = 0; z < size_t(n[2]) + 2; ++z) std::fill_n(g.begin() + ptrdiff_t(z * wx * wy), wx, 0);
    for (int i = 0; i < passes_; ++i) {
        heatTemperatures(matter_, energy_, laws_, n, airT_, airG_, t, g, backend);
        heatExchange(matter_, n, t, g, energy_, backend);
    }
}
void HeatField::swap(size_t a, size_t b) { std::swap(matter_[a], matter_[b]); std::swap(energy_[a], energy_[b]); std::swap(was_[a], was_[b]); }

// Solid pieces that nothing holds sink by one cell. The ground, and liquid below, hold.
void HeatField::fall(HeatReport& r) {
    const auto& n = config_.size;
    std::vector<uint8_t> held(matter_.size(), 0);
    std::vector<uint32_t> open;
    const auto hold = [&](size_t i) { if (!held[i] && matter_[i] && !liquid(i)) { held[i] = 1; open.push_back(uint32_t(i)); } };
    for (int z = 0; z < n[2]; ++z) for (int y = 0; y < n[1]; ++y) for (int x = 0; x < n[0]; ++x) {
        const size_t i = index(x, y, z);
        if (matter_[i] && (y == 0 || liquid(i - size_t(n[0])))) hold(i);
    }
    for (size_t k = 0; k < open.size(); ++k) {
        const size_t i = open[k];
        const int x = int(i % size_t(n[0])), y = int(i / size_t(n[0]) % size_t(n[1])), z = int(i / size_t(n[0]) / size_t(n[1]));
        if (x > 0) hold(i - 1);
        if (x + 1 < n[0]) hold(i + 1);
        if (y > 0) hold(i - size_t(n[0]));
        if (y + 1 < n[1]) hold(i + size_t(n[0]));
        if (z > 0) hold(index(x, y, z - 1));
        if (z + 1 < n[2]) hold(index(x, y, z + 1));
    }
    for (int y = 1; y < n[1]; ++y) for (int z = 0; z < n[2]; ++z) for (int x = 0; x < n[0]; ++x) {
        const size_t i = index(x, y, z);
        if (matter_[i] && !held[i] && !liquid(i) && !matter_[i - size_t(n[0])]) { swap(i, i - size_t(n[0])); ++r.fell; }
    }
}
// Liquid cells fall, else step towards the nearest edge within reach, else spread when more liquid stands on them.
void HeatField::run(HeatReport& r) {
    constexpr int kReach = 16, dx[]{1, 0, -1, 0}, dz[]{0, 1, 0, -1};
    const auto& n = config_.size;
    std::vector<uint8_t> done(matter_.size(), 0);
    const auto free = [&](int x, int y, int z) { return inside(x, y, z) && !matter_[index(x, y, z)]; };
    for (int y = 0; y < n[1]; ++y) for (int z = 0; z < n[2]; ++z) for (int x = 0; x < n[0]; ++x) {
        const size_t i = index(x, y, z);
        if (!matter_[i] || done[i] || !liquid(i) || tick_ % uint32_t(kMaterials[matter_[i] - 1].stiff)) continue;
        size_t to = i;
        if (free(x, y - 1, z)) to = index(x, y - 1, z);
        else {
            const uint32_t turn = (uint32_t(i) * 2654435761u >> 13) + tick_;
            int best = kReach + 1;
            for (uint32_t k = 0; k < 4; ++k) {
                const uint32_t d = (turn + k) & 3;
                for (int s = 1; s < best && free(x + dx[d] * s, y, z + dz[d] * s); ++s)
                    if (free(x + dx[d] * s, y - 1, z + dz[d] * s)) { best = s; to = index(x + dx[d], y, z + dz[d]); }
            }
            if (to == i && y + 1 < n[1] && matter_[i + size_t(n[0])] && liquid(i + size_t(n[0])))
                for (uint32_t k = 0; k < 4 && to == i; ++k) if (const uint32_t d = (turn + k) & 3; free(x + dx[d], y, z + dz[d])) to = index(x + dx[d], y, z + dz[d]);
        }
        if (to == i) continue;
        swap(i, to); done[to] = 1; ++r.moved;
    }
}
HeatReport HeatField::settle() {
    HeatReport r;
    for (size_t i = 0; i < matter_.size(); ++i) {
        if (!matter_[i]) continue;
        const HeatLaw& l = laws_[matter_[i]];
        if (l.boils && energy_[i] >= l.boilTo) { matter_[i] = 0; energy_[i] = 0; was_[i] = 0; ++r.boiled; continue; }
        if (const uint8_t now = liquid(i); now != was_[i]) { was_[i] = now; ++(now ? r.melted : r.frozen); }
    }
    if (tick_ % 2 == 0) fall(r);
    run(r);
    ++tick_;
    if (r != HeatReport{}) ++version_;
    return r;
}
HeatReport HeatField::step(SimdBackend backend) { conduct(backend); return settle(); }

} // namespace aiverse::heat
