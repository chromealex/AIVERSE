// The regions of a world on several servers (engine/net/shard/WorldShard.h, engine/fledge/world_regions.fdg): who owns what, which region
// moves, what is near a point, and packets that come damaged, late or from a stranger. The sums are those of the C++ which these rules
// replaced; the worlds themselves are held against one server by tests/shard.
#include "engine/net/shard/ShardTrial.h"

#include <cstdio>
#include <cstring>

using namespace nemi;
using namespace nemi::net::shard;

namespace {
uint64_t seed = 11, sum = kFnv64Offset;
int fails = 0;
uint32_t R(uint32_t n) { seed = seed * 6364136223846793005ull + 1442695040888963407ull; return uint32_t(seed >> 33) % n; }
void add(uint64_t v) { sum = fnv1a64Le(sum, v); }
void check(const char* what, uint64_t fixed, uint64_t floating) {
    const uint64_t want = kNumericMode == NumericMode::Deterministic ? fixed : floating;
    std::printf("%s 0x%016llx\n", what, static_cast<unsigned long long>(sum));
    if (want && want != sum) { ++fails; std::printf("FAIL %s: wanted 0x%016llx\n", what, static_cast<unsigned long long>(want)); }
    sum = kFnv64Offset;
}

void maps() {
    for (int servers = 1; servers <= 64; ++servers) for (int reach = 0; reach < 9; ++reach) {
        const auto map = RegionMap::split(servers, reach);
        for (const auto& [c, s] : map.cells()) { add(uint64_t(uint32_t(c.x)) << 32 | uint32_t(c.z)); add(s); }
    }
    for (int n = 0; n < 4000; ++n) {
        const int servers = 1 + int(R(9)), reach = 1 + int(R(5));
        auto map = RegionMap::split(servers, reach);
        for (uint32_t k = R(20); k > 0; --k) {
            const int x = int(R(12)) - 6, z = int(R(12)) - 6;
            map.set({x, 0, z}, uint16_t(R(uint32_t(servers))));
        }
        std::map<world::Cell, uint32_t> load;
        for (uint32_t k = R(60); k > 0; --k) {
            const int x = int(R(14)) - 7, z = int(R(14)) - 7;
            load[{x, 0, z}] = R(3) ? R(40) : R(1000);
        }
        const auto m = balanceMove(map, servers, load);
        add(m.has_value());
        if (m) { add(uint64_t(uint32_t(m->cell.x)) << 32 | uint32_t(m->cell.z)); add(m->to); }
    }
}

// A world whose step looks around with every radius up to the halo, also from places where nobody stands.
WorldShardRules lookers(int size, Real halo, uint64_t* out) {
    auto rules = crowdRules({260, 3, size, 5, false, 6});
    rules.halo = halo;
    const auto step = rules.step;
    rules.step = [step, halo, out](ShardTick& t) {
        std::vector<Neighbour> near;
        uint64_t h = *out;
        for (const auto& [id, e] : t.owned()) {
            const auto* me = t.find(id);
            const uint64_t luck = splitMix64(id + t.tick() * 977);
            const Vec3 at = me->at + Vec3{Real::fromRatio(int64_t(luck % 200) - 100, 50), 0_fx, Real::fromRatio(int64_t(luck >> 20) % 200 - 100, 50)};
            t.near(luck & 1024 ? me->at : at, halo * Real::fromRatio(int64_t(luck >> 40) % 11, 10), near);
            h = fnv1a64Le(h, near.size());
            for (const auto& n : near) h = fnv1a64Le(h, n.id);
        }
        *out = h;
        step(t);
    };
    return rules;
}

void worlds() {
    for (int n = 0; n < 10; ++n) {
        const int servers = 1 + int(R(9)), size = 4 + int(R(20)), reach = 3;
        const Real halo = Real::fromRatio(int64_t(R(20)) + 30, 10);
        uint64_t seen = kFnv64Offset;
        ShardCluster c(lookers(size, halo, &seen), servers, RegionMap::split(servers, reach), {R(6), R(9), R(60)}, uint64_t(n) + 1, 64 + R(3000));
        add(c.run(60, 4000));
        WorldAudit all;
        std::string why;
        add(c.whole(all, why));
        add(all.checksum); add(all.entities); add(seen);
        for (int i = 0; i < servers; ++i) if (const auto* s = c.server(i)) {
            const auto& t = s->stats();
            for (const uint64_t v : {t.arrived, t.left, t.copies, t.sentBytes, t.resent, t.regionsMoved, t.refused}) add(v);
            for (const auto& [cell, to] : s->regions().cells()) add(uint64_t(uint32_t(cell.x)) << 32 ^ uint32_t(cell.z) ^ uint64_t(to) << 20);
        }
    }
}

// Two servers whose packets go through a hand that spoils some of them.
void packets() {
    for (int n = 0; n < 60; ++n) {
        MemoryJournal ja, jb;
        const auto rules = crowdRules({40, 1, 16, 3, false, 0});
        auto a = WorldShard::open(rules, 0, 2, RegionMap::split(2, 1), ja), b = WorldShard::open(rules, 1, 2, RegionMap::split(2, 1), jb);
        std::vector<ShardPacket> old;
        for (uint64_t now = 0; now < 1200; now += 40) {
            for (auto* s : {a.get(), b.get()}) {
                s->update(now, 20);
                for (ShardPacket p; s->poll(p);) {
                    for (const uint8_t v : p.bytes) sum = (sum ^ v) * kFnv64Prime;
                    old.push_back(p);
                    if (!R(3)) old.push_back(old[R(uint32_t(old.size()))]);
                }
            }
            for (uint32_t k = R(14); k > 0 && !old.empty(); --k) {
                const uint32_t i = R(uint32_t(old.size()));
                auto p = old[i];
                if (!R(4)) old.erase(old.begin() + i);
                if (!R(3)) {
                    const uint32_t at = R(R(2) ? 40 : uint32_t(p.bytes.size()));
                    if (at < p.bytes.size()) p.bytes[at] = uint8_t(R(3));
                    if (!R(4)) p.bytes.resize(R(uint32_t(p.bytes.size()) + 4));
                    if (R(3) && p.bytes.size() >= 8) {   // a sum that fits
                        const uint64_t h = fnv1a64(p.bytes.data(), p.bytes.size() - 8);
                        for (size_t j = 0; j < 8; ++j) p.bytes[p.bytes.size() - 8 + j] = uint8_t(h >> (8 * j));
                    }
                }
                auto* s = R(9) ? (p.to ? b.get() : a.get()) : a.get();
                s->receive(p.bytes.data(), p.bytes.size());
                add(s->stats().refused); add(s->tick()); add(s->fault().size());
            }
        }
        add(a->own().checksum); add(b->own().checksum);
    }
}
} // namespace

int main() {
    maps();
    check("maps", 0x68f1dd4e0a687171ull, 0x68f1dd4e0a687171ull);
    worlds();
    check("worlds", 0xa320467345f2de6aull, 0);
    packets();
    check("packets", 0x699db858f1128f5bull, 0);
    std::puts(fails ? "world regions: FAILED" : "world regions: OK");
    return fails ? 1 : 0;
}
