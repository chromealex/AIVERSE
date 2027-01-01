// One world on several servers. Each server owns whole regions; an entity belongs to the server that owns the region it
// stands in, and every server derives that owner from the same region map on the same tick, so there is always exactly
// one. The servers run tick by tick together: before tick T each of them has the message of every other server for T
// with the entities that crossed over, copies of the entities next to its border, effects on others and region moves.
// The result is bit for bit the world one server would compute (docs/distributed-world.md).
//
// Everything a server needs to continue is on disk before its messages leave: a snapshot now and then, the messages it
// received and the orders it took. A server that died repeats its last ticks from there, sends the same messages again
// and the others drop what they already have. While it is away the world waits; nothing is guessed.
//
// A game gives WorldShardRules: its components, where an entity is, and one step. The step writes only entities of this
// server and reads others through `seen`, the state at the start of the tick.
// Owners of regions, what is near a point and the packets are Fledge: engine/fledge/world_regions.fdg.
// GPU-TWIN: exempt — message exchange, durable records and ownership bookkeeping; the step belongs to the game.
#pragma once
#include "engine/core/Archive.h"
#include "engine/core/ECS.h"
#include "engine/core/Fixed.h"
#include "engine/mechanics/world/RegionEntityLedger.h"
#include "engine/net/shard/ShardJournal.h"
#include <array>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace nemi::net::shard {
using EntityId = world::RegionEntityId;
using world::Cell;

// The stable name of an entity in every server and every restart. Entity handles are local, so a component refers to
// another entity by this number.
struct ShardId { EntityId id = 0; };

// The components an entity takes along when it moves to another server: field by field with io(Archive&, T&), like a save.
class ShardComponents {
public:
    // `visible`: servers next to the border may read it.
    template <class T> void add(std::string id, bool visible = false, uint32_t version = 1) {
        list_.push_back({std::move(id), version, visible,
            [](const World& w, Entity e, std::string& out) {
                const T* value = w.tryGetConst<T>(e);
                if (!value) return false;
                T copy = *value;
                Archive a(&out);
                io(a, copy);
                return true;
            },
            [](World& w, Entity e, const std::string& in) {
                T value{};
                Archive a(in);
                io(a, value);
                if (!a.ok() || a.remaining()) return false;
                w.add<T>(e, std::move(value));
                return true;
            }});
    }
private:
    friend class WorldShard;
    struct Entry {
        std::string id;
        uint32_t version;
        bool visible;
        bool (*write)(const World&, Entity, std::string&);
        bool (*read)(World&, Entity, const std::string&);
    };
    std::vector<Entry> list_;
};

// What one entity does to another, wherever that one lives. It arrives at the start of the next tick, sorted by target,
// source and order, also when both are on one server. An order of a player is an effect whose source is the player.
struct Effect {
    EntityId target = 0, source = 0;
    uint32_t order = 0, kind = 0;
    std::string value;
    bool operator==(const Effect&) const = default;
};

// Region -> server. Regions are columns of cellSize metres (Cell.y stays 0). A region that is not listed belongs to
// server 0.
class RegionMap {
public:
    void set(Cell cell, uint16_t server) { owners_[cell] = server; }
    uint16_t ownerOf(Cell cell) const { const auto it = owners_.find(cell); return it == owners_.end() ? uint16_t(0) : it->second; }
    const std::map<Cell, uint16_t>& cells() const { return owners_; }
    // Columns from -reach to reach-1 in x and z, split between the servers in strips or, for a square number, in blocks.
    static RegionMap split(int servers, int reach);
private:
    std::map<Cell, uint16_t> owners_;
};
struct RegionMove { Cell cell; uint16_t to = 0; bool operator==(const RegionMove&) const = default; };

// The region that is worth moving from the busiest server to a less busy neighbour, or nothing. Every server computes
// the same answer from the same counts, so no server is in charge.
std::optional<RegionMove> balanceMove(const RegionMap& map, int servers, const std::map<Cell, uint32_t>& load);

struct Neighbour { EntityId id = 0; Vec3 at{}; Entity entity; }; // `entity` lives in ShardTick::seen()

class ShardTick {
public:
    uint64_t tick() const { return tick_; }
    World& world() { return *world_; }            // the entities of this server; the only thing a step may change
    const World& seen() const { return *seen_; }  // visible components of own and nearby entities at the start of the tick
    const std::map<EntityId, Entity>& owned() const { return *owned_; }
    const Neighbour* find(EntityId id) const;     // own or near the border; null for one far away or gone
    // Entities within `radius` (at most the halo) of a point inside this server's regions, by id.
    void near(Vec3 at, Real radius, std::vector<Neighbour>& out) const;
    void emit(EntityId source, EntityId target, uint32_t kind, std::string value);
    Entity spawn(EntityId parent);                // a new entity; its id depends on the parent and the tick only
    void remove(EntityId id);
private:
    friend class WorldShard;
    uint64_t tick_ = 0;
    World* world_ = nullptr;
    const World* seen_ = nullptr;
    std::map<EntityId, Entity>* owned_ = nullptr;
    const std::vector<Neighbour>* list_ = nullptr;
    std::vector<Vec3> places_;                    // of list_, with the squares they stand in (world_regions.fdg)
    std::vector<std::array<int32_t, 3>> squares_;
    std::vector<int32_t> next_;
    mutable std::vector<int32_t> found_;
    Real halo_{};
    std::vector<Effect> effects_;
    std::map<EntityId, uint32_t> emitted_, born_;
    std::vector<EntityId> removed_;
    std::map<EntityId, Entity> fresh_;
    mutable std::string fault_;
};

struct WorldShardRules {
    std::string name;                             // servers with different rules refuse each other
    uint32_t version = 1;
    int cellSize = 32;                            // metres
    Real halo = 8_fx;                             // how far a step may look past the border
    ShardComponents components;                   // world-wide state is an entity too
    std::function<Vec3(const World&, Entity)> position; // from visible components only
    // The first world. Every server runs it and keeps what it owns.
    std::function<void(World&, const std::function<Entity(EntityId)>& create)> populate;
    std::function<void(ShardTick&, EntityId, Entity, const Effect&)> apply;
    std::function<void(ShardTick&)> step;
    uint32_t snapshotEvery = 64, checksumEvery = 16, balanceEvery = 0; // ticks; 0 = never
};

struct WorldAudit { uint64_t tick = 0, checksum = 0, entities = 0; bool operator==(const WorldAudit&) const = default; };

struct ShardPacket { uint16_t to = 0; std::vector<uint8_t> bytes; };

struct ShardStats {
    uint64_t arrived = 0, left = 0, copies = 0, sentBytes = 0, resent = 0, regionsMoved = 0, refused = 0;
};

class WorldShard {
public:
    static constexpr size_t kPartBytes = 512 * 1024; // a tick message is cut into packets of this size
    static constexpr int kMaxServers = 64;

    // Starts server `index` of `servers`, or continues it when the journal holds one. Null with a reason in `why`.
    static std::unique_ptr<WorldShard> open(const WorldShardRules& rules, int index, int servers, const RegionMap& map,
                                            ShardJournal& journal, std::string* why = nullptr, size_t partBytes = kPartBytes);

    void receive(const uint8_t* data, size_t n);  // a packet of another server, in any order, any number of times
    // Runs ticks while the messages for them are here, up to `goal`, writes the journal and queues packets.
    void update(uint64_t nowMs, uint64_t goal);
    bool poll(ShardPacket& out);
    // True once the order is on disk. It reaches its target on any server with the next tick.
    bool order(Effect effect);
    bool moveRegion(Cell cell, uint16_t to);

    uint64_t tick() const { return tick_; }       // ticks done
    int index() const { return index_; }
    uint32_t incarnation() const { return incarnation_; } // 1 for the first start, one more after every restart
    const RegionMap& regions() const { return map_; }
    const World& world() const { return world_; }
    const std::map<EntityId, Entity>& owned() const { return owned_; }
    const std::deque<WorldAudit>& audits() const { return audits_; } // of the whole world, the newest last
    WorldAudit own() const;                       // of this server's part now
    const std::vector<Effect>& effects() const { return effects_; } // made by the last tick, on their way
    const ShardStats& stats() const { return stats_; }
    const std::string& fault() const { return fault_; } // not empty: the server stopped and must be opened again
    // Servers whose message for the current tick is still missing.
    std::vector<uint16_t> waitingFor() const;

private:
    struct EntityState { EntityId id = 0; std::vector<std::pair<uint16_t, std::string>> parts; };
    struct Message;
    struct Waiting { uint16_t to = 0; uint64_t tick = 0; std::string bytes; uint64_t sentAt = 0; bool sent = false; };
    struct Parts { uint16_t count = 0, have = 0; std::vector<std::string> bytes; };
    struct Orders { std::vector<Effect> effects; std::vector<RegionMove> moves; };
    enum class Record : uint8_t { Start = 1, Input, Order, Closed };
    friend struct ShardCodec;

    WorldShard(const WorldShardRules& rules, int index, int servers, ShardJournal& journal, size_t partBytes);
    bool start(const RegionMap& map, std::string& why);
    bool restore(const std::string& snapshot, const std::vector<std::string>& records, std::string& why);
    std::string snapshot() const;
    bool flush();
    void fail(std::string why);
    EntityState capture(EntityId id, Entity e, bool visibleOnly) const;
    Entity install(World& to, const EntityState& s, bool visibleOnly) const;
    void compose();
    bool step();
    void accept(uint16_t from, uint64_t tick, std::string bytes);
    void send(uint16_t to, uint8_t kind, uint64_t tick, const char* data, size_t n, uint16_t part, uint16_t parts);
    bool take(uint64_t at, Orders order);

    WorldShardRules rules_;
    int index_, servers_;
    ShardJournal& journal_;
    size_t partBytes_;
    uint64_t lease_ = 0, contract_ = 0;
    uint32_t incarnation_ = 0;
    World world_;
    std::map<EntityId, Entity> owned_;
    RegionMap map_;
    uint64_t tick_ = 0, first_ = 0;               // entities of the whole first world
    uint64_t spawned_ = 0, removed_ = 0;
    std::vector<Effect> effects_;                 // made by the last step, not sent yet
    std::map<uint64_t, Orders> orders_;           // on disk, by the tick that takes them
    bool composed_ = false;                       // the message for the current tick is made
    uint64_t closed_ = 0;                         // on disk: orders for ticks before this one may have left
    std::string self_;                            // the common part of this server's message for the current tick
    std::vector<EntityState> views_;              // what this server's step sees of the entities it held
    std::map<uint64_t, std::map<uint16_t, std::string>> inbox_;
    std::map<std::pair<uint16_t, uint64_t>, Parts> parts_;
    std::deque<Waiting> outbox_;
    std::vector<std::pair<uint16_t, uint64_t>> acks_;
    std::vector<std::string> pending_;            // records not on disk yet
    std::deque<ShardPacket> packets_;
    std::deque<WorldAudit> audits_;
    ShardStats stats_;
    std::string fault_;
};
} // namespace nemi::net::shard
