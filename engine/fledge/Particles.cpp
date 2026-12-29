#include "Particles.h"
#include "Call.h"
#include "EffectFile.h"
#include "engine/fx/FxEffect.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <new>
#include <span>
#include <utility>

namespace nemi::fledge {
namespace {

using render::float3;

constexpr int kMostPlays = 2048;
constexpr size_t kMostStarts = 256;

// The rows have the sizes that fx_world.fdg names.
static_assert(sizeof(Particle) == 51 * 4 && sizeof(Particle) == sizeof(::Particle) && sizeof(ParticleWords) == sizeof(::Words));
static_assert(offsetof(Particle, tint) == offsetof(::Particle, tint) && offsetof(Particle, vtot) == offsetof(::Particle, shown_speed));
static_assert(sizeof(ParticlePlay) == sizeof(::Play) && offsetof(ParticlePlay, time) == offsetof(::Play, time));
static_assert(sizeof(ParticlePlayCounts) == 64 * 4 && sizeof(ParticlePlayWords) == sizeof(::PlayState) && offsetof(ParticlePlayWords, emitting) == offsetof(::PlayState, emitting));
static_assert(sizeof(ParticleTrail) == 39 * 4 && sizeof(TrailWithoutParticle) == 6 * 4 && sizeof(TrailWithoutParticleWords) == 3 * 4);
static_assert(sizeof(ParticleStart) == 12 * 4 && sizeof(ParticleStartWords) == 4 * 4);
static_assert(sizeof(ParticleMeshes::Corner) == sizeof(::Shaped) && offsetof(ParticleMeshes::Corner, uv) == offsetof(::Shaped, u));
static_assert(sizeof(ParticleCorner) == sizeof(::Drawn) && offsetof(ParticleCorner, graphData) == offsetof(::Drawn, inputs));
static_assert(sizeof(ParticleView) == 34 * 4 && sizeof(ParticleLive) == 5 * 4 && sizeof(ParticleNow) == 5 * 4);
static_assert(offsetof(Particle, birthNumber) == (kProgramFields - 1) * 4);

template <class T> fl_arr_f32 numbers(const T* rows, size_t count) {
    return {const_cast<float*>(reinterpret_cast<const float*>(rows)), int64_t(count * (sizeof(T) / 4))};
}
template <class T> fl_arr_int whole(const T* rows, size_t count) {
    return {const_cast<int32_t*>(reinterpret_cast<const int32_t*>(rows)), int64_t(count * (sizeof(T) / 4))};
}
template <class Row> struct RowsOf;
template <> struct RowsOf<Emitter> { using type = fl_arr_Emitter; };
template <> struct RowsOf<::Particle> { using type = fl_arr_Particle; };
template <> struct RowsOf<Key> { using type = fl_arr_Key; };
template <> struct RowsOf<Words> { using type = fl_arr_Words; };
template <> struct RowsOf<PlayState> { using type = fl_arr_PlayState; };
template <> struct RowsOf<Drawn> { using type = fl_arr_Drawn; };
template <> struct RowsOf<Play> { using type = fl_arr_Play; };
template <> struct RowsOf<Shaped> { using type = fl_arr_Shaped; };
template <class Row> typename RowsOf<Row>::type rows(const void* first, size_t count) {
    return {static_cast<Row*>(const_cast<void*>(first)), int64_t(count)};
}
template <class T, class D> void grow(std::unique_ptr<T[], D>& rows, size_t used, size_t room) {
    // As C memory: the constructors of T would touch all of it.
    static_assert(std::is_trivially_copyable_v<T> && std::is_trivially_destructible_v<T>);
    auto* more = static_cast<T*>(std::malloc(room * sizeof(T)));
    if (!more) throw std::bad_alloc();
    if (used) std::memcpy(static_cast<void*>(more), rows.get(), used * sizeof(T));
    rows.reset(more);
}

} // namespace

float3 upright(float3 up, float3 v) {
    const detail::SmallMemory memory;
    const auto r = nemi_fdg_fx_upright({up.x, up.y, up.z}, {v.x, v.y, v.z});
    return {r.x, r.y, r.z};
}

std::string particleProgramFault(const std::string& json) {
    const detail::ThreadMemory memory;
    return detail::text(nemi_fdg_fx_program_fault(detail::given(json)));
}

std::vector<float> particleProgram(const std::string& json) {
    const detail::ThreadMemory memory;
    return detail::copiedAs<float>(nemi_fdg_fx_program(detail::given(json)));
}

std::string particleProgramCardFault(const std::string& json, bool birthRandom) {
    const detail::ThreadMemory memory;
    return detail::text(nemi_fdg_fx_program_card(detail::given(json), birthRandom));
}

bool isProgramField(std::string_view name) {
    const detail::ThreadMemory memory;
    return nemi_fdg_fx_program_field(detail::given(name));
}

bool runParticleProgram(const std::vector<float>& program, ParticleStage stage, std::array<float, kProgramFields>& fields) {
    if (program.empty()) return true;
    const detail::SmallMemory memory;
    std::array<float, 128> stack;
    return nemi_fdg_fx_program_run(detail::view(program), int(stage), detail::view(fields), detail::view(stack));
}

ParticleMesh particleMesh(const std::vector<float3>& places, const std::vector<float3>& normals, const std::vector<uint32_t>& corners) {
    ParticleMesh out;
    const bool given = normals.size() == places.size();
    out.normals = given ? normals : std::vector<float3>(places.size());
    out.areas.resize(corners.size() / 3);
    const detail::ThreadMemory memory;
    out.radius = nemi_fdg_fx_mesh(numbers(places.data(), places.size()), detail::view(corners), numbers(out.normals.data(), out.normals.size()),
                                  detail::view(out.areas), given);
    return out;
}

void Particles::define(int effect, const fx::EffectDef& def, const std::vector<ParticleForm>& forms) {
    std::vector<float> places, normals, areas, radii;
    std::vector<uint32_t> corners;
    std::vector<int32_t> sizes, batches, inputs, meshes, counts;
    std::vector<float> pictures, frames;
    std::vector<std::string> programs;
    for (const auto& form : forms) {
        programs.push_back(form.program);
        const ParticleLook& look = form.look;
        batches.push_back(look.picture.batch);
        const auto picture = [&](const ParticlePicture& p) { pictures.insert(pictures.end(), {p.u0, p.v0, p.u1, p.v1, float(p.batch)}); };
        picture(look.picture);
        picture(look.trail);
        for (const auto& sprite : look.sprites) picture(sprite);
        counts.insert(counts.end(), {int32_t(look.sprites.size()) + 2, int32_t(look.meshes.size())});
        frames.insert(frames.end(), look.frame.begin(), look.frame.end());
        inputs.insert(inputs.end(), look.inputs.begin(), look.inputs.end());
        meshes.insert(meshes.end(), look.meshes.begin(), look.meshes.end());
        radii.push_back(form.meshRadius);
        sizes.push_back(form.places ? int32_t(form.places->size()) : 0);
        sizes.push_back(form.places ? int32_t(form.corners->size()) : 0);
        if (!form.places) continue;
        for (const auto& p : *form.places) places.insert(places.end(), {p.x, p.y, p.z});
        for (const auto& n : *form.normals) normals.insert(normals.end(), {n.x, n.y, n.z});
        areas.insert(areas.end(), form.areas->begin(), form.areas->end());
        corners.insert(corners.end(), form.corners->begin(), form.corners->end());
    }
    auto bytes = effectBytes(def);
    const detail::ThreadMemory memory;
    detail::GivenTexts texts(programs);
    drop(effect);
    if (size_t(effect) >= effects_.size()) effects_.resize(size_t(effect) + 1);
    std::vector<Emitter> rows(forms.size());
    const auto table = nemi_fdg_fx_table({rows.data(), int64_t(rows.size())}, int32_t(table_.size()), {bytes.data(), int64_t(bytes.size())}, texts,
                                         whole(batches.data(), batches.size()), detail::view(radii), detail::view(pictures), detail::view(frames), whole(inputs.data(), inputs.size()), whole(meshes.data(), meshes.size()), whole(counts.data(), counts.size()), whole(sizes.data(), sizes.size()), detail::view(places),
                                         detail::view(normals), detail::view(areas), detail::view(corners));
    effects_[size_t(effect)] = {int32_t(table_.size()), int32_t(emitters_.size() / sizeof(Emitter)), int32_t(rows.size()), int32_t(table.len)};
    table_.insert(table_.end(), table.ptr, table.ptr + table.len);
    const auto added = std::as_bytes(std::span(rows));
    emitters_.insert(emitters_.end(), added.begin(), added.end());
    place();
}

// Takes an effect out; what stands behind it moves.
void Particles::drop(int effect) {
    if (size_t(effect) >= effects_.size() || effects_[size_t(effect)].table < 0) return;
    const Place gone = std::exchange(effects_[size_t(effect)], {});
    table_.erase(table_.begin() + gone.table, table_.begin() + gone.table + gone.numbers);
    const auto from = emitters_.begin() + int64_t(gone.emitter) * int64_t(sizeof(Emitter));
    emitters_.erase(from, from + int64_t(gone.emitters) * int64_t(sizeof(Emitter)));
    for (Place& p : effects_) {
        if (p.table <= gone.table) continue;
        p.table -= gone.numbers;
        p.emitter -= gone.emitters;
        for (int32_t k = 0; k < p.emitters; ++k) reinterpret_cast<Emitter*>(emitters_.data())[p.emitter + k].base -= gone.numbers;
    }
}

void Particles::place() {
    places_.clear();
    for (const Place& p : effects_) places_.insert(places_.end(), {p.table, p.emitter, p.emitters});
}

void Particles::forget() {
    table_.clear();
    emitters_.clear();
    effects_.clear();
    places_.clear();
}

bool Particles::endless(int effect) const { return table_[size_t(effects_[size_t(effect)].table) + 1] != 0; }
float Particles::emitEnd(int effect) const { return table_[size_t(effects_[size_t(effect)].table) + 2]; }
float Particles::reach(int effect) const { return table_[size_t(effects_[size_t(effect)].table) + 3]; }

void Particles::reserve(int most) {
    s_.most = most;
    if (most <= room_) return;
    // A trail can outlive its particle, so there are more of them. One that finds no room is left out.
    const auto trails = size_t(most) * 2 + 256;
    grow(p_, size_t(s_.particles), size_t(most));
    grow(q_, size_t(s_.particles), size_t(most));
    grow(trails_, size_t(s_.trails), trails);
    grow(freeTrails_, size_t(s_.freeTrails), trails);
    grow(orphans_, size_t(s_.orphans), trails);
    grow(orphanWords_, size_t(s_.orphans), trails);
    room_ = most;
    s_.trailRoom = s_.orphanRoom = int32_t(trails);
    starts_.resize(kMostStarts);
    startWords_.resize(kMostStarts);
}

int Particles::find(uint32_t handle) const {
    const int slot = int(handle & 0xffff) - 1;
    if (slot < 0 || slot >= s_.slots) return -1;
    const auto& w = playWords_[size_t(slot)];
    return w.used && uint32_t(w.gen) == handle >> 16 ? slot : -1;
}

int Particles::newPlay() {
    int slot;
    if (s_.freeSlots > 0) slot = freePlays_[size_t(--s_.freeSlots)];
    else if (s_.slots < kMostPlays) {
        slot = s_.slots++;
        plays_.emplace_back();
        playCounts_.emplace_back();
        playWords_.emplace_back();
        freePlays_.push_back(0);
    } else return -1;
    auto& w = playWords_[size_t(slot)];
    const int32_t gen = w.gen == 0xffff ? 1 : w.gen + 1;
    plays_[size_t(slot)] = {};
    playCounts_[size_t(slot)] = {};
    w = {};
    w.gen = gen;
    w.used = true;
    return slot;
}

void Particles::add(const Particle& p, ParticleWords w) {
    if (s_.particles >= room_) return;
    w.uid = ++s_.lastUid;
    p_[size_t(s_.particles)] = p;
    q_[size_t(s_.particles)] = w;
    ++s_.particles;
}

bool Particles::answer(int question) {
    float* a = asked_.data();
    const float3 p{a[0], a[1], a[2]};
    switch (question) {
    case 0: a[0] = ground(p.x, p.y); return true;
    case 1: {
        const float3 u = up(p);
        a[0] = u.x; a[1] = u.y; a[2] = u.z;
        return true;
    }
    case 2: a[0] = altitude(p); return true;
    default: {
        Contact c{};
        if (!scene(p, {a[3], a[4], a[5]}, a[6], c)) return false;
        a[0] = c.normal.x; a[1] = c.normal.y; a[2] = c.normal.z; a[3] = c.fraction; a[4] = c.penetration;
        return true;
    }
    }
}

// Calls `call` with the questions that Fledge may ask, and takes the clock and the wind to it.
template <class F> void Particles::asking(F&& call) {
    s_.curved = (up ? 1 : 0) | (altitude ? 2 : 0) | (ground ? 4 : 0) | (scene ? 8 : 0);
    std::array<float, 4> r{clock, wind.x, wind.y, wind.z};
    // An exception must not cross Fledge: the first one waits until the call is over, and the questions after it get no answer.
    struct Asking { Particles* self; std::exception_ptr fault; } asking{this, {}};
    const fl_fn_int__bool ask{[](void* to, int32_t question) {
        auto& from = *static_cast<Asking*>(to);
        if (from.fault) return false;
        try { return from.self->answer(question); }
        catch (...) { from.fault = std::current_exception(); return false; }
    }, &asking};
    call(detail::view(r), ask);
    clock = r[0];
    if (asking.fault) std::rethrow_exception(asking.fault);
}

void Particles::run(int task, int id, float a, float b, float c) {
    const auto room = size_t(room_), trails = size_t(s_.trailRoom);
    asking([&](fl_arr_f32 r, fl_fn_int__bool ask) {
        const detail::SmallMemory memory;
        nemi_fdg_fx_particles(detail::view(table_), rows<Key>(table_.data(), table_.size() / 2), whole(places_.data(), places_.size()), rows<Emitter>(emitters_.data(), emitters_.size() / sizeof(Emitter)),
                              rows<::Particle>(p_.get(), room), numbers(p_.get(), room), rows<Words>(q_.get(), room), rows<Play>(plays_.data(), plays_.size()),
                              numbers(playCounts_.data(), playCounts_.size()), rows<PlayState>(playWords_.data(), playWords_.size()), whole(freePlays_.data(), freePlays_.size()),
                              numbers(trails_.get(), trails), whole(freeTrails_.get(), trails), numbers(orphans_.get(), trails), whole(orphanWords_.get(), trails),
                              numbers(starts_.data(), starts_.size()), whole(startWords_.data(), startWords_.size()), whole(&s_, 1), r,
                              detail::view(asked_), detail::view(stack_), ask, task, id, a, b, c);
    });
}

void ParticleMeshes::add(const std::vector<float3>& places, const std::vector<float3>& normals, const std::vector<render::float2>& picture,
                         const std::vector<uint32_t>& triangles, float radius) {
    const auto first = int32_t(points.size());
    for (size_t i = 0; i < places.size(); ++i)
        points.push_back({places[i], normals[i], picture[i]});
    parts.insert(parts.end(), {int32_t(corners.size()), int32_t(triangles.size())});
    for (const uint32_t c : triangles) corners.push_back(first + int32_t(c));
    radii.push_back(radius);
}

void Particles::draw(const ParticleView& view, bool farFirst, const std::vector<ParticleLive>& live, const ParticleMeshes& meshes, ParticleDrawing& out) {
    const auto room = size_t(room_), trails = size_t(s_.trailRoom);
    out.runs.clear();
    out.used = 0;
    asking([&](fl_arr_f32 r, fl_fn_int__bool ask) {
        std::array<float, 5> stats{};
        for (int turn = 0; turn < 2; ++turn) {   // the second one if there was not enough room
            const detail::ThreadMemory memory;
            const auto runs = nemi_fdg_fx_draw(detail::view(table_), rows<Key>(table_.data(), table_.size() / 2), whole(places_.data(), places_.size()),
                rows<Emitter>(emitters_.data(), emitters_.size() / sizeof(Emitter)), rows<::Particle>(p_.get(), room), numbers(p_.get(), room), rows<Words>(q_.get(), room),
                rows<Play>(plays_.data(), plays_.size()), rows<PlayState>(playWords_.data(), playWords_.size()), numbers(trails_.get(), trails),
                numbers(orphans_.get(), trails), whole(orphanWords_.get(), trails), whole(&s_, 1), r, detail::view(asked_), ask, numbers(&view, 1), farFirst,
                numbers(live.data(), live.size()), rows<Shaped>(meshes.points.data(), meshes.points.size()), whole(meshes.corners.data(), meshes.corners.size()), whole(meshes.parts.data(), meshes.parts.size()), detail::view(meshes.radii),
                rows<Drawn>(out.corners.data(), out.corners.size()), detail::view(stats));
            if (size_t(stats[4]) > out.corners.size()) {
                out.corners.resize(size_t(stats[4]) + size_t(stats[4]) / 2);
                continue;
            }
            for (int64_t i = 0; i < runs.len; ++i) {
                out.runs.push_back({runs.ptr[i].batch, runs.ptr[i].first, runs.ptr[i].count, runs.ptr[i].mesh});
                out.used = size_t(runs.ptr[i].first + runs.ptr[i].count);
            }
            break;
        }
        out.records = int(stats[0]);
        out.trailParts = int(stats[1]);
        out.meshCorners = int(stats[2]);
        out.filled = stats[3];
    });
}

std::vector<ParticleLight> Particles::lights(int most) const {
    const detail::ThreadMemory memory;
    const auto found = nemi_fdg_fx_lights(detail::view(table_), rows<Key>(table_.data(), table_.size() / 2), whole(places_.data(), places_.size()),
        rows<Emitter>(emitters_.data(), emitters_.size() / sizeof(Emitter)), rows<::Particle>(p_.get(), size_t(room_)), rows<Words>(q_.get(), size_t(room_)), whole(&s_, 1), most);
    std::vector<ParticleLight> out;
    for (int64_t i = 0; i < found.len; ++i) {
        const Light& l = found.ptr[i];
        out.push_back({{l.place.x, l.place.y, l.place.z}, {l.colour.x, l.colour.y, l.colour.z}, l.radius, l.strength, uint32_t(l.uid)});
    }
    return out;
}

std::vector<ParticleNow> Particles::looks() const {
    std::vector<ParticleNow> out(size_t(s_.particles));
    const detail::ThreadMemory memory;
    nemi_fdg_fx_looks(detail::view(table_), rows<Key>(table_.data(), table_.size() / 2), whole(places_.data(), places_.size()),
        rows<Emitter>(emitters_.data(), emitters_.size() / sizeof(Emitter)), rows<::Particle>(p_.get(), size_t(room_)), rows<Words>(q_.get(), size_t(room_)), whole(&s_, 1),
        numbers(out.data(), out.size()));
    return out;
}

void Particles::update(float dt, float share) { run(0, 0, dt, share); }
void Particles::warm(int slot, float seconds, float dt, float share) { run(1, slot, seconds, dt, share); }
void Particles::endPlay(uint32_t handle) { run(2, int(handle)); }
void Particles::endEffect(int effect) { run(3, effect); }
void Particles::endDownTo(int most) { if (s_.particles > most) run(4, most); }
void Particles::callManual(uint32_t handle) { run(5, int(handle)); }

void Particles::clear() {
    s_.particles = s_.trails = s_.freeTrails = s_.orphans = s_.waiting = 0;
    s_.freeSlots = 0;
    for (int i = 0; i < s_.slots; ++i) {
        playWords_[size_t(i)].used = false;
        freePlays_[size_t(s_.freeSlots++)] = i;
    }
}

void Particles::seed(uint32_t seed) {
    s_.random = seed ? seed : State{}.random;   // zero would stay zero
    s_.lastUid = 0;
}

std::vector<std::pair<ParticleStart, ParticleStartWords>> Particles::takeStarts() {
    std::vector<std::pair<ParticleStart, ParticleStartWords>> out;
    const int count = std::exchange(s_.waiting, 0);
    for (size_t i = 0; i < size_t(count); ++i) out.emplace_back(starts_[i], startWords_[i]);
    return out;
}

float Particles::chance() {
    uint32_t& x = s_.random;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return float(x >> 8) * (1.0f / 16777216.0f);
}

} // namespace nemi::fledge
