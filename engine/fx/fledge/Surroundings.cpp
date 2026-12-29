// The C++ side of engine/fledge/fx_surroundings.fdg and fx_inbox.fdg: signals that wait, and questions about the world of a game.
#include "engine/fledge/Call.h"
#include "engine/fx/SpectraFxAccelerationFields.h"
#include "engine/fx/SpectraFxCueInbox.h"
#include "engine/fx/SpectraTerrainCollision.h"
#include <algorithm>
#include <limits>
#include <new>

namespace nemi::fx {
using namespace fledge::detail;

namespace {
// The generated header may name the types otherwise when another module gets one with the same name.
template<class F> struct Given;
template<class R, class A, class B, class C> struct Given<R (*)(A, B, C)> {
    using Second = B;
    using Third = C;
};
template<class F> struct Says;
template<class R, class... A> struct Says<R (*)(A...)> { using Type = R; };
template<class F> using Said = typename Says<decltype(F::fn)>::Type; // of a function that Fledge calls
using Question = Given<decltype(&nemi_fdg_fx_first_hit)>::Second;
using Answer = Said<Given<decltype(&nemi_fdg_fx_first_hit)>::Third>;
using Below = Said<Given<decltype(&nemi_fdg_fx_hit_ground)>::Third>;
using Blown = Said<Given<decltype(&nemi_fdg_fx_push_at)>::Third>;
using Point = decltype(Answer::normal);
constexpr float kNowhere = std::numeric_limits<float>::quiet_NaN();
Point point(render::float3 p) { return {p.x, p.y, p.z}; }
render::float3 vec(const Point& p) { return {p.x, p.y, p.z}; }

Question way(const SceneCollisionQuery& q) { return {point(q.from), point(q.to), q.radius}; }
bool give(const Answer& h, SceneCollisionHit& out) {
    if (h.is_there) out = {h.fraction, h.depth, vec(h.normal), 0};
    return h.is_there;
}
} // namespace

bool SceneCollisionRegistry::bind(uint64_t id, Sweep sweep) {
    if (!id || !sweep) return false;
    const auto at = std::ranges::lower_bound(providers_, id, {}, &Provider::id);
    if (at != providers_.end() && at->id == id) {
        at->sweep = std::move(sweep);
        return true;
    }
    if (providers_.size() >= kMaxProviders) return false;
    providers_.insert(at, {id, std::move(sweep)});
    return true;
}

bool SceneCollisionRegistry::sweep(const SceneCollisionQuery& q, SceneCollisionHit& result, SceneCollisionStats& stats) const {
    struct Asked {
        const SceneCollisionQuery& q;
        const std::vector<Provider>& all;
    } asked{q, providers_};
    const OutsideMemory memory;
    const auto r = nemi_fdg_fx_first_hit(int32_t(providers_.size()), way(q), {[](void* self, int32_t i) -> Answer {
        const auto& a = *static_cast<const Asked*>(self);
        SceneCollisionHit h;
        const bool there = a.all[size_t(i)].sweep(a.q, h);
        return {h.fraction, h.penetration, point(h.normal), there};
    }, &asked});
    stats.invalid += uint32_t(r.invalid);
    if (!give(r.hit, result)) return false;
    result.provider = providers_[size_t(r.who)].id;
    return true;
}

SceneCollisionRegistry::Sweep makeSceneSdfSweep(SceneSignedDistance field, float epsilon) {
    if (!field || !nemi_fdg_fx_is_reach(epsilon)) return {};
    return [field = std::move(field), epsilon](const SceneCollisionQuery& q, SceneCollisionHit& out) {
        const OutsideMemory memory;
        return give(nemi_fdg_fx_hit_distances(way(q), epsilon, {[](void* self, Point p) {
            float d = 0;
            return (*static_cast<const SceneSignedDistance*>(self))(vec(p), d) ? d : kNowhere;
        }, const_cast<SceneSignedDistance*>(&field)}), out);
    };
}

SceneCollisionRegistry::Sweep makeTerrainSweep(TerrainCollisionSampler sampler, float stepMetres) {
    if (!sampler || !nemi_fdg_fx_is_step(stepMetres)) return {};
    return [sampler = std::move(sampler), stepMetres](const SceneCollisionQuery& q, SceneCollisionHit& out) {
        const OutsideMemory memory;
        return give(nemi_fdg_fx_hit_ground(way(q), stepMetres, {[](void* self, Point p) -> Below {
            TerrainCollisionSample s;
            const bool there = (*static_cast<const TerrainCollisionSampler*>(self))(vec(p), s);
            return {s.clearance, point(s.up), there};
        }, const_cast<TerrainCollisionSampler*>(&sampler)}), out);
    };
}

bool SpectraFxAccelerationFields::bind(uint64_t id, float weight, Sampler callback) {
    if (!callback || !nemi_fdg_fx_is_field(int64_t(id), weight)) return false;
    auto at = std::ranges::find(entries_, id, &Entry::id);
    if (at == entries_.end()) {
        if (entries_.size() >= kMaxProviders) return false;
        at = entries_.insert(at, Entry{id, weight, {}});
    }
    at->weight = weight;
    at->sample = std::move(callback);
    return true;
}

bool SpectraFxAccelerationFields::evaluate(Point position, Point& out, Stats* stats) const {
    struct Asked {
        const std::vector<Entry>& all;
        Point at;
    } asked{entries_, position};
    float weights[kMaxProviders];
    for (size_t i = 0; i < entries_.size(); ++i) weights[i] = entries_[i].weight;
    const OutsideMemory memory;
    const auto r = nemi_fdg_fx_push_at(point(position), {weights, int64_t(entries_.size())}, {[](void* self, int32_t i) -> Blown {
        const auto& a = *static_cast<const Asked*>(self);
        Point v{};
        const bool there = a.all[size_t(i)].sample(a.at, v);
        return {point(v), there};
    }, &asked});
    out = vec(r.sum);
    if (stats) *stats = {uint32_t(r.consulted), uint32_t(r.accepted), uint32_t(r.outside), uint32_t(r.invalid)};
    return r.accepted != 0;
}

namespace {
struct Row { // of fx_inbox.fdg
    explicit Row(const SpectraFxCue& c)
        : key(c.key), id(c.id), action(int32_t(c.action)), scale(c.scale), position(c.position), direction(c.direction), tint(c.tint) {}
    Row() = default;
    SpectraFxCue cue() const { return {uint32_t(id), SpectraFxCue::Action(action), key, position, direction, scale, tint}; }
    uint64_t key = 0, id = 0;
    int32_t action = 0;
    float scale = 1;
    float3 position, direction;
    float4 tint;
};
static_assert(sizeof(Row) == 64);

std::vector<SpectraFxCue> cues(const std::vector<Row>& rows, int64_t count) {
    std::vector<SpectraFxCue> out;
    out.reserve(size_t(count));
    for (int64_t i = 0; i < count; ++i) out.push_back(rows[size_t(i)].cue());
    return out;
}
} // namespace

struct SpectraFxCueInbox::State {
    explicit State(size_t most) {
        if (!memory) throw std::bad_alloc();
        const InMemory inside(memory);
        inbox = nemi_fdg_fx_inbox(int32_t(most));
        facts = reinterpret_cast<const uint64_t*>(intptr_t(call(InboxDo_FACTS)));
    }
    ~State() { nemi_fdg_memory_free(memory); }
    int64_t call(int what, int64_t a = 0, int64_t b = 0, void* at = nullptr, const void* more = nullptr) {
        const InMemory inside(memory);
        return inbox.fn(inbox.ctx, what, a, b, at, const_cast<void*>(more));
    }
    fl_memory* memory = nemi_fdg_memory_new(0);
    decltype(nemi_fdg_fx_inbox(0)) inbox{};
    const uint64_t* facts = nullptr;
};

SpectraFxCueInbox::SpectraFxCueInbox(size_t capacity) : capacity_(std::clamp<size_t>(capacity, 1, 65536)), state_(std::make_unique<State>(capacity_)) {}
SpectraFxCueInbox::~SpectraFxCueInbox() = default;

uint64_t SpectraFxCueInbox::epoch() const { return state_->facts[0]; }
size_t SpectraFxCueInbox::pending() const { return size_t(state_->facts[1]); }

void SpectraFxCueInbox::count() {
    const uint64_t* n = state_->facts + 2;
    stats_ = {n[0], n[1], n[2], n[3], n[4], n[5], n[6], n[7], n[8], n[9], n[10], n[11], n[12], n[13]};
}

bool SpectraFxCueInbox::submit(const SpectraFxCue& cue, bool visibleToViewer, uint64_t expectedEpoch) {
    Row row(cue);
    const bool ok = state_->call(InboxDo_SUBMIT, visibleToViewer, int64_t(expectedEpoch), &row) != 0;
    count();
    return ok;
}

std::vector<SpectraFxCue> SpectraFxCueInbox::waiting() const {
    std::vector<Row> rows(pending());
    return cues(rows, state_->call(InboxDo_PEEK, 0, 0, rows.data()));
}

std::vector<SpectraFxCue> SpectraFxCueInbox::taken(size_t limit, const std::vector<double>* scores) {
    std::vector<Row> rows(std::min(limit, pending()));
    if (rows.empty()) return {};
    const auto out = cues(rows, state_->call(scores ? InboxDo_TAKE_BEST : InboxDo_TAKE, int64_t(rows.size()), 0, rows.data(), scores ? scores->data() : nullptr));
    count();
    return out;
}

void SpectraFxCueInbox::failed(size_t n) {
    state_->call(InboxDo_FAILED, int64_t(n));
    count();
}

void SpectraFxCueInbox::reset() {
    state_->call(InboxDo_CLEAR);
    count();
}

void SpectraFxCueInbox::resetStats() {
    state_->call(InboxDo_FORGET_COUNTS);
    count();
}

} // namespace nemi::fx
