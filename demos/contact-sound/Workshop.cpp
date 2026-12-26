// GPU-TWIN: exempt — a handful of objects of one small scene; PHYSIS and the contact sound do the work.
#include "Workshop.h"
#include <algorithm>
#include <cmath>

namespace aiverse::contactdemo {
using namespace audio::contact;
namespace {
constexpr float kBarWide = .11f, kBarThick = .02f;
const Material& made(int m) { return *findMaterial(kMaterials[size_t(m)]); }
constexpr int kScale[kBars]{0, 2, 4, 5, 7, 9, 11, 12};      // major scale, semitones
}

b3Vec3 barPlace(int i) { return {(float(i) - (kBars - 1) * .5f) * .17f, kTable, -1.15f}; }

Workshop::Workshop(audio::AudioEngine& audio) {
    physics::SceneConfig config;
    config.tickRate = 120; config.maxBodies = 128;
    scene_ = std::make_unique<physics::Scene>(config);
    PhysicsSoundConfig sound;
    sound.distance = {audio::Rolloff::Inverse, 4, 80, .8f, .3f, .6f};
    sound_ = std::make_unique<PhysicsSound>(audio, sound);
    physics::BodyDesc floor;
    floor.motion = physics::Motion::Static; floor.size = {60, 1, 60}; floor.position = {0, -.5f, 0}; floor.friction = .6f;
    sound_->bind(*scene_, scene_->create(floor), *findMaterial("stone"));
    tune(0);
}
float Workshop::barLength(int i) const { return .45f * std::exp2(-float(kScale[i]) / 24); }   // the pitch goes with 1 / length^2

void Workshop::tune(int material) {
    barMaterial_ = material;
    for (int i = 0; i < kBars; ++i) {
        auto& bar = bars_[size_t(i)];
        if (bar.body) { sound_->unbind(bar.body); scene_->destroy(bar.body); }
        const b3Vec3 size{kBarWide, kBarThick, barLength(i)};
        physics::BodyDesc d;
        d.motion = physics::Motion::Static; d.size = size; d.position = barPlace(i); d.friction = .4f; d.restitution = .5f; d.hitEvents = true;
        bar = {scene_->create(d), material, Form::Bar, size, 0};
        Shape shape; shape.size = {size.x, size.y, size.z};   // a shape of its own: a fixed bar rings
        sound_->bind(*scene_, bar.body, made(material), shape);
    }
}
void Workshop::limit() {
    while (objects_.size() >= size_t(kMaxObjects)) { sound_->unbind(objects_[0].body); scene_->destroy(objects_[0].body); objects_.erase(objects_.begin()); }
}
void Workshop::drop(int material, Form form, b3Vec3 above) {
    limit();
    const auto random = [&] { turn_ = turn_ * 1664525u + 1013904223u; return float(turn_ >> 8) / 16777216.f - .5f; };
    physics::BodyDesc d;
    const Material& m = made(material);
    d.position = above; d.density = m.density; d.friction = m.friction; d.hitEvents = true;
    d.restitution = material == 5 ? .75f : material == 4 ? .45f : .3f;
    float wall = 0;
    switch (form) {
    case Form::Bar: d.size = {.6f, .04f, .08f}; break;
    case Form::Plate: d.size = {.45f, .025f, .45f}; break;
    case Form::Ball: d.shape = physics::ShapeKind::Sphere; d.radius = .13f; d.size = {.26f, .26f, .26f}; break;
    default: d.size = {.42f, .34f, .42f}; wall = .015f; d.density = m.density * .22f; break;    // a hollow crate
    }
    const b3Vec3 axis{random(), random() * .4f, random() + .7f};
    d.rotation = b3MakeQuatFromAxisAngle(b3Normalize(axis), .25f + random() * .9f);
    d.angularVelocity = {random() * 3, random() * 3, random() * 3};
    const auto body = scene_->create(d);
    if (!body) return;
    sound_->bind(*scene_, body, m, wall);
    objects_.push_back({body, material, form, d.size, 0});
}
bool Workshop::hit(b3Vec3 from, b3Vec3 direction, float speed) {
    const auto r = scene_->raycast(from, b3MulSV(100, direction));
    const auto o = std::find_if(objects_.begin(), objects_.end(), [&](const Object& x) { return x.body == r.body; });
    if (r.body == physics::kNoBody || o == objects_.end()) return false;
    const float mass = b3Body_GetMass(scene_->native(r.body));
    scene_->applyImpulseAt(r.body, b3MulSV(mass * speed, b3Normalize(b3Vec3{direction.x, .9f, direction.z})), r.point);
    return true;
}
b3Vec3 Workshop::ground(b3Vec3 from, b3Vec3 d) const { const float t = d.y < -.01f ? -from.y / d.y : 0; return {from.x + d.x * t, 0, from.z + d.z * t}; }
void Workshop::play() { song_ = 0; next_ = 0; }
void Workshop::clear() {
    for (const auto& o : objects_) { sound_->unbind(o.body); scene_->destroy(o.body); }
    objects_.clear();
    song_ = -1;
}
std::string Workshop::lastMaterial() const {
    for (const auto& o : objects_) if (o.body == last_.body) return kMaterials[size_t(o.material)];
    for (const auto& o : bars_) if (o.body == last_.body) return kMaterials[size_t(o.material)];
    return {};
}
void Workshop::update(double seconds) {
    left_ += std::min(seconds, .1);
    for (; left_ >= scene_->dt(); left_ -= scene_->dt()) {
        const float dt = scene_->dt();
        if (song_ >= 0) {
            song_ += double(dt);
            if (song_ > next_ * .28) {                   // a wooden ball for every bar
                limit();
                physics::BodyDesc d;
                d.shape = physics::ShapeKind::Sphere; d.radius = .035f; d.density = 700; d.restitution = .5f; d.hitEvents = true;
                d.position = barPlace(next_); d.position.y += 1.1f; d.position.z += barLength(next_) * .1f;
                d.linearVelocity = {0, 0, .25f};
                const auto body = scene_->create(d);
                sound_->bind(*scene_, body, made(2));
                objects_.push_back({body, 2, Form::Ball, {.07f, .07f, .07f}, 0});
                if (++next_ == kBars) song_ = -1;
            }
        }
        scene_->step();
        sound_->update(*scene_);
        lastAge_ += dt;
        for (auto& r : ripples_) r.age += dt;
        std::erase_if(ripples_, [](const Ripple& r) { return r.age > .5f; });
        const auto fade = [&](Object& o) { o.light *= std::exp(-dt * 5); };
        for (auto& o : objects_) fade(o);
        for (auto& o : bars_) fade(o);
        for (const auto& p : sound_->played()) {
            ++blows_;
            const float strength = std::clamp((p.decibels - 60) / 60, 0.f, 1.f);
            for (auto& o : objects_) if (o.body == p.body || o.body == p.other) o.light = std::max(o.light, strength);
            for (auto& o : bars_) if (o.body == p.body || o.body == p.other) o.light = std::max(o.light, strength);
            if (strength > .15f && ripples_.size() < 40) for (const auto& h : scene_->hits()) if ((h.a == p.body && h.b == p.other) || (h.b == p.body && h.a == p.other)) { ripples_.push_back({h.point, 0, strength}); break; }
            if (p.decibels > last_.decibels - 25 * lastAge_) { last_ = p; lastAge_ = 0; }
        }
    }
}
} // namespace aiverse::contactdemo
