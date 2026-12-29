// The C++ side of engine/fledge/shatter.fdg, shatter_loads.fdg and shatter_fall.fdg: it lends them the columns of the World, and makes and removes
// entities as they say.
#include "engine/destruction/Destruction.h"
#include "engine/core/Columns.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cstring>
#include <utility>

namespace nemi::destruction {
namespace {
using namespace fledge::detail;
using fledge::entities;
using fledge::entity;
using fledge::flags;
using fledge::owners;
using fledge::slots;
#define BOTH(name) pick<Real>(nemi_fdg_shatter_##name, nemi_fdg_shatter_##name##_float)

#define SAME(A, B, a, b) static_assert(offsetof(A, a) == offsetof(::B, b))
static_assert(sizeof(Chunk) == sizeof(::ShatterChunk) && sizeof(Chunk) == 13 * sizeof(Real) && offsetof(Chunk, box) == 6 * sizeof(Real));
SAME(Chunk, ShatterChunk, parent, parent);
SAME(Chunk, ShatterChunk, level, level);
SAME(Chunk, ShatterChunk, dormant, dormant);
SAME(Chunk, ShatterChunk, anchored, anchored);
SAME(Chunk, ShatterChunk, health, health);
SAME(Chunk, ShatterChunk, armor, armor);
SAME(Chunk, ShatterChunk, mass, mass);
static_assert(sizeof(fracture::Member) == sizeof(::ShatterMember) && sizeof(fracture::Bond) == sizeof(::ShatterBond));
SAME(fracture::Member, ShatterMember, detached, detached);
SAME(fracture::Bond, ShatterBond, damage, damage);
SAME(fracture::Bond, ShatterBond, enabled, enabled);
static_assert(sizeof(Breakage) == sizeof(::ShatterNote) && sizeof(fracture::Collapse) == sizeof(::ShatterNote));
SAME(Breakage, ShatterNote, tick, tick);
SAME(Breakage, ShatterNote, delivery, delivery);
SAME(fracture::Collapse, ShatterNote, detachedTick, tick);
SAME(fracture::Collapse, ShatterNote, delivery, delivery);
static_assert(sizeof(DamageRequest) == sizeof(::ShatterHit) && sizeof(AreaDamageRequest) == 6 * sizeof(Real));
SAME(DamageRequest, ShatterHit, amount, amount);
static_assert(offsetof(AreaDamageRequest, centre) == 8 && offsetof(AreaDamageRequest, radius) == 32 && offsetof(AreaDamageRequest, amount) == 40);
static_assert(sizeof(RuntimeFracture) == sizeof(::ShatterPlan) && sizeof(SplitRecord) == sizeof(::ShatterSplit));
SAME(RuntimeFracture, ShatterPlan, maxLevel, deepest);
SAME(RuntimeFracture, ShatterPlan, bondPerFace, per_face);
SAME(SplitRecord, ShatterSplit, focus, focus);
SAME(SplitRecord, ShatterSplit, focusRadius, radius);
static_assert(sizeof(Destructible) == 16 && offsetof(Destructible, debris) == 12);
static_assert(sizeof(DebrisPiece) == sizeof(::DebrisPiece) && offsetof(DebrisPiece, gone) == offsetof(::DebrisPiece, gone));
constexpr std::size_t kBody = 40;  // numbers of a body
static_assert(sizeof(DebrisBody) == kBody * 4 && offsetof(DebrisBody, key) == 8 && offsetof(DebrisBody, spawnTick) == 16 && offsetof(DebrisBody, mass) == 20 &&
              offsetof(DebrisBody, origin) == 24 && offsetof(DebrisBody, state) == 48 && offsetof(DebrisBody, rotation) == 112 && offsetof(DebrisBody, external) == 128 &&
              offsetof(DebrisBody, spin) == 132 && offsetof(DebrisBody, impact) == 148);

template <class T> Items rows(const Pool<T>* pool) { return items(pool ? pool->values() : std::span<const T>()); }
template <class T> Items rows(Pool<T>* pool) { return items(pool ? pool->values() : std::span<T>()); }
template <class T, class As> Items rowsAs(const Pool<T>* pool) {
    const auto all = pool ? pool->values() : std::span<const T>();
    return items(std::span<const As>(reinterpret_cast<const As*>(all.data()), all.size_bytes() / sizeof(As)));
}
template <class T> Items one(const T& v) { return items(std::span<const T>(&v, 1)); }
template <class As, class T> Items wordsOf(std::span<const T> list) {
    return items(std::span<const As>(reinterpret_cast<const As*>(list.data()), list.size_bytes() / sizeof(As)));
}
Items box(world::Bounds& b) { return items(std::span<Real>(&b.min.x, 6)); }
static_assert(sizeof(world::Bounds) == 6 * sizeof(Real));

// The parameters of a column in the order of the exports.
#define ALL(pool) slots(pool), owners(pool), rows(pool)
#define BOXES(pool) rowsAs<Chunk, Real>(pool)
#define BODIES(pool) slots(pool), owners(pool), rowsAs<DebrisBody, std::int32_t>(pool)
#define LIVING(world) view((world).generations()), flags((world).livingFlags())

template <class T> void changed(World& world, const Pool<T>* pool, Entity e) {
    if (!pool || !pool->has(e.index)) return;
    const auto row = std::int32_t(pool->slots()[e.index]);
    world.columnTouched<T>(std::span<const std::int32_t>(&row, 1));
}
template <class T> void changedAll(World& world, const std::vector<std::int32_t>& rows) {
    if (!rows.empty()) world.columnTouched<T>(rows);
}
std::vector<Entity> entitiesOf(const fl_arr_Entity& list) {
    std::vector<Entity> out;
    out.reserve(std::size_t(list.len));
    for (std::int64_t i = 0; i < list.len; ++i) out.push_back(entity(list.ptr[i]));
    return out;
}

// The region of what changed, taken out of the World for a call and written back if the call made it larger.
struct Region {
    World& world;
    Entity root;
    std::int32_t any = 0;
    world::Bounds bounds;
    bool before;
    Region(World& w, Entity r) : world(w), root(r) {
        const auto* d = static_cast<const World&>(w).tryGetConst<DirtyRegion>(r);
        any = before = d->any;
        bounds = d->box;
    }
    void keep() {
        const auto* d = static_cast<const World&>(world).tryGetConst<DirtyRegion>(root);
        if (any == std::int32_t(before) && std::memcmp(&d->box, &bounds, sizeof bounds) == 0) return;
        auto& to = world.get<DirtyRegion>(root);
        to.any = any != 0;
        to.box = bounds;
    }
};
#define REGION(r) items(std::span(&(r).any, 1)), box((r).bounds)

struct FallNumbers {
    ::FallSettings words{};
    std::array<Real, 5> numbers;
    explicit FallNumbers(const DebrisSettings& s) : numbers{s.gravity, s.groundY, s.restSpeed, s.scatter, s.splitOnImpact} {
        words.lifetime = s.lifetime;
        words.most = s.maxBodies;
        words.rate = s.tickRate;
        words.bounce = s.bounce;
        words.friction = s.friction;
        words.tumble = s.tumble;
        words.topple = s.topple;
        words.brittle = s.brittle;
        words.external = s.external && externalDebrisAllowed();
    }
};
#define SETTINGS(f) (f).words, items(std::span((f).numbers))

std::vector<DebrisBody> bodiesOf(const fl_arr_int& list) {
    std::vector<DebrisBody> out(std::size_t(list.len) / kBody);
    if (!out.empty()) std::memcpy(static_cast<void*>(out.data()), list.ptr, out.size() * sizeof(DebrisBody));
    return out;
}

void untie(World& world, std::span<const Entity> list) {
    std::vector<Entity> loose;
    {
        const ThreadMemory memory;
        const auto* bonds = world.readColumn<fracture::Bond>();
        loose = entitiesOf(nemi_fdg_shatter_ties(owners(bonds), rows(bonds), entities(list)));
    }
    for (const Entity b : loose) world.destroy(b);
}

// Splits a chunk into active pieces (D5) if its thing has a RuntimeFracture and it is large enough. `hit`: the blast that broke it (Q8 centre and
// radius), a radius of 0 splits it evenly. Gives the new pieces in the order in which they were made.
std::vector<Entity> split(World& world, Entity e, std::uint64_t key, const std::array<std::int64_t, 4>& hit = {}) {
    const World& read = world;
    const Entity owner = read.tryGetConst<Chunk>(e)->owner;
    const auto* plan = read.alive(owner) ? read.tryGetConst<RuntimeFracture>(owner) : nullptr;
    const Entity r = root(read);
    if (!plan || !r.valid()) return {};
    std::array<Chunk, 32> made;
    std::array<std::int32_t, 33> cells;
    SplitRecord record;
    std::vector<fracture::Bond> links;
    {
        const ThreadMemory memory;
        const auto* chunks = world.readColumn<Chunk>();
        const auto* members = world.readColumn<fracture::Member>();
        const auto* bonds = world.readColumn<fracture::Bond>();
        ::ShatterPlan how;
        std::memcpy(static_cast<void*>(&how), plan, sizeof how);
        const auto list = BOTH(split)(ALL(chunks), BOXES(chunks), slots(members), rows(members), owners(bonds), rows(bonds), entity(e), how, value(plan->minSize), key, items(std::span(hit)),
                                      read.tryGetConst<Settings>(r)->maxChunks, items(std::span(made)), wordsOf<Real>(std::span<const Chunk>(made)), items(std::span(cells)), one(record));
        links.resize(std::size_t(list.len));
        if (!links.empty()) std::memcpy(static_cast<void*>(links.data()), list.ptr, links.size() * sizeof(fracture::Bond));
    }
    std::vector<Entity> pieces;
    for (std::int32_t i = 0; i < cells[32]; ++i) {
        const Entity p = world.create();
        world.add<Chunk>(p, made[std::size_t(i)]);
        world.add<fracture::Member>(p, fracture::Member{made[std::size_t(i)].anchored, false, false});
        world.add<fracture::Collapse>(p);
        world.add<Breakage>(p);
        world.add<SplitPiece>(p, SplitPiece{e, std::uint32_t(cells[std::size_t(i)])});
        pieces.push_back(p);
    }
    if (pieces.empty()) return pieces;
    constexpr std::uint32_t kPiece = 0xffffffffu;  // the generation of a piece that has only a number yet
    for (auto& b : links) {
        if (b.first.gen == kPiece) b.first = pieces[b.first.index];
        if (b.second.gen == kPiece) b.second = pieces[b.second.index];
        world.add<fracture::Bond>(world.create(), b);
    }
    // The parent's own bonds were handed to its pieces: a broken chunk holds nothing.
    untie(world, {&e, 1});
    world.add<SplitRecord>(e, record);
    world.get<Settings>(r).loadPending = true;
    return pieces;
}

std::uint64_t breakKey(Entity e, std::uint32_t tick) { return nemi_fdg_shatter_break_key(entity(e), tick); }

// A chunk that lost its support broke into `pieces`, which are loose at once.
void letGo(World& world, Entity e, const std::vector<Entity>& pieces, std::uint64_t key, std::uint32_t tick) {
    auto* members = world.writeColumn<fracture::Member>();
    auto* breaks = world.writeColumn<Breakage>();
    auto* falls = world.writeColumn<fracture::Collapse>();
    {
        const ThreadMemory memory;
        nemi_fdg_shatter_let_go(slots(members), rows(members), slots(breaks), rows(breaks), slots(falls), rows(falls), entity(e), entities(pieces), key, tick);
    }
    changed(world, members, e);
    changed(world, breaks, e);
    for (const Entity p : pieces) {
        changed(world, members, p);
        changed(world, falls, p);
    }
}

// Bodies for chunks that came loose and hold together.
void fall(World& world, Entity r, const FallNumbers& numbers, const std::vector<Entity>& loose, std::uint32_t tick) {
    const World& read = world;
    std::vector<std::int32_t> which(loose.size());
    std::int32_t lost = 0;
    std::vector<DebrisBody> bodies;
    {
        const ThreadMemory memory;
        const auto* chunks = world.readColumn<Chunk>();
        const auto* bonds = world.readColumn<fracture::Bond>();
        bodies = bodiesOf(BOTH(islands)(ALL(chunks), BOXES(chunks), owners(bonds), rows(bonds), entities(loose), SETTINGS(numbers), std::int32_t(read.countExisting<DebrisBody>()), tick,
                                        items(std::span(which)), items(std::span(&lost, 1))));
    }
    if (lost) world.get<DebrisSettings>(r).dropped += std::uint32_t(lost);
    std::vector<std::vector<Entity>> chunksOf(bodies.size());
    std::vector<Entity> placed;
    for (std::size_t i = 0; i < loose.size(); ++i)
        if (which[i] >= 0) {
            chunksOf[std::size_t(which[i])].push_back(loose[i]);
            placed.push_back(loose[i]);
        }
    for (std::size_t k = 0; k < bodies.size(); ++k) {
        const Entity body = world.create();
        world.add<DebrisBody>(body, bodies[k]);
        for (const Entity e : chunksOf[k]) world.add<DebrisPiece>(e, DebrisPiece{body, false});
    }
    // Brittle: every body is one loose chunk, so its bonds hold nothing any more; dropping them keeps the bond budget for the structure that still
    // stands.
    if (numbers.words.brittle) untie(world, placed);
}

// splitOnImpact: a one-chunk body that landed hard on the previous tick breaks into its runtime Voronoi pieces. Each piece becomes its own body
// where the piece is now; the old body expires.
void breakLanded(World& world, Entity r, const FallNumbers& numbers, std::uint32_t tick) {
    const World& read = world;
    std::vector<DebrisPiece> landed;  // pairs: the chunk to break, the body
    {
        const ThreadMemory memory;
        auto* bodies = world.writeColumn<DebrisBody>();
        const auto* pieces = world.readColumn<DebrisPiece>();
        const auto list = nemi_fdg_shatter_landed(BODIES(bodies), owners(pieces), rows(pieces));
        landed.resize(std::size_t(list.len));
        if (!landed.empty()) std::memcpy(static_cast<void*>(landed.data()), list.ptr, landed.size() * sizeof(DebrisPiece));
        for (std::size_t i = 1; i < landed.size(); i += 2) changed(world, bodies, landed[i].body);
    }
    std::vector<DebrisBody> gone;  // whatever rested on them falls again
    std::size_t many = read.countExisting<DebrisBody>();
    for (std::size_t i = 0; i < landed.size(); i += 2) {
        if (landed[i].gone) continue;
        const Entity chunk = landed[i].body, old = landed[i + 1].body;
        if (many + 8 >= std::min<std::size_t>(std::size_t(numbers.words.most), kMaxDebrisBodies)) continue;
        const std::uint64_t key = breakKey(chunk, tick);
        const auto pieces = split(world, chunk, key);
        if (pieces.empty()) continue;
        letGo(world, chunk, pieces, key, tick);
        const DebrisBody parent = *read.tryGetConst<DebrisBody>(old);
        world.get<DebrisBody>(old).state.pos[3] |= kDebrisExpired;
        gone.push_back(parent);
        std::vector<DebrisBody> bodies;
        {
            const ThreadMemory memory;
            const auto* chunks = world.readColumn<Chunk>();
            bodies = bodiesOf(BOTH(shards)(wordsOf<std::int32_t>(std::span(&parent, 1)), ALL(chunks), BOXES(chunks), entities(pieces), SETTINGS(numbers), std::int32_t(many), tick));
        }
        for (std::size_t k = 0; k < pieces.size(); ++k) {
            if (!bodies[k].mass) {  // no body for this piece: it leaves the world with its parent
                ++world.get<DebrisSettings>(r).dropped;
                world.add<DebrisPiece>(pieces[k], DebrisPiece{kNullEntity, true});
                continue;
            }
            const Entity body = world.create();
            world.add<DebrisBody>(body, bodies[k]);
            world.add<DebrisPiece>(pieces[k], DebrisPiece{body, false});
            ++many;
        }
        // The pieces fly apart as separate bodies: their bonds hold nothing any more and would only fill the bond budget.
        auto loose = pieces;
        loose.push_back(chunk);
        untie(world, loose);
    }
    if (gone.empty()) return;
    std::vector<std::int32_t> woken;
    {
        const ThreadMemory memory;
        auto* bodies = world.writeColumn<DebrisBody>();
        woken = copiedAs<std::int32_t>(nemi_fdg_shatter_wake(BODIES(bodies), wordsOf<std::int32_t>(std::span<const DebrisBody>(gone))));
    }
    changedAll<DebrisBody>(world, woken);
}
} // namespace

Entity ensureRoot(World& world) {
    Entity e = root(world);
    if (e.valid()) return e;
    e = world.create();
    world.add<Root>(e);
    world.add<DamageInbox>(e);
    world.add<DirtyRegion>(e);
    world.add<Settings>(e);
    world.add<DebrisSettings>(e);
    return e;
}

Entity createDestructible(World& world, Destructible d) {
    if (static_cast<std::uint8_t>(d.debris) > 1) return kNullEntity;
    const Entity e = world.create();
    world.add<Destructible>(e, d);
    return e;
}

Entity addChunk(World& world, Entity owner, const ChunkSpec& spec) {
    const World& read = world;
    const Entity r = ensureRoot(world);
    Chunk made{owner, spec.parent, 0, false, spec.anchored, spec.health, spec.health, spec.armor, spec.box, spec.mass};
    {
        const SmallMemory memory;
        const auto* chunks = world.readColumn<Chunk>();
        if (!BOTH(make)(LIVING(read), ALL(chunks), slots(world.readColumn<Destructible>()), one(made), wordsOf<Real>(std::span<const Chunk>(&made, 1)), read.tryGetConst<Settings>(r)->maxChunks))
            return kNullEntity;
    }
    const Entity e = world.create();
    world.add<Chunk>(e, made);
    world.get<Settings>(r).loadPending = true;
    // A dormant chunk is not in the support graph yet: it gets its Member when its parent breaks.
    if (!made.dormant) world.add<fracture::Member>(e, fracture::Member{spec.anchored, false, false});
    world.add<fracture::Collapse>(e);
    world.add<Breakage>(e);
    return e;
}

Entity addBond(World& world, Entity a, Entity b, std::int64_t strength) {
    ::ShatterTie tie;
    {
        const SmallMemory memory;
        const auto* chunks = world.readColumn<Chunk>();
        tie = nemi_fdg_shatter_tie(ALL(chunks), entity(a), entity(b), strength, std::int32_t(static_cast<const World&>(world).countExisting<fracture::Bond>()));
    }
    if (tie == ::ShatterTie_REFUSED) return kNullEntity;
    const Entity e = world.create();
    world.get<Settings>(ensureRoot(world)).loadPending = true;
    world.add<fracture::Bond>(e, fracture::Bond{a, b, strength, 0, tie == ::ShatterTie_HOLDS});
    if (tie == ::ShatterTie_WAITS) world.add<PendingBond>(e);
    return e;
}

bool applyDamage(World& world, const DamageRequest& request) {
    const Entity r = ensureRoot(world);
    const auto* inbox = static_cast<const World&>(world).tryGetConst<DamageInbox>(r);
    {
        const SmallMemory memory;
        const auto* chunks = world.readColumn<Chunk>();
        ::ShatterHit hit;
        std::memcpy(static_cast<void*>(&hit), &request, sizeof hit);
        if (!nemi_fdg_shatter_takes_hit(ALL(chunks), hit, inbox->lastKey, items(std::span(inbox->requests)), wordsOf<std::int64_t>(std::span(inbox->areas)))) return false;
    }
    world.get<DamageInbox>(r).requests.push_back(request);
    return true;
}

bool applyAreaDamage(World& world, const AreaDamageRequest& request) {
    const Entity r = ensureRoot(world);
    const auto* inbox = static_cast<const World&>(world).tryGetConst<DamageInbox>(r);
    {
        const SmallMemory memory;
        const std::span<const AreaDamageRequest> asked(&request, 1);
        if (!BOTH(takes_blast)(wordsOf<std::int64_t>(asked), wordsOf<Real>(asked), inbox->lastKey, items(std::span(inbox->requests)), wordsOf<std::int64_t>(std::span(inbox->areas)))) return false;
    }
    world.get<DamageInbox>(r).areas.push_back(request);
    return true;
}

bool quantize(Real v, std::int32_t& out) {
    std::int32_t q = 0;
    if (BOTH(small)(value(v), &q)) return false;
    out = q;
    return true;
}

void applyStage(World& world, std::uint32_t tick) {
    const World& read = world;
    const Entity r = root(world);
    if (!r.valid()) return;
    {
        const auto* d = read.tryGetConst<DirtyRegion>(r);
        if (d->any || d->tick != tick) world.get<DirtyRegion>(r) = DirtyRegion{tick, false, {}};
    }
    {
        const auto* inbox = read.tryGetConst<DamageInbox>(r);
        if (inbox->requests.empty() && inbox->areas.empty()) return;
    }
    DamageInbox taken = std::move(world.get<DamageInbox>(r));
    std::vector<::ShatterBlow> blows;
    {
        const ThreadMemory memory;
        const auto hits = items(std::span(taken.requests));
        const auto words = wordsOf<std::int64_t>(std::span<const AreaDamageRequest>(taken.areas));
        world.get<DamageInbox>(r) = DamageInbox{{}, {}, nemi_fdg_shatter_last_key(taken.lastKey, hits, words)};
        auto* chunks = world.writeColumn<Chunk>();
        auto* members = world.writeColumn<fracture::Member>();
        auto* breaks = world.writeColumn<Breakage>();
        const auto list = BOTH(strike)(ALL(chunks), BOXES(chunks), slots(members), rows(members), slots(breaks), rows(breaks), hits, words,
                                       wordsOf<Real>(std::span<const AreaDamageRequest>(taken.areas)), tick);
        blows.assign(list.ptr, list.ptr + list.len);
        for (const auto& b : blows) {
            if (b.fate == ::ShatterFate_WAKES) continue;
            changed(world, chunks, entity(b.who));
            if (b.fate == ::ShatterFate_HURT) continue;
            changed(world, members, entity(b.who));
            changed(world, breaks, entity(b.who));
        }
    }
    bool woke = false;
    for (std::size_t i = 0; i < blows.size(); ++i) {
        const auto& b = blows[i];
        const Entity e = entity(b.who);
        if (b.fate == ::ShatterFate_HURT) continue;
        std::vector<std::int32_t> rowsNow{b.row};  // the chunk, then what comes out of it
        std::vector<Entity> out;
        if (b.fate == ::ShatterFate_SPLITS) {
            out = split(world, e, b.key, {b.x, b.y, b.z, b.radius});
            if (out.empty()) untie(world, {&e, 1});  // too small to split again: its bonds hold nothing any more
        } else {
            for (; i + 1 < blows.size() && blows[i + 1].fate == ::ShatterFate_WAKES; ++i) {
                const Entity child = entity(blows[i + 1].who);
                world.add<fracture::Member>(child, fracture::Member{read.tryGetConst<Chunk>(child)->anchored, false, false});
                out.push_back(child);
            }
        }
        woke = woke || !out.empty();
        auto* chunks = world.writeColumn<Chunk>();
        for (const Entity p : out) rowsNow.push_back(std::int32_t(chunks->slots()[p.index]));
        Region region(world, r);
        {
            const ThreadMemory memory;
            BOTH(open)(rows(chunks), BOXES(chunks), items(std::span(rowsNow)), REGION(region));
        }
        region.keep();
        if (b.fate == ::ShatterFate_OPENS) {
            rowsNow.erase(rowsNow.begin());
            changedAll<Chunk>(world, rowsNow);
        }
    }
    if (!woke) return;
    auto* bonds = world.writeColumn<fracture::Bond>();
    std::vector<std::int32_t> ready;
    {
        const ThreadMemory memory;
        const auto* chunks = world.readColumn<Chunk>();
        ready = copiedAs<std::int32_t>(nemi_fdg_shatter_ready(ALL(chunks), ALL(bonds), owners(world.readColumn<PendingBond>())));
    }
    changedAll<fracture::Bond>(world, ready);
    for (const std::int32_t row : ready) world.remove<PendingBond>(bonds->entityAt(std::size_t(row)));
}

void loadStage(World& world, std::uint32_t) {
    const World& read = world;
    const Entity r = root(world);
    if (!r.valid()) return;
    const auto* settings = read.tryGetConst<Settings>(r);
    if (!settings->loadPaths || (!settings->loadPending && !read.tryGetConst<DirtyRegion>(r)->any)) return;
    world.get<Settings>(r).loadPending = false;
    settings = read.tryGetConst<Settings>(r);
    std::vector<std::int32_t> gone;
    {
        const ThreadMemory memory;
        const auto* chunks = world.readColumn<Chunk>();
        const auto* members = world.readColumn<fracture::Member>();
        auto* bonds = world.writeColumn<fracture::Bond>();
        gone = copiedAs<std::int32_t>(BOTH(settle)(ALL(chunks), BOXES(chunks), slots(members), rows(members), owners(bonds), rows(bonds), settings->sharedLoad, settings->bendingLoad));
    }
    changedAll<fracture::Bond>(world, gone);
}

void publishStage(World& world, std::uint32_t tick) {
    const Entity r = root(world);
    if (!r.valid()) return;
    Region region(world, r);
    {
        const ThreadMemory memory;
        const auto* chunks = world.readColumn<Chunk>();
        const auto* falls = world.readColumn<fracture::Collapse>();
        if (!BOTH(loosened)(slots(chunks), BOXES(chunks), owners(falls), rows(falls), tick, REGION(region))) return;
    }
    world.get<Settings>(r).loadPending = true;  // support changed: loads may reroute on the next tick
    region.keep();
}

const DebrisSettings& debrisSettings(const World& world) {
    static const DebrisSettings defaults{};
    const Entity r = root(world);
    const auto* s = r.valid() ? world.tryGetConst<DebrisSettings>(r) : nullptr;
    return s ? *s : defaults;
}

Vec3 debrisOffset(const DebrisBody& b) {
    return {Real::fromRatio(b.state.pos[0] - b.origin[0], 256), Real::fromRatio(b.state.pos[1] - b.origin[1], 256), Real::fromRatio(b.state.pos[2] - b.origin[2], 256)};
}
world::Bounds debrisBox(const DebrisBody& b) {
    world::Bounds out;
    const SmallMemory memory;
    BOTH(body_box)(wordsOf<std::int32_t>(std::span(&b, 1)), box(out));
    return out;
}
Vec3 debrisTransform(const DebrisBody& b, Vec3 p) {
    const SmallMemory memory;
    BOTH(moved)(wordsOf<std::int32_t>(std::span(&b, 1)), items(std::span<Real>(&p.x, 3)));
    return p;
}
world::Bounds chunkBox(const World& world, Entity chunk) {
    const auto* c = world.tryGetConst<Chunk>(chunk);
    if (!c) return {};
    const auto* piece = world.tryGetConst<DebrisPiece>(chunk);
    const auto* body = piece ? world.tryGetConst<DebrisBody>(piece->body) : nullptr;
    world::Bounds out = c->box;
    if (!body) return out;
    const SmallMemory memory;
    BOTH(box_now)(wordsOf<std::int32_t>(std::span(body, 1)), box(out));
    return out;
}

void debrisStage(World& world, std::uint32_t tick) {
    const World& read = world;
    const Entity r = root(world);
    if (!r.valid() || !read.has<DebrisSettings>(r)) return;
    const DebrisSettings settings = *read.tryGetConst<DebrisSettings>(r);
    const FallNumbers numbers(settings);

    std::vector<Entity> loose;
    {
        const ThreadMemory memory;
        const auto* chunks = world.readColumn<Chunk>();
        const auto* members = world.readColumn<fracture::Member>();
        const auto* falls = world.readColumn<fracture::Collapse>();
        const auto* things = world.readColumn<Destructible>();
        loose = entitiesOf(nemi_fdg_shatter_fresh(LIVING(read), slots(chunks), rows(chunks), slots(members), rows(members), owners(falls), rows(falls), slots(world.readColumn<DebrisPiece>()),
                                                  slots(things), rowsAs<Destructible, std::uint8_t>(things), tick));
    }
    // splitOnDetach: a falling chunk does not fall whole. It breaks into its runtime Voronoi pieces (D5, the same split as a blast, sites from its
    // break key), which take its place as detached chunks this tick.
    if (settings.splitOnDetach && !loose.empty()) {
        std::vector<Entity> expanded;
        for (const Entity e : loose) {
            const std::uint64_t key = breakKey(e, tick);
            const auto pieces = split(world, e, key);
            if (pieces.empty()) {
                expanded.push_back(e);
                continue;
            }
            letGo(world, e, pieces, key, tick);
            expanded.insert(expanded.end(), pieces.begin(), pieces.end());
        }
        loose = std::move(expanded);
        std::sort(loose.begin(), loose.end(), [](Entity a, Entity b) { return a.packed() < b.packed(); });
    }
    if (!loose.empty()) fall(world, r, numbers, loose, tick);
    if (settings.splitOnImpact > Real{}) breakLanded(world, r, numbers, tick);

    auto* bodies = world.writeColumn<DebrisBody>();
    if (!bodies || bodies->size() == 0) return;
    std::vector<std::int32_t> moved, left;
    std::vector<Entity> spent;
    Region region(world, r);
    {
        const ThreadMemory memory;
        const auto* chunks = world.readColumn<Chunk>();
        const auto* members = world.readColumn<fracture::Member>();
        auto* pieces = world.writeColumn<DebrisPiece>();
        moved = copiedAs<std::int32_t>(BOTH(roll)(BODIES(bodies), ALL(chunks), BOXES(chunks), slots(members), rows(members), slots(pieces), SETTINGS(numbers), tick, REGION(region)));
        spent = entitiesOf(BOTH(spent)(BODIES(bodies), REGION(region)));
        if (!spent.empty()) left = copiedAs<std::int32_t>(nemi_fdg_shatter_gone(BODIES(bodies), owners(pieces), rows(pieces)));
    }
    region.keep();
    changedAll<DebrisBody>(world, moved);
    changedAll<DebrisPiece>(world, left);
    for (const Entity e : spent) world.destroy(e);
}

std::vector<Entity> externalDebris(const World& world) {
    std::vector<Entity> out;
    world.eachExistingConst<DebrisBody>([&](Entity e, const DebrisBody& b) {
        if (world.alive(e) && b.external && !(b.state.pos[3] & kDebrisExpired)) out.push_back(e);
    });
    std::sort(out.begin(), out.end(), [](Entity a, Entity b) { return a.packed() < b.packed(); });
    return out;
}

bool setDebrisPose(World& world, Entity body, Vec3 centre, const std::array<Real, 4>& rotation, bool resting) {
    const World& read = world;
    const auto* b = read.tryGetConst<DebrisBody>(body);
    if (!b) return false;
    DebrisBody next = *b;
    const std::array<Real, 7> numbers{centre.x, centre.y, centre.z, rotation[0], rotation[1], rotation[2], rotation[3]};
    const Entity r = root(read);
    std::int32_t any = 0;
    world::Bounds grown{};
    const auto* d = r.valid() ? read.tryGetConst<DirtyRegion>(r) : nullptr;
    if (d) {
        any = d->any;
        grown = d->box;
    }
    {
        const SmallMemory memory;
        const bool rested = next.state.pos[3] & kDebrisResting;
        if (!BOTH(pose)(wordsOf<std::int32_t>(std::span<const DebrisBody>(&next, 1)), items(std::span(numbers)), resting, debrisSettings(read).lifetime, items(std::span(&any, 1)), box(grown))) return false;
        if (d && resting && !rested) {
            auto& to = world.get<DirtyRegion>(r);
            to.any = true;
            to.box = grown;
        }
    }
    world.get<DebrisBody>(body) = next;
    return true;
}

std::vector<Event> pending(const World& world) {
    std::vector<Event> events;
    world.eachExistingConst<Breakage>([&](Entity e, const Breakage& b) {
        if (world.alive(e) && b.delivery == Delivery::Pending) events.push_back({EventKind::Broken, e, b.eventKey, b.tick});
    });
    std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) { return a.chunk.packed() < b.chunk.packed(); });
    for (const auto& f : fracture::pending(world))
        if (world.has<Chunk>(f.entity)) events.push_back({EventKind::Detached, f.entity, f.key, f.tick});
    return events;
}

bool acknowledge(World& world, const Event& event) {
    if (!world.alive(event.chunk)) return false;
    if (event.kind == EventKind::Detached) return fracture::acknowledge(world, {event.chunk, event.key, event.tick});
    const auto* b = static_cast<const World&>(world).tryGetConst<Breakage>(event.chunk);
    if (!b || b->delivery != Delivery::Pending || b->eventKey != event.key || b->tick != event.tick) return false;
    world.get<Breakage>(event.chunk).delivery = Delivery::Acknowledged;
    return true;
}
std::optional<world::Bounds> dirtyRegion(const World& world) {
    const Entity r = root(world);
    if (!r.valid()) return std::nullopt;
    const auto* d = world.tryGetConst<DirtyRegion>(r);
    return d && d->any ? std::optional<world::Bounds>(d->box) : std::nullopt;
}

Stats stats(const World& world) {
    Stats s;
    s.destructibles = world.countExisting<Destructible>();
    world.eachExistingConst<Chunk>([&](Entity e, const Chunk& c) {
        if (!world.alive(e)) return;
        ++s.chunks;
        const auto* m = world.tryGetConst<fracture::Member>(e);
        if (c.dormant) ++s.dormant;
        else if (m && m->broken) ++s.broken;
        else if (m && m->detached) ++s.detached;
        else ++s.active;
    });
    s.pendingBonds = world.countExisting<PendingBond>();
    const Entity r = root(world);
    if (r.valid()) s.queuedDamage = world.tryGetConst<DamageInbox>(r)->requests.size();
    s.pendingEvents = pending(world).size();
    world.eachExistingConst<DebrisBody>([&](Entity e, const DebrisBody& b) {
        if (!world.alive(e)) return;
        ++s.debrisBodies;
        if (b.state.pos[3] & kDebrisResting) ++s.restingBodies;
        if (b.external) ++s.externalBodies;
    });
    world.eachExistingConst<DebrisPiece>([&](Entity e, const DebrisPiece& p) {
        if (world.alive(e) && p.gone) ++s.goneChunks;
    });
    s.droppedIslands = debrisSettings(world).dropped;
    return s;
}

void registerPersistence(Simulation& sim) {
    sim.registerPersistentComponent<Destructible>("destruction.destructible", 1);
    sim.registerPersistentComponent<Chunk>("destruction.chunk", 1);
    sim.registerPersistentComponent<PendingBond>("destruction.pending_bond", 1);
    sim.registerPersistentComponent<Breakage>("destruction.breakage", 1);
    sim.registerPersistentComponent<DamageInbox>("destruction.damage_inbox", 1);
    sim.registerPersistentComponent<DirtyRegion>("destruction.dirty_region", 1);
    sim.registerPersistentComponent<Settings>("destruction.settings", 1);
    sim.registerPersistentComponent<Root>("destruction.root", 1);
    sim.registerPersistentComponent<DebrisSettings>("destruction.debris_settings", 1);
    sim.registerPersistentComponent<DebrisBody>("destruction.debris_body", 1);
    sim.registerPersistentComponent<DebrisPiece>("destruction.debris_piece", 1);
    sim.registerPersistentComponent<RuntimeFracture>("destruction.runtime_fracture", 1);
    sim.registerPersistentComponent<SplitPiece>("destruction.split_piece", 1);
    sim.registerPersistentComponent<SplitRecord>("destruction.split_record", 1);
}
// Install once in Simulation::setup: apply -> load -> fracture.support -> publish -> debris. Also installs FRACTURE (do not install it a second time).
void install(Simulation& sim) {
    registerPersistence(sim);
    ensureRoot(sim.world());
    sim.addSystem(SystemAccess::named("destruction.apply")
        .read<Root, RuntimeFracture>()
        .write<DirtyRegion, DamageInbox, Chunk, fracture::Member, Breakage, PendingBond, fracture::Bond,
               fracture::Collapse, SplitPiece, SplitRecord, Settings>().changesStructure(), [](Simulation& s) { applyStage(s.world(), s.tick()); });
    sim.addSystem(SystemAccess::named("destruction.load")
        .read<Root, DirtyRegion, Chunk, fracture::Member>().write<Settings, fracture::Bond>(), [](Simulation& s) { loadStage(s.world(), s.tick()); });
    fracture::install(sim);
    sim.addSystem(SystemAccess::named("destruction.publish")
        .read<Root, fracture::Collapse, Chunk>().write<Settings, DirtyRegion>(), [](Simulation& s) { publishStage(s.world(), s.tick()); });
    sim.addSystem(SystemAccess::named("destruction.debris")
        .read<Root, Destructible>()
        .write<DebrisSettings, DebrisBody, DebrisPiece, DirtyRegion, Chunk, Breakage, Settings,
               fracture::Member, fracture::Collapse, fracture::Bond, SplitPiece, SplitRecord>()
        .read<RuntimeFracture>().changesStructure(), [](Simulation& s) { debrisStage(s.world(), s.tick()); });
}

}  // namespace nemi::destruction
