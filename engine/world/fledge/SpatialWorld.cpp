// The C++ side of engine/fledge/world_solids.fdg.
#include "engine/mechanics/world/SpatialWorld.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <atomic>
#include <bit>
#include <mutex>
#include <new>
#include <type_traits>

namespace nemi::world {
namespace {
using fledge::detail::SmallMemory;
constexpr bool kWhole = std::is_same_v<Real, Fixed>;
using Number = std::conditional_t<kWhole, ::Fix, ::Float>;
static_assert(sizeof(Vec3) == 3 * sizeof(Number) && sizeof(Bounds) == 6 * sizeof(Number) && sizeof(Triangle) == 9 * sizeof(Number));

// For either number of the simulation.
[[maybe_unused]] auto open(int size, std::type_identity<::Fix>) { return nemi_fdg_world_solids(size); }
[[maybe_unused]] auto open(int size, std::type_identity<::Float>) { return nemi_fdg_world_solids_float(size); }
template <class... V> bool boxHit(fl_arr_Fix out, V... v) { return nemi_fdg_box_hit(v..., out); }
template <class... V> bool boxHit(fl_arr_Float out, V... v) { return nemi_fdg_box_hit_float(v..., out); }
[[maybe_unused]] bool faceFits(fl_arr_Fix v) { return nemi_fdg_face_fits(v); }
[[maybe_unused]] bool faceFits(fl_arr_Float v) { return nemi_fdg_face_fits_float(v); }
using Numbers = std::conditional_t<kWhole, fl_arr_Fix, fl_arr_Float>;
using Object = decltype(open(0, std::type_identity<Number>{}));

Number number(Real v) { return std::bit_cast<Number>(v); }
Real real(Number v) { return std::bit_cast<Real>(v); }

// Takes `count` numbers that nobody else gets, and gives the first.
uint64_t fresh(uint64_t count = 1) {
    static std::atomic<uint64_t> last{0};
    return last.fetch_add(count, std::memory_order_relaxed) + 1;
}

struct Asked {
    int64_t id = 0;
    uint64_t born = 0;
    Vec3 a{}, b{}, c{};
    void* at = nullptr;
    void* more = nullptr;
    size_t count = 0;
};

Hit hit(int64_t id, const Number (&out)[4]) {
    if (!id) return {};
    return {true, uint32_t(id), real(out[0]), {real(out[1]), real(out[2]), real(out[3])}};
}
} // namespace

struct SpatialWorld::State {
    explicit State(int cellSize) {
        if (!memory) throw std::bad_alloc();
        const Inside inside(memory);
        solids = open(cellSize, std::type_identity<Number>{});
    }
    ~State() { nemi_fdg_memory_free(memory); }
    State(const State&) = delete;
    State& operator=(const State&) = delete;

    int64_t call(SolidDo what, const Asked& q) const {
        return solids.fn(solids.ctx, what, q.id, q.born, number(q.a.x), number(q.a.y), number(q.a.z), number(q.b.x), number(q.b.y), number(q.b.z),
                         number(q.c.x), number(q.c.y), number(q.c.z), q.at, q.more, int32_t(q.count));
    }
    int64_t ask(SolidDo what, const Asked& q) const {
        const SmallMemory memory;
        return call(what, q);
    }
    int64_t change(SolidDo what, const Asked& q) {
        const Inside inside(memory);
        return call(what, q);
    }

    struct Inside {
        explicit Inside(fl_memory* m) : before(nemi_fdg_memory_use(m)) {}
        ~Inside() { nemi_fdg_memory_use(before); }
        Inside(const Inside&) = delete;
        Inside& operator=(const Inside&) = delete;
        fl_memory* before;
    };
    // All rows by id.
    struct Rows {
        std::vector<int64_t> ids;
        std::vector<uint64_t> born;
        std::vector<int32_t> face;
        std::vector<Real> sides, corners;
        void* places[5];
        explicit Rows(size_t n, bool whole)
            : ids(n), born(n), face(n), sides(n * 6), corners(whole ? n * 9 : 0), places{ids.data(), born.data(), face.data(), sides.data(), corners.data()} {}
    };

    fl_memory* memory = nemi_fdg_memory_new(0);
    Object solids{};
    // For loops over all, made when somebody asks.
    std::mutex making;
    std::atomic<uint64_t> rowsOf{0};
    std::vector<Colliders::value_type> rows;
};

SpatialWorld::SpatialWorld(int cellSize) : cellSize_(cellSize > 0 ? cellSize : 32) {}
SpatialWorld::~SpatialWorld() = default;
SpatialWorld::SpatialWorld(SpatialWorld&& other) noexcept = default;
SpatialWorld& SpatialWorld::operator=(SpatialWorld&& other) noexcept = default;

SpatialWorld::SpatialWorld(const SpatialWorld& other) : mutationVersion_(other.mutationVersion_), cellSize_(other.cellSize_) {
    const size_t n = other.colliders().size();
    if (!n) return;
    State::Rows rows(n, true);
    Asked q;
    q.at = rows.places;
    q.id = other.state_->ask(SolidDo_ALL, q);
    q.count = n;
    state().change(SolidDo_FILL, q);
}
SpatialWorld& SpatialWorld::operator=(const SpatialWorld& other) {
    if (this != &other) *this = SpatialWorld(other);
    return *this;
}

SpatialWorld::State& SpatialWorld::state() {
    if (!state_) state_ = std::make_unique<State>(cellSize_);
    return *state_;
}

bool SpatialWorld::add(Collider c) {
    const uint64_t born = fresh();
    if (!state().change(SolidDo_PUT, {c.id, born, c.bounds.min, c.bounds.max})) return false;
    mutationVersion_ = born;
    return true;
}
bool SpatialWorld::addTriangle(uint32_t id, Triangle t) {
    const uint64_t born = fresh();
    if (!state().change(SolidDo_FACE, {id, born, t.a, t.b, t.c})) return false;
    mutationVersion_ = born;
    return true;
}
void SpatialWorld::remove(uint32_t id) {
    if (state_ && state_->change(SolidDo_ERASE, {id})) mutationVersion_ = fresh();
}
void SpatialWorld::clear() {
    mutationVersion_ = fresh();
    state_.reset();
}
bool SpatialWorld::applyBoxBatch(const std::vector<BoxUpdate>& updates) {
    if (updates.empty()) return true;
    if (updates.size() > 4096) return false;
    std::vector<uint64_t> moves;
    std::vector<Bounds> to;
    moves.reserve(updates.size() * 2);
    to.reserve(updates.size());
    for (const auto& u : updates) {
        moves.push_back(u.id);
        moves.push_back(u.expectedGeneration);
        to.push_back(u.bounds);
    }
    Asked q;
    q.at = moves.data();
    q.more = to.data();
    q.count = updates.size();
    q.born = fresh(updates.size());
    if (!state().change(SolidDo_MOVE, q)) return false;
    mutationVersion_ = q.born + updates.size() - 1;
    return true;
}
bool SpatialWorld::publishCopyIfCurrent(SpatialWorld&& candidate, uint64_t expectedVersion) {
    if (this == &candidate || mutationVersion_ != expectedVersion || cellSize_ != candidate.cellSize_) return false;
    *this = std::move(candidate);
    mutationVersion_ = fresh();
    return true;
}

uint64_t SpatialWorld::colliderGeneration(uint32_t id) const noexcept { return state_ ? uint64_t(state_->ask(SolidDo_BORN, {id})) : 0; }
bool SpatialWorld::isBoxCollider(uint32_t id) const { return state_ && state_->ask(SolidDo_IS_BOX, {id}); }
bool SpatialWorld::look(uint32_t id, Collider& out) const {
    if (!state_) return false;
    Asked q{id};
    q.at = &out.bounds;
    out.generation = uint64_t(state_->ask(SolidDo_BOUNDS, q));
    out.id = id;
    return out.generation != 0;
}
std::vector<uint32_t> SpatialWorld::query(Bounds b) const {
    if (!state_) return {};
    uint32_t some[512];
    Asked q{0, 0, b.min, b.max};
    q.at = some;
    q.count = std::size(some);
    const auto n = size_t(state_->ask(SolidDo_QUERY, q));
    if (n <= std::size(some)) return {some, some + n};
    std::vector<uint32_t> all(n);
    q.at = all.data();
    q.count = n;
    state_->ask(SolidDo_QUERY, q);
    return all;
}
bool SpatialWorld::blocked(Bounds b) const { return state_ && state_->ask(SolidDo_BLOCKED, {0, 0, b.min, b.max}); }
Hit SpatialWorld::cast(Vec3 p, Vec3 delta, Vec3 half) const {
    if (!state_) return {};
    Number out[4];
    return hit(state_->ask(SolidDo_CAST, {0, 0, p, delta, half, out}), out);
}
Hit SpatialWorld::castCollider(uint32_t id, Vec3 p, Vec3 delta, Vec3 half) const {
    if (!state_) return {};
    Number out[4];
    return hit(state_->ask(SolidDo_CAST_ONE, {id, 0, p, delta, half, out}), out);
}

size_t SpatialWorld::Colliders::size() const { return world_->state_ ? size_t(world_->state_->ask(SolidDo_COUNT, {})) : 0; }
SpatialWorld::Colliders::iterator SpatialWorld::Colliders::lower_bound(uint32_t id) const {
    const auto& all = world_->rows();
    const auto at = std::lower_bound(all.begin(), all.end(), id, [](const value_type& row, uint32_t want) { return row.first < want; });
    return {&all, size_t(at - all.begin())};
}
const std::vector<SpatialWorld::Colliders::value_type>& SpatialWorld::rows() const {
    static const std::vector<Colliders::value_type> none;
    if (!state_) return none;
    auto& s = *state_;
    if (s.rowsOf.load(std::memory_order_acquire) == mutationVersion_) return s.rows;
    const std::lock_guard lock(s.making);
    if (s.rowsOf.load(std::memory_order_relaxed) == mutationVersion_) return s.rows;
    const size_t n = colliders().size();
    State::Rows from(n, false);
    Asked q;
    q.id = 1; // in the order of ids
    q.at = from.places;
    if (n) s.ask(SolidDo_ALL, q);
    s.rows.resize(n);
    for (size_t i = 0; i < n; ++i) {
        auto& [id, c] = s.rows[i];
        id = c.id = uint32_t(from.ids[i]);
        c.generation = from.born[i];
        std::memcpy(static_cast<void*>(&c.bounds), &from.sides[i * 6], sizeof c.bounds);
    }
    s.rowsOf.store(mutationVersion_, std::memory_order_release);
    return s.rows;
}

Cell SpatialWorld::cell(Vec3 p) const {
    const auto down = [size = int64_t(cellSize_) * kQ16One](Real v) {
        const int64_t steps = q16(v);
        return int32_t(steps / size - (steps % size < 0));
    };
    return {down(p.x), down(p.y), down(p.z)};
}
bool SpatialWorld::validTriangle(const Triangle& t) {
    const SmallMemory memory;
    return faceFits(Numbers{reinterpret_cast<Number*>(const_cast<Triangle*>(&t)), 9});
}
bool intersect(Vec3 start, Vec3 delta, const Bounds& b, Real& t, Vec3& normal) {
    const SmallMemory memory;
    Number out[4];
    if (!boxHit(Numbers{out, 4}, number(start.x), number(start.y), number(start.z), number(delta.x), number(delta.y), number(delta.z), number(b.min.x),
                number(b.min.y), number(b.min.z), number(b.max.x), number(b.max.y), number(b.max.z)))
        return false;
    t = real(out[0]);
    normal = {real(out[1]), real(out[2]), real(out[3])};
    return true;
}
bool overlaps(const Bounds& a, const Bounds& b) {
    return a.min.x <= b.max.x && a.max.x >= b.min.x && a.min.y <= b.max.y && a.max.y >= b.min.y && a.min.z <= b.max.z && a.max.z >= b.min.z;
}
Vec3 relativeTo(Vec3 p, Cell c, int size) {
    return p - Vec3{Real::fromInt(int64_t(c.x) * size), Real::fromInt(int64_t(c.y) * size), Real::fromInt(int64_t(c.z) * size)};
}

void Streamer::pump(size_t budget, const Load& load, const Unload& unload) {
    // Load first: a failed replacement must not destroy still-useful resident content.
    for (auto c : desired_)
        if (!resident_.contains(c) && budget) {
            --budget;
            if (load(c)) resident_.insert(c);
        }
    if (!ready()) return;
    for (auto it = resident_.begin(); it != resident_.end();) {
        if (desired_.contains(*it)) ++it;
        else {
            unload(*it);
            it = resident_.erase(it);
        }
    }
}
bool Streamer::ready() const { return std::ranges::all_of(desired_, [&](Cell c) { return resident_.contains(c); }); }
} // namespace nemi::world
