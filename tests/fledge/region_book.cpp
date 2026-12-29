// Who owns what in the regions of the world, in Fledge (region_book.fdg) against the C++ before: random things that come, go and move alone and
// together, transactions that go through and that are taken back, saves, copies, what is asked about changes, and rows that are taken out.
#include "engine/mechanics/world/RegionEntityLedger.h"
#include <chrono>
#include <cstdio>
#include <optional>
#include <random>
#include <algorithm>
#include <utility>

using namespace nemi;
using namespace nemi::world;
namespace {
struct Digest {
    uint64_t h = 1469598103934665603ull;
    void add(uint64_t v) { h = (h ^ v) * 1099511628211ull; }
    void add(const RegionEntityRecord& r) {
        for (const int v : {r.owner.x, r.owner.y, r.owner.z}) add(uint64_t(int64_t(v)));
        add(r.revision), add(r.live);
    }
    template <class List> void rows(const List& list) {
        add(list.size());
        for (const auto& [id, r] : list) add(id), add(r);
    }
    void all(const RegionEntityLedger& l) {
        rows(l.records());
        for (const uint64_t v : {l.lastRevision(), l.retiredFloor(), l.historyFloor(), l.nextIdentity(), uint64_t(l.liveCount()), uint64_t(l.tombstoneCount())}) add(v);
        for (const auto id : l.liveIds()) add(id);
    }
};
struct Dice {
    std::mt19937_64 g;
    int64_t in(int64_t low, int64_t high) { return low + int64_t(g() % uint64_t(high - low + 1)); }
    bool one(int n) { return in(1, n) == 1; }
};
int counted[8];

void play(Digest& d, uint64_t seed, int steps, int span) {
    Dice dice{std::mt19937_64(seed)};
    RegionEntityLedger l;
    std::optional<RegionEntityLedger> kept;
    const auto cell = [&] { return Cell{int32_t(dice.in(-2, 2)), int32_t(dice.in(-1, 0)), int32_t(dice.in(-2, 2))}; };
    const auto id = [&]() -> uint64_t { return dice.one(3) ? l.nextIdentity() : uint64_t(dice.in(0, span)); };
    const auto home = [&](uint64_t i) { const auto* r = l.find(i); return r && !dice.one(12) ? r->owner : cell(); };
    const auto act = [&](auto& on) {
        const uint64_t i = id();
        switch (dice.in(0, 4)) {
            case 0: case 1: d.add(on.spawn(i, cell())); break;
            case 2: { const bool done = on.despawn(i, home(i)); counted[0] += done; d.add(done); break; }
            case 3: { const bool done = on.transfer(i, home(i), cell()); counted[1] += done; d.add(done); break; }
            default: {
                std::vector<std::pair<uint64_t, Cell>> group;
                for (int64_t k = dice.in(0, 5); k > 0; --k)
                    if (const uint64_t j = l.liveCount() && !dice.one(9) ? *std::next(l.liveIds().begin(), dice.in(0, int64_t(l.liveCount()) - 1)) : id(); true) group.push_back({j, home(j)});
                const bool done = on.transferGroup(group, cell());
                counted[2] += done;
                d.add(done);
            }
        }
        const auto* r = l.find(i);
        d.add(r != nullptr);
        if (r) d.add(*r);
        d.add(l.isRetired(i));
    };
    for (int t = 0; t < steps; ++t) {
        switch (dice.in(0, 9)) {
            case 0: {
                std::optional<RegionEntityLedger::MutationCapture> seen;
                if (dice.one(2)) seen.emplace(l, dice.one(4) ? 3 : 1000);
                {
                    RegionEntityLedger::Transaction tx(l, dice.one(2));
                    for (int64_t k = dice.in(0, 12); k > 0; --k) act(tx);
                    d.rows(tx.mutations());
                    if (dice.one(2)) tx.commit(), ++counted[3];
                    else ++counted[4];
                }
                if (seen) d.add(seen->ok()), d.rows(seen->records());
                break;
            }
            case 1: {
                std::vector<uint64_t> same;
                const Cell from = cell(), to = cell();
                for (const auto i : l.activeIn(from)) if (dice.one(2)) same.push_back(i);
                std::shuffle(same.begin(), same.end(), std::minstd_rand(1)); // only the order of the input
                if (!same.empty() && dice.one(6)) same.push_back(same[0]);
                d.add(l.transfer(same, from, to));
                break;
            }
            case 2: {
                const uint64_t after = uint64_t(dice.in(0, int64_t(l.lastRevision()) + 1));
                const auto page = l.pageSince(after, size_t(dice.in(0, 9)));
                d.rows(page.changes), d.add(page.nextRevision), d.add(page.more), d.add(page.resetRequired);
                if (after >= l.historyFloor()) d.rows(l.since(after));
                break;
            }
            case 3:
                if (dice.one(4)) { const auto gone = l.compactRetired(uint64_t(dice.in(0, int64_t(l.lastRevision()) + 1)), size_t(dice.in(0, 20))); counted[5] += int(gone); d.add(gone); }
                break;
            case 4: {
                std::string bytes;
                { Archive a(&bytes); io(a, l); d.add(a.ok()); }
                for (const unsigned char c : bytes) d.add(c);
                if (dice.one(3)) bytes[size_t(dice.in(0, int64_t(bytes.size()) - 1))] ^= char(1 << dice.in(0, 7));
                RegionEntityLedger other;
                Archive a(std::as_const(bytes));
                io(a, other);
                d.add(a.ok()), d.all(other);
                counted[a.ok() ? 6 : 7]++;
                if (dice.one(3) && a.ok() && other.records() == l.records()) l = other;
                break;
            }
            case 5:
                if (dice.one(2)) kept = l;
                else if (kept) d.add(kept->sameState(l)), l = *kept;
                break;
            default: act(l);
        }
        if (dice.one(8)) d.all(l);
    }
    d.all(l);
}
template <class F> double fastest(F f) {
    double best = 1e30;
    for (int i = 0; i < 7; ++i) {
        const auto from = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count());
    }
    return best;
}
} // namespace

int main(int argc, char**) {
    if (argc > 1) {
        RegionEntityLedger l;
        std::printf("10000 come %.0f us\n", fastest([&] { l = {}; for (uint64_t i = 1; i <= 10000; ++i) l.spawn(i, {int32_t(i % 9), 0, 0}); }));
        std::printf("a copy %.0f us\n", fastest([&] { RegionEntityLedger c = l; if (c.size() == 1) std::puts(""); }));
        uint64_t sum = 0;
        std::printf("10000 found %.0f us\n", fastest([&] { for (uint64_t i = 1; i <= 10000; ++i) sum += l.find(i * 7919 % 10000 + 1)->revision; }));
        int32_t to = 0;
        std::printf("1000 move %.0f us\n", fastest([&] { ++to; RegionEntityLedger::Transaction tx(l); for (uint64_t i = 1; i <= 1000; ++i) tx.transfer(i * 7, l.find(i * 7)->owner, {to, 1, 0}); tx.commit(); }));
        std::printf("1000 move and go back %.0f us\n", fastest([&] { RegionEntityLedger::Transaction tx(l); for (uint64_t i = 1; i <= 1000; ++i) tx.transfer(i * 7, l.find(i * 7)->owner, {-1, 1, 0}); }));
        std::printf("the last 100 changes %.1f us\n", fastest([&] { sum += l.pageSince(l.lastRevision() - 100, 100).changes.size(); }));
        std::printf("saved %.0f us\n", fastest([&] { std::string s; Archive a(&s); io(a, l); sum += s.size(); }));
        return sum == 0;
    }
    const uint64_t before[2] = {0xe67142f303db570e, 0x7807e85dcbfb0a0b}; // of the C++
    Digest few, many;
    for (uint64_t seed = 1; seed <= 300; ++seed) play(few, seed, 200, 12);
    for (uint64_t seed = 1; seed <= 20; ++seed) play(many, seed, 3000, 400);
    std::printf("few %016llx many %016llx (gone %d moved %d together %d kept %d back %d taken out %d read %d refused %d)\n", (unsigned long long)few.h, (unsigned long long)many.h, counted[0],
                counted[1], counted[2], counted[3], counted[4], counted[5], counted[6], counted[7]);
    return few.h != before[0] || many.h != before[1];
}
