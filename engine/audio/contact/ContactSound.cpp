#include "ContactSound.h"
#include "engine/audio/Audio.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <cmath>
#include <map>
#include <mutex>
#include <numbers>
#include <stdexcept>

namespace aiverse::audio::contact {
namespace {
constexpr float kPi = std::numbers::pi_v<float>, kAir = 1.2f, kSpeed = 343.f;   // density of air, speed of sound

[[noreturn]] void fail(const std::string& path, const std::string& what) { throw std::runtime_error(path + ": " + what); }
double number(const Json& j, const std::string& path, double lo, double hi) {
    if (!j.isNumber()) fail(path, "expected a number");
    const double v = j.toDouble();
    if (!(v >= lo && v <= hi)) fail(path, "out of range");
    return v;
}
std::vector<double> numbers(const Json& j, const std::string& path, size_t count, double lo, double hi) {
    if (!j.isArray() || j.size() != count) fail(path, "expected " + std::to_string(count) + " numbers");
    std::vector<double> v;
    for (size_t i = 0; i < count; ++i) v.push_back(number(j[i], path + "[" + std::to_string(i) + "]", lo, hi));
    return v;
}
float length(Vec v) { return std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); }
Vec unit(Vec v) { const float l = length(v); return l > 1e-9f ? Vec{v[0] / l, v[1] / l, v[2] / l} : Vec{0, 1, 0}; }

// The same proportions, stiffness ratio and kind share one analysis.
std::shared_ptr<const ModalModel> model(const Shape& s, float poisson) {
    if (s.kind == Shape::Kind::Mesh) return analyse(s, poisson);
    const Vec e = s.extents();
    const float longest = std::max({e[0], e[1], e[2]});
    const auto part = [&](float v) { return int(std::lround(v / longest * 500)); };
    const std::array<int, 6> key{int(s.kind), part(e[0]), part(e[1]), part(e[2]), s.wall > 0 ? std::max(1, int(std::lround(s.wall / longest * 5000))) : 0, int(std::lround(poisson * 10))};
    static std::mutex lock;
    static std::map<std::array<int, 6>, std::shared_ptr<const ModalModel>> cache;
    {
        const std::lock_guard hold(lock);
        if (const auto it = cache.find(key); it != cache.end()) return it->second;
    }
    auto made = analyse(s, float(key[5]) / 10);
    const std::lock_guard hold(lock);
    if (cache.size() > 256) cache.clear();
    return cache.emplace(key, std::move(made)).first->second;
}
// How the air near a body answers a sudden push: the pressure follows the change of acceleration, smoothed over the time sound
// needs to pass the body.
struct Push {
    float gain = 0, keep = 0, state = 0, last = 0;
    Push(const Body& b, float rate) {
        if (b.endless()) return;
        const Shape outer = [&] { Shape s = b.shape(); s.wall = 0; return s; }();
        const float volume = outer.volume(), radius = std::cbrt(volume * .75f / kPi);
        gain = kAir * 1.5f * volume / (4 * kPi * kSpeed) / b.mass() * rate * rate;   // impulse per sample -> force -> its derivative
        keep = std::exp(-kSpeed / (std::max(radius, 1e-4f) * rate));
    }
    float next(float impulse) {
        state = keep * state + (1 - keep) * impulse;
        const float p = gain * (state - last);
        last = state;
        return p;
    }
};
float ringTime(float decay) { return 6.9078f / decay; }
float held(float decay, float grip) { return decay * (1 + 6 * grip) + 25 * grip; }

AIVERSE_SIMD_NO_CONTRACT void bankScalar(float* x, float* y, const float* c, const float* s, const float* g, const float* o, int padded, const float* force, float* sum, int count) {
    AIVERSE_SIMD_STRICT_FP
    for (int i = 0; i < count; ++i) {
        float lane[4]{};
        for (int k = 0; k < padded; ++k) {
            const float fx = x[k] + force[i] * g[k], nx = c[k] * fx - s[k] * y[k], ny = s[k] * fx + c[k] * y[k];
            x[k] = nx; y[k] = ny;
            lane[k & 3] = lane[k & 3] + ny * o[k];
        }
        sum[i] += (lane[0] + lane[1]) + (lane[2] + lane[3]);
    }
}
#if defined(AIVERSE_SIMD_SSE2)
void bankVector(float* x, float* y, const float* c, const float* s, const float* g, const float* o, int padded, const float* force, float* sum, int count) {
    AIVERSE_SIMD_STRICT_FP
    for (int i = 0; i < count; ++i) {
        __m128 lane = _mm_setzero_ps();
        const __m128 f = _mm_set1_ps(force[i]);
        for (int k = 0; k < padded; k += 4) {
            const __m128 vy = _mm_loadu_ps(y + k), vc = _mm_loadu_ps(c + k), vs = _mm_loadu_ps(s + k);
            const __m128 fx = _mm_add_ps(_mm_loadu_ps(x + k), _mm_mul_ps(f, _mm_loadu_ps(g + k)));
            const __m128 ny = _mm_add_ps(_mm_mul_ps(vs, fx), _mm_mul_ps(vc, vy));
            _mm_storeu_ps(x + k, _mm_sub_ps(_mm_mul_ps(vc, fx), _mm_mul_ps(vs, vy)));
            _mm_storeu_ps(y + k, ny);
            lane = _mm_add_ps(lane, _mm_mul_ps(ny, _mm_loadu_ps(o + k)));
        }
        alignas(16) float l[4];
        _mm_store_ps(l, lane);
        sum[i] += (l[0] + l[1]) + (l[2] + l[3]);
    }
}
#elif defined(AIVERSE_SIMD_NEON)
AIVERSE_SIMD_NO_CONTRACT void bankVector(float* x, float* y, const float* c, const float* s, const float* g, const float* o, int padded, const float* force, float* sum, int count) {
    AIVERSE_SIMD_STRICT_FP
    for (int i = 0; i < count; ++i) {
        float32x4_t lane = vdupq_n_f32(0);
        const float32x4_t f = vdupq_n_f32(force[i]);
        for (int k = 0; k < padded; k += 4) {
            const float32x4_t vy = vld1q_f32(y + k), vc = vld1q_f32(c + k), vs = vld1q_f32(s + k);
            const float32x4_t fx = vaddq_f32(vld1q_f32(x + k), vmulq_f32(f, vld1q_f32(g + k)));
            const float32x4_t ny = vaddq_f32(vmulq_f32(vs, fx), vmulq_f32(vc, vy));
            vst1q_f32(x + k, vsubq_f32(vmulq_f32(vc, fx), vmulq_f32(vs, vy)));
            vst1q_f32(y + k, ny);
            lane = vaddq_f32(lane, vmulq_f32(ny, vld1q_f32(o + k)));
        }
        float l[4];
        vst1q_f32(l, lane);
        sum[i] += (l[0] + l[1]) + (l[2] + l[3]);
    }
}
#elif defined(AIVERSE_SIMD_WASM128)
void bankVector(float* x, float* y, const float* c, const float* s, const float* g, const float* o, int padded, const float* force, float* sum, int count) {
    AIVERSE_SIMD_STRICT_FP
    for (int i = 0; i < count; ++i) {
        v128_t lane = wasm_f32x4_splat(0);
        const v128_t f = wasm_f32x4_splat(force[i]);
        for (int k = 0; k < padded; k += 4) {
            const v128_t vy = wasm_v128_load(y + k), vc = wasm_v128_load(c + k), vs = wasm_v128_load(s + k);
            const v128_t fx = wasm_f32x4_add(wasm_v128_load(x + k), wasm_f32x4_mul(f, wasm_v128_load(g + k)));
            const v128_t ny = wasm_f32x4_add(wasm_f32x4_mul(vs, fx), wasm_f32x4_mul(vc, vy));
            wasm_v128_store(x + k, wasm_f32x4_sub(wasm_f32x4_mul(vc, fx), wasm_f32x4_mul(vs, vy)));
            wasm_v128_store(y + k, ny);
            lane = wasm_f32x4_add(lane, wasm_f32x4_mul(ny, wasm_v128_load(o + k)));
        }
        sum[i] += (wasm_f32x4_extract_lane(lane, 0) + wasm_f32x4_extract_lane(lane, 1)) + (wasm_f32x4_extract_lane(lane, 2) + wasm_f32x4_extract_lane(lane, 3));
    }
}
#endif
} // namespace

void resonatorBank(float* x, float* y, const float* cos, const float* sin, const float* gain, const float* out, int padded, const float* force, float* sum, int count, simd::SimdBackend backend) {
#if defined(AIVERSE_SIMD_SSE2) || defined(AIVERSE_SIMD_NEON) || defined(AIVERSE_SIMD_WASM128)
    if (simd::simdResolve(backend) != simd::SimdBackend::Scalar) { bankVector(x, y, cos, sin, gain, out, padded, force, sum, count); return; }
#else
    (void)backend;
#endif
    bankScalar(x, y, cos, sin, gain, out, padded, force, sum, count);
}

namespace {
// Rings a bank for `count` samples. Vibrations that died are set to zero between blocks: numbers near the smallest a float can
// hold cost a hundred times more. The high modes are last and die first, so the bank gets shorter.
void ring(float* x, float* y, const float* cos, const float* sin, const float* gain, const float* out, int modes, const float* force, int pushed, float* sum, int count) {
    int padded = (modes + 3) / 4 * 4;
    for (int at = 0; at < count && padded; at += 256) {
        const int n = std::min(256, count - at);
        resonatorBank(x, y, cos, sin, gain, out, padded, force + at, sum + at, n);
        for (int k = 0; k < padded; ++k) if ((std::abs(x[k]) + std::abs(y[k])) * std::max(1.f, std::abs(out[k])) < 1e-9f) x[k] = y[k] = 0;
        while (at + n >= pushed && padded && !x[padded - 1] && !y[padded - 1] && !x[padded - 2] && !y[padded - 2] && !x[padded - 3] && !y[padded - 3] && !x[padded - 4] && !y[padded - 4]) padded -= 4;
    }
}
} // namespace

// ------------------------------------------------------------------ materials
std::span<const Material> materials() {
    // name, kg/m3, Pa, Poisson, loss, grain m, roughness, friction
    static const std::vector<Material> all{
        {"steel", 7850, 2.0e11f, .29f, .0008f, .00015f, .12f, .45f},   {"aluminium", 2700, 6.9e10f, .33f, .0010f, .00015f, .12f, .45f},
        {"brass", 8500, 1.0e11f, .34f, .0009f, .00012f, .10f, .40f},   {"glass", 2500, 7.0e10f, .22f, .0015f, .00005f, .05f, .40f},
        {"ceramic", 2400, 6.5e10f, .22f, .0030f, .00030f, .20f, .50f}, {"stone", 2650, 5.0e10f, .25f, .0070f, .00200f, .80f, .65f},
        {"concrete", 2300, 3.0e10f, .20f, .0200f, .00150f, .90f, .70f}, {"brick", 1800, 1.2e10f, .20f, .0180f, .00120f, .85f, .65f},
        {"wood", 650, 1.0e10f, .30f, .0180f, .00060f, .45f, .50f},     {"plywood", 600, 7.0e9f, .30f, .0300f, .00050f, .40f, .50f},
        {"plastic", 1050, 2.3e9f, .38f, .0400f, .00020f, .15f, .35f},  {"rubber", 1100, 6.0e6f, .45f, .2500f, .00050f, .40f, .90f},
        {"ice", 917, 9.0e9f, .33f, .0100f, .00040f, .15f, .08f},       {"bone", 1900, 1.5e10f, .30f, .0250f, .00040f, .30f, .45f},
        {"cardboard", 300, 1.0e9f, .30f, .0900f, .00050f, .35f, .50f}, {"soil", 1500, 3.0e7f, .30f, .4500f, .00300f, 1.0f, .70f},
    };
    return all;
}
const Material* findMaterial(std::string_view name) {
    for (const auto& m : materials()) if (m.name == name) return &m;
    return nullptr;
}
Material materialFromJson(const Json& j, const std::string& path) {
    const auto known = [&](const Json& name, const std::string& at) -> const Material& {
        if (name.isString()) if (const auto* m = findMaterial(name.str())) return *m;
        std::string all;
        for (const auto& m : materials()) all += (all.empty() ? "" : ", ") + m.name;
        fail(at, "expected one of " + all);
    };
    if (!j.isObject()) return known(j, path);
    Material m = known(j["base"], path + ".base");
    for (const auto& [k, v] : j.members()) {
        const std::string at = path + "." + k;
        if (k == "base") continue;
        if (k == "name") { if (!v.isString()) fail(at, "expected a string"); m.name = v.str(); }
        else if (k == "density") m.density = float(number(v, at, 10, 25000));
        else if (k == "young") m.young = float(number(v, at, 1e5, 2e12));
        else if (k == "poisson") m.poisson = float(number(v, at, 0, .45));
        else if (k == "loss") m.loss = float(number(v, at, 1e-5, 1));
        else if (k == "grain") m.grain = float(number(v, at, 1e-6, .1));
        else if (k == "rough") m.rough = float(number(v, at, 0, 1));
        else if (k == "friction") m.friction = float(number(v, at, 0, 2));
        else fail(at, "unknown key");
    }
    return m;
}
Shape shapeFromJson(const Json& j, const std::string& path) {
    if (!j.isObject()) fail(path, "expected {\"box\": [x, y, z]}, {\"sphere\": radius}, {\"capsule\": [radius, height]} or {\"cylinder\": [radius, height]}");
    Shape s;
    int kinds = 0;
    for (const auto& [k, v] : j.members()) {
        const std::string at = path + "." + k;
        if (k == "wall") { s.wall = float(number(v, at, 1e-5, 10)); continue; }
        ++kinds;
        if (k == "box") { const auto n = numbers(v, at, 3, .001, 100); s.kind = Shape::Kind::Box; for (size_t i = 0; i < 3; ++i) s.size[i] = float(n[i]); }
        else if (k == "sphere") { s.kind = Shape::Kind::Sphere; s.radius = float(number(v, at, .001, 50)); }
        else if (k == "capsule" || k == "cylinder") { const auto n = numbers(v, at, 2, .001, 100); s.kind = k == "capsule" ? Shape::Kind::Capsule : Shape::Kind::Cylinder; s.radius = float(n[0]); s.height = float(n[1]); }
        else fail(at, "unknown key");
    }
    if (kinds != 1) fail(path, "expected exactly one of box, sphere, capsule, cylinder");
    return s;
}

// ------------------------------------------------------------------ bodies
Body Body::ground(const Material& m) { Body b; b.material_ = m; b.mass_ = 1e9f; return b; }
Body Body::make(const Material& m, const Shape& s) {
    Body b;
    b.material_ = m; b.shape_ = s;
    b.model_ = contact::model(s, m.poisson);
    const Vec e = s.extents();
    b.extent_ = std::max({e[0], e[1], e[2]});
    b.mass_ = std::max(1e-6f, m.density * s.volume());
    b.scale_ = 1 / std::sqrt(m.density * b.extent_ * b.extent_ * b.extent_);
    const float speed = std::sqrt(m.young / m.density) / b.extent_, area = s.area(), radius = std::sqrt(area / (4 * kPi));
    // Neighbouring parts of the surface move against each other and cancel most of the sound: this share of it is heard.
    constexpr float kHeard = .2f;
    const auto add = [&](int index, float w, float motion) {
        const float f = w / (2 * kPi);
        if (f < 25 || f > 19000 || b.modes_ == kModes + kDiffuse) return;
        const float reach = w * radius / kSpeed, efficiency = reach * reach / (1 + reach * reach) * kHeard;
        const float d = .5f * m.loss * w + .5f * kAir * kSpeed * area * efficiency * motion * motion + 1.5f;
        if (d > .5f * w) return;                        // overdamped: a thud, not a tone
        const auto i = size_t(b.modes_++);
        b.index_[i] = index;
        b.omega_[i] = w;
        b.decay_[i] = d;
        b.pressure_[i] = kAir / (4 * kPi) * area * motion * w * efficiency;
    };
    float motion = 0;
    for (int k = 0; k < b.model_->modes; ++k) {
        const float r = b.model_->radiate[size_t(k)] * b.scale_;
        motion += r * r / float(b.model_->modes);
        add(k, b.model_->omega[size_t(k)] * speed, r);
    }
    const float top = b.model_->omega[size_t(b.model_->modes - 1)] * speed, high = 2 * kPi * 11000;
    if (top < high * .6f) {
        // Evenly many vibrations per hertz, as in a sheet; every diffuse mode stands for its share of them.
        const float step = std::pow(high / top, 1.f / kDiffuse), density = float(b.model_->modes) / top;
        for (int k = 0; k < kDiffuse; ++k) {
            const float lo = top * std::pow(step, float(k)), jitter = float((uint32_t(k) * 2654435761u) >> 20) / 4096.f;
            add(kModes + k, lo * std::pow(step, jitter), std::sqrt(motion));
        }
        b.diffuse_ = std::sqrt(top * (step - 1) * density) / (1 + 10 * m.loss);     // in a lossy body waves die before they fill it
    }
    return b;
}
float Body::frequency(int k) const { return omega_[size_t(k)] / (2 * kPi); }
float Body::ring(int k) const { return ringTime(decay_[size_t(k)]); }
void Body::drive(Vec point, Vec direction, float out[kPadded]) const {
    std::fill(out, out + kPadded, 0.f);
    if (!model_) return;
    const Vec c = shape_.centre(), d = unit(direction);
    const Vec p{(point[0] - c[0]) / extent_, (point[1] - c[1]) / extent_, (point[2] - c[2]) / extent_};
    const float step = diffuse_ > 0 ? std::pow(2 * kPi * 11000 / (model_->omega[size_t(model_->modes - 1)] * std::sqrt(material_.young / material_.density) / extent_), 1.f / kDiffuse) : 1;
    for (int i = 0; i < modes_; ++i) {
        const int k = index_[size_t(i)];
        if (k < kModes) { out[i] = model_->at(k, p, d) * scale_; continue; }
        const float n = float(k - kModes), wave = 14 + 3 * n, turn = 2.399963f * n;     // a wave across the body, another way for every mode
        const float phase = wave * (p[0] * std::cos(turn) + p[2] * std::sin(turn) + p[1] * std::cos(turn * 1.7f)) + n;
        out[i] = 1.4142f * std::cos(phase) / std::sqrt(mass_) * diffuse_ * std::pow(step, n * .5f);
    }
}
float Body::inertia(Vec point, Vec direction) const {
    if (!model_) return mass_;
    const Vec c = shape_.centre(), n = unit(direction), e = shape_.extents(), r{point[0] - c[0], point[1] - c[1], point[2] - c[2]};
    const Vec turn{r[1] * n[2] - r[2] * n[1], r[2] * n[0] - r[0] * n[2], r[0] * n[1] - r[1] * n[0]};
    float inverse = 1;
    for (size_t i = 0; i < 3; ++i) { const float a = e[(i + 1) % 3], b = e[(i + 2) % 3]; inverse += turn[i] * turn[i] * 12 / (a * a + b * b); }
    return mass_ / inverse;
}
float Body::curvature(Vec p) const {
    if (!model_) return 10;
    const Vec e = shape_.extents();
    const float least = std::min({e[0], e[1], e[2]});
    if (shape_.kind != Shape::Kind::Box && shape_.kind != Shape::Kind::Mesh) return shape_.radius;
    if (shape_.kind == Shape::Kind::Mesh) return .1f * least;
    int sides = 0;                                       // on a face, an edge or a corner
    for (size_t i = 0; i < 3; ++i) sides += std::abs(p[i]) > .46f * e[i];
    return least * (sides >= 3 ? .04f : sides == 2 ? .08f : .5f);
}

Pulse contactPulse(const Body& a, const Body& b, const Touch& t) {
    const auto soft = [](const Material& m) { return (1 - m.poisson * m.poisson) / m.young; };
    const float ma = a.inertia(t.point, t.normal), mb = b.inertia(t.otherPoint, t.otherNormal), mass = ma * mb / (ma + mb), stiff = 1 / (soft(a.material()) + soft(b.material()));
    const float ra = a.curvature(t.point), rb = b.curvature(t.otherPoint), radius = ra * rb / (ra + rb), v = std::max(std::abs(t.speed), 1e-3f);
    // Hertz: 2.87 (m^2 / (R E^2 v))^1/5. The bell used for the force is as wide as his curve when it lasts a quarter longer.
    const float bounce = std::clamp(.85f - 1.5f * std::max(a.material().loss, b.material().loss), .05f, .85f);
    return {3.6f * std::pow(mass * mass / (radius * stiff * stiff * v), .2f), mass * v * (1 + bounce)};
}

float Sound::decibels() const { return peak > 0 ? 20 * std::log10(peak / 2e-5f) : 0; }

Sound impact(const Body& a, const Body& b, const Touch& t, int rate, float maxSeconds) {
    const Pulse pulse = contactPulse(a, b, t);
    const float dt = 1 / float(rate), grip = std::clamp(t.held, 0.f, 1.f);
    Sound s;
    s.sampleRate = rate;
    const int push = std::clamp(int(std::ceil(pulse.seconds / dt)), 1, rate / 4);
    float seconds = std::max(pulse.seconds * 2, .03f);
    struct Side { const Body* body; float gain[kPadded]; };
    Side sides[2]{{&a, {}}, {&b, {}}};
    a.drive(t.point, t.normal, sides[0].gain);
    b.drive(t.otherPoint, t.otherNormal, sides[1].gain);
    // How much of the blow reaches a mode: a long push does not excite high vibrations.
    const auto reach = [&](float w) { const float u = w * pulse.seconds / (2 * kPi), d = 1 - u * u; return u < 1e-3f ? 1.f : std::abs(d) < .05f ? .5f : std::abs(std::sin(kPi * u) / (kPi * u * d)); };
    float loudest = 0;
    for (const auto& side : sides) for (int k = 0; k < side.body->modes(); ++k) loudest = std::max(loudest, std::abs(side.gain[k]) * side.body->pressure()[k] * reach(side.body->omega()[k]));
    for (const auto& side : sides) for (int k = 0; k < side.body->modes(); ++k) {
        const float level = std::abs(side.gain[k]) * side.body->pressure()[k] * reach(side.body->omega()[k]);
        if (level > 1e-3f * loudest) seconds = std::max(seconds, pulse.seconds + std::log(level / (1e-3f * loudest)) / held(side.body->decay()[k], grip));
    }
    const int count = int(std::min(seconds, maxSeconds) * float(rate));
    std::vector<float> force(size_t(count), 0.f);
    for (int i = 0; i < std::min(push, count); ++i) {
        const float u0 = std::min(1.f, float(i) * dt / pulse.seconds), u1 = std::min(1.f, float(i + 1) * dt / pulse.seconds);
        force[size_t(i)] = pulse.impulse * (u1 - u0 - (std::sin(2 * kPi * u1) - std::sin(2 * kPi * u0)) / (2 * kPi));   // a smooth bell
    }
    s.pressure.assign(size_t(count), 0.f);
    for (const auto& side : sides) {
        if (side.body->endless()) continue;
        float x[kPadded]{}, y[kPadded]{}, c[kPadded]{}, sn[kPadded]{};
        for (int k = 0; k < side.body->modes(); ++k) {
            const float shrink = std::exp(-held(side.body->decay()[k], grip) * dt), w = side.body->omega()[k] * dt;
            c[k] = shrink * std::cos(w); sn[k] = shrink * std::sin(w);
        }
        ring(x, y, c, sn, side.gain, side.body->pressure(), side.body->modes(), force.data(), push, s.pressure.data(), count);
        Push air(*side.body, float(rate));
        for (int i = 0; i < std::min(count, push + rate / 100); ++i) s.pressure[size_t(i)] += air.next(force[size_t(i)]);
    }
    const int fade = std::min(count, rate / 100);
    for (int i = 0; i < fade; ++i) s.pressure[size_t(count - 1 - i)] *= float(i) / float(fade);
    for (float v : s.pressure) s.peak = std::max(s.peak, std::abs(v));
    return s;
}

std::shared_ptr<const Clip> toClip(const Sound& s, float* volume) {
    auto clip = std::make_shared<Clip>();
    clip->channels = 1;
    clip->sampleRate = s.sampleRate;
    clip->pcm.reserve(s.pressure.size());
    const float g = s.peak > 0 ? 29500.f / s.peak : 0;
    double energy = 0;
    for (float v : s.pressure) { clip->pcm.push_back(int16_t(std::lround(v * g))); energy += double(v * g) * double(v * g); }
    clip->rms = clip->pcm.empty() ? 0 : float(std::sqrt(energy / double(clip->pcm.size())) / 32768);
    if (volume) *volume = std::pow(std::clamp((s.decibels() - 35) / 85, 0.f, 1.f), 1.6f);
    return clip;
}

// ------------------------------------------------------------------ scraping and rolling
Friction::Friction(const Body& a, const Body& b, const Touch& t, int rate) : rate_(float(rate)), seed_(t.seed) {
    const bool first = a.material().rough * a.material().grain > b.material().rough * b.material().grain;   // the coarser profile wins
    grain_ = (first ? a : b).material().grain;
    rough_ = std::max(a.material().rough, b.material().rough);
    const float grip = std::clamp(std::max(t.held, .2f), 0.f, 1.f);
    const Body* bodies[2]{&a, &b};
    for (size_t i = 0; i < 2; ++i) {
        const Body& body = *bodies[i];
        Bank& bank = banks_[i];
        if (body.endless()) continue;
        Vec n = unit(i ? t.otherNormal : t.normal);
        body.drive(i ? t.otherPoint : t.point, n, bank.gain.data());
        bank.modes = body.modes();
        for (int k = 0; k < bank.modes; ++k) {
            const float shrink = std::exp(-held(body.decay()[k], grip) / rate_), w = body.omega()[k] / rate_;
            bank.cos[size_t(k)] = shrink * std::cos(w); bank.sin[size_t(k)] = shrink * std::sin(w); bank.out[size_t(k)] = body.pressure()[k];
        }
        click_ += Push(body, rate_).gain * .02f;         // the hiss of the surfaces themselves
    }
}
void Friction::set(float speed, float force, bool rolling) {
    nextSpeed_ = std::max(0.f, speed);
    nextForce_ = std::max(0.f, force);
    rolling_ = rolling;
}
void Friction::render(float* out, int count) {
    std::fill(out, out + count, 0.f);
    level_ = 0;
    if (count <= 0) return;
    const auto lattice = [&](int64_t i, uint32_t salt) {
        uint32_t h = seed_ ^ salt ^ (uint32_t(uint64_t(i)) * 0x9E3779B9u);
        h ^= h >> 16; h *= 0x7FEB352Du; h ^= h >> 15; h *= 0x846CA68Bu; h ^= h >> 16;
        return float(h >> 8) * (1.f / 8388608.f) - 1;
    };
    const auto profile = [&](double u, uint32_t salt) { const double f = std::floor(u); const auto i = int64_t(f); const float t = float(u - f); return lattice(i, salt) * (1 - t) + lattice(i + 1, salt) * t; };
    float force[256];
    const float from = speed_, to = nextSpeed_, f0 = force_, f1 = nextForce_;
    // A rolling surface touches with a patch: fine grain is averaged out, the blows are weaker.
    const double grain = double(grain_) * (rolling_ ? 9 : 1);
    const float part = (rolling_ ? .10f : .35f) * rough_;
    for (int done = 0; done < count;) {
        const int n = std::min(256, count - done);
        for (int i = 0; i < n; ++i) {
            const float u = float(done + i + 1) / float(count), v = from + (to - from) * u, load = f0 + (f1 - f0) * u;
            travel_ += double(v / rate_);
            const float height = .75f * profile(travel_ / grain, 0x51u) + .45f * profile(travel_ / (grain * 6.3), 0xA7u);
            force[i] = height * part * load * std::min(1.5f, std::sqrt(v)) / rate_;
        }
        for (auto& b : banks_) if (b.modes) ring(b.x.data(), b.y.data(), b.cos.data(), b.sin.data(), b.gain.data(), b.out.data(), b.modes, force, n, out + done, n);
        for (int i = 0; i < n; ++i) { smooth_ += .5f * (force[i] - smooth_); out[done + i] += click_ * (smooth_ - last_); last_ = smooth_; }
        done += n;
    }
    speed_ = to; force_ = f1;
    for (int i = 0; i < count; ++i) level_ = std::max(level_, std::abs(out[i]));
}

// ------------------------------------------------------------------ audio.json
std::vector<Sound> contactFromJson(const Json& j, const std::string& path, int rate) {
    if (!j.isObject()) fail(path, "expected an object");
    for (const auto& [k, v] : j.members()) {
        static const char* const known[]{"material", "shape", "against", "againstShape", "speed", "at", "variations", "held", "seconds", "seed", "motion", "force"};
        if (std::none_of(std::begin(known), std::end(known), [&](const char* n) { return k == n; })) fail(path + "." + k, "unknown key");
    }
    const Body a = Body::make(materialFromJson(j["material"], path + ".material"), shapeFromJson(j["shape"], path + ".shape"));
    const Material other = j.has("against") ? materialFromJson(j["against"], path + ".against") : *findMaterial("concrete");
    const Body b = j.has("againstShape") ? Body::make(other, shapeFromJson(j["againstShape"], path + ".againstShape")) : Body::ground(other);
    float slow = 2, fast = 2;
    if (const Json& v = j["speed"]; v.isArray()) { const auto n = numbers(v, path + ".speed", 2, .01, 200); slow = float(n[0]); fast = float(n[1]); }
    else if (!v.isNull()) slow = fast = float(number(v, path + ".speed", .01, 200));
    const int variations = j.has("variations") ? int(number(j["variations"], path + ".variations", 1, 8)) : slow == fast ? 1 : 3;
    Touch t;
    t.held = j.has("held") ? float(number(j["held"], path + ".held", 0, 1)) : 0;
    t.seed = j.has("seed") ? uint32_t(number(j["seed"], path + ".seed", 0, 4294967295.0)) : 1;
    const float seconds = j.has("seconds") ? float(number(j["seconds"], path + ".seconds", .05, 10)) : 2;
    const Vec e = a.shape().extents();
    const std::string motion = j.has("motion") ? j["motion"].str("") : "impact";
    if (motion != "impact" && motion != "scrape" && motion != "roll") fail(path + ".motion", "expected impact, scrape or roll");
    const float force = j.has("force") ? float(number(j["force"], path + ".force", .01, 1e6)) : a.mass() * 9.81f;
    std::vector<Sound> out;
    uint32_t h = t.seed * 2654435761u + 77;
    const auto random = [&] { h ^= h << 13; h ^= h >> 17; h ^= h << 5; return float(h >> 8) / 16777216.f - .5f; };
    for (int i = 0; i < variations; ++i) {
        t.speed = slow * std::pow(fast / slow, variations > 1 ? float(i) / float(variations - 1) : 0.f);
        if (j.has("at")) { const auto n = numbers(j["at"], path + ".at", 3, -1, 1); t.point = {float(n[0]) * e[0] / 2, float(n[1]) * e[1] / 2, float(n[2]) * e[2] / 2}; t.normal = unit({-t.point[0], -t.point[1], -t.point[2]}); }
        else { t.point = {random() * e[0], -e[1] / 2, random() * e[2]}; t.normal = {0, 1, 0}; }   // falls on its lower side, a little elsewhere every time
        t.seed = h;
        if (motion == "impact") { out.push_back(impact(a, b, t, rate, seconds)); continue; }
        Friction f(a, b, t, rate);
        f.set(t.speed, force, motion == "roll");
        Sound s;
        s.sampleRate = rate;
        const int count = int(seconds * float(rate)), lead = rate / 4, cross = rate / 10;   // settled, then a seamless loop
        std::vector<float> run(size_t(lead + count + cross));
        f.render(run.data(), lead);
        f.render(run.data() + lead, count + cross);
        s.pressure.assign(run.begin() + lead, run.begin() + lead + count);
        for (int k = 0; k < std::min(cross, count); ++k) { const float u = float(k) / float(cross); s.pressure[size_t(k)] = s.pressure[size_t(k)] * std::sqrt(u) + run[size_t(lead + count + k)] * std::sqrt(1 - u); }
        for (float v : s.pressure) s.peak = std::max(s.peak, std::abs(v));
        out.push_back(std::move(s));
    }
    return out;
}

} // namespace aiverse::audio::contact
