// The code of engine/audio/contact/ModalShape.h and ContactSound.h is Fledge (contact_modes.fdg, contact_sound.fdg).
#include "Call.h"
#include "engine/audio/Audio.h"
#include "engine/audio/contact/ContactSound.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <map>
#include <mutex>
#include <numbers>
#include <stdexcept>

namespace nemi::audio::contact {
using namespace nemi::fledge::detail;

namespace {
constexpr size_t kCorners = 15 * 15 * 15;   // (FINEST + 1)^3 in contact_modes.fdg

ContactShape shapeOf(const Shape& s) {
    return {s.size[0], s.size[1], s.size[2], s.radius, s.height, s.wall, ContactKind(int(s.kind))};
}
template <class T> Items all(const T& list) { return items(std::span(list)); }
Items points(const Shape& s) { return {const_cast<Vec*>(s.vertices.data()), s.vertices.size() * 3, sizeof(float)}; }
Vec three(const fl_arr_f32& from) { return {from.ptr[0], from.ptr[1], from.ptr[2]}; }

ContactModel modelIn(const ModalModel& m) { return {m.cells[0], m.cells[1], m.cells[2], m.cell[0], m.cell[1], m.cell[2], m.modes, ContactProblem_None}; }

const char* told(ContactProblem problem) {
    switch (problem) {
    case ContactProblem_Empty: return "contact shape: empty";
    case ContactProblem_NothingSolid: return "contact shape: nothing solid inside (is the mesh closed?)";
    case ContactProblem_Failed: return "contact shape: the analysis failed";
    default: return "contact shape: no vibration found";
    }
}
} // namespace

Vec Shape::extents() const {
    const ThreadMemory memory;
    return three(nemi_fdg_contact_extents(shapeOf(*this), points(*this)));
}

Vec Shape::centre() const {
    const ThreadMemory memory;
    return three(nemi_fdg_contact_centre(shapeOf(*this), points(*this)));
}

float Shape::area() const {
    const ThreadMemory memory;
    return nemi_fdg_contact_area(shapeOf(*this), points(*this), all(indices));
}

float Shape::volume() const {
    const ThreadMemory memory;
    return nemi_fdg_contact_volume(shapeOf(*this), points(*this), all(indices));
}

std::shared_ptr<const ModalModel> analyse(const Shape& shape, float poisson) {
    auto out = std::make_shared<ModalModel>();
    ContactModel model{};
    out->node.resize(kCorners);
    const ThreadMemory memory;
    out->phi = copiedAs<float>(nemi_fdg_contact_analyse(shapeOf(shape), points(shape), all(shape.indices), poisson, Items{&model, 1, sizeof model},
                                                       all(out->omega), all(out->radiate), all(out->node)));
    if (model.problem != ContactProblem_None) throw std::runtime_error(told(model.problem));
    out->modes = model.modes;
    out->cells = {model.nx, model.ny, model.nz};
    out->cell = {model.hx, model.hy, model.hz};
    out->node.resize(size_t((model.nx + 1) * (model.ny + 1) * (model.nz + 1)));
    return out;
}

float ModalModel::at(int k, Vec p, Vec direction) const {
    ContactModel model = modelIn(*this);
    const ThreadMemory memory;
    return nemi_fdg_contact_motion(Items{&model, 1, sizeof model}, all(node), all(phi), k, p[0], p[1], p[2], direction[0], direction[1], direction[2]);
}

namespace {
ContactStuff stuffOf(const Material& m) { return {m.density, m.young, m.poisson, m.loss, m.grain, m.rough, m.friction}; }
template <class T> Items one(T& value) { return {&value, 1, sizeof(T)}; }
Items vec(const Vec& v) { return all(v); }

// Shapes of the same kind with the same proportions share one analysis.
std::shared_ptr<const ModalModel> modelOf(const Shape& s, float poisson) {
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
} // namespace

struct BodyRows {
    using Rows = std::array<float, 2 * kPadded>;
    ContactBody bodies[2];
    Rows omega, decay, pressure;

    static ContactBody of(const Body& b) { return {b.mass_, b.extent_, b.scale_, b.diffuse_, b.outer_, b.modes_, b.endless()}; }
    BodyRows(const Body& a, const Body& b) : bodies{of(a), of(b)} {
        const Body* const both[2]{&a, &b};
        for (size_t i = 0; i < 2; ++i) {
            std::ranges::copy(both[i]->omega_, omega.begin() + ptrdiff_t(i * kPadded));
            std::ranges::copy(both[i]->decay_, decay.begin() + ptrdiff_t(i * kPadded));
            std::ranges::copy(both[i]->pressure_, pressure.begin() + ptrdiff_t(i * kPadded));
        }
    }
    Items list() { return items(std::span(bodies)); }
};

std::span<const Material> materials() {
    static const std::vector<Material> list = [] {
        const ThreadMemory memory;
        const auto names = texts(nemi_fdg_contact_names());
        const auto stuff = copiedAs<ContactStuff>(nemi_fdg_contact_materials());
        std::vector<Material> made;
        for (size_t i = 0; i < names.size(); ++i) {
            const ContactStuff& s = stuff[i];
            made.push_back({names[i], s.density, s.young, s.poisson, s.loss, s.grain, s.rough, s.friction});
        }
        return made;
    }();
    return list;
}

const Material* findMaterial(std::string_view name) {
    for (const auto& m : materials()) if (m.name == name) return &m;
    return nullptr;
}

Body Body::ground(const Material& m) {
    Body b;
    b.material_ = m;
    b.mass_ = 1e9f;
    return b;
}

Body Body::make(const Material& m, const Shape& s) {
    Body b;
    b.material_ = m;
    b.shape_ = s;
    b.model_ = modelOf(s, m.poisson);
    const ThreadMemory memory;
    const ContactBody made = nemi_fdg_contact_body(stuffOf(m), shapeOf(s), points(s), all(s.indices), b.model_->modes, all(b.model_->omega),
                                                   all(b.model_->radiate), all(b.index_), all(b.omega_), all(b.decay_), all(b.pressure_));
    b.mass_ = made.mass; b.extent_ = made.extent; b.scale_ = made.scale; b.diffuse_ = made.diffuse; b.outer_ = made.outer; b.modes_ = made.modes;
    return b;
}

float Body::frequency(int k) const { return omega_[size_t(k)] / (2 * std::numbers::pi_v<float>); }
float Body::ring(int k) const { return 6.9078f / decay_[size_t(k)]; }

void Body::drive(Vec point, Vec direction, float out[kPadded]) const {
    std::fill(out, out + kPadded, 0.f);
    if (!model_) return;
    ContactModel model = modelIn(*model_);
    const ThreadMemory memory;
    nemi_fdg_contact_drive(BodyRows::of(*this), stuffOf(material_), shapeOf(shape_), points(shape_), one(model), all(model_->omega), all(model_->node),
                           all(model_->phi), all(index_), vec(point), vec(direction), items(std::span(out, size_t(kPadded))));
}

float Body::inertia(Vec point, Vec direction) const {
    const ThreadMemory memory;
    return nemi_fdg_contact_inertia(BodyRows::of(*this), shapeOf(shape_), points(shape_), vec(point), vec(direction));
}

float Body::curvature(Vec point) const {
    const ThreadMemory memory;
    return nemi_fdg_contact_curvature(BodyRows::of(*this), shapeOf(shape_), points(shape_), vec(point));
}

Pulse contactPulse(const Body& a, const Body& b, const Touch& t) {
    const float ia = a.inertia(t.point, t.normal), ib = b.inertia(t.otherPoint, t.otherNormal), ra = a.curvature(t.point), rb = b.curvature(t.otherPoint);
    const ThreadMemory memory;
    const ContactPulse p = nemi_fdg_contact_pulse(stuffOf(a.material()), stuffOf(b.material()), ia, ib, ra, rb, t.speed);
    return {p.seconds, p.impulse};
}

float Sound::decibels() const {
    const ThreadMemory memory;
    return nemi_fdg_contact_decibels(peak);
}

Sound impact(const Body& a, const Body& b, const Touch& t, int rate, float maxSeconds) {
    const Pulse pulse = contactPulse(a, b, t);
    BodyRows rows(a, b);
    BodyRows::Rows gain;
    a.drive(t.point, t.normal, gain.data());
    b.drive(t.otherPoint, t.otherNormal, gain.data() + kPadded);
    Sound s;
    s.sampleRate = rate;
    const ThreadMemory memory;
    s.pressure = copiedAs<float>(nemi_fdg_contact_impact(rows.list(), {pulse.seconds, pulse.impulse}, t.held, all(gain), all(rows.omega), all(rows.decay),
                                                         all(rows.pressure), rate, maxSeconds));
    s.peak = nemi_fdg_contact_peak(all(s.pressure));
    return s;
}

std::shared_ptr<const Clip> toClip(const Sound& s, float* volume) {
    auto clip = std::make_shared<Clip>();
    clip->channels = 1;
    clip->sampleRate = s.sampleRate;
    std::array<float, 2> level{};
    const ThreadMemory memory;
    clip->pcm = copiedAs<int16_t>(nemi_fdg_contact_clip(all(s.pressure), s.peak, all(level)));
    clip->rms = level[0];
    if (volume) *volume = level[1];
    return clip;
}

Friction::Friction(const Body& a, const Body& b, const Touch& t, int rate) {
    static_assert(sizeof(State) == sizeof(ContactRub) && offsetof(State, seed) == offsetof(ContactRub, seed) && offsetof(State, rolling) == offsetof(ContactRub, rolling));
    BodyRows rows(a, b);
    BodyRows::Rows gain;
    a.drive(t.point, t.normal, gain.data());
    b.drive(t.otherPoint, t.otherNormal, gain.data() + kPadded);
    const ThreadMemory memory;
    const ContactRub made = nemi_fdg_contact_rub(rows.list(), stuffOf(a.material()), stuffOf(b.material()), t.held, int64_t(t.seed), rate, all(gain),
                                                 all(rows.omega), all(rows.decay), all(rows.pressure), all(banks_[0]), all(banks_[1]));
    std::memcpy(static_cast<void*>(&state_), &made, sizeof made);
}

void Friction::set(float speed, float force, bool rolling) {
    state_.nextSpeed = std::max(0.f, speed);
    state_.nextForce = std::max(0.f, force);
    state_.rolling = rolling;
}

void Friction::render(float* out, int count) {
    const ThreadMemory memory;
    nemi_fdg_contact_rub_on(one(state_), all(banks_[0]), all(banks_[1]), items(std::span(out, size_t(std::max(count, 0)))));
}

Sound rubbing(const Body& a, const Body& b, const Touch& t, float force, bool rolling, float seconds, int rate) {
    Friction f(a, b, t, rate);
    f.set(t.speed, force, rolling);
    const int count = int(seconds * float(rate)), lead = rate / 4, cross = rate / 10;   // settled first, then the loop
    std::vector<float> run(size_t(lead + count + cross));
    f.render(run.data(), lead);
    f.render(run.data() + lead, count + cross);
    Sound s;
    s.sampleRate = rate;
    const ThreadMemory memory;
    s.pressure = copiedAs<float>(nemi_fdg_contact_seamless(all(run), lead, count));
    s.peak = nemi_fdg_contact_peak(all(s.pressure));
    return s;
}

} // namespace nemi::audio::contact
