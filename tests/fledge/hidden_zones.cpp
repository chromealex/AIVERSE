// Hidden zones and decisions made at once in Fledge (engine/fledge/secret_rules.fdg) against numbers that the C++ gave before.
#include <cstdio>
#include <cstdlib>
#include <nemilib/mechanics/SecretState.h>
using namespace nemi;
using namespace nemi::lib::mechanics;

namespace {
struct Sum {
    uint64_t h = 1469598103934665603ull;
    void add(uint64_t v) { h = (h ^ v) * 1099511628211ull, h ^= h >> 29; }
    void add(const CommitDigest& d) {
        for (auto b : d.bytes) add(uint64_t(b));
    }
    template <class T> void bytes(T v) {
        std::string b;
        Archive a(&b);
        a(v);
        add(b.size());
        for (char c : b) add(uint64_t(uint8_t(c)));
    }
};

uint64_t zones(Random& g) {
    Sum s;
    SecretState t;
    t.secret = uint64_t(g.next()) << 32 | g.next();
    for (uint32_t i = 0, n = 1 + g.below(6); i < n; ++i) {
        SecretZone z;
        z.id = g.below(9), z.owner = g.below(5), z.visibility = Visibility(g.below(g.below(20) ? 4 : 6)), z.ordered = g.below(2);
        for (uint32_t k = g.below(4); k; --k) z.seats.push_back(int32_t(g.below(6)));
        s.add(uint64_t(addZone(t, z)));
    }
    const std::vector<int32_t> seats{0, 1, 2, 3, 4, 7};
    std::optional<ZoneReveal> kept;
    for (int i = 0; i < 40; ++i) {
        const int64_t zone = g.below(9), thing = int64_t(g.below(30)) * (g.below(9) ? 1 : 5000000000) - 1;
        std::vector<RevealEvent> told;
        s.add(uint64_t(placeObject(t, thing, zone, g.below(5) ? &told : nullptr, seats)));
        for (const auto& e : told) s.add(uint64_t(e.seat)), s.add(uint64_t(e.object)), s.add(uint64_t(e.zone));
        if (g.below(6) == 0) s.add(uint64_t(shuffleZone(t, zone, g.next())));
        if (g.below(6) == 0) kept = revealZone(t, zone);
        if (kept) {
            if (g.below(20) == 0) kept->objects.push_back(1);
            s.add(zoneCommitment(*kept)), s.add(uint64_t(verifyZoneReveal(currentZoneCommitment(t, kept->zone), *kept)));
        }
        if (g.below(4)) continue;
        const int32_t seat = seats[g.below(6)];
        const auto view = projectForSeat(t, seat);
        s.add(view.version), s.add(uint64_t(view.seat));
        for (const auto& z : view.zones) {
            s.add(uint64_t(z.zone)), s.add(z.count), s.add(z.commitment);
            for (const auto& o : z.objects) s.add(o.handle), s.add(uint64_t(o.object)), s.add(uint64_t(o.visible));
            if (z.objects.empty()) continue;
            const uint64_t handle = z.objects[g.below(uint32_t(z.objects.size()))].handle;
            const auto who = resolveHandle(t, g.below(5) ? seat : 3, z.zone, handle);
            s.add(uint64_t(who.has_value())), s.add(uint64_t(who.value_or(-9)));
        }
        s.add(uint64_t(valid(t)));
    }
    s.bytes(t);
    if (!t.objectZone.empty()) {
        const uint32_t how = g.below(5);
        auto some = std::next(t.objectZone.begin(), g.below(uint32_t(t.objectZone.size())));
        if (how == 0) some->second = g.below(9);
        if (how == 1) t.zoneObjects[some->second].push_back(77);
        if (how == 2) t.zones.erase(some->second);
        if (how == 3) t.objectZone[0] = some->second, t.zoneObjects[some->second].push_back(0);
    }
    s.add(uint64_t(valid(t)));
    return s.h;
}

template <class R, class Seal, class Send, class Show> uint64_t round(Random& g, R r, Seal seal, Send send, Show show) {
    Sum s;
    for (uint32_t i = g.below(5); i; --i) r.seats.push_back(int32_t(g.below(6)));
    r.deadline = g.below(40), r.defaultValue = int64_t(g.below(9)) - 4;
    std::map<int32_t, int64_t> value;
    for (uint32_t tick = 0; tick < 40; ++tick) {
        const int32_t seat = int32_t(g.below(6));
        if (!value.contains(seat)) value[seat] = int64_t(g.next()) - 5;
        const bool wrong = g.below(9) == 0;
        if (g.below(2)) s.add(uint64_t(send(r, seat, seal(seat, value[seat]))));
        else s.add(uint64_t(show(r, seat, value[seat] + wrong)));
        const auto all = g.below(3) ? std::nullopt : resolveRound(r, tick);
        s.add(uint64_t(all.has_value()));
        if (all)
            for (const auto& [who, v] : *all) s.add(uint64_t(who)), s.add(uint64_t(v));
        s.add(uint64_t(valid(r)));
        s.bytes(r);
        if (g.below(200) == 0) r.reveals[9] = 1;
        if (g.below(200) == 0) r.commits[int32_t(g.below(9))] = {};
    }
    return s.h;
}
uint64_t decisions(Random& g) {
    return round(g, CommitRound{}, [](int32_t seat, int64_t v) { return fnvCommit(v, uint64_t(seat) * 77); },
                 [](CommitRound& r, int32_t seat, uint64_t c) { return submitCommit(r, seat, c); },
                 [](CommitRound& r, int32_t seat, int64_t v) { return submitReveal(r, seat, v, uint64_t(seat) * 77); });
}
uint64_t sealed(Random& g) {
    CommitSalt salt;
    for (auto& b : salt.bytes) b = uint8_t(g.next());
    SecureCommitRound r;
    r.id = g.next();
    const uint64_t id = r.id;
    return round(g, r, [=](int32_t seat, int64_t v) { return seat == 5 ? CommitDigest{} : sha256Commit(id, seat, v, salt); },
                 [](SecureCommitRound& to, int32_t seat, const CommitDigest& c) { return submitCommit(to, seat, c); },
                 [=](SecureCommitRound& to, int32_t seat, int64_t v) { return submitReveal(to, seat, v, salt); });
}

using Part = uint64_t (*)(Random&);
constexpr Part parts[] = {zones, decisions, sealed};
constexpr const char* names[] = {"zones", "decisions", "sealed"};
} // namespace

int main(int argc, char** argv) {
    if (argc > 2) { // each case by itself: runs, seed
        for (int i = 0; i < std::atoi(argv[1]); ++i)
            for (size_t k = 0; k < 3; ++k) {
                Random g(uint64_t(i) + uint64_t(std::atoi(argv[2])) * 1000003, k);
                std::printf("%s %d %016llx\n", names[k], i, static_cast<unsigned long long>(parts[k](g)));
            }
        return 0;
    }
    constexpr uint64_t expected[] = {0x466fd534a4536928, 0x1b44fec35dce7b31, 0x5daaa4cfeef565ee};
    int failed = 0;
    for (size_t k = 0; k < 3; ++k) {
        Sum s;
        for (uint64_t i = 0; i < 200; ++i) {
            Random g(i, k);
            s.add(parts[k](g));
        }
        const bool good = s.h == expected[k];
        std::printf("%s %s 0x%016llx\n", good ? "ok  " : "FAIL", names[k], static_cast<unsigned long long>(s.h));
        failed += !good;
    }
    return failed ? 1 : 0;
}
