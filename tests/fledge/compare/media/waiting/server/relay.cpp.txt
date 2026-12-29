// The server of matches with clients that send, lag, drop out, pause and cheat at random: every message that it sends, as the C++
// code sent it (engine/net/server/ServerMatch.cpp, engine/fledge/match_relay.fdg).
#include "engine/net/server/Server.h"
#include "engine/net/BattleProtocol.h"
#include "engine/net/LockstepMode.h"
#include "engine/net/MatchTicket.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <deque>
#include <random>

using namespace nemi;
using namespace nemi::net;

namespace {
uint64_t sum = 1469598103934665603ull;
static FILE* tr = std::getenv("TR") ? std::fopen(std::getenv("TR"), "w") : nullptr;
void add(uint64_t x) { if (tr) std::fprintf(tr, "%llx\n", (unsigned long long)x); for (int i = 0; i < 8; ++i) sum = (sum ^ (x >> (i * 8) & 255)) * 1099511628211ull; }
void add(const Bytes& b) { if (tr) { for (const uint8_t x : b) std::fprintf(tr, "%02x", x); std::fputs("|\n", tr); } add(b.size()); for (const uint8_t x : b) sum = (sum ^ x) * 1099511628211ull; }
int wrong = 0;
void check(const char* what, uint64_t want) {
    std::printf("%s 0x%016llx\n", what, static_cast<unsigned long long>(sum));
    if (want && sum != want) { std::printf("  differs from the C++ code: 0x%016llx\n", static_cast<unsigned long long>(want)); ++wrong; }
    sum = 1469598103934665603ull;
}
std::mt19937 g(1);
int R(int n) { return int(g() % uint32_t(n)); }

struct Wire { std::deque<Bytes> in, out; bool closed = false; };
struct Line : Conn {
    std::shared_ptr<Wire> w;
    explicit Line(std::shared_ptr<Wire> x) : w(std::move(x)) {}
    void send(const Bytes& m) override { if (!w->closed) w->out.push_back(m); }
    bool recv(Bytes& m) override { if (w->in.empty()) return false; m = std::move(w->in.front()); w->in.pop_front(); return true; }
    void update(uint64_t) override {}
    ConnState state() const override { return w->closed ? ConnState::Closed : ConnState::Connected; }
    void close() override { w->closed = true; }
    std::string describe() const override { return "test"; }
};

struct Player {
    std::shared_ptr<Wire> wire;
    uint64_t token = 0, seed = 0;
    uint32_t confirmed = 0, frame = 0, stop = 0, room = 0, agreed = 0;
    std::vector<uint8_t> slots;
    uint8_t slot = 0;
    bool playing = false, paused = false, watches = false;
    int slow = 0;
    std::string id;
};

// Commands of its own, made up from the match alone.
struct Machine : ConfirmedSystemInput {
    uint32_t seen = 0;
    std::vector<uint8_t> own;
    std::optional<Command> take(uint32_t tick) override {
        if (tick % 7) return {};
        Command c;
        c.type = 77; c.tick = tick; c.units = {Entity{1, 1}}; c.args = {int64_t(tick), int64_t(seen)};
        return c;
    }
    std::vector<uint8_t> systemOwnedSlots() const override { return own; }
    bool observe(uint32_t tick, std::span<const Command> batch) override { seen += uint32_t(batch.size()); return tick < 700; }
};

MapInfo mapOf(int n) {
    MapInfo m;
    m.file = "maps/a.json"; m.title = "A"; m.dataHash = 99;
    const int teams = 1 + R(3);
    for (int i = 0; i < n; ++i) m.slotTeams.push_back(uint8_t(1 + i % teams));
    return m;
}

struct Game {
    ServerConfig cfg;
    std::unique_ptr<Server> server;
    std::vector<Player> players;
    uint64_t now = 1000;
    MapInfo map;
    RoomSettings rules;
    bool hosted = false;
    uint64_t messages = 0;

    void to(Player& p, const Bytes& b) { p.wire->in.push_back(b); }
    void link(Player& p) {
        p.wire = std::make_shared<Wire>();
        if (hosted) {
            TicketClaims c;
            c.matchId = 5; c.playerId = p.id; c.slot = uint8_t(1 + (&p - players.data()));
            server->addSecureConnection(std::make_unique<Line>(p.wire), c);
        } else server->addConnection(std::make_unique<Line>(p.wire));
        HelloMsg h;
        h.name = "P" + std::to_string(&p - players.data()); h.gameId = "g"; h.clientKey = 7 + uint64_t(&p - players.data()); h.reconnectToken = p.token;
        if (p.playing && R(4)) { h.resumeSeed = p.seed; h.resumeTick = p.confirmed; }
        else { p.confirmed = 0; p.frame = 0; }
        to(p, encode(h));
    }
    void hear(Player& p) {
        while (!p.wire->out.empty()) {
            Bytes b = std::move(p.wire->out.front());
            p.wire->out.pop_front();
            ++messages;
            const Msg type = peekType(b);
            ByteReader r(b.data(), b.size());
            r.u8();
            add(uint64_t(type));
            if (type == Msg::Welcome) {
                WelcomeMsg w; decode(r, w);
                p.token = w.reconnectToken; add(w.clientId); add(w.resumed);
                continue;
            }
            if (type == Msg::MatchStart) {
                MatchStartMsg m; decode(r, m);
                if (!p.playing || m.seed != p.seed) p.agreed = 0;
                p.seed = m.seed; p.slots = m.controlled; p.slot = m.localSlot; p.playing = true; p.confirmed = 0; p.paused = false;
                p.frame = std::max(p.frame, m.settings.inputDelay);
                m.seed = 0;
                add(encode(m));
                continue;
            }
            add(b);
            if (type == Msg::RoomState) { RoomStateMsg m; decode(r, m); p.room = m.id; if (!m.id) p.playing = false; }
            if (type == Msg::TickBatch) { TickBatchMsg m; decode(r, m); p.confirmed = std::max(p.confirmed, m.first + m.count); }
            if (type == Msg::SlotControl) { p.slots.clear(); for (uint32_t n = r.u32(); n; --n) p.slots.push_back(r.u8()); }
            if (type == Msg::MatchEnd) p.playing = false;
            if (type == Msg::MatchPause) { MatchPauseMsg m; decode(r, m); p.paused = m.paused; p.stop = m.tick; }
        }
    }
    void step(uint64_t ms) { now += ms; server->update(now); for (auto& p : players) hear(p); }
    Command command(Player& p) {
        Command c;
        static const uint16_t kinds[] = {1, 2, 3, 4, 5, 6, 77, kSetSeatController, kLiveEditCommand, 9};
        c.type = kinds[R(3) ? R(4) : R(10)];
        c.player = p.slots.empty() || R(9) == 0 ? uint8_t(R(9)) : p.slots[size_t(R(int(p.slots.size())))];
        for (int n = R(4); n; --n) c.units.push_back({uint32_t(R(100)), 1});
        if (R(3) == 0) c.args = {R(1000), R(7)};
        c.param = R(100);
        return c;
    }
    void act(Player& p) {
        if (p.wire->closed) { if (R(40) == 0) link(p); return; }
        if (!p.playing) return;
        // input up to where a client may be
        const uint32_t reach = p.confirmed + rules.inputDelay + rules.rollbackWindow;
        for (int n = p.slow ? R(2) : 3; n && p.frame <= reach && !(p.paused && p.frame > p.stop + rules.inputDelay); --n) {
            InputFrameMsg f;
            f.tick = p.frame++;
            for (int k = R(5) == 0 ? R(90) == 0 ? 100 : 1 + R(5) : 0; k; --k) f.commands.push_back(command(p));
            to(p, encode(f));
        }
        while (p.slot && p.agreed + rules.checksumInterval <= p.confirmed) {
            p.agreed += rules.checksumInterval;
            to(p, encode(ChecksumMsg{p.agreed, p.agreed * 77ull + (R(900) == 0 ? 1u : 0u)}));
        }
        const int what = R(3000);
        if (what < 12) p.slow ^= 1;
        else if (what < 18) p.wire->closed = true;
        else if (what < 40) to(p, encode(MarkupPauseMsg{uint8_t(R(3) != 0)}));
        else if (what < 70 && p.paused) to(p, encode(MarkupPauseMsg{uint8_t(R(8) == 0)}));
        else if (what < 200 && p.paused) {
            LivePatchMsg m;
            m.tick = p.stop - uint32_t(R(9) == 0); m.first = uint32_t(R(3));
            for (int k = R(4); k; --k) { Command c; c.type = kLiveEditCommand; c.param = 3; m.commands.push_back(c); }
            to(p, encode(m, false));
        } else if (what < 206) { Writer w(Msg::Away); w.u8(uint8_t(R(2))); to(p, w.buf); }
        else if (what < 208) { Writer w(Msg::LeaveRoom); to(p, w.buf); p.playing = false; }
        else if (what < 230) for (auto& o : players) to(o, encode(ClockRateMsg{o.confirmed, kClockRateOne * uint32_t(1 + what % 3)}, false));
        else if (what < 236) to(p, encode(ClockRateMsg{p.confirmed, 40000}, false));
        else if (what < 240) { Writer w(Msg::Ping); w.u64(uint64_t(what)); to(p, w.buf); }
    }
    void finish(bool agree) {
        int k = 0;
        for (auto& p : players) if (p.playing && !p.wire->closed) to(p, encode(MatchResultMsg{p.confirmed, agree ? 1 : 1 + k++ % 2, 1234}));
    }
};

uint64_t round(int k, bool hosted) {
    Game G;
    G.hosted = hosted;
    G.cfg.log = false;
    G.cfg.reconnectGraceSec = uint32_t(1 + R(6));
    G.cfg.surrenderCommand = uint16_t(R(2) ? 6 : 0);
    if (R(2)) G.cfg.arbiter = [](const ArbiterJob& j) {
        ArbiterResult r;
        r.ok = true; r.result = 2; r.tick = j.endTick; r.hash = j.commands.size();
        return r;
    };
    if (!hosted && R(3) == 0) {
        G.cfg.systemInputType = 77;
        G.cfg.systemInputFactory = [](const ConfirmedInputContext& c) {
            auto m = std::make_unique<Machine>();
            for (auto& p : c.players) if (p.kind == SlotKind::Bot && p.slot % 2) m->own.push_back(p.slot);
            return m;
        };
    }
    std::vector<uint64_t> ends;
    G.cfg.onMatchReport = [&](const MatchReport& r) {
        ends.push_back(uint64_t(r.result)); ends.push_back(r.endTick); ends.push_back(r.endHash); ends.push_back(r.durationMs);
        ends.push_back(r.desync); ends.push_back(r.aborted); ends.push_back(r.verified);
        for (auto& p : r.players) { ends.push_back(p.left); ends.push_back(p.joined); ends.push_back(p.connectedAtEnd); ends.push_back(p.droppedCommands); }
    };
    G.server = std::make_unique<Server>(G.cfg);
    const int seats = 1 + R(8), humans = 1 + R(seats);
    G.map = mapOf(seats);
    G.rules.tickRate = uint32_t(10 + R(3) * 10); G.rules.inputDelay = uint32_t(1 + R(4)); G.rules.rollbackWindow = uint32_t(R(9));
    G.rules.lagToleranceMs = uint32_t(R(400)); G.rules.checksumInterval = uint32_t(5 + R(30)); G.rules.spectatorDelayTicks = uint32_t(R(60));
    if (hosted) {
        MatchAllocation a;
        a.matchId = 5; a.gameId = "g"; a.compatKey = "c"; a.map = G.map; a.settings = G.rules; a.seed = R(2) ? 9 : 0;
        a.joinTimeoutMs = 500; a.maxDurationSec = uint32_t(10 + R(60)); a.maxCommandsPerTick = uint32_t(R(4));
        if (R(2)) a.allowedCommands = {1, 2, 9};
        for (int i = 0; i < seats; ++i) {
            MatchAllocation::Player p;
            p.info.slot = uint8_t(i + 1); p.info.team = G.map.slotTeams[size_t(i)]; p.info.kind = i < humans ? SlotKind::Human : SlotKind::Bot;
            if (i < humans) p.playerId = "id" + std::to_string(i);
            a.players.push_back(p);
        }
        add(G.server->allocateMatch(a));
    }
    G.players.resize(size_t(humans + (hosted ? 0 : R(3))));
    for (size_t i = 0; i < G.players.size(); ++i) {
        Player& p = G.players[i];
        p.id = "id" + std::to_string(i);
        p.watches = int(i) >= humans;
        p.slow = R(4) == 0;
        if (!hosted || R(5)) G.link(p);
        else { p.wire = std::make_shared<Wire>(); p.wire->closed = true; }
    }
    G.step(10);
    if (!hosted) {
        {
            Writer w(Msg::CreateRoom);
            w.str("room"); write(w, G.map); write(w, G.rules);
            G.to(G.players[0], w.buf);
        }
        G.step(10);
        const uint32_t id = G.players[0].room;
        for (size_t i = 1; i < G.players.size(); ++i) {
            Writer w(Msg::JoinRoom);
            w.u32(id); w.u64(99); w.u8(G.players[i].watches);
            G.to(G.players[i], w.buf);
        }
        for (int s = humans; s < seats; ++s) {
            Writer w(Msg::SetSlotKind);
            w.u8(uint8_t(s + 1)); w.u8(uint8_t(R(4) ? SlotKind::Bot : SlotKind::Closed));
            G.to(G.players[0], w.buf);
        }
        G.step(10);
        for (auto& p : G.players) { Writer w(Msg::SetReady); w.u8(1); G.to(p, w.buf); }
        G.step(10);
        G.to(G.players[0], Writer(Msg::StartMatch).buf);
    }
    const int length = 600 + R(1200), end = R(3);
    for (int t = 0; t < length; ++t) {
        for (auto& p : G.players) G.act(p);
        if (t == length - 60 && end) G.finish(end == 1);
        G.step(uint64_t(5 + R(50)));
        while (G.server->busy()) G.step(0);
    }
    for (auto& p : G.players) p.wire->closed = true;
    for (int t = 0; t < 12; ++t) { G.step(1000); while (G.server->busy()) G.step(0); }
    const ServerStats s = G.server->stats();
    for (const uint32_t v : {s.clients, s.rooms, s.activeMatches, s.matchesStarted, s.matchesFinished, s.desyncs, s.verdicts}) add(v);
    for (const uint64_t v : ends) add(v);
    (void)k;
    return G.messages;
}
} // namespace

int main(int argc, char** argv) {
    if (!lockstepSupported()) { std::puts("a build with floats has no lockstep"); return 0; }
    const auto t0 = std::chrono::steady_clock::now();
    uint64_t n = 0;
    const int rounds = argc > 1 ? std::atoi(argv[1]) : 60;
    for (int k = 0; k < rounds; ++k) n += round(k, false);
    check("rooms", argc > 1 ? 0 : 0x0b38676ba57f0f07ull);
    for (int k = 0; k < rounds; ++k) n += round(k, true);
    check("hosted", argc > 1 ? 0 : 0x00beb093b4488425ull);
    std::printf("%llu messages, %.0f ms\n", static_cast<unsigned long long>(n),
                std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
    return wrong != 0;
}
