// SHATTER D1: the engine's destruction owner. One path for every destructible thing: damage requests -> chunk
// health -> break (children activate, pending bonds enable) -> FRACTURE support cascade -> durable events and one
// dirty region per tick for the owners of collision, navigation, rendering, VFX and saves.
//
// Reuses FRACTURE (engine/world/FractureEcs.h) for Member/Bond/Collapse and the support graph; nothing here moves or
// rewrites it. A chunk is an entity with Chunk + fracture::Collapse, plus fracture::Member once active: dormant
// children stay out of the support graph until their parent breaks. Bonds are fracture::Bond
// entities; a PendingBond marker keeps a bond disabled until both of its chunks are active (hierarchical assets).
//
// Deterministic: integer health and damage, requests processed by (key, target) ascending, event keys from Hasher,
// entity order by packed id. Real only for bounds. No RNG, no float.
//
// GPU-TWIN: exempt — control/bookkeeping: the inbox drain is O(requests) per tick (capped by kMaxRequestsPerTick)
// with one ECS write per hit chunk; the bulk work (area falloff, load propagation, island labelling) arrives in D3
// with its GPU twins (docs/agents/destruction.md).
#pragma once
#include "engine/world/FractureEcs.h"
#include "engine/world/SpatialWorld.h"
#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace aiverse::destruction {

inline constexpr std::size_t kMaxRequestsPerTick = 4096;
inline constexpr std::int64_t kMaxHealth = 1000000000;
inline constexpr std::uint16_t kMaxLevels = 8;

enum class DebrisMode : std::uint8_t { Gameplay = 0, Cosmetic = 1 };

// On the destructible object (the owner of its chunks).
struct Destructible {
    std::uint64_t asset = 0;     // destruction asset id (D2); 0 = built in code
    std::uint32_t material = 0;  // presentation/audio material id; SHATTER never interprets it
    DebrisMode debris = DebrisMode::Gameplay;
};

// One piece of a destructible. Level 0 is the intact object; children (level+1) stay dormant until their parent
// breaks. `box` is in simulation space and feeds the dirty region.
struct Chunk {
    Entity owner = kNullEntity;
    Entity parent = kNullEntity;
    std::uint16_t level = 0;
    bool dormant = false;
    bool anchored = false;  // copied into fracture::Member when the chunk becomes active
    std::int64_t health = 100, maxHealth = 100;
    std::int64_t armor = 0;  // subtracted from each hit, never below zero damage
    world::Bounds box{};
};

// On a fracture::Bond entity: enable the bond once both of its chunks are active.
struct PendingBond {};

enum class Delivery : std::uint8_t { Empty = 0, Pending = 1, Acknowledged = 2 };
// Durable "this chunk broke" outbox on the chunk (the FRACTURE Collapse outbox records detachment).
struct Breakage {
    std::uint64_t eventKey = 0;
    std::uint32_t tick = 0;
    Delivery delivery = Delivery::Empty;
};

struct DamageRequest {
    std::uint64_t key = 0;  // unique per source event; 0 is invalid
    Entity target = kNullEntity;
    std::int64_t amount = 0;
};

// World singletons, on the entity install() creates.
struct DamageInbox {
    std::vector<DamageRequest> requests;
    std::uint64_t lastKey = 0;  // keys must grow: a replayed or delayed duplicate never applies twice
};
struct DirtyRegion {
    std::uint32_t tick = 0;
    bool any = false;
    world::Bounds box{};
};
struct Settings {
    std::uint32_t maxChunks = static_cast<std::uint32_t>(fracture::kMaxMembers);
};
struct Root {};  // marks the singleton entity

inline void io(Archive& a, Destructible& v) {
    a(v.asset, v.material, v.debris);
    if (!a.writing() && static_cast<std::uint8_t>(v.debris) > 1) a.fail();
}
inline void io(Archive& a, Chunk& v) {
    a(v.owner, v.parent, v.level, v.dormant, v.anchored, v.health, v.maxHealth, v.armor, v.box.min, v.box.max);
    if (!a.writing() && (v.level >= kMaxLevels || v.maxHealth <= 0 || v.maxHealth > kMaxHealth || v.health < 0 ||
                         v.health > v.maxHealth || v.armor < 0 || v.armor > kMaxHealth))
        a.fail();
}
inline void io(Archive&, PendingBond&) {}
inline void io(Archive& a, Breakage& v) {
    a(v.eventKey, v.tick, v.delivery);
    if (!a.writing() && (static_cast<std::uint8_t>(v.delivery) > 2 || (v.delivery != Delivery::Empty && !v.eventKey)))
        a.fail();
}
inline void io(Archive& a, DamageRequest& v) { a(v.key, v.target, v.amount); }
inline void io(Archive& a, DamageInbox& v) {
    a(v.requests, v.lastKey);
    if (!a.writing() && v.requests.size() > kMaxRequestsPerTick) a.fail();
}
inline void io(Archive& a, DirtyRegion& v) { a(v.tick, v.any, v.box.min, v.box.max); }
inline void io(Archive& a, Settings& v) {
    a(v.maxChunks);
    if (!a.writing() && (v.maxChunks == 0 || v.maxChunks > fracture::kMaxMembers)) a.fail();
}
inline void io(Archive&, Root&) {}

inline bool validBox(const world::Bounds& b) { return b.min.x <= b.max.x && b.min.y <= b.max.y && b.min.z <= b.max.z; }

inline Entity root(const World& world) {
    Entity found = kNullEntity;
    world.eachExistingConst<Root>([&](Entity e, const Root&) {
        if (world.alive(e) && (!found.valid() || e.packed() < found.packed())) found = e;
    });
    return found;
}
inline Entity ensureRoot(World& world) {
    Entity e = root(world);
    if (e.valid()) return e;
    e = world.create();
    world.add<Root>(e);
    world.add<DamageInbox>(e);
    world.add<DirtyRegion>(e);
    world.add<Settings>(e);
    return e;
}

// ---- authoring (setup, map hydration, D2 asset loader) ----
inline Entity createDestructible(World& world, Destructible d = {}) {
    if (static_cast<std::uint8_t>(d.debris) > 1) return kNullEntity;
    const Entity e = world.create();
    world.add<Destructible>(e, d);
    return e;
}
struct ChunkSpec {
    Entity parent = kNullEntity;
    std::int64_t health = 100, armor = 0;
    bool anchored = false;
    world::Bounds box{};
};
// Children of a parent chunk start dormant. Returns kNullEntity on invalid input or a full budget.
inline Entity addChunk(World& world, Entity owner, const ChunkSpec& spec) {
    const World& read = world;
    const Entity r = ensureRoot(world);
    if (!world.alive(owner) || !read.has<Destructible>(owner) || spec.health <= 0 || spec.health > kMaxHealth ||
        spec.armor < 0 || spec.armor > kMaxHealth || !validBox(spec.box))
        return kNullEntity;
    if (read.countExisting<Chunk>() >= read.tryGetConst<Settings>(r)->maxChunks ||
        read.countExisting<Chunk>() >= fracture::kMaxMembers)
        return kNullEntity;
    std::uint16_t level = 0;
    if (spec.parent.valid()) {
        const auto* p = world.alive(spec.parent) ? read.tryGetConst<Chunk>(spec.parent) : nullptr;
        if (!p || p->owner != owner || p->level + 1 >= kMaxLevels) return kNullEntity;
        level = static_cast<std::uint16_t>(p->level + 1);
    }
    const Entity e = world.create();
    const bool dormant = spec.parent.valid();
    world.add<Chunk>(e, Chunk{owner, spec.parent, level, dormant, spec.anchored, spec.health, spec.health,
                              spec.armor, spec.box});
    // A dormant chunk is not in the support graph yet: it gets its Member when its parent breaks.
    if (!dormant) world.add<fracture::Member>(e, fracture::Member{spec.anchored, false, false});
    world.add<fracture::Collapse>(e);
    world.add<Breakage>(e);
    return e;
}
// A bond between two chunks of one destructible. A bond touching a dormant chunk is added pending (disabled).
inline Entity addBond(World& world, Entity a, Entity b, std::int64_t strength) {
    const World& read = world;
    if (a == b || !world.alive(a) || !world.alive(b) || strength <= 0 || strength > fracture::kMaxBondStrength)
        return kNullEntity;
    const auto *ca = read.tryGetConst<Chunk>(a), *cb = read.tryGetConst<Chunk>(b);
    if (!ca || !cb || ca->owner != cb->owner || read.countExisting<fracture::Bond>() >= fracture::kMaxBonds)
        return kNullEntity;
    const bool pending = ca->dormant || cb->dormant;
    const Entity e = world.create();
    world.add<fracture::Bond>(e, fracture::Bond{a, b, strength, 0, !pending});
    if (pending) world.add<PendingBond>(e);
    return e;
}

// ---- runtime input ----
// Queue a hit on one chunk. Rejected (false, nothing changes): key 0 or not above every key seen before, a dead or
// non-chunk target, a non-positive amount, a full inbox.
inline bool applyDamage(World& world, const DamageRequest& request) {
    const World& read = world;
    const Entity r = ensureRoot(world);
    const auto* inbox = read.tryGetConst<DamageInbox>(r);
    if (!request.key || request.key <= inbox->lastKey || request.amount <= 0 || request.amount > kMaxHealth ||
        !world.alive(request.target) || !read.has<Chunk>(request.target) ||
        inbox->requests.size() >= kMaxRequestsPerTick)
        return false;
    for (const auto& q : inbox->requests)
        if (q.key == request.key) return false;
    world.get<DamageInbox>(r).requests.push_back(request);
    return true;
}

inline std::uint64_t breakEventKey(Entity e, std::uint32_t tick) {
    Hasher h;
    h.u64(0x5348415454455221ull);  // "SHATTER!"
    h.u64(e.packed());
    h.u32(tick);
    const std::uint64_t k = h.value();
    return k ? k : 1;
}

inline void grow(DirtyRegion& d, const world::Bounds& b) {
    if (!d.any) {
        d.any = true;
        d.box = b;
        return;
    }
    d.box.min = {fxMin(d.box.min.x, b.min.x), fxMin(d.box.min.y, b.min.y), fxMin(d.box.min.z, b.min.z)};
    d.box.max = {fxMax(d.box.max.x, b.max.x), fxMax(d.box.max.y, b.max.y), fxMax(d.box.max.z, b.max.z)};
}

// System stage 1, before fracture::advance: drain the inbox, break chunks, activate children, enable pending bonds.
inline void applyStage(World& world, std::uint32_t tick) {
    const World& read = world;
    const Entity r = root(world);
    if (!r.valid()) return;
    {
        const auto* d = read.tryGetConst<DirtyRegion>(r);
        if (d->any || d->tick != tick) world.get<DirtyRegion>(r) = DirtyRegion{tick, false, {}};
    }
    if (read.tryGetConst<DamageInbox>(r)->requests.empty()) return;
    auto requests = std::move(world.get<DamageInbox>(r).requests);
    world.get<DamageInbox>(r).requests.clear();
    std::sort(requests.begin(), requests.end(), [](const DamageRequest& a, const DamageRequest& b) {
        return a.key != b.key ? a.key < b.key : a.target.packed() < b.target.packed();
    });
    world.get<DamageInbox>(r).lastKey = std::max(read.tryGetConst<DamageInbox>(r)->lastKey, requests.back().key);

    std::vector<Entity> broken;
    for (const auto& q : requests) {
        if (!world.alive(q.target)) continue;
        const auto* c = read.tryGetConst<Chunk>(q.target);
        const auto* m = read.tryGetConst<fracture::Member>(q.target);
        if (!c || !m || c->dormant || c->health <= 0 || m->broken) continue;
        const std::int64_t hit = std::max<std::int64_t>(0, q.amount - c->armor);
        if (!hit) continue;
        auto& chunk = world.get<Chunk>(q.target);
        chunk.health = std::max<std::int64_t>(0, chunk.health - hit);
        if (chunk.health == 0) broken.push_back(q.target);
    }
    if (broken.empty()) return;
    std::sort(broken.begin(), broken.end(), [](Entity a, Entity b) { return a.packed() < b.packed(); });

    // Children of broken chunks, in packed order.
    std::map<std::uint64_t, std::vector<Entity>> children;
    read.eachExistingConst<Chunk>([&](Entity e, const Chunk& c) {
        if (read.alive(e) && c.dormant && c.parent.valid()) children[c.parent.packed()].push_back(e);
    });
    auto& dirty = world.get<DirtyRegion>(r);
    std::vector<Entity> activated;
    for (const Entity e : broken) {
        world.get<fracture::Member>(e).broken = true;
        auto& out = world.get<Breakage>(e);
        if (out.delivery == Delivery::Empty) out = Breakage{breakEventKey(e, tick), tick, Delivery::Pending};
        grow(dirty, read.tryGetConst<Chunk>(e)->box);
        auto it = children.find(e.packed());
        if (it == children.end()) continue;
        std::sort(it->second.begin(), it->second.end(), [](Entity a, Entity b) { return a.packed() < b.packed(); });
        for (const Entity child : it->second) {
            auto& c = world.get<Chunk>(child);
            c.dormant = false;
            world.add<fracture::Member>(child, fracture::Member{c.anchored, false, false});
            activated.push_back(child);
            grow(dirty, read.tryGetConst<Chunk>(child)->box);
        }
    }
    if (activated.empty()) return;
    std::vector<Entity> enable;
    read.eachExistingConst<PendingBond>([&](Entity e, const PendingBond&) {
        const auto* b = read.alive(e) ? read.tryGetConst<fracture::Bond>(e) : nullptr;
        if (!b) return;
        const auto *ca = read.tryGetConst<Chunk>(b->first), *cb = read.tryGetConst<Chunk>(b->second);
        if (ca && cb && !ca->dormant && !cb->dormant) enable.push_back(e);
    });
    std::sort(enable.begin(), enable.end(), [](Entity a, Entity b) { return a.packed() < b.packed(); });
    for (const Entity e : enable) {
        world.get<fracture::Bond>(e).enabled = true;
        world.remove<PendingBond>(e);
    }
}

// System stage 3, after fracture::advance: chunks detached this tick join the dirty region.
inline void publishStage(World& world, std::uint32_t tick) {
    const World& read = world;
    const Entity r = root(world);
    if (!r.valid()) return;
    std::vector<world::Bounds> boxes;
    read.eachExistingConst<fracture::Collapse>([&](Entity e, const fracture::Collapse& c) {
        const auto* chunk = read.alive(e) ? read.tryGetConst<Chunk>(e) : nullptr;
        if (chunk && c.delivery == fracture::Delivery::Pending && c.detachedTick == tick) boxes.push_back(chunk->box);
    });
    if (boxes.empty()) return;
    auto& dirty = world.get<DirtyRegion>(r);
    for (const auto& b : boxes) grow(dirty, b);  // union is order independent
}

// ---- output ----
enum class EventKind : std::uint8_t { Broken = 0, Detached = 1 };
struct Event {
    EventKind kind = EventKind::Broken;
    Entity chunk = kNullEntity;
    std::uint64_t key = 0;
    std::uint32_t tick = 0;
};
// Pending events, Broken before Detached, each in packed entity order.
inline std::vector<Event> pending(const World& world) {
    std::vector<Event> events;
    world.eachExistingConst<Breakage>([&](Entity e, const Breakage& b) {
        if (world.alive(e) && b.delivery == Delivery::Pending) events.push_back({EventKind::Broken, e, b.eventKey, b.tick});
    });
    std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) { return a.chunk.packed() < b.chunk.packed(); });
    for (const auto& f : fracture::pending(world))
        if (world.has<Chunk>(f.entity)) events.push_back({EventKind::Detached, f.entity, f.key, f.tick});
    return events;
}
// Acknowledge only after the consequence (collider removed, debris spawned, ...) is durably handled.
inline bool acknowledge(World& world, const Event& event) {
    if (!world.alive(event.chunk)) return false;
    if (event.kind == EventKind::Detached) return fracture::acknowledge(world, {event.chunk, event.key, event.tick});
    const auto* b = static_cast<const World&>(world).tryGetConst<Breakage>(event.chunk);
    if (!b || b->delivery != Delivery::Pending || b->eventKey != event.key || b->tick != event.tick) return false;
    world.get<Breakage>(event.chunk).delivery = Delivery::Acknowledged;
    return true;
}
// The union of everything that changed in the last processed tick (nullopt if nothing did).
inline std::optional<world::Bounds> dirtyRegion(const World& world) {
    const Entity r = root(world);
    if (!r.valid()) return std::nullopt;
    const auto* d = world.tryGetConst<DirtyRegion>(r);
    return d && d->any ? std::optional<world::Bounds>(d->box) : std::nullopt;
}

struct Stats {
    std::size_t destructibles = 0, chunks = 0, active = 0, dormant = 0, broken = 0, detached = 0;
    std::size_t pendingBonds = 0, queuedDamage = 0, pendingEvents = 0;
};
inline Stats stats(const World& world) {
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
    return s;
}

inline void registerPersistence(Simulation& sim) {
    sim.registerPersistentComponent<Destructible>("destruction.destructible", 1);
    sim.registerPersistentComponent<Chunk>("destruction.chunk", 1);
    sim.registerPersistentComponent<PendingBond>("destruction.pending_bond", 1);
    sim.registerPersistentComponent<Breakage>("destruction.breakage", 1);
    sim.registerPersistentComponent<DamageInbox>("destruction.damage_inbox", 1);
    sim.registerPersistentComponent<DirtyRegion>("destruction.dirty_region", 1);
    sim.registerPersistentComponent<Settings>("destruction.settings", 1);
    sim.registerPersistentComponent<Root>("destruction.root", 1);
}
// Install once in Simulation::setup. Also installs FRACTURE (do not install it a second time).
inline void install(Simulation& sim) {
    registerPersistence(sim);
    ensureRoot(sim.world());
    sim.addSystem("destruction.apply", [](Simulation& s) { applyStage(s.world(), s.tick()); });
    fracture::install(sim);
    sim.addSystem("destruction.publish", [](Simulation& s) { publishStage(s.world(), s.tick()); });
}

}  // namespace aiverse::destruction
