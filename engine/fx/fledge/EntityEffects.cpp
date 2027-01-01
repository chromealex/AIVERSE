// The C++ side of engine/fledge/fx_entities.fdg: names, the processor's effects and the queue for the graphics card.
#include "EmitterRows.h"
#include "engine/fledge/AskDoor.h"
#include "engine/fx/SpectraFxEntityEffects.h"
#include <new>

namespace nemi::fx {
using namespace fledge::detail;

namespace {
// The questions ASK_ of fx_entities.fdg in their order.
enum EntityAsk { EntityAsk_SAY, EntityAsk_NAME, EntityAsk_KIND, EntityAsk_ROUTE, EntityAsk_CUE, EntityAsk_PLAY, EntityAsk_MOVE, EntityAsk_END, EntityAsk_BINDING };
enum EntityKind { EntityKind_GPU = 1, EntityKind_CPU, EntityKind_NOWHERE };
constexpr int kRules = 11; // of its numbers
render::float3 vec(const float* v) { return {v[0], v[1], v[2]}; }
} // namespace

struct SpectraFxEntityTable::State {
    State() {
        if (!memory) throw std::bad_alloc();
        const rows::Inside inside(memory);
        effects = nemi_fdg_fx_entities(&host);
        now = reinterpret_cast<int64_t*>(effects.fn(effects.ctx, EntityDo_FACTS, 0, 0, nullptr, nullptr, 0));
    }
    ~State() { nemi_fdg_memory_free(memory); }

    int64_t call(int what, int64_t a = 0, int64_t b = 0, const void* at = nullptr, std::string_view text = {}) {
        const rows::Inside inside(memory);
        return effects.fn(effects.ctx, EntityDo(what), a, b, const_cast<void*>(at), const_cast<char*>(text.data()), int32_t(text.size()));
    }
    // What the operation says.
    std::vector<std::string> told(int what, int64_t a = 0, const void* at = nullptr, std::string_view text = {}) {
        said.clear();
        call(what, a, 0, at, text);
        return std::move(said);
    }
    bool read(int what, const Json& json, std::string_view names, std::string* error) {
        const std::string bytes = json.dump(-1);
        const auto wrong = told(what, int64_t(bytes.size()), bytes.data(), names);
        if (!wrong.empty() && error) *error = wrong.front();
        return wrong.empty();
    }

    static int64_t answer(fledge::AskDoor* door, int32_t what, int64_t a, int64_t b, const fledge::AskDoor::More* more) {
        return static_cast<State*>(door->self)->of(what, a, b, *more);
    }
    int64_t of(int32_t what, int64_t a, int64_t b, const fledge::AskDoor::More& more) {
        const auto* v = static_cast<const float*>(more.data);
        switch (what) {
            case EntityAsk_SAY: return said.emplace_back(more.text[0]), 0;
            case EntityAsk_NAME:
                if (names.size() <= size_t(a)) names.resize(size_t(a) + 1);
                return names[size_t(a)] = more.text[0], 0;
            case EntityAsk_KIND: {
                const auto& name = names[size_t(a)];
                if (backend->isGpuAsset && backend->routeGpu && backend->isGpuAsset(name)) return EntityKind_GPU;
                return backend->cpu && backend->cpu->effect(name) >= 0 ? EntityKind_CPU : EntityKind_NOWHERE;
            }
            case EntityAsk_ROUTE: return backend->routeGpu(uint32_t(a), names[uint32_t(b)], std::bit_cast<float>(uint32_t(uint64_t(b) >> 32))), 0;
            case EntityAsk_CUE: {
                SpectraFxCue cue;
                cue.id = uint32_t(a >> 8);
                cue.action = SpectraFxCue::Action(a & 255);
                cue.key = uint64_t(b);
                cue.position = vec(v);
                cue.direction = vec(v + 3);
                cue.scale = v[6];
                return queue->push_back(cue), 0;
            }
            case EntityAsk_PLAY: return backend->cpu->play(names[size_t(a)], vec(v), vec(v + 3), v[6]).id;
            case EntityAsk_MOVE: return backend->cpu->move({uint32_t(a)}, vec(v), vec(v + 3)), 0;
            case EntityAsk_END:
                if (b) backend->cpu->kill({uint32_t(a)});
                else backend->cpu->stop({uint32_t(a)});
                return 0;
            case EntityAsk_BINDING: {
                SpectraFxEffectRef ref{said.back(), vec(v), v[3], SpectraFxEffectRef::When(int(v[6])), v[4], SpectraFxEffectRef::Axis(int(v[7])), v[8] != 0, v[5]};
                if (a) shown->on[said[said.size() - 2]] = std::move(ref);
                else shown->attach.push_back(std::move(ref));
                return 0;
            }
        }
        return 0;
    }

    fledge::AskDoor host{&answer, nullptr, this};
    fl_memory* memory = nemi_fdg_memory_new(0);
    decltype(nemi_fdg_fx_entities({})) effects{};
    int64_t* now = nullptr;
    std::vector<std::string> names; // of effects
    std::vector<std::string> said;
    Resolved* shown = nullptr;
    // Of who plays with this table
    SpectraFxEntityEffects::Backend* backend = nullptr;
    std::vector<SpectraFxCue>* queue = nullptr;
};

SpectraFxEntityTable::SpectraFxEntityTable() : state_(std::make_unique<State>()) {}
SpectraFxEntityTable::~SpectraFxEntityTable() = default;
SpectraFxEntityTable::SpectraFxEntityTable(SpectraFxEntityTable&&) noexcept = default;
SpectraFxEntityTable& SpectraFxEntityTable::operator=(SpectraFxEntityTable&&) noexcept = default;

bool SpectraFxEntityTable::read(const Json& block, std::string* error) { return state_->read(EntityDo_READ, block, {}, error); }
bool SpectraFxEntityTable::readInline(const Json& list, const std::string& prefix, const char* idKey, std::string* error) {
    return state_->read(EntityDo_READ_LIST, list, prefix + '\n' + idKey, error);
}
size_t SpectraFxEntityTable::size() const { return size_t(state_->now[kRules]); }
std::vector<std::string> SpectraFxEntityTable::effectNames() const { return state_->told(EntityDo_NAMES); }
int SpectraFxEntityTable::resolve(const std::vector<std::string>& selectors) {
    std::string key;
    for (const auto& s : selectors) (key += s) += '\n';
    return int(state_->call(EntityDo_RESOLVE, 0, 0, nullptr, key));
}
SpectraFxEntityTable::Resolved SpectraFxEntityTable::resolved(int index) const {
    Resolved out;
    state_->shown = &out;
    state_->told(EntityDo_SHOW_BINDINGS, index);
    return out;
}

int64_t SpectraFxEntityEffects::call(int what, int64_t a, int64_t b, const void* at, std::string_view text) const {
    return table_.state_->call(what, a, b, at, text);
}
void SpectraFxEntityEffects::configure(SpectraFxEntityTable table, Backend backend, bool liveEdit) {
    reset(!liveEdit);
    const auto old = std::exchange(table_, std::move(table));
    backend_ = std::move(backend);
    table_.state_->backend = &backend_;
    table_.state_->queue = &pendingGpu_;
    call(EntityDo_CONFIGURE, liveEdit, backend_.cpu != nullptr, old.state_->now);
}
bool SpectraFxEntityEffects::enabled() const { return !table_.empty() && backend_.cpu; }

void SpectraFxEntityEffects::beginFrame(float dt) { call(EntityDo_BEGIN, rows::bits(dt)); }
void SpectraFxEntityEffects::entity(uint64_t id, int rule, const Pose& pose, bool alive, float health) {
    const float at[7] = {pose.position.x, pose.position.y, pose.position.z, pose.forward.x, pose.forward.y, pose.forward.z, health};
    call(EntityDo_SHOW, int64_t(id), int64_t(alive) << 32 | uint32_t(std::max(rule, -1) + 1), at);
}
void SpectraFxEntityEffects::cue(uint64_t id, std::string_view name, const Pose& pose) { call(EntityDo_CUE, int64_t(id), 0, &pose, name); }
void SpectraFxEntityEffects::cue(uint64_t id, std::string_view name) { call(EntityDo_CUE, int64_t(id), 0, nullptr, name); }
bool SpectraFxEntityEffects::pose(uint64_t id, Pose& out) const {
    static_assert(sizeof(Pose) == 6 * sizeof(float));
    return call(EntityDo_POSE, int64_t(id), 0, &out);
}
void SpectraFxEntityEffects::cueAt(int rule, std::string_view name, const Pose& pose) { call(EntityDo_CUE_AT, rule, 0, &pose, name); }
void SpectraFxEntityEffects::endFrame() { call(EntityDo_END); }
void SpectraFxEntityEffects::reset(bool killParticles) { call(EntityDo_RESET, killParticles); }
const SpectraFxEntityEffects::Stats& SpectraFxEntityEffects::stats() const {
    static_assert(sizeof(Stats) == 11 * sizeof(int64_t));
    return reinterpret_cast<const Stats&>(*table_.state_->now);
}
bool SpectraFxEntityEffects::tracked(uint64_t id) const { return call(EntityDo_KNOWS, int64_t(id)); }

} // namespace nemi::fx
