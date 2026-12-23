// A trial of a distributed world inside one process: several servers with journals in memory, a network that loses,
// repeats and reorders packets, and servers that stop in the middle of a write. The same crowd also runs on one server;
// the world must be the same bit for bit. Used by the tests, the agent operation and the web demo.
#pragma once
#include "engine/core/Random.h"
#include "engine/net/shard/WorldShard.h"

namespace aiverse::net::shard {

// The trial world: people walk between places, step aside for each other, throw coins to someone near, have children
// and leave: who leaves says so first, so nobody throws him a coin, and hands over his purse. The coins of the world, with those in the air, never change.
struct Walker { Vec3 at{}, speed{}, goal{}; uint32_t stage = 0, leaving = 0; };
struct Purse { uint32_t coins = 0, given = 0, got = 0; };
inline void io(Archive& a, Walker& w) { a(w.at, w.speed, w.goal, w.stage, w.leaving); }
inline void io(Archive& a, Purse& p) { a(p.coins, p.given, p.got); }
inline constexpr uint32_t kCoinEffect = 1, kCallEffect = 2; // kCallEffect: everybody told so walks to the place in `value`

struct CrowdOptions { int people = 200; int reach = 2, cellSize = 16; uint64_t seed = 1; bool gather = false; uint32_t balanceEvery = 0; };
WorldShardRules crowdRules(const CrowdOptions& options);

struct ShardNetwork { uint32_t lossPercent = 0, repeatPercent = 0; uint32_t delayMs = 0; };

class ShardCluster {
public:
    ShardCluster(WorldShardRules rules, int servers, const RegionMap& map, ShardNetwork network = {}, uint64_t seed = 1, size_t partBytes = WorldShard::kPartBytes);
    // One round of the virtual clock: packets arrive, servers continue up to `goal` ticks.
    void round(uint64_t goal, uint32_t ms = 20);
    bool run(uint64_t goal, uint64_t roundsAtMost = 1000000); // false: a server stopped and stayed down, or no progress
    void kill(int i);
    bool revive(int i);
    int servers() const { return int(nodes_.size()); }
    const WorldShard* server(int i) const { return nodes_[size_t(i)].shard.get(); } // null while down
    WorldShard* server(int i) { return nodes_[size_t(i)].shard.get(); }
    MemoryJournal& journal(int i) { return *nodes_[size_t(i)].journal; }
    bool reviveAtOnce = false; // a server that stops comes back in the next round
    uint32_t stops = 0;
    // Everybody at the same tick: the whole world by entity number. Fails when someone has two owners.
    bool whole(WorldAudit& out, std::string& why) const;
    const std::string& trouble() const { return trouble_; }
    uint64_t coins() const; // with those in the air when everybody stands at the same tick

private:
    struct Node { std::unique_ptr<MemoryJournal> journal; std::unique_ptr<WorldShard> shard; };
    struct Flying { uint64_t at = 0, order = 0; ShardPacket packet; };
    WorldShardRules rules_;
    RegionMap map_;
    ShardNetwork network_;
    size_t partBytes_;
    Random random_;
    uint64_t now_ = 0, order_ = 0;
    std::vector<Node> nodes_;
    std::vector<Flying> air_;
    std::string trouble_;
};

struct TrialResult {
    bool same = false;         // equal to one server at every checksum and at the end
    std::string why;
    uint64_t ticks = 0, checksum = 0, entities = 0, moved = 0, copies = 0, resent = 0, regionsMoved = 0, bytes = 0;
    uint32_t stops = 0;
};
struct TrialOptions { CrowdOptions crowd; int servers = 4; uint64_t ticks = 300; uint32_t stops = 3; ShardNetwork network{5, 5, 40}; };
TrialResult shardTrial(const TrialOptions& options);
} // namespace aiverse::net::shard
