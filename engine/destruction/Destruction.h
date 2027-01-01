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
// with one ECS write per hit chunk; the bulk work has its own twins (docs/agents/destruction.md): area falloff and load paths
// (GpuDestructionLoad.h), the motion of debris (GpuDestructionDebris.h) and the cells of a runtime split (GpuDestructionSplit.h).
//
// The rules are Fledge: engine/fledge/shatter.fdg (hits, breaks, splits), shatter_loads.fdg (loads and bonds), shatter_fall.fdg (debris). They
// read and write the components where the World keeps them; engine/destruction/fledge/Destruction.cpp makes and removes entities.
#pragma once
#include "engine/destruction/Debris.h"
#include "engine/destruction/Load.h"
#include "engine/destruction/Split.h"
#include "engine/world/FractureEcs.h"
#include "engine/mechanics/world/SpatialWorld.h"
#include <array>
#include <cstdint>
#include <optional>
#include <vector>

namespace nemi::destruction {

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
    std::uint32_t mass = 1;  // load units carried through bonds (D3), 1..2^19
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
// Damage around a point (D3): full amount at the centre, falling to 0 at the radius (see Load.h).
struct AreaDamageRequest {
    std::uint64_t key = 0;
    Vec3 centre{};
    Real radius{};  // 1/256 m .. 128 m
    std::int64_t amount = 0;  // 1 .. 2^30
};

// World singletons, on the entity install() creates.
struct DamageInbox {
    std::vector<DamageRequest> requests;
    std::vector<AreaDamageRequest> areas;
    std::uint64_t lastKey = 0;  // keys must grow: a replayed or delayed duplicate never applies twice
};
struct DirtyRegion {
    std::uint32_t tick = 0;
    bool any = false;
    world::Bounds box{};
};
struct Settings {
    std::uint32_t maxChunks = static_cast<std::uint32_t>(fracture::kMaxMembers);
    bool loadPaths = true;    // D3: bonds break when the weight they carry exceeds their remaining strength
    bool loadPending = true;  // structure changed: solve load paths on the next tick
    bool sharedLoad = false;  // weight split over all supports, supports only from below (Load.h), not one parent
    bool bendingLoad = false; // with sharedLoad: off-centre loads add bending to the support joints (Load.h)
};
struct Root {};  // marks the singleton entity

inline void io(Archive& a, Destructible& v) {
    a(v.asset, v.material, v.debris);
    if (!a.writing() && static_cast<std::uint8_t>(v.debris) > 1) a.fail();
}
inline void io(Archive& a, Chunk& v) {
    a(v.owner, v.parent, v.level, v.dormant, v.anchored, v.health, v.maxHealth, v.armor, v.box.min, v.box.max, v.mass);
    if (!a.writing() && (v.level >= kMaxLevels || v.maxHealth <= 0 || v.maxHealth > kMaxHealth || v.health < 0 ||
                         v.health > v.maxHealth || v.armor < 0 || v.armor > kMaxHealth || v.mass < 1 || v.mass > kMaxChunkMass))
        a.fail();
}
inline void io(Archive&, PendingBond&) {}
inline void io(Archive& a, Breakage& v) {
    a(v.eventKey, v.tick, v.delivery);
    if (!a.writing() && (static_cast<std::uint8_t>(v.delivery) > 2 || (v.delivery != Delivery::Empty && !v.eventKey)))
        a.fail();
}
inline void io(Archive& a, DamageRequest& v) { a(v.key, v.target, v.amount); }
inline void io(Archive& a, AreaDamageRequest& v) { a(v.key, v.centre, v.radius, v.amount); }
inline void io(Archive& a, DamageInbox& v) {
    a(v.requests, v.areas, v.lastKey);
    if (!a.writing() && (v.requests.size() > kMaxRequestsPerTick || v.areas.size() > kMaxAreaRequests)) a.fail();
}
inline void io(Archive& a, DirtyRegion& v) { a(v.tick, v.any, v.box.min, v.box.max); }
inline void io(Archive& a, Settings& v) {
    a(v.maxChunks, v.loadPaths, v.loadPending, v.sharedLoad, v.bendingLoad);
    if (!a.writing() && (v.maxChunks == 0 || v.maxChunks > fracture::kMaxMembers)) a.fail();
}
inline void io(Archive&, Root&) {}

// D5: runtime Voronoi split, on a Destructible. A breaking chunk without authored children splits into up to `pieces`
// cells (Split.h) seeded by its break event key, while its level is below `maxLevel` and its largest extent is at
// least `minSize`. Pieces inherit the parent's bonds to neighbours they touch; neighbouring pieces are bonded with
// `bondPerFace` per shared sample face.
struct RuntimeFracture {
    std::uint32_t pieces = 8;   // 2..32 sites
    std::uint32_t grid = 12;    // 2..32 samples per axis
    std::uint16_t maxLevel = 2; // split chunks of level < maxLevel only
    Real minSize = Real::fromRatio(1, 4);
    std::int64_t bondPerFace = 4;
};
// On a piece made by a runtime split: its parent and the cell index (sites follow from the parent's Breakage key).
struct SplitPiece {
    Entity parent = kNullEntity;
    std::uint32_t cell = 0;
};
// On a chunk that split at runtime: what D6/presentation needs to rebuild the exact cells.
struct SplitRecord {
    std::uint64_t key = 0;
    std::uint32_t grid = 0, pieces = 0;
    std::array<std::int32_t, 3> focus{};  // grid units: half the sites crowd around the impact (focusRadius > 0)
    std::int32_t focusRadius = 0;
};
inline void io(Archive& a, RuntimeFracture& v) {
    a(v.pieces, v.grid, v.maxLevel, v.minSize, v.bondPerFace);
    if (!a.writing() && (v.pieces < kMinSplitSites || v.pieces > kMaxSplitSites || v.grid < kMinSplitGrid ||
                         v.grid > kMaxSplitGrid || v.bondPerFace < 1 || v.bondPerFace > fracture::kMaxBondStrength))
        a.fail();
}
inline void io(Archive& a, SplitPiece& v) { a(v.parent, v.cell); }
inline void io(Archive& a, SplitRecord& v) {
    a(v.key, v.grid, v.pieces, v.focus[0], v.focus[1], v.focus[2], v.focusRadius);
}

struct DebrisSettings {
    Real gravity = Real::fromRatio(98, 10);  // m/s^2, down -Y
    Real groundY{};                          // ground plane of the deterministic integrator
    std::int32_t bounce = 51;                // Q8 restitution (0.2)
    std::int32_t friction = 204;             // Q8 tangential keep on contact (0.8)
    Real restSpeed = Real::fromRatio(1, 2);  // m/s
    std::uint32_t lifetime = 1800;           // ticks until a body expires (0 = never)
    std::uint32_t maxBodies = 512;
    std::uint32_t tickRate = 60;
    bool external = false;                   // float mode only: a physics bridge moves the bodies
    std::uint32_t dropped = 0;               // islands not spawned because the budget was full
    bool brittle = false;                    // every detached chunk falls as its own body (masonry, concrete panels)
    Real scatter{};                          // m/s: random horizontal speed at spawn, seeded by the body key (0 = none)
    std::int32_t tumble = 256;               // Q8 scale of the seeded spawn spin (256 = 1x, up to 8x)
    std::int32_t topple = 0;                 // Q14 rad per tick: supported bodies turn to lie on their broadest face (0 = off)
    bool splitOnDetach = false;              // a chunk that loses support breaks into its runtime Voronoi pieces first
    Real splitOnImpact{};                    // m/s: a falling one-chunk body that lands this fast breaks into its Voronoi pieces (0 = off);
                                             // detached chunks then fall without seeded spin/scatter, the pieces get them
};
struct DebrisBody {
    Entity owner = kNullEntity;              // the destructible
    std::uint64_t key = 0;                   // spawn event key
    std::uint32_t spawnTick = 0;
    std::uint32_t mass = 1;                  // sum of chunk masses (capped at 2^31)
    std::array<std::int32_t, 3> origin{};    // Q8 centre at spawn
    DebrisState state{};                     // Debris.h integrator state (pos/sub/vel/half, flags, age)
    std::array<std::int32_t, 4> rotation{0, 0, 0, 16384};  // Q14 quaternion x,y,z,w (both modes)
    bool external = false;
    std::array<std::int32_t, 4> spin{};      // Q14 rad per tick (deterministic integrator; seeded at spawn)
    bool impact = false;                     // landed hard last tick: breaks into its pieces (splitOnImpact)
};
struct DebrisPiece {
    Entity body = kNullEntity;
    bool gone = false;  // its body expired: the chunk left the world
};

inline void io(Archive& a, DebrisSettings& v) {
    a(v.gravity, v.groundY, v.bounce, v.friction, v.restSpeed, v.lifetime, v.maxBodies, v.tickRate, v.external, v.dropped, v.brittle, v.scatter, v.tumble, v.topple, v.splitOnDetach, v.splitOnImpact);
    if (!a.writing() && (v.bounce < 0 || v.bounce > 255 || v.friction < 0 || v.friction > 256 || v.maxBodies == 0 ||
                         v.maxBodies > kMaxDebrisBodies || v.tickRate < 10 || v.tickRate > 240 || v.scatter < Real{} ||
                         v.scatter > Real::fromInt(64) || v.tumble < 0 || v.tumble > 2048 || v.topple < 0 ||
                         v.topple > kMaxDebrisSpin))
        a.fail();
}
inline void io(Archive& a, DebrisBody& v) {
    a(v.owner, v.key, v.spawnTick, v.mass, v.external, v.impact);
    for (auto& x : v.origin) a(x);
    for (auto* q : {&v.state.pos, &v.state.sub, &v.state.vel, &v.state.half, &v.rotation, &v.spin})
        for (auto& x : *q) a(x);
    if (!a.writing() && (!validDebrisState(v.state) || !validDebrisSpin(DebrisSpin{v.rotation, v.spin, {}}))) a.fail();
}
inline void io(Archive& a, DebrisPiece& v) { a(v.body, v.gone); }


inline Entity root(const World& world) {
    Entity found = kNullEntity;
    world.eachExistingConst<Root>([&](Entity e, const Root&) {
        if (world.alive(e) && (!found.valid() || e.packed() < found.packed())) found = e;
    });
    return found;
}
// The entity with the singletons above; made if it is not there.
Entity ensureRoot(World& world);

// ---- authoring (setup, map hydration, D2 asset loader) ----
Entity createDestructible(World& world, Destructible d = {});
struct ChunkSpec {
    Entity parent = kNullEntity;
    std::int64_t health = 100, armor = 0;
    bool anchored = false;
    world::Bounds box{};
    std::uint32_t mass = 1;
};
// Children of a parent chunk start dormant. Returns kNullEntity on invalid input or a full budget.
Entity addChunk(World& world, Entity owner, const ChunkSpec& spec);
// A bond between two chunks of one destructible. A bond touching a dormant chunk is added pending (disabled).
Entity addBond(World& world, Entity a, Entity b, std::int64_t strength);

// ---- runtime input ----
// Queue a hit on one chunk. Rejected (false, nothing changes): key 0 or not above every key seen before, a dead or
// non-chunk target, a non-positive amount, a full inbox.
bool applyDamage(World& world, const DamageRequest& request);
// Queue damage around a point. Same key rule as applyDamage (keys of both kinds grow together).
bool applyAreaDamage(World& world, const AreaDamageRequest& request);
// Q8 quantization for the Load.h kernels; false outside +-2^30 (the chunk or request is then ignored).
bool quantize(Real v, std::int32_t& out);

// ---- stages of a tick ----
// Before fracture::advance: drain the inbox, break chunks, activate children or split (D5), enable pending bonds.
void applyStage(World& world, std::uint32_t tick);
// Then, also before fracture::advance: when the structure changed, solve load paths (D3) and sever every bond whose carried load exceeds its
// remaining strength.
void loadStage(World& world, std::uint32_t tick);
// After fracture::advance: chunks detached this tick join the dirty region.
void publishStage(World& world, std::uint32_t tick);

// ---- debris (D4) ----
// Chunks that lose support in one tick form islands (connected through their still intact bonds); each island of a
// Gameplay destructible becomes one DebrisBody entity (DebrisSettings::brittle: one body per chunk). Cosmetic destructibles get no bodies: presentation spawns
// its own shards from the Detached events. In the deterministic numeric mode the body moves with the integer
// integrator of Debris.h (GPU twin GpuDestructionDebris.h); in the float mode a physics bridge may own the motion
// (DebrisSettings::external, see engine/destruction/DestructionDebris.h). Chunk boxes stay as authored; the current
// box of a chunk is its box moved by the body's offset (chunkBox).
inline bool externalDebrisAllowed() {
#if NEMI_NUMERIC_FLOAT
    return true;
#else
    return false;  // deterministic mode: gameplay debris is simulation state, moved by the integer integrator
#endif
}
const DebrisSettings& debrisSettings(const World& world);
// Offset of a body since spawn, in metres.
Vec3 debrisOffset(const DebrisBody& b);
world::Bounds debrisBox(const DebrisBody& b);
// Where a point given in the spawn frame of a body is now: rotated about the spawn centre, moved with the body.
Vec3 debrisTransform(const DebrisBody& b, Vec3 p);
// The current box of a chunk: authored box, moved and rotated with its debris body (if any); the box of the rotated box.
world::Bounds chunkBox(const World& world, Entity chunk);
// After publish: spawn bodies for this tick's islands, break up what landed hard, then advance the integrator and retire old bodies.
void debrisStage(World& world, std::uint32_t tick);
// Float mode bridge input: the bodies a physics owner moves (external), in packed order.
std::vector<Entity> externalDebris(const World& world);
// Float mode bridge output: pose of an external body (centre in metres, unit quaternion x,y,z,w). Ages the body and
// expires it at its lifetime; false for a non-external or dead body or a pose outside +-2^30 Q8.
bool setDebrisPose(World& world, Entity body, Vec3 centre, const std::array<Real, 4>& rotation, bool resting);

// ---- output ----
enum class EventKind : std::uint8_t { Broken = 0, Detached = 1 };
struct Event {
    EventKind kind = EventKind::Broken;
    Entity chunk = kNullEntity;
    std::uint64_t key = 0;
    std::uint32_t tick = 0;
};
// Pending events, Broken before Detached, each in packed entity order.
std::vector<Event> pending(const World& world);
// Acknowledge only after the consequence (collider removed, debris spawned, ...) is durably handled.
bool acknowledge(World& world, const Event& event);
// The union of everything that changed in the last processed tick (nullopt if nothing did).
std::optional<world::Bounds> dirtyRegion(const World& world);

struct Stats {
    std::size_t destructibles = 0, chunks = 0, active = 0, dormant = 0, broken = 0, detached = 0;
    std::size_t pendingBonds = 0, queuedDamage = 0, pendingEvents = 0;
    std::size_t debrisBodies = 0, restingBodies = 0, externalBodies = 0, goneChunks = 0, droppedIslands = 0;
};
Stats stats(const World& world);

void registerPersistence(Simulation& sim);
// Install once in Simulation::setup: apply -> load -> fracture.support -> publish -> debris. Also installs FRACTURE (do not install it a second time).
void install(Simulation& sim);

}  // namespace nemi::destruction
