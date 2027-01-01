// A city server with moving heroes, what every player is told, his picture of it and the drawn hero: sums that the C++ code gave.
#include "engine/game/DirectControl.h"
#include "engine/game/GameCore.h"
#include "engine/net/HeroInput.h"
#include "engine/net/city/CityMirror.h"
#include "engine/net/city/CityNet.h"
#include <algorithm>
#include <cstdio>
#include <deque>
#include <map>
#include <random>

using namespace nemi;
namespace cn = nemi::net::city;

namespace {
struct Sum {
    uint64_t v = 1469598103934665603ull;
    void add(uint64_t x) { for (int i = 0; i < 8; ++i) v = (v ^ (x >> (i * 8) & 255)) * 1099511628211ull; }
    void add(const net::Bytes& b) { for (const uint8_t x : b) v = (v ^ x) * 1099511628211ull; add(b.size()); }
    void add(const std::string& s) { add(net::Bytes(s.begin(), s.end())); }
};
// Keeps what was sent; numbers of units that went away have no order, so they are sorted here.
struct Tape {
    std::vector<net::Bytes> all;
    std::vector<uint32_t> gone;
    Sum sum;
    void endGone() {
        std::sort(gone.begin(), gone.end());
        for (const uint32_t id : gone) sum.add(id);
        size_t from = all.size();
        while (from && all[from - 1][0] != 8) --from;
        while (from && all[from - 1][0] == 8) --from;
        size_t at = 0;
        for (; from < all.size() && all[from][0] == 8; ++from)
            for (size_t i = 7; i + 4 <= all[from].size(); i += 4, ++at) for (size_t k = 0; k < 4; ++k) all[from][i + k] = uint8_t(gone[at] >> (8 * k));
        gone.clear();
    }
    void take(const net::Bytes& b) {
        all.push_back(b);
        if (b[0] == 8) { for (size_t i = 7; i + 4 <= b.size(); i += 4) gone.push_back(uint32_t(b[i] | b[i + 1] << 8 | b[i + 2] << 16) | uint32_t(b[i + 3]) << 24); return; }
        if (!gone.empty()) { all.pop_back(); endGone(); all.push_back(b); }
        sum.add(b);
    }
};
struct Taped final : net::Conn {
    std::unique_ptr<net::Conn> to;
    Tape* tape;
    Taped(std::unique_ptr<net::Conn> to, Tape* tape) : to(std::move(to)), tape(tape) {}
    void send(const net::Bytes& b) override { tape->take(b); to->send(b); }
    void sendLatest(const net::Bytes& b) override { tape->take(b); to->sendLatest(b); }
    bool recv(net::Bytes& b) override { return to->recv(b); }
    void update(uint64_t now) override { to->update(now); }
    net::ConnState state() const override { return to->state(); }
    void close() override { to->close(); }
    std::string describe() const override { return "tape"; }
};
// Gives a client whatever the test wants him to read.
struct Fed final : net::Conn {
    std::deque<net::Bytes> list, sent;
    void send(const net::Bytes& b) override { sent.push_back(b); }
    bool recv(net::Bytes& b) override { if (list.empty()) return false; b = list.front(); list.pop_front(); return true; }
    void update(uint64_t) override {}
    net::ConnState state() const override { return net::ConnState::Connected; }
    void close() override {}
    std::string describe() const override { return "fed"; }
};

const char* kRules = R"J({
  "victory": "noUnits", "resources": {"cash": {"start": 1000}},
  "commerce": {"currency": "cash", "dayMinutes": 5, "weekDays": 7, "sellShare": 0.8, "accounts": "external",
    "bank": {"rateWeek": 0.02, "unsecured": 2000, "collateralShare": 0.5, "termWeeks": 10, "graceWeeks": 1},
    "businesses": {"kiosk": {"kinds": ["shop"], "setup": 100, "incomeDay": 50, "costDay": 10}}},
  "directControl": {"heroes": ["drone"], "move": {"accel": 36, "decel": 54, "turnRate": 720},
    "input": {"sectors": 45, "magnitudeSteps": 1, "deadzone": 0.05}},
  "types": {
    "drone": {"health": {"max": 600}, "move": {"speed": 6, "radius": 0.45}, "sight": 12},
    "dummy": {"health": {"max": 100000}, "move": {"speed": 0, "radius": 0.4}, "sight": 2},
    "mover": {"health": {"max": 300}, "move": {"speed": 2, "radius": 0.4}, "sight": 2}}
})J";
Json cityMap(std::mt19937& g, int units) {
    std::string rows, things = R"({"type":"drone","owner":1,"pos":[30.5,30.5]},{"type":"drone","owner":2,"pos":[90.5,40.5]},{"type":"drone","owner":3,"pos":[60.5,100.5]})";
    for (int i = 0; i < 128; ++i) rows += std::string(i ? "," : "") + "\"" + std::string(128, '.') + "\"";
    for (int i = 0; i < units; ++i) {
        const uint32_t x = g() % 126 + 1, z = g() % 126 + 1, kind = g() % 3;
        things += std::string(",{\"type\":\"") + (kind ? "dummy" : "mover") + "\",\"owner\":" + std::to_string(g() % 3 + 1) + ",\"pos\":[" + std::to_string(x) + ".5," + std::to_string(z) + ".5]}";
    }
    std::string shops;
    for (int i = 0; i < 60; ++i) shops += std::string(i ? "," : "") + R"({"id":"p)" + std::to_string(i) + R"(","kind":"shop","at":[)" + std::to_string(i * 2 + 2) + R"(,5],"price":500,"rentWeek":70})";
    return Json::parse(R"({"size":[128,128],"players":[{"name":"A","team":1},{"name":"B","team":2},{"name":"C","team":3}],"terrain":{"rows":[)" + rows + "]},\"premises\":[" + shops + "],\"entities\":[" + things + "]}");
}
void addClient(Sum& s, const cn::Client& c) {
    std::map<uint32_t, cn::Client::Seen> list(c.entities().begin(), c.entities().end());
    for (const auto& [id, e] : list) for (const uint64_t v : {uint64_t(id), uint64_t(e.state.type), uint64_t(e.state.owner), uint64_t(e.state.x), uint64_t(e.state.z), uint64_t(e.state.yaw), uint64_t(e.state.hp), uint64_t(e.state.flags), uint64_t(e.tick), uint64_t(e.fixed)}) s.add(v);
    for (const auto& h : c.shots()) for (const uint64_t v : {uint64_t(h.id), uint64_t(h.source), uint64_t(h.x), uint64_t(h.z), uint64_t(h.y)}) s.add(v);
    for (const auto& p : c.premises()) for (const int64_t v : {int64_t(p.owner), int64_t(p.tenant), int64_t(p.business), int64_t(p.staff), int64_t(p.flags), int64_t(p.attendance), p.lastNet, p.total, p.served, p.stashCash}) s.add(uint64_t(v));
    for (const uint64_t v : {uint64_t(c.account().cash), uint64_t(c.account().debt), uint64_t(c.account().day), uint64_t(c.slot()), uint64_t(c.hero()), uint64_t(c.tick()), uint64_t(c.tickRate()), c.snapshots(), uint64_t(c.premisesVersion())}) s.add(v);
}
void addNews(Sum& s, cn::Client& c) {
    for (const auto& e : c.takeSimEvents()) {
        for (const uint64_t v : {uint64_t(e.type), uint64_t(e.player), uint64_t(e.a), uint64_t(e.b), uint64_t(e.value), uint64_t(e.x), uint64_t(e.z), uint64_t(e.flags), uint64_t(e.resource), uint64_t(e.subjectType), uint64_t(e.subjectOwner), e.subjectKey, uint64_t(e.chainX), uint64_t(e.chainZ), uint64_t(e.chainPayload)}) s.add(v);
        if (e.message) { s.add(e.message->text); s.add(e.message->style); s.add(uint64_t(e.message->duration * 1000)); }
    }
    for (const auto& e : c.takeEvents()) for (const uint64_t v : {uint64_t(e.tick), uint64_t(e.id), uint64_t(e.kind), uint64_t(e.x), uint64_t(e.z), uint64_t(e.subject)}) s.add(v);
}
int wrong = 0;
void check(const char* what, uint64_t got, uint64_t want) {
    std::printf("%s 0x%016llx\n", what, static_cast<unsigned long long>(got));
    if (want && got != want) { std::printf("  differs from the C++ code: 0x%016llx\n", static_cast<unsigned long long>(want)); ++wrong; }
}
} // namespace

int main(int argc, char**) {
    std::mt19937 g(7);
    const Json rules = Json::parse(kRules), map = cityMap(g, 700);
    cn::Options o;
    o.radius = 24; o.emptySeats = false; o.maxEntities = 40; o.restMs = 1000;
    cn::Server server(rules, map, 1, o);
    Simulation& sim = server.simulation();
    std::vector<Tape> tapes(3);
    std::vector<std::unique_ptr<cn::Client>> clients;
    for (uint8_t i = 0; i < 3; ++i) {
        net::LoopbackOptions lo;
        lo.latencyMs = 60;
        auto pair = net::makeLoopbackPair(lo);
        if (!server.attach(uint8_t(i + 1), std::make_unique<Taped>(std::move(pair.first), &tapes[i]), "p" + std::to_string(i))) { std::puts("no seat"); return 2; }
        clients.push_back(std::make_unique<cn::Client>(std::move(pair.second), server.content()));
    }
    Simulation local(SimConfig{}, std::make_unique<game::GameCore>());
    local.setup(rules, map);
    cn::Mirror mirror(local, *clients[0]);
    std::mt19937 h(11);
    sim.addSystem("test.show", [&](Simulation& s) {
        // Units jump about, shots fly and all kinds of events happen.
        std::vector<Entity> units;
        s.world().each<game::Unit, Transform>([&](Entity e, game::Unit&, Transform&) { units.push_back(e); });
        for (int i = 0; i < 20; ++i) {
            const Entity e = units[h() % units.size()];
            if (e == game::directControlHeroOf(s, 1)) continue;
            auto& t = s.world().get<Transform>(e);
            t.pos.x = fromQ16(int64_t(h() % 500) << 14); t.pos.z = fromQ16(int64_t(h() % 500) << 14);
            auto& u = s.world().get<game::Unit>(e);
            const int64_t fx = int64_t(h() % 129) - 64, fz = int64_t(h() % 129) - 64;
            u.facing = Vec3{fromQ16(fx << 10), Real{}, fromQ16(fz << 10)};
            if (h() % 4 == 0) u.hp = fromQ16(int64_t(h() % 500) << 16);
        }
        if (h() % 3 == 0) {
            const Entity e = s.world().create();
            const Vec3 at{fromQ16(int64_t(h() % 500) << 14), fromQ16(int64_t(h() % 90) << 15), fromQ16(int64_t(h() % 500) << 14)};
            s.world().add<Transform>(e, Transform{at, at, Real{}});
            game::Projectile p;
            p.source = h() % 2 ? units[h() % units.size()] : kNullEntity; p.speed = Real::fromRatio(1, 8); p.start = at; p.aim = at + Vec3{Real::fromInt(3), Real{}, Real{}}; p.total = Real::fromInt(3);
            s.world().add<game::Projectile>(e, p);
        }
        for (uint32_t i = h() % 4; i--;) {
            SimEvent e;
            const uint32_t kind = h() % 5;
            e.type = kind == 0 ? uint16_t(game::kEvMessage) : kind == 1 ? uint16_t(game::kEvChat) : kind == 2 ? uint16_t(game::kEvChainJump) : uint16_t(900 + h() % 9);
            e.player = uint8_t(h() % 4); e.value = int64_t(h()) - 2000000000; e.flags = uint16_t(h()); e.resource = uint16_t(h()); e.subjectType = uint16_t(h()); e.subjectOwner = uint16_t(h()); e.subjectKey = uint64_t(h()) << 33;
            if (h() % 2) e.a = units[h() % units.size()];
            e.pos = Vec3{fromQ16(int64_t(h() % 500) << 14), Real{}, fromQ16(int64_t(h() % 500) << 14)};
            if (kind < 2) {
                auto m = std::make_shared<MatchMessage>();
                m->duration = float(h() % 100) / 4.f;
                m->style = h() % 2 ? "warning" : "";
                const uint32_t n = h() % 6 ? h() % 60 : 9000;
                for (uint32_t k = 0; k < n; ++k) m->text += h() % 3 ? "a" : "ж";
                e.message = m;
            }
            if (kind == 2) e.chain = std::make_shared<ChainJumpPresentation>(ChainJumpPresentation{{fromQ16(int64_t(h() % 500) << 14), {}, fromQ16(int64_t(h() % 500) << 14)}, int16_t(h() % 9)});
            s.emit(e);
        }
    });
    Sum seen, news, drawn;
    uint64_t now = 0;
    for (int turn = 0; turn < 400; ++turn) {
        now += 1000 / sim.tickRate();
        for (auto& c : clients) c->poll(now);
        if (turn % 12 == 0)
            for (uint8_t i = 0; i < 3; ++i) {
                game::direct_control::Input in;
                in.moveAngle = int32_t(h() % 65536); in.moveMag = h() % 4 ? 1000 : 0;
                Command c = net::heroInputCommand(uint8_t(i + 1), in);
                if (i == 0) local.submit(c); else clients[i]->submit(c);
            }
        server.poll(now);
        server.step();
        for (int k = 0; k < 3; ++k) {
            mirror.update(1.0 / 60.0);
            if (mirror.hero().valid()) { const Vec3 at = local.world().get<Transform>(mirror.hero()).pos; drawn.add(uint64_t(q16(at.x) >> 4)); drawn.add(uint64_t(q16(at.z) >> 4)); }
        }
        for (auto& c : clients) { addClient(seen, *c); if (c != clients[0]) addNews(news, *c); }
    }
    Sum told;
    size_t bytes = 0;
    for (auto& t : tapes) { t.endGone(); told.add(t.sum.v); for (const auto& b : t.all) bytes += b.size(); }
    std::map<uint16_t, uint64_t> kinds(server.stats().byType.begin(), server.stats().byType.end());
    for (const auto& [type, n] : kinds) { told.add(type); told.add(n); }
    for (const uint64_t v : {server.stats().snapshots, server.stats().entities, server.stats().snapshotBytes, server.stats().fixedTold, server.stats().simEvents, server.stats().premisesTold, server.stats().commands}) told.add(v);
    std::printf("%zu bytes in %zu packets for the first player\n", bytes, tapes[0].all.size());
    check("told", told.v, 0x823d015d5e6e5128ull);
    check("seen", seen.v, 0x7cf74513fd5d3fe5ull);
    check("news", news.v, 0x499b4fc19b675f0aull);
    check("drawn", drawn.v, 0xa20e2b3b91c35dc8ull);

    // Broken packets.
    Sum broken;
    for (int k = 0; k < 20000; ++k) {
        auto fed = std::make_unique<Fed>();
        for (int i = 0; i < 4; ++i) {
            const auto& from = tapes[h() % 3].all;
            if (from.empty()) return 3;
            net::Bytes b = from[h() % from.size()];
            if (b.size() > 3000) continue;
            const uint32_t what = h() % 5;
            if (what == 0) b.resize(h() % (b.size() + 1));
            if (what == 1) b[h() % b.size()] = uint8_t(h());
            if (what == 2) b[h() % std::min<size_t>(b.size(), 12)] = uint8_t(h());
            if (what == 3) for (uint32_t n = h() % 9; n--;) b.push_back(uint8_t(h()));
            if (b.size() > 4 && b[0] == 4 && b[4] > 127) b[4] = 0;   // the C++ believed ticks past 2^31
            fed->list.push_back(b);
        }
        cn::Client c(std::move(fed), 5, "x");
        c.poll(1);
        addClient(broken, c);
        addNews(broken, c);
    }
    check("broken", broken.v, 0x1c8b5c53d843c071ull);

    // Who may come in.
    Sum doors;
    cn::Options locked = o;
    locked.emptySeats = true;
    locked.key.assign(32, 9);
    locked.clock = [] { return int64_t(1000); };
    for (const bool open : {false, true}) {
        if (open) locked.key.clear();
        cn::Server door(rules, map, 1, locked);
        uint64_t t = 0;
        for (int k = 0; k < 600; ++k) {
            const std::string name = k % 7 == 0 ? "" : k % 5 == 0 ? "a b" : "guest_" + std::to_string(h() % 40);
            auto pass = cn::ticket(std::vector<uint8_t>(32, 9), name, int64_t(h() % 2000));
            if (h() % 9 == 0) pass[h() % pass.size()] ^= 1;
            if (h() % 9 == 0) pass.resize(h() % 40);
            auto pair = net::makeLoopbackPair();
            door.admit(std::move(pair.first));
            cn::Client c(std::move(pair.second), h() % 9 ? door.content() : 3, name, pass);
            c.poll(t += 50); door.poll(t); door.step(); door.poll(t += 50); c.poll(t);
            doors.add(c.slot()); doors.add(door.clients()); doors.add(door.stats().rejected);
            if (h() % 2) { c.close(); door.poll(t += 50); }
        }
    }
    doors.add(cn::toHex(cn::ticket(std::vector<uint8_t>(32, 3), "Анна", 1234567890123)));
    doors.add(cn::fromHex("00FFab10")); doors.add(cn::fromHex("0")); doors.add(cn::fromHex("0g")); doors.add(cn::fromHex(""));
    check("doors", doors.v, 0xc36a75a8a0b8c276ull);
    if (argc > 1) for (const auto& t : tapes) for (const auto& b : t.all) std::printf("%s\n", cn::toHex(b).c_str());
    return wrong != 0;
}
