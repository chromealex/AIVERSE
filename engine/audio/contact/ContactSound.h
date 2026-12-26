// The sound of things touching: impact, scraping and rolling, computed from what the objects are made of, their shape,
// where they touch and how fast. No recordings.
//
//   Body bell = Body::make(*findMaterial("steel"), shape);          // vibrations of the shape (ModalShape.h, cached)
//   auto hit  = impact(bell, floor, {.speed = 2.f, .point = {0, -.1f, 0}, .normal = {0, 1, 0}});
//   engine.playClip(toClip(hit), {...});
//
// Impact: the contact lasts as long as Hertz' theory says (hard, light and fast: short and bright; soft or slow: long and
// dull). The force pulse excites every vibration of both bodies as strongly as it moves at the contact point; each rings down
// by the losses of the material and by the sound it gives off. Small solid objects also click: they push the air when
// they are stopped. Scraping drags one surface over the other: the profile of the rougher one is the force.
// Units are SI, sound is pressure in pascals one metre away. Presentation only, never simulation state.
//
// GPU-TWIN: exempt — a chain of resonators where every sample needs the one before it, due within one audio block; a
// read-back from the GPU comes later than that. The bank has a SIMD path (resonatorBank).
#pragma once
#include "ModalShape.h"
#include "engine/core/simd/Simd.h"
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace aiverse::audio {
struct Clip;
}

namespace aiverse::audio::contact {

struct Material {
    std::string name;
    float density = 1000;        // kg / m3
    float young = 1e9f;          // Pa
    float poisson = .3f;
    float loss = .02f;           // share of the energy lost per radian of vibration
    float grain = .001f;         // m, size of the surface roughness
    float rough = .3f;           // 0 polished .. 1 coarse
    float friction = .5f;
};
std::span<const Material> materials();
const Material* findMaterial(std::string_view name);
// "glass" or {"base": "glass", "loss": 0.01, ...}. Throws std::runtime_error with `path` for unknown names, keys or values.
Material materialFromJson(const Json& j, const std::string& path);
// {"box": [x, y, z]} | {"sphere": radius} | {"capsule": [radius, height]} | {"cylinder": [radius, height]}, plus "wall": metres.
Shape shapeFromJson(const Json& j, const std::string& path);

// Modes of the analysis, then diffuse ones: a sheet has hundreds of vibrations in the hearing range, and above the analysed ones
// only their density matters.
inline constexpr int kDiffuse = 32, kPadded = (kModes + kDiffuse + 3) / 4 * 4;

class Body {
public:
    static Body make(const Material& material, const Shape& shape);
    static Body ground(const Material& material);        // endless: gives no sound of its own, only takes the blow
    const Material& material() const { return material_; }
    const Shape& shape() const { return shape_; }
    bool endless() const { return !model_; }
    float mass() const { return mass_; }                 // kg
    int modes() const { return modes_; }                 // audible ones
    float frequency(int k) const;                        // Hz
    float ring(int k) const;                             // seconds until the mode is 60 dB quieter
    // Motion of every mode per unit of impulse at `point` along `direction` (local space, metres).
    void drive(Vec point, Vec direction, float out[kPadded]) const;
    float curvature(Vec point) const;                    // radius of the surface there, m
    float inertia(Vec point, Vec direction) const;       // kg that a push at `point` has to move; less far from the centre
    const float* omega() const { return omega_.data(); }
    const float* decay() const { return decay_.data(); }
    const float* pressure() const { return pressure_.data(); }
private:
    Material material_;
    Shape shape_;
    std::shared_ptr<const ModalModel> model_;
    std::array<int, kPadded> index_{};                   // audible mode -> mode of the model, kModes and more: diffuse
    std::array<float, kPadded> omega_{}, decay_{}, pressure_{};
    int modes_ = 0;
    float mass_ = 0, extent_ = 1, scale_ = 0, diffuse_ = 0;
};

struct Touch {
    float speed = 1;                                     // m / s along the normal (impact) or along the surface (scrape)
    Vec point{0, 0, 0}, normal{0, 1, 0};                 // on the first body, in its space; the normal points into it
    Vec otherPoint{0, 0, 0}, otherNormal{0, 1, 0};       // the same on the second body
    float held = 0;                                      // 0 free .. 1 gripped or lying on the floor: rings shorter
    uint32_t seed = 1;
};
struct Pulse { float seconds = 0, impulse = 0; };        // of the contact force, N s
Pulse contactPulse(const Body& a, const Body& b, const Touch& touch);

struct Sound {
    std::vector<float> pressure;                         // Pa at one metre
    int sampleRate = 48000;
    float peak = 0;
    float decibels() const;                              // peak level, dB SPL
};
Sound impact(const Body& a, const Body& b, const Touch& touch, int sampleRate = 48000, float maxSeconds = 4);

// An ordinary clip. The loudness range of real contacts (about 100 dB) is folded into the range of a game mix: `volume`
// receives what to pass as PlayParams::volume.
std::shared_ptr<const Clip> toClip(const Sound& sound, float* volume = nullptr);

// "contact" of a sound in audio.json (docs/contact-sound.md): one sound per variation, slow to fast.
std::vector<Sound> contactFromJson(const Json& j, const std::string& path, int sampleRate = 48000);

// One long contact (scrape or roll): render block by block, change speed and force at any time.
class Friction {
public:
    Friction(const Body& a, const Body& b, const Touch& touch, int sampleRate = 48000);
    void set(float speed, float force, bool rolling = false);    // m / s, N
    void render(float* out, int count);                          // Pa, overwrites; fades to silence at speed 0
    float level() const { return level_; }                       // of the last block
private:
    struct Bank { std::array<float, kPadded> x{}, y{}, cos{}, sin{}, gain{}, out{}; int modes = 0; };
    Bank banks_[2];
    float grain_ = .001f, rough_ = .3f, click_ = 0, rate_ = 48000;
    float speed_ = 0, force_ = 0, nextSpeed_ = 0, nextForce_ = 0, level_ = 0, last_ = 0, smooth_ = 0;
    double travel_ = 0;
    bool rolling_ = false;
    uint32_t seed_ = 1;
};

// The resonator bank: per sample and mode, turn (x + force * gain, y) by the angle of the mode and shrink it, add y * out.
// Every backend gives the same bits.
void resonatorBank(float* x, float* y, const float* cos, const float* sin, const float* gain, const float* out, int padded,
                   const float* force, float* sum, int count, simd::SimdBackend backend = simd::SimdBackend::Auto);

} // namespace aiverse::audio::contact
