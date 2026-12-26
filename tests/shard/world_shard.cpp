// One world on several servers equals the world of one server, whatever the network loses and whenever a server stops.
#include "engine/net/shard/ShardTrial.h"
#include <cstdio>
#include <cstdlib>
#ifndef __EMSCRIPTEN__
#include <filesystem>
#include <random>
#include <fstream>
#endif
using namespace aiverse;
using namespace aiverse::net::shard;

#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #c); std::exit(1); } } while (0)

static WorldAudit alone(const CrowdOptions& crowd, uint64_t ticks) {
    ShardCluster one(crowdRules(crowd), 1, RegionMap::split(1, crowd.reach));
    CHECK(one.run(ticks));
    WorldAudit a; std::string why;
    CHECK(one.whole(a, why) && one.coins() == uint64_t(crowd.people) * 10);
    return a;
}

static void sameWorld() {
    const CrowdOptions crowd{300, 2, 16, 5};
    const auto expected = alone(crowd, 400);
    CHECK(expected.entities != 300);
    for (const int servers : {2, 3, 4, 9}) {
        for (const auto net : {ShardNetwork{}, ShardNetwork{20, 20, 100}}) {
            // Small packets: every message arrives in many parts.
            ShardCluster many(crowdRules(crowd), servers, RegionMap::split(servers, 2), net, uint64_t(servers), net.lossPercent ? 700 : WorldShard::kPartBytes);
            CHECK(many.run(400));
            WorldAudit a; std::string why;
            CHECK(many.whole(a, why));
            CHECK(a == expected && many.coins() == 3000);
            uint64_t arrived = 0, left = 0;
            for (int i = 0; i < servers; ++i) { arrived += many.server(i)->stats().arrived; left += many.server(i)->stats().left; }
            CHECK(arrived == left && arrived > 100);
        }
    }
}

// Server 1 stops at every single write of its journal in turn, once before and once after the bytes are safe.
static void everyStop() {
    const CrowdOptions crowd{60, 1, 12, 9};
    constexpr uint64_t ticks = 70; // two snapshots
    const auto expected = alone(crowd, ticks);
    ShardCluster calm(crowdRules(crowd), 3, RegionMap::split(3, 1), {}, 1);
    CHECK(calm.run(ticks));
    const auto writes = calm.journal(1).writes();
    CHECK(writes > ticks);
    for (uint64_t at = 1; at <= writes; ++at) for (const bool stored : {false, true}) {
        ShardCluster many(crowdRules(crowd), 3, RegionMap::split(3, 1), {}, 1);
        many.reviveAtOnce = true;
        many.journal(1).stopAt(at + 1, stored);
        CHECK(many.run(ticks, 5000));
        WorldAudit a; std::string why;
        CHECK(many.whole(a, why) && a == expected && many.coins() == 600);
        CHECK(at >= writes || many.stops == 1);
    }
    // All servers at once, again and again.
    ShardCluster many(crowdRules(crowd), 3, RegionMap::split(3, 1), {10, 10, 60}, 3);
    many.reviveAtOnce = true;
    Random r(4);
    for (int i = 0; i < 5000 && many.server(0)->tick() < ticks; ++i) {
        many.round(ticks);
        if (r.below(8) == 0) { for (int s = 0; s < 3; ++s) { many.kill(s); CHECK(many.revive(s)); } }
    }
    CHECK(many.run(ticks) && many.stops > 30);
    WorldAudit a; std::string why;
    CHECK(many.whole(a, why) && a == expected);
}

// Orders and moved regions given to any server take part once, also when that server stops right after it said yes.
static void ordersAndRegions() {
    const CrowdOptions crowd{120, 2, 16, 3};
    const auto rules = crowdRules(crowd);
    ShardCluster one(rules, 1, RegionMap::split(1, 2)), many(rules, 4, RegionMap::split(4, 2));
    std::string call; { Archive a(&call); Vec3 v{20_fx, 0_fx, 20_fx}; io(a, v); }
    uint32_t moves = 0;
    for (uint64_t t = 1; t <= 200; ++t) {
        if (t % 10 == 0) {
            const Effect e{EntityId(t / 2), 900, uint32_t(t), kCallEffect, call};
            CHECK(one.server(0)->order(e) && many.server(int(t / 10) % 4)->order(e));
            CHECK(many.server(1)->moveRegion({int32_t(t / 10) % 4 - 2, 0, 0}, uint16_t(t / 10 % 4)));
            for (int i = 0; i < 4; ++i) { many.kill(i); CHECK(many.revive(i)); }
        }
        CHECK(one.run(t) && many.run(t));
        moves = std::max<uint32_t>(moves, uint32_t(many.server(2)->stats().regionsMoved));
        WorldAudit a, b; std::string why;
        CHECK(one.whole(a, why) && many.whole(b, why) && a == b);
        for (int i = 1; i < 4; ++i) CHECK(many.server(i)->regions().cells() == many.server(0)->regions().cells());
    }
    CHECK(moves > 0);
    CHECK(!many.server(0)->moveRegion({0, 0, 0}, 4));
}

// Everybody walks to one corner: the servers share that corner without anyone in charge.
static void balance() {
    CrowdOptions crowd{400, 4, 8, 2}; crowd.gather = true; crowd.balanceEvery = 10;
    ShardCluster many(crowdRules(crowd), 4, RegionMap::split(4, 4));
    CHECK(many.run(600));
    size_t most = 0, all = 0;
    for (int i = 0; i < 4; ++i) { most = std::max(most, many.server(i)->owned().size()); all += many.server(i)->owned().size(); }
    crowd.balanceEvery = 0;
    ShardCluster fixed(crowdRules(crowd), 4, RegionMap::split(4, 4));
    CHECK(fixed.run(600));
    size_t before = 0;
    for (int i = 0; i < 4; ++i) before = std::max(before, fixed.server(i)->owned().size());
    std::printf("busiest server: %zu of %zu, without moving regions %zu\n", most, all, before);
    CHECK(most * 3 < before * 2);
    WorldAudit a, b; std::string why;
    CHECK(many.whole(a, why) && fixed.whole(b, why) && a == b); // who owns what does not change the world
}

static void refusals() {
    const CrowdOptions crowd{20, 1, 12, 1};
    MemoryJournal journal;
    std::string why;
    auto first = WorldShard::open(crowdRules(crowd), 0, 1, RegionMap::split(1, 1), journal, &why);
    CHECK(first);
    first->update(0, 10);
    CHECK(first->tick() == 10);
    // The replacement takes the journal; the old server can neither run on nor take an order.
    auto second = WorldShard::open(crowdRules(crowd), 0, 1, RegionMap::split(1, 1), journal, &why);
    CHECK(second && second->incarnation() == 2);
    CHECK(!first->order({1, 2, 3, 4, {}}) && !first->fault().empty());
    // Other rules do not continue this world.
    auto other = crowdRules(crowd); other.version = 2;
    CHECK(!WorldShard::open(other, 0, 1, RegionMap::split(1, 1), journal, &why) && why.find("rules") != std::string::npos);
    // Servers with other rules, broken packets and packets from nowhere do nothing.
    MemoryJournal ja, jb;
    auto a = WorldShard::open(crowdRules(crowd), 0, 2, RegionMap::split(2, 1), ja), b = WorldShard::open(other, 1, 2, RegionMap::split(2, 1), jb);
    b->update(0, 1);
    ShardPacket p;
    CHECK(b->poll(p));
    a->receive(p.bytes.data(), p.bytes.size());
    CHECK(a->stats().refused == 1);
    a->update(0, 1);
    while (a->poll(p)) for (size_t i = 0; i < p.bytes.size(); i += 7) { auto bad = p.bytes; bad[i] ^= 4; b->receive(bad.data(), bad.size()); b->receive(p.bytes.data(), i); }
    CHECK(a->fault().empty() && b->fault().empty() && a->tick() == 0 && a->waitingFor() == std::vector<uint16_t>{1});
    // A step that looks farther than the halo would see a different world on several servers.
    auto far = crowdRules(crowd);
    far.step = [](ShardTick& t) { std::vector<Neighbour> n; t.near({}, 100_fx, n); };
    MemoryJournal jf;
    auto f = WorldShard::open(far, 0, 1, RegionMap::split(1, 1), jf);
    f->update(0, 1);
    CHECK(f->fault().find("halo") != std::string::npos);
}

#ifndef __EMSCRIPTEN__
// The journal in files: a restart continues, a record cut at any byte is dropped, a damaged one is refused.
static void files() {
    namespace fs = std::filesystem;
    const auto dir = fs::temp_directory_path() / ("aiverse-shard-" + std::to_string(std::random_device{}()));
    const CrowdOptions crowd{30, 1, 12, 6};
    const auto rules = crowdRules(crowd);
    const auto map = RegionMap::split(1, 1);
    std::string why;
    std::vector<WorldAudit> at;
    {
        auto journal = openFileJournal(dir.string());
        auto s = WorldShard::open(rules, 0, 1, map, *journal, &why);
        CHECK(s);
        for (uint64_t t = 0; t <= 80; ++t) { s->update(t, t); at.push_back(s->own()); if (t % 9 == 5) CHECK(s->order({3, 900, uint32_t(t), kCoinEffect, std::string(4, '\0')})); }
        auto rival = openFileJournal(dir.string());
        CHECK(!WorldShard::open(rules, 0, 1, map, *rival, &why) && why.find("in use") != std::string::npos);
    }
    const auto wal = dir / "world.3.wal"; // the first world, tick 32, tick 64
    CHECK(fs::exists(wal) && fs::exists(dir / "world.3.snapshot") && !fs::exists(dir / "world.2.wal"));
    std::string bytes; { std::ifstream in(wal, std::ios::binary); bytes.assign(std::istreambuf_iterator<char>(in), {}); }
    const auto open = [&](const std::string& content) {
        { std::ofstream out(wal, std::ios::binary | std::ios::trunc); out << content; }
        auto journal = openFileJournal(dir.string());
        why.clear();
        auto s = WorldShard::open(rules, 0, 1, map, *journal, &why);
        if (!s) return false;
        CHECK(s->tick() == 64);
        s->update(0, 80);
        return true;
    };
    for (size_t n = 0; n <= bytes.size(); n += 5) CHECK(open(bytes.substr(0, n)));
    CHECK(open(bytes));
    { auto journal = openFileJournal(dir.string()); auto s = WorldShard::open(rules, 0, 1, map, *journal, &why); CHECK(s); s->update(0, 80); CHECK(s->own() == at[80]); }
    auto bad = bytes; bad[30] = char(bad[30] ^ 1);
    CHECK(!open(bad) && why.find("damaged") != std::string::npos);
    fs::remove_all(dir);
}
#endif

int main() {
    sameWorld();
    everyStop();
    ordersAndRegions();
    balance();
    refusals();
#ifndef __EMSCRIPTEN__
    files();
#endif
    const auto r = shardTrial({});
    std::printf("trial: %s%s, %llu ticks, %llu people, %llu moved between servers, %u stops\n", r.same ? "same world" : "different: ", r.why.c_str(),
                (unsigned long long)r.ticks, (unsigned long long)r.entities, (unsigned long long)r.moved, r.stops);
    CHECK(r.same && r.stops == 3 && r.moved > 50);
    std::puts("world shard: OK");
}
