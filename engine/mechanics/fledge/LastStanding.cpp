// The last one standing: rows of numbers for last_field.fdg and last_table.fdg, in their order.
#include "engine/fledge/Call.h"
#include "engine/mechanics/laststanding/LastStanding.h"
#include <array>

#define BOTH(name) pick<Real>(nemi_fdg_last_##name, nemi_fdg_last_##name##_float)

namespace nemi::lib::mechanics {
using namespace fledge::detail;
namespace {
using Numbers = std::array<int64_t, 8>;

template <class T, size_t N> Items all(std::array<T, N>& list) { return items(std::span(list)); }
template <class T, size_t N> Items all(const std::array<T, N>& list) { return items(std::span(list)); }
template <class T> Items first(std::vector<T>& list) { return items(std::span(list)); }

int64_t word(uint64_t v) { return int64_t(v); }
void put(Real* to, const LastStandingCircle& c) { to[0] = c.center.x, to[1] = c.center.y, to[2] = c.radius; }
LastStandingCircle circle(const Real* from) { return {{from[0], from[1]}, from[2]}; }
void put(Real* to, const Vec3& v) { to[0] = v.x, to[1] = v.y, to[2] = v.z; }
Vec3 spot(const Real* from) { return {from[0], from[1], from[2]}; }

enum class Sound : int32_t { Bounds, Circle, Zone, ZoneState, Fire, FireState, Crates, CratesState, FlightRules, Flight, Jump, Jumper };
bool sound(Sound what, Items d, Items r) {
    BriefMemory memory;
    return BOTH(field_sound)(int32_t(what), d, r);
}

struct ZoneRow {
    std::array<int64_t, 3 + kLastStandingMaxPhases * 5> d;
    std::array<Real, 8 + kLastStandingMaxPhases * 3> r;
    size_t phases;
    explicit ZoneRow(const SafeZoneDef& z) : phases(z.phases.size() > kLastStandingMaxPhases ? 0 : z.phases.size()) { // 0 is refused as well
        d[0] = z.startTick, d[1] = z.preDamage, d[2] = z.preDamageInterval;
        r[0] = z.bounds.min.x, r[1] = z.bounds.min.y, r[2] = z.bounds.max.x, r[3] = z.bounds.max.y;
        put(&r[4], z.initial);
        r[7] = z.centerPull;
        for (size_t i = 0; i < phases; ++i) {
            const auto& p = z.phases[i];
            int64_t* n = &d[3 + i * 5];
            n[0] = p.waitTicks, n[1] = p.shrinkTicks, n[2] = p.damage, n[3] = p.damageInterval, n[4] = p.center.has_value();
            put(&r[8 + i * 3], LastStandingCircle{});
            r[8 + i * 3] = p.radius;
            if (p.center) r[9 + i * 3] = p.center->x, r[10 + i * 3] = p.center->y;
        }
    }
    Items numbers() const { return items(std::span(d).first(3 + phases * 5)); }
    Items reals() const { return items(std::span(r).first(8 + phases * 3)); }
};

struct ZoneState {
    std::array<int64_t, 7> s;
    std::array<Real, 6> c;
    explicit ZoneState(const SafeZoneState& z) : s{int64_t(z.stage), z.phase, z.stageStart, z.lastTick, z.initialized, word(z.rng.state), word(z.rng.inc)} {
        put(&c[0], z.from), put(&c[3], z.to);
    }
    void store(SafeZoneState& z) const {
        z.stage = SafeZoneStage(s[0]), z.phase = uint32_t(s[1]), z.stageStart = uint32_t(s[2]), z.lastTick = uint32_t(s[3]), z.initialized = s[4] != 0;
        z.rng.state = uint64_t(s[5]), z.from = circle(&c[0]), z.to = circle(&c[3]);
    }
};

struct FireRow {
    std::array<int64_t, 8> d;
    std::array<Real, 2> r;
    explicit FireRow(const BombardmentDef& b)
        : d{b.firstTick, b.intervalTicks, b.durationTicks, b.maxStrikes, b.warningTicks, b.shellInterval, b.shellsPerVolley, b.damage}, r{b.areaRadius, b.shellRadius} {}
};
struct FireState {
    std::array<int64_t, 7> s;
    std::array<Real, 3> place;
    explicit FireState(const BombardmentState& b)
        : s{int64_t(b.stage), b.strikes, b.activeFrom, b.lastTick, b.initialized, word(b.rng.state), word(b.rng.inc)}, place{b.area.center.x, b.area.center.y, b.area.radius} {}
};

struct CrateRow {
    std::array<int64_t, 5> d;
    std::array<Real, 2> r;
    explicit CrateRow(const SupplyDropDef& c) : d{c.firstTick, c.intervalTicks, c.maxDrops, c.fallTicks, c.lootTable}, r{c.altitude, c.edgeMargin} {}
};
// The state and behind it the crates, with room for one more.
struct CrateState {
    std::vector<int64_t> s;
    std::vector<Real> places;
    explicit CrateState(const SupplyDropState& c) : s{c.dropped, c.lastTick, c.initialized, word(c.rng.state), word(c.rng.inc)} {
        s.resize(5 + (c.falling.size() + 1) * 4), places.resize((c.falling.size() + 1) * 2);
        for (size_t i = 0; i < c.falling.size(); ++i) {
            const auto& f = c.falling[i];
            int64_t* n = &s[5 + i * 4];
            n[0] = f.id, n[1] = f.announced, n[2] = f.lands, n[3] = f.landed;
            places[i * 2] = f.point.x, places[i * 2 + 1] = f.point.y;
        }
    }
    SupplyDrop crate(size_t i) const {
        const int64_t* n = &s[5 + i * 4];
        return {uint32_t(n[0]), uint32_t(n[1]), uint32_t(n[2]), {places[i * 2], places[i * 2 + 1]}, false};
    }
};

std::array<Real, 5> row(const InsertionFlightDef& d) { return {d.speed, d.altitude, d.margin, d.crossRadius, d.exitCarry}; }
std::array<Real, 6> row(const InsertionFlight& f) { return {f.start.x, f.start.y, f.start.z, f.end.x, f.end.y, f.end.z}; }
std::array<Real, 10> row(const SkydiveDef& d) {
    return {d.gravity, d.fallSpeed, d.diveFallSpeed, d.glideSpeed, d.diveGlideSpeed, d.chuteFallSpeed, d.chuteSpeed, d.steer, d.autoDeployHeight, d.minDeployHeight};
}
struct Jumper {
    std::array<int64_t, 4> s;
    std::array<Real, 6> p;
    explicit Jumper(const SkydiverState& j) : s{int64_t(j.phase), j.phaseTick, j.lastTick, j.initialized} { put(&p[0], j.position), put(&p[3], j.velocity); }
};
int64_t takes(const InsertionFlight& f) { return f.initialized ? int64_t(f.durationTicks) : -1; }

struct Table {
    std::array<int64_t, 4> m;
    std::vector<int64_t> players, teams, lines;
    std::array<int32_t, 1> count{};
    explicit Table(const LastStandingStandings& s, bool told = true) : m{s.winner, s.started, s.finished, s.lastTick} {
        players.reserve(s.players.size() * 10), teams.reserve(s.teams.size() * 3);
        for (const auto& [id, c] : s.players) players.insert(players.end(), {id, c.team, int64_t(c.life), c.kills, c.knocks, c.revives, c.outTick, c.damage, c.knockedBy, c.knockedWeapon});
        for (const auto& [id, t] : s.teams) teams.insert(teams.end(), {id, t.placement, t.outTick});
        if (told) lines.resize((s.players.size() + s.teams.size() + 2) * 4);
    }
    KillFeedEvents store(LastStandingStandings& s, uint32_t tick) const {
        s.winner = m[0], s.started = m[1] != 0, s.finished = m[2] != 0, s.lastTick = uint32_t(m[3]);
        const int64_t* n = players.data();
        for (auto& [id, c] : s.players) {
            c.life = LastStandingLife(n[2]), c.kills = uint32_t(n[3]), c.knocks = uint32_t(n[4]), c.revives = uint32_t(n[5]), c.outTick = uint32_t(n[6]);
            c.damage = n[7], c.knockedBy = n[8], c.knockedWeapon = n[9], n += 10;
        }
        n = teams.data();
        for (auto& [id, t] : s.teams) t = {uint32_t(n[1]), uint32_t(n[2])}, n += 3;
        KillFeedEvents out;
        out.resize(size_t(count[0]));
        n = lines.data();
        for (auto& e : out) e = {KillFeedKind(n[0]), n[1], n[2], n[3], tick}, n += 4;
        return out;
    }
};
enum class Report : int32_t { Down, Out, Revive, Damage };
std::optional<KillFeedEvents> report(Report what, const LastStandingStandingsConfig& c, LastStandingStandings& s, std::span<const int64_t> who, int64_t with, uint32_t tick) {
    SmallMemory memory;
    Table t(s);
    if (!nemi_fdg_last_report(int32_t(what), c.knockdowns | c.finishKnocked << 1 | c.friendlyCredit << 2, all(t.m), first(t.players), first(t.teams), first(t.lines), items(who), with,
                              tick, all(t.count)))
        return {};
    return t.store(s, tick);
}
} // namespace

bool valid(const LastStandingBounds& b) { return sound(Sound::Bounds, {}, all(std::array{b.min.x, b.min.y, b.max.x, b.max.y})); }
bool valid(const LastStandingCircle& c) { return sound(Sound::Circle, {}, all(std::array{c.center.x, c.center.y, c.radius})); }
bool insideCircle(const LastStandingCircle& c, Vec2 p) {
    BriefMemory memory;
    return BOTH(inside)(value(c.center.x), value(c.center.y), value(c.radius), value(p.x), value(p.y));
}
Real distanceOutside(const LastStandingCircle& c, Vec2 p) {
    BriefMemory memory;
    return std::bit_cast<Real>(BOTH(beyond)(value(c.center.x), value(c.center.y), value(c.radius), value(p.x), value(p.y)));
}

bool valid(const SafeZoneDef& d) {
    const ZoneRow row(d);
    return sound(Sound::Zone, row.numbers(), row.reals());
}
bool valid(const SafeZoneState& s) {
    const ZoneState row(s);
    return sound(Sound::ZoneState, all(row.s), all(row.c));
}
std::optional<SafeZoneEvents> stepSafeZone(const SafeZoneDef& d, SafeZoneState& state, uint32_t tick) {
    SmallMemory memory;
    const ZoneRow rules(d);
    ZoneState s(state);
    std::array<int32_t, 2 * (3 * kLastStandingMaxPhases + 1)> events;
    std::array<Real, 3 * (3 * kLastStandingMaxPhases + 1)> circles;
    const int32_t count = BOTH(zone)(rules.numbers(), rules.reals(), all(s.s), all(s.c), tick, all(events), all(circles));
    if (count < 0) return {};
    s.store(state);
    SafeZoneEvents out;
    out.reserve(size_t(count));
    for (size_t i = 0; i < size_t(count); ++i) out.push_back({SafeZoneEventKind(events[2 * i]), uint32_t(events[2 * i + 1]), circle(&circles[3 * i])});
    return out;
}
LastStandingCircle safeZoneCircle(const SafeZoneDef& d, const SafeZoneState& s, uint32_t tick) {
    BriefMemory memory;
    const std::array<Real, 3> first{d.initial.center.x, d.initial.center.y, d.initial.radius};
    const ZoneState now(s);
    std::array<Real, 3> out;
    BOTH(zone_now)(now.s[0], s.stageStart, s.initialized, s.phase < d.phases.size() ? int64_t(d.phases[s.phase].shrinkTicks) : -1, tick, all(first), all(now.c), all(out));
    return circle(out.data());
}

bool valid(const BombardmentDef& d) {
    const FireRow row(d);
    return sound(Sound::Fire, all(row.d), all(row.r));
}
bool valid(const BombardmentState& s) {
    const FireState row(s);
    return sound(Sound::FireState, all(row.s), all(row.place));
}
std::optional<BombardmentEvents> stepBombardment(const BombardmentDef& d, BombardmentState& state, const LastStandingCircle& safe, uint32_t tick) {
    SmallMemory memory;
    const FireRow rules(d);
    FireState s(state);
    const std::array<Real, 3> inside{safe.center.x, safe.center.y, safe.radius};
    std::array<int32_t, 2 * 67> events;
    std::array<Real, 3 * 67> circles;
    const int32_t count = BOTH(fire)(all(rules.d), all(rules.r), all(s.s), all(s.place), all(inside), tick, all(events), all(circles));
    if (count < 0) return {};
    state = {BombardmentStage(s.s[0]), uint32_t(s.s[1]), uint32_t(s.s[2]), uint32_t(s.s[3]), s.s[4] != 0, circle(s.place.data()), {uint64_t(s.s[5]), uint64_t(s.s[6])}};
    BombardmentEvents out;
    out.reserve(size_t(count));
    for (size_t i = 0; i < size_t(count); ++i) {
        const auto kind = BombardmentEventKind(events[2 * i]);
        out.push_back({kind, uint32_t(events[2 * i + 1]), circle(&circles[3 * i]), kind == BombardmentEventKind::Shell ? d.damage : 0});
    }
    return out;
}

bool valid(const SupplyDropDef& d) {
    const CrateRow row(d);
    return sound(Sound::Crates, all(row.d), all(row.r));
}
bool valid(const SupplyDropState& s) {
    CrateState row(s);
    row.s.resize(row.s.size() - 4);
    return sound(Sound::CratesState, first(row.s), first(row.places));
}
std::optional<SupplyDropEvents> stepSupplyDrops(const SupplyDropDef& d, SupplyDropState& state, const LastStandingCircle& area, uint32_t tick) {
    SmallMemory memory;
    const CrateRow rules(d);
    CrateState s(state);
    const std::array<Real, 3> inside{area.center.x, area.center.y, area.radius};
    std::array<int32_t, 2> news{};
    const std::span<int64_t> numbers(s.s);
    const int32_t kept = BOTH(crates)(all(rules.d), all(rules.r), items(numbers.first(5)), items(numbers.subspan(5)), first(s.places), int32_t(state.falling.size()), all(inside), tick,
                                      all(news));
    if (kept < 0) return {};
    state.dropped = uint32_t(s.s[0]), state.lastTick = uint32_t(s.s[1]), state.initialized = true, state.rng.state = uint64_t(s.s[3]);
    state.falling.clear();
    for (int32_t i = 0; i < kept; ++i) state.falling.push_back(s.crate(size_t(i)));
    SupplyDropEvents out;
    const auto tell = [&](SupplyDropEventKind kind, const SupplyDrop& f) { out.push_back({kind, f.id, f.point, f.lands, d.lootTable}); };
    if (news[0]) tell(SupplyDropEventKind::Announced, s.crate(size_t(d.fallTicks ? kept - 1 : kept + news[1] - 1)));
    for (int32_t i = kept; i < kept + news[1]; ++i) tell(SupplyDropEventKind::Landed, s.crate(size_t(i)));
    return out;
}
Vec3 supplyDropPosition(const SupplyDropDef& d, const SupplyDrop& f, uint32_t tick, Real ground) {
    BriefMemory memory;
    return {f.point.x, std::bit_cast<Real>(BOTH(crate_height)(value(d.altitude), f.announced, f.lands, tick, value(ground))), f.point.y};
}

bool valid(const InsertionFlightDef& d) { return sound(Sound::FlightRules, all(Numbers{d.doorOpenTicks}), all(row(d))); }
bool valid(const InsertionFlight& f) { return sound(Sound::Flight, all(Numbers{f.startTick, f.durationTicks, f.initialized}), all(row(f))); }
std::optional<InsertionFlight> planInsertionFlight(const InsertionFlightDef& d, const LastStandingBounds& b, uint64_t seed, uint32_t startTick) {
    BriefMemory memory;
    const auto rng = lastStandingDetail::seeded(seed, 0xf11);
    std::array<int64_t, 2> stream{word(rng.state), word(rng.inc)};
    std::array<Real, 6> way;
    const std::array<Real, 4> bounds{b.min.x, b.min.y, b.max.x, b.max.y};
    const int64_t ticks = BOTH(plan)(all(row(d)), d.doorOpenTicks, all(bounds), all(stream), startTick, all(way));
    if (ticks <= 0) return {};
    return InsertionFlight{spot(&way[0]), spot(&way[3]), startTick, uint32_t(ticks), true};
}
Vec3 insertionPosition(const InsertionFlight& f, uint32_t tick) {
    BriefMemory memory;
    std::array<Real, 3> at, speed;
    BOTH(flight)(f.startTick, takes(f), all(row(f)), tick, all(at), all(speed));
    return spot(at.data());
}
Vec3 insertionVelocity(const InsertionFlight& f) {
    BriefMemory memory;
    std::array<Real, 3> at, speed;
    BOTH(flight)(f.startTick, takes(f), all(row(f)), 0, all(at), all(speed));
    return spot(speed.data());
}

bool valid(const SkydiveDef& d) { return sound(Sound::Jump, all(Numbers{d.chuteDelayTicks}), all(row(d))); }
bool valid(const SkydiverState& s) {
    const Jumper row(s);
    return sound(Sound::Jumper, all(row.s), all(row.p));
}
std::optional<SkydiveEvents> stepSkydiver(const SkydiveDef& d, const InsertionFlightDef& fd, const InsertionFlight& f, SkydiverState& state, const SkydiveInput& in, Real ground, uint32_t tick) {
    BriefMemory memory;
    Jumper j(state);
    const int32_t event = BOTH(jump)(all(row(d)), d.chuteDelayTicks, all(row(fd)), fd.doorOpenTicks, f.startTick, takes(f), all(row(f)), all(j.s), all(j.p), value(in.move.x), value(in.move.y),
                                     in.jump | in.deploy << 1 | in.dive << 2, value(ground), tick);
    if (event < 0) return {};
    state = {SkydivePhase(j.s[0]), spot(&j.p[0]), spot(&j.p[3]), uint32_t(j.s[1]), uint32_t(j.s[2]), j.s[3] != 0};
    SkydiveEvents out;
    if (event < 4) out.push_back({SkydiveEventKind(event), state.position});
    return out;
}

bool valid(const LastStandingStandings& s) {
    SmallMemory memory;
    Table t(s, false);
    return nemi_fdg_last_sound(all(t.m), first(t.players), first(t.teams));
}
std::optional<KillFeedEvents> startLastStandingStandings(LastStandingStandings& s, uint32_t tick) {
    SmallMemory memory;
    Table t(s);
    if (!nemi_fdg_last_open(all(t.m), first(t.players), first(t.teams), first(t.lines), tick, all(t.count))) return {};
    return t.store(s, tick);
}
std::optional<KillFeedEvents> reportDown(const LastStandingStandingsConfig& c, LastStandingStandings& s, int64_t victim, int64_t attacker, int64_t weapon, uint32_t tick) {
    return report(Report::Down, c, s, std::array{victim, attacker}, weapon, tick);
}
std::optional<KillFeedEvents> reportOut(const LastStandingStandingsConfig& c, LastStandingStandings& s, int64_t victim, int64_t actor, int64_t weapon, uint32_t tick) {
    return report(Report::Out, c, s, std::array{victim, actor}, weapon, tick);
}
std::optional<KillFeedEvents> reportOutTogether(const LastStandingStandingsConfig& c, LastStandingStandings& s, const std::vector<std::pair<int64_t, int64_t>>& victims, uint32_t tick) {
    std::vector<int64_t> who;
    who.reserve(victims.size() * 2);
    for (const auto& [victim, actor] : victims) who.insert(who.end(), {victim, actor});
    return report(Report::Out, c, s, who, 0, tick);
}
std::optional<KillFeedEvents> reportRevive(LastStandingStandings& s, int64_t victim, int64_t reviver, uint32_t tick) {
    return report(Report::Revive, {}, s, std::array{victim, reviver}, 0, tick);
}
bool reportDamage(LastStandingStandings& s, int64_t attacker, int64_t victim, int64_t amount, uint32_t tick) {
    return report(Report::Damage, {}, s, std::array{attacker, victim}, amount, tick).has_value();
}
std::vector<std::pair<int64_t, uint32_t>> lastStandingRanking(const LastStandingStandings& s) {
    SmallMemory memory;
    Table t(s, false);
    const auto list = nemi_fdg_last_ranking(first(t.teams));
    std::vector<std::pair<int64_t, uint32_t>> out;
    for (int64_t i = 0; i < list.len; i += 2) out.push_back({list.ptr[i], uint32_t(list.ptr[i + 1])});
    return out;
}

static std::array<int64_t, 6> row(const LastStandingLobbyDef& d) { return {d.minPlayers, d.fillPlayers, d.maxPlayers, d.maxWaitTicks, d.countdownTicks, d.fillWithBots}; }
static std::array<int64_t, 6> row(const LastStandingLobbyState& s) { return {int64_t(s.stage), s.opened, s.countdownFrom, s.lastTick, s.initialized, 0}; }
bool valid(const LastStandingLobbyDef& d) {
    BriefMemory memory;
    return nemi_fdg_last_room_sound(all(row(d)), {});
}
bool valid(const LastStandingLobbyState& s) {
    BriefMemory memory;
    return nemi_fdg_last_room_sound({}, all(row(s)));
}
std::optional<LastStandingLobbyEvents> stepLastStandingLobby(const LastStandingLobbyDef& d, LastStandingLobbyState& state, uint32_t players, uint32_t tick) {
    BriefMemory memory;
    auto s = row(state);
    const int32_t told = nemi_fdg_last_room(all(row(d)), all(s), players, tick);
    if (told < 0) return {};
    state = {LastStandingLobbyStage(s[0]), uint32_t(s[1]), uint32_t(s[2]), uint32_t(s[3]), s[4] != 0};
    LastStandingLobbyEvents out;
    for (int k = 0; k < 3; ++k)
        if (told >> k & 1) out.push_back({LastStandingLobbyEventKind(k), players, k == 2 ? uint32_t(s[5]) : 0});
    return out;
}

} // namespace nemi::lib::mechanics
