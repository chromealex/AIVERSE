// GPU-TWIN: exempt — a dozen walls and one walker; the way of the sound is audio::SoundPropagation.
#include "House.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace aiverse::roomsdemo {
namespace {
constexpr float kLeft = -6, kRight = 6, kBack = -4.6f, kFront = 4.6f, kHallBack = -.9f, kHallFront = .9f, kSplit = 1;
constexpr float kBody = .3f;
constexpr int kSong[]{0, 4, 7, 12, 11, 7, 4, 7, 5, 9, 12, 17, 16, 12, 9, 12};       // semitones above C
const char* kBank = R"({"spatial":{"minDistance":2.5,"maxDistance":40,"rolloff":"inverse","airAbsorption":0},"sounds":{
  "note":{"synth":[{"wave":"triangle","freq":261.63,"duration":0.55,"attack":0.004,"release":0.45,"volume":0.8},
                   {"wave":"sine","freq":523.25,"duration":0.4,"attack":0.004,"release":0.35,"volume":0.3},
                   {"wave":"square","freq":261.63,"duration":0.2,"release":0.18,"lowpass":2500,"volume":0.12}],"maxInstances":8},
  "anvil":{"contact":{"material":"steel","shape":{"box":[0.5,0.03,0.09]},"against":"steel","speed":[1.5,2.5],"variations":3},"maxInstances":4},
  "water":{"synth":[{"wave":"noise","freq":9000,"duration":3,"attack":0.001,"release":0.001,"lowpass":3500,"volume":0.35}],"loop":true}}})";
}

House::House(audio::AudioEngine& audio) : audio_(audio) {
    std::string error;
    if (!audio_.loadBank(Json::parse(kBank), {}, &error)) throw std::runtime_error(error);
    doors_ = {{-3.4f, kHallBack, true, true, 1}, {3.6f, kHallBack, true, false, 0}, {-1.6f, kHallFront, true, true, 1}, {kRight, 0, false, true, 1}};
    const auto row = [&](float from, float to, float z) {                          // a wall along x with gaps for its doors
        for (const auto& d : doors_) if (d.alongX && d.z == z && d.x > from && d.x < to) {
            walls_.push_back({(from + d.x - kDoorWide / 2) / 2, z, d.x - kDoorWide / 2 - from, kThick});
            from = d.x + kDoorWide / 2;
        }
        walls_.push_back({(from + to) / 2, z, to - from, kThick});
    };
    const float half = kThick / 2;
    row(kLeft - half, kRight + half, kBack); row(kLeft - half, kRight + half, kFront);
    row(kLeft + half, kRight - half, kHallBack); row(kLeft + half, kRight - half, kHallFront);
    walls_.push_back({kLeft, 0, kThick, kFront - kBack - kThick});
    for (float side : {-1.f, 1.f}) walls_.push_back({kRight, side * (kFront - half + kDoorWide / 2) / 2, kThick, kFront - half - kDoorWide / 2});
    walls_.push_back({0, (kBack + kHallBack) / 2, kThick, kHallBack - kBack - kThick});
    walls_.push_back({kSplit + 1.2f, (kFront + kHallFront) / 2, kThick, kFront - kHallFront - kThick});
    sources_ = {{"radio", {-4.7f, 1.1f, -3.6f}}, {"anvil", {4.4f, .9f, -3.3f}}, {"water", {9.6f, .8f, .4f}}};
    straight(false);
    finish();
}
House::~House() { if (water_ != audio::kNoVoice) audio_.stop(water_); }

void House::paint() {
    auto& s = travel_->space();
    s.clear();
    const auto n = s.size();
    s.box({s.corner()[0] + s.cell() * float(n[0]) / 2, -.12f, s.corner()[2] + s.cell() * float(n[2]) / 2}, {s.cell() * float(n[0]), .2f, s.cell() * float(n[2])}, 0, "earth");
    s.box({0, -.12f, 0}, {kRight - kLeft, .2f, kFront - kBack}, 0, "wood");
    s.box({0, kWallHeight + .12f, 0}, {kRight - kLeft + kThick, .2f, kFront - kBack + kThick}, 0, "concrete");   // the page does not draw the roof
    for (const auto& w : walls_) s.box({w.x, kWallHeight / 2, w.z}, {w.width, kWallHeight, w.depth}, 0, kWalls[size_t(material_)]);
    for (const auto& d : doors_) if (!d.open) s.box({d.x, kWallHeight / 2, d.z}, {d.alongX ? kDoorWide : .1f, kWallHeight, d.alongX ? .1f : kDoorWide}, 0, "wood");
}
void House::finish() {
    audio_.setListener(audio::ListenerPose{{x_, kEar, z_}, {std::sin(yaw_), 0, std::cos(yaw_)}, {0, 1, 0}, 1});
    if (travel_) { travel_->finish(); field_ = audio_.soundField(); }
}
void House::straight(bool on) {
    straight_ = on;
    travel_.reset(); field_.reset();
    if (on) return;
    travel_ = std::make_unique<audio::SoundPropagation>(audio_, audio::SoundSpaceConfig{{-7, -.25f, -6}, .25f, {76, 14, 48}, 40, 4000});
    paint();
    finish();
}
void House::door(int i) {
    if (i < 0 || size_t(i) >= doors_.size()) return;
    doors_[size_t(i)].open ^= true;
    if (travel_) paint();
}
void House::walls(int m) {
    material_ = std::clamp(m, 0, int(kWalls.size()) - 1);
    if (travel_) paint();
}
int House::doorAt(SoundPoint from, SoundPoint d) const {
    int best = -1;
    float nearest = 1e9f;
    const auto slab = [&](float a, float v, float centre, float half, float& enter, float& leave) {
        if (std::abs(v) < 1e-6f) { if (std::abs(a - centre) > half) leave = -1; return; }
        float p = (centre - half - a) / v, q = (centre + half - a) / v;
        if (p > q) std::swap(p, q);
        enter = std::max(enter, p); leave = std::min(leave, q);
    };
    for (size_t i = 0; i < doors_.size(); ++i) {
        float enter = 0, leave = 1e9f;
        slab(from[0], d[0], doors_[i].x, doors_[i].alongX ? kDoorWide / 2 : .3f, enter, leave);
        slab(from[1], d[1], .65f, .65f, enter, leave);
        slab(from[2], d[2], doors_[i].z, doors_[i].alongX ? .3f : kDoorWide / 2, enter, leave);
        if (enter <= leave && enter < nearest) { nearest = enter; best = int(i); }
    }
    return best;
}
void House::walkTo(float x, float z) { goalX_ = std::clamp(x, -6.8f, 11.4f); goalZ_ = std::clamp(z, -5.7f, 5.7f); walking_ = true; }

audio::SoundPath House::path(int i) const {
    if (field_) return field_->path(sources_[size_t(i)].at, ear());
    audio::SoundPath p;
    const auto& at = sources_[size_t(i)].at;
    p.from = at; p.distance = std::hypot(at[0] - x_, at[1] - kEar, at[2] - z_);
    return p;
}
void House::step(float seconds) {
    const float left = std::hypot(goalX_ - x_, goalZ_ - z_);
    if (left < .12f) { walking_ = false; return; }
    float tx = goalX_, tz = goalZ_;
    if (field_) {                                              // sound and feet use the same free way
        const auto way = field_->way({goalX_, kEar, goalZ_});
        for (size_t i = 1; i < way.size(); ++i) { tx = way[i][0]; tz = way[i][2]; if (std::hypot(tx - x_, tz - z_) > .4f) break; }
    }
    const float dx = tx - x_, dz = tz - z_, d = std::max(1e-4f, std::hypot(dx, dz)), go = std::min(1.9f * seconds, d);
    const float beforeX = x_, beforeZ = z_;
    x_ += dx / d * go; z_ += dz / d * go;
    const auto push = [&](float cx, float cz, float w, float h) {      // a round body slides along a box
        const float px = std::clamp(x_, cx - w / 2, cx + w / 2), pz = std::clamp(z_, cz - h / 2, cz + h / 2);
        const float ox = x_ - px, oz = z_ - pz, r = std::hypot(ox, oz);
        if (r < kBody && r > 1e-5f) { x_ = px + ox / r * kBody; z_ = pz + oz / r * kBody; }
    };
    for (int pass = 0; pass < 2; ++pass) {
        for (const auto& w : walls_) push(w.x, w.z, w.width, w.depth);
        for (const auto& b : doors_) if (!b.open) push(b.x, b.z, b.alongX ? kDoorWide : .1f, b.alongX ? .1f : kDoorWide);
        push(sources_[0].at[0], sources_[0].at[2] - .1f, 1.3f, .6f); push(sources_[1].at[0], sources_[1].at[2], .9f, .6f); push(sources_[2].at[0], sources_[2].at[2], 1.5f, 1.5f);
    }
    const float moved = std::hypot(x_ - beforeX, z_ - beforeZ);
    if (moved < .1f * go) { walking_ = false; return; }        // a shut door
    const float want = std::atan2(x_ - beforeX, z_ - beforeZ), turn = std::remainder(want - yaw_, 6.2831853f);
    yaw_ += std::clamp(turn, -6 * seconds, 6 * seconds);
    stride_ += moved * 5;
}
void House::ring(Source& s, const char* sound, float volume, float pitch) {
    audio::PlayParams p;
    p.volume = volume; p.pitch = pitch; p.positional = true;
    p.x = s.at[0]; p.y = s.at[1]; p.z = s.at[2];
    const auto voice = audio_.play(sound, p);
    if (s.at == sources_[2].at) water_ = voice;
    s.beat = 1;
}
void House::update(double seconds) {
    const float dt = float(seconds);
    if (walking_) step(dt);
    for (auto& d : doors_) d.swing += std::clamp((d.open ? 1.f : 0.f) - d.swing, -4 * dt, 4 * dt);
    for (auto& s : sources_) s.beat *= std::exp(-4 * dt);
    audio_.setListener(audio::ListenerPose{{x_, kEar, z_}, {std::sin(yaw_), 0, std::cos(yaw_)}, {0, 1, 0}, 1});
    if (travel_ && travel_->update()) field_ = audio_.soundField();
    if ((song_ -= seconds) <= 0) {
        song_ = std::max(song_ + .3, 0.);
        ring(sources_[0], "note", .7f, std::exp2(float(kSong[size_t(note_++) % std::size(kSong)]) / 12));
    }
    if ((strike_ -= seconds) <= 0) { strike_ = std::max(strike_ + 1.4, 0.); ring(sources_[1], "anvil", .9f); }
    if (water_ == audio::kNoVoice) ring(sources_[2], "water", .8f);
    sources_[2].beat = std::max(sources_[2].beat, .5f);
}

} // namespace aiverse::roomsdemo
