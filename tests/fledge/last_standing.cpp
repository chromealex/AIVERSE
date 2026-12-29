// The rules of the last one standing in Fledge (engine/fledge/last_field.fdg, last_table.fdg) against numbers that the C++ gave before: the circle, places under
// fire, crates, flights with their jumpers, the table of the teams and the waiting room, with rules and states that are wrong now and then.
#include "engine/mechanics/laststanding/LastStanding.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <type_traits>
using namespace nemi;
using namespace nemi::lib::mechanics;

namespace {
struct Sum {
    uint64_t h = 1469598103934665603ull;
    void add(uint64_t v) { h = (h ^ v) * 1099511628211ull, h ^= h >> 29; }
    void add(Real r) {
        uint64_t v = 0;
        std::memcpy(&v, &r, sizeof r);
        add(v);
    }
    void add(const LastStandingCircle& c) { add(c.center.x), add(c.center.y), add(c.radius); }
    void add(const Vec3& v) { add(v.x), add(v.y), add(v.z); }
    template <class S> void state(const S& s) { add(lastStandingHash(s)), add(valid(s)); }
};

Real part(Random& g, int least, int most) {
    const Real whole = Real::fromInt(g.range(least, most));
    return whole + (g.below(3) ? g.unit() : Real{});
}
uint32_t few(Random& g, uint32_t most) { return g.below(5) ? g.below(most) : 0; }
// Something wrong, about once in 60 times.
template <class T> void spoil(Random& g, T& to) {
    if (g.below(60)) return;
    if constexpr (std::is_same_v<T, Real>) {
        const Real odd[]{Real::fromInt(-3), Real{}, Real::fromInt(1000001), Real::fromInt(-1000001), Real::fromInt(20)};
        to = odd[g.below(5)];
    } else {
        const uint32_t odd[]{0, 1, 100000001, 4000000000u, 33};
        to = static_cast<T>(odd[g.below(5)]);
    }
}
LastStandingBounds bounds(Random& g) {
    LastStandingBounds b{{part(g, -900, 10), part(g, -900, 10)}, {part(g, 11, 900), part(g, 11, 900)}};
    spoil(g, b.min.x), spoil(g, b.max.y);
    return b;
}
LastStandingCircle circle(Random& g) {
    LastStandingCircle c{{part(g, -300, 300), part(g, -300, 300)}, part(g, 0, 700)};
    spoil(g, c.radius), spoil(g, c.center.x);
    return c;
}

uint64_t zone(Random& g) {
    Sum s;
    SafeZoneDef d;
    d.bounds = bounds(g), d.initial = circle(g), d.startTick = few(g, 40), d.centerPull = g.below(3) ? 1_fx : g.unit();
    d.preDamage = int32_t(few(g, 4)), d.preDamageInterval = 1 + g.below(9);
    Real r = d.initial.radius;
    for (uint32_t i = 0, n = g.below(40) ? 1 + g.below(6) : 33 * g.below(2); i < n; ++i) {
        SafeZonePhase p;
        p.waitTicks = few(g, 30), p.shrinkTicks = few(g, 40), p.radius = g.below(6) ? r * g.unit() : r, p.damage = int32_t(g.below(5)), p.damageInterval = 1 + g.below(12);
        if (g.below(4) == 0) p.center = Vec2{part(g, -500, 500), part(g, -500, 500)};
        spoil(g, p.waitTicks), spoil(g, p.radius), spoil(g, p.damageInterval);
        r = p.radius, d.phases.push_back(p);
    }
    spoil(g, d.startTick), spoil(g, d.centerPull), spoil(g, d.preDamageInterval), spoil(g, d.initial.radius);
    s.add(valid(d)), s.add(valid(d.bounds)), s.add(valid(d.initial));
    auto z = beginSafeZone(g.next());
    s.state(z);
    uint32_t tick = g.below(3);
    for (int i = 0; i < 60; ++i) {
        if (g.below(200) == 0) z.phase = g.below(40);
        if (g.below(200) == 0) z.stage = SafeZoneStage(g.below(6));
        if (g.below(200) == 0) z.from = circle(g);
        const auto events = stepSafeZone(d, z, tick);
        s.add(events.has_value());
        if (events)
            for (const auto& e : *events) s.add(uint64_t(e.kind)), s.add(e.phase), s.add(e.circle);
        s.state(z);
        const uint32_t then = tick + g.below(20);
        const auto now = safeZoneCircle(d, z, then);
        const Vec3 at{part(g, -600, 600), {}, part(g, -600, 600)};
        s.add(now), s.add(safeZoneTarget(d, z)), s.add(safeZoneTicksLeft(d, z, then)), s.add(uint64_t(safeZoneDamage(d, z, then))), s.add(outsideSafeZone(d, z, then, at));
        s.add(distanceOutside(now, at.xz())), s.add(insideCircle(now, at));
        tick += g.below(9) ? 1 + g.below(12) : 0;
    }
    return s.h;
}

uint64_t fire(Random& g) {
    Sum s;
    BombardmentDef d;
    d.firstTick = few(g, 60), d.intervalTicks = 1 + g.below(80), d.durationTicks = 1 + g.below(d.intervalTicks), d.maxStrikes = few(g, 4), d.areaRadius = part(g, 1, 200);
    d.warningTicks = few(g, 30), d.shellInterval = 1 + g.below(8), d.shellsPerVolley = 1 + g.below(g.below(9) ? 4 : 64), d.shellRadius = part(g, 1, 9), d.damage = int32_t(g.below(90));
    spoil(g, d.durationTicks), spoil(g, d.areaRadius), spoil(g, d.shellsPerVolley), spoil(g, d.shellRadius), spoil(g, d.warningTicks), spoil(g, d.shellInterval), spoil(g, d.damage);
    s.add(valid(d));
    auto b = beginBombardment(d, g.next());
    uint32_t tick = g.below(4);
    for (int i = 0; i < 80; ++i) {
        if (g.below(300) == 0) b.stage = BombardmentStage(g.below(6));
        const auto safe = circle(g);
        const auto events = stepBombardment(d, b, safe, tick);
        s.add(events.has_value());
        if (events)
            for (const auto& e : *events) s.add(uint64_t(e.kind)), s.add(e.strike), s.add(e.circle), s.add(uint64_t(e.damage));
        s.state(b), s.add(bombardmentActive(b));
        tick += g.below(9) ? 1 + g.below(6) : 0;
    }
    return s.h;
}

uint64_t crates(Random& g) {
    Sum s;
    SupplyDropDef d;
    d.firstTick = few(g, 40), d.intervalTicks = 1 + g.below(30), d.maxDrops = few(g, 12), d.fallTicks = few(g, 90), d.altitude = part(g, 0, 400), d.lootTable = 1 + g.below(9), d.edgeMargin = part(g, 0, 30);
    spoil(g, d.firstTick), spoil(g, d.intervalTicks), spoil(g, d.maxDrops), spoil(g, d.altitude), spoil(g, d.edgeMargin), spoil(g, d.lootTable);
    s.add(valid(d));
    auto c = beginSupplyDrops(g.next());
    uint32_t tick = g.below(4);
    for (int i = 0; i < 60; ++i) {
        if (!c.falling.empty() && g.below(200) == 0) c.falling[0].id = g.below(20);
        if (!c.falling.empty() && g.below(200) == 0) c.falling.back().landed = true;
        const auto events = stepSupplyDrops(d, c, circle(g), tick);
        s.add(events.has_value());
        if (events)
            for (const auto& e : *events) s.add(uint64_t(e.kind)), s.add(e.id), s.add(e.point.x), s.add(e.point.y), s.add(e.lands), s.add(uint64_t(e.lootTable));
        s.state(c);
        for (const auto& f : c.falling) s.add(supplyDropPosition(d, f, tick + g.below(20), d.edgeMargin));
        tick += g.below(9) ? 1 + g.below(9) : 0;
    }
    return s.h;
}

uint64_t flights(Random& g) {
    Sum s;
    InsertionFlightDef fd;
    fd.speed = part(g, 1, 60), fd.altitude = part(g, 0, 300), fd.margin = part(g, 0, 200), fd.crossRadius = part(g, 0, 400), fd.doorOpenTicks = few(g, 20), fd.exitCarry = g.unit();
    spoil(g, fd.speed), spoil(g, fd.altitude), spoil(g, fd.crossRadius), spoil(g, fd.doorOpenTicks), spoil(g, fd.exitCarry);
    s.add(valid(fd));
    const auto map = bounds(g);
    const uint32_t from = few(g, 20);
    auto f = planInsertionFlight(fd, map, g.next(), from);
    s.add(f.has_value());
    InsertionFlight way = f ? *f : InsertionFlight{};
    if (g.below(40) == 0) way.initialized = !way.initialized;
    s.state(way), s.add(insertionVelocity(way));
    SkydiveDef d;
    if (g.below(4)) {
        d.gravity = g.unit(), d.fallSpeed = part(g, 1, 9), d.diveFallSpeed = d.fallSpeed + g.unit(), d.glideSpeed = part(g, 1, 4), d.diveGlideSpeed = part(g, 1, 6), d.chuteFallSpeed = g.unit();
        d.chuteSpeed = part(g, 1, 3), d.steer = g.unit(), d.autoDeployHeight = part(g, 30, 90), d.minDeployHeight = part(g, 0, 40), d.chuteDelayTicks = few(g, 9);
        spoil(g, d.gravity), spoil(g, d.fallSpeed), spoil(g, d.steer), spoil(g, d.chuteDelayTicks), spoil(g, d.minDeployHeight);
    }
    s.add(valid(d));
    for (int who = 0; who < 3; ++who) {
        SkydiverState j;
        uint32_t tick = from + g.below(4);
        for (int i = 0; i < 90; ++i) {
            SkydiveInput in;
            in.move = {g.unit() * 2 - 1_fx, g.unit() * 2 - 1_fx}, in.jump = g.below(30) == 0, in.deploy = g.below(9) == 0, in.dive = g.below(3) == 0;
            if (g.below(300) == 0) in.move.x = 2_fx;
            if (g.below(300) == 0) j.phase = SkydivePhase(g.below(6));
            if (g.below(300) == 0) j.velocity.y = 1001_fx;
            if (g.below(300) == 0) j.position.x = 1000000_fx;
            const Real ground = part(g, -3, 12);
            const auto events = stepSkydiver(d, fd, way, j, in, ground, tick);
            s.add(events.has_value());
            if (events)
                for (const auto& e : *events) s.add(uint64_t(e.kind)), s.add(e.position);
            s.state(j), s.add(insertionPosition(way, tick)), s.add(insertionDoorOpen(fd, way, tick)), s.add(insertionOver(way, tick));
            tick += g.below(20) ? 1 + g.below(3) : 0;
        }
    }
    return s.h;
}

uint64_t table(Random& g) {
    Sum s;
    LastStandingStandings t;
    const uint32_t players = g.below(20) ? 1 + g.below(14) : g.below(3), teams = 1 + g.below(6);
    for (uint32_t i = 0; i < players; ++i) {
        const int64_t who = g.below(30), team = 3 * int64_t(1 + g.below(teams));
        s.add(addLastStandingCompetitor(t, who, team));
    }
    const LastStandingStandingsConfig c{g.below(4) != 0, g.below(4) != 0, g.below(4) == 0};
    const auto told = [&](const std::optional<KillFeedEvents>& events) {
        s.add(events.has_value());
        if (events)
            for (const auto& e : *events) s.add(uint64_t(e.kind)), s.add(uint64_t(e.subject)), s.add(uint64_t(e.actor)), s.add(uint64_t(e.value)), s.add(e.tick);
        s.state(t), s.add(lastStandingTeamsIn(t)), s.add(lastStandingTeamStanding(t, 3));
        for (const auto& [team, place] : lastStandingRanking(t)) s.add(uint64_t(team)), s.add(place);
    };
    uint32_t tick = g.below(3);
    const auto some = [&] { // mostly somebody of the match
        if (t.players.empty() || g.below(12) == 0) return int64_t(g.below(32)) - 1;
        return std::next(t.players.begin(), g.below(uint32_t(t.players.size())))->first;
    };
    if (g.below(20) == 0) told(reportDown(c, t, some(), 0, 1, tick));
    told(startLastStandingStandings(t, tick));
    if (g.below(20) == 0) told(startLastStandingStandings(t, tick));
    for (int i = 0; i < 40; ++i) {
        const int64_t a = some(), b = g.below(4) ? some() : 0, with = g.below(9);
        switch (g.below(6)) {
        case 0:
        case 1: told(reportDown(c, t, a, b, with, tick)); break;
        case 2:
            if (g.below(3) == 0) told(reportOut(c, t, a, b, with, tick));
            break;
        case 3:
            if (g.below(3) == 0) {
                std::vector<std::pair<int64_t, int64_t>> all;
                for (uint32_t k = 0, n = g.below(5); k < n; ++k) {
                    const int64_t who = some();
                    all.push_back({who, g.below(3) ? some() : 0});
                }
                told(reportOutTogether(c, t, all, tick));
            }
            break;
        case 4: told(reportRevive(t, a, b, tick)); break;
        default:
            s.add(reportDamage(t, a, b, int64_t(g.below(200)) - 2, tick));
            if (g.below(60) == 0 && !t.players.empty()) t.players.begin()->second.damage = g.below(2) ? -1 : std::numeric_limits<int64_t>::max() - 5;
            s.state(t);
        }
        if (g.below(3) == 0) tick += g.below(4);
        if (g.below(300) == 0) --tick;
    }
    return s.h;
}

uint64_t rooms(Random& g) {
    Sum s;
    LastStandingLobbyDef d;
    d.minPlayers = 1 + g.below(5), d.fillPlayers = d.minPlayers + g.below(9), d.maxPlayers = d.fillPlayers + g.below(9), d.maxWaitTicks = few(g, 60), d.countdownTicks = few(g, 20), d.fillWithBots = g.below(2);
    spoil(g, d.minPlayers), spoil(g, d.maxPlayers), spoil(g, d.maxWaitTicks), spoil(g, d.countdownTicks);
    s.add(valid(d));
    LastStandingLobbyState w;
    uint32_t tick = g.below(9), people = g.below(4);
    for (int i = 0; i < 80; ++i) {
        const auto events = stepLastStandingLobby(d, w, people, tick);
        s.add(events.has_value());
        if (events)
            for (const auto& e : *events) s.add(uint64_t(e.kind)), s.add(e.players), s.add(e.botFill);
        s.state(w), s.add(lastStandingLobbyTicksLeft(d, w, tick));
        if (g.below(300) == 0) w.stage = LastStandingLobbyStage(g.below(5));
        if (g.below(3) == 0) people += g.below(4);
        if (people && g.below(4) == 0) --people;
        tick += g.below(12) ? 1 + g.below(6) : 0;
    }
    return s.h;
}

using Part = uint64_t (*)(Random&);
constexpr Part parts[] = {zone, fire, crates, flights, table, rooms};
constexpr const char* names[] = {"zone", "fire", "crates", "flights", "table", "rooms"};
} // namespace

int main(int argc, char** argv) {
    if (argc > 2) { // each case by itself: runs, seed
        for (int i = 0; i < std::atoi(argv[1]); ++i)
            for (size_t k = 0; k < 6; ++k) {
                Random g(uint64_t(i) + uint64_t(std::atoi(argv[2])) * 1000003, k);
                std::printf("%s %d %016llx\n", names[k], i, static_cast<unsigned long long>(parts[k](g)));
            }
        return 0;
    }
    constexpr bool fixed = std::is_same_v<Real, Fixed>;
    constexpr uint64_t expected[] = {fixed ? 0x81cdecc4e16b6e73 : 0x587b78e1253d6fb4, fixed ? 0x8b3b37c75c5ec2df : 0x5c2237da893940bf, fixed ? 0x2552180ea141828e : 0x90b91a25f138fb4d,
                                     fixed ? 0x84cbc63a5a0f8024 : 0xa0215f1e9b59a2f3, 0xac9fadde70b85273, 0x792738b5bfb24c35};
    int failed = 0;
    for (size_t k = 0; k < 6; ++k) {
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
