// The client of a match server (engine/net/NetClient.h, engine/fledge/net_client.fdg) against a played server that greets, starts matches, pauses
// them, sends edits, falls silent and drops the line: what the client sends, says and plays gives the sum that the C++ of before gave.
#include "engine/net/NetClient.h"
#include "engine/sim/LiveEdit.h"

#include <cstdio>
#include <cstdlib>
#include <random>

using namespace nemi;
using namespace nemi::net;

namespace {
std::mt19937_64 numbers;
uint64_t sum = 1469598103934665603ull;
bool telling = false;

int below(int n) { return int(numbers() % uint64_t(n)); }
void add(int64_t x) { sum = (sum ^ uint64_t(x)) * 1099511628211ull; }
void add(const std::string& s) { add(int64_t(s.size())); for (const char c : s) add(c); }

struct Score { uint64_t points = 0; };
Entity things[3];   // the same in every simulation
class Game {
public:
    std::string name() const { return "client"; }
    void setup(Simulation& sim, const Json&, const Json&) {
        sim.world().setResource<Score>();
        for (Entity& e : things) e = sim.world().create();
        sim.registerLiveEditRemove([](Simulation& s, Entity e) { s.world().resource<Score>()->points += e.index; return true; });
        sim.addSystem("count", [](Simulation& s) { ++s.world().resource<Score>()->points; });
    }
    void applyCommand(Simulation& sim, const Command& c) {
        auto& score = *sim.world().resource<Score>();
        score.points = score.points * 3 + uint64_t(c.param) + c.player;
    }
    void hashState(Simulation& sim, Hasher& h) { h.i64(int64_t(sim.world().resource<Score>()->points)); }
    int result(Simulation& sim) { return sim.tick() >= 25 && sim.world().resource<Score>()->points % 3 == 1 ? 1 : 0; }
};

struct Server {              // what it knows of the match, over all lines
    uint32_t me = 5, next = 0, pauseTick = 0;
    bool started = false, paused = false;
    std::vector<uint64_t> pings;
    std::vector<Command> own;
};

struct Line;
Line* line = nullptr;   // the one in use
struct Line final : Conn {
    Server& server;
    ConnState now;
    std::vector<Bytes> in;
    size_t at = 0;
    uint32_t rtt;
    bool datagrams;
    Line(Server& s, ConnState start) : server(s), now(start), rtt(below(4) ? 0 : uint32_t(below(90))), datagrams(below(2)) {}
    ~Line() override { if (line == this) line = nullptr; }
    void send(const Bytes& m) override {
        if (telling) std::printf("  sent %d, %zu bytes\n", m.empty() ? -1 : int(m[0]), m.size());
        add(int64_t(m.size()));
        for (const uint8_t b : m) add(b);
        ByteReader r(m.data(), m.size());
        const Msg type = Msg(r.u8());
        if (type == Msg::Ping) server.pings.push_back(r.u64());
        if (type == Msg::InputFrame) { InputFrameMsg f; if (decode(r, f)) for (auto& c : f.commands) server.own.push_back(c); }
    }
    bool recv(Bytes& m) override { if (at == in.size()) { in.clear(); at = 0; return false; } m = in[at++]; return true; }
    bool sendDatagram(const Bytes& m) override { if (datagrams) add(int64_t(m.size())); return datagrams; }
    void update(uint64_t t) override { add(int64_t(t)); if (now == ConnState::Connecting && !below(3)) now = ConnState::Connected; }
    ConnState state() const override { return now; }
    void close() override { add(77); now = ConnState::Closed; }
    uint32_t rttMs() const override { return rtt; }
    std::string describe() const override { return "played"; }
};

Command edit(uint32_t tick) {
    Command c;
    if (below(4)) {   // one that the game takes
        LiveEdit e;
        e.op = LiveEditOp::Remove;
        e.entity = things[below(3)];
        c = encodeLiveEdit(e);
        c.tick = tick;
        return c;
    }
    c.tick = tick; c.type = kLiveEditCommand; c.param = below(9);
    for (int i = below(3); i > 0; --i) c.args.push_back(below(100));
    return c;
}

void say(Line& to, Server& s, const NetClient& client) {
    auto give = [&](Bytes b) { if (!below(40) && !b.empty()) b.resize(b.size() - 1 - size_t(below(int(b.size())))); to.in.push_back(std::move(b)); };
    switch (below(18)) {
    case 0: case 1: {
        WelcomeMsg m;
        m.clientId = s.me; m.reconnectToken = uint64_t(below(5)); m.serverName = "S"; m.resumed = below(2);
        return give(encode(m));
    }
    case 2: {
        if (s.started && below(5)) return;
        MatchStartMsg m;
        m.seed = uint64_t(below(1000)); m.localSlot = uint8_t(below(4) ? 1 : 0);
        m.settings.inputDelay = uint8_t(below(4)); m.settings.rollbackWindow = uint8_t(below(8)); m.settings.checksumInterval = uint8_t(5 + below(10));
        if (m.localSlot) m.controlled = {1};
        m.players.push_back({1, 1, SlotKind::Human, s.me, "Me"});
        m.players.push_back({2, 2, SlotKind::Human, 9, ""});
        s.started = true; s.next = 0; s.paused = false; s.own.clear();
        return give(encode(m));
    }
    case 3: case 4: case 5: case 6: case 7: case 8: {
        if (!s.started) return;
        const uint32_t room = s.paused && s.pauseTick > s.next ? s.pauseTick - s.next : s.paused ? 0 : 1000;
        TickBatchMsg m;
        m.first = s.next; m.count = std::min(uint32_t(1 + below(6)), room);
        for (auto& c : s.own) if (c.tick >= m.first && c.tick < m.first + m.count && below(6)) m.commands.push_back(c);
        s.next += m.count;
        m.serverTick = s.next + uint32_t(below(4));
        return to.in.push_back(encode(m));
    }
    case 9: case 10: {
        MatchPauseMsg m;
        m.paused = uint8_t(below(3) != 0); m.bySlot = uint8_t(1 + below(2)); m.orphaned = uint8_t(m.paused && !below(4));
        if (s.paused && m.paused) m.tick = s.pauseTick; else m.tick = s.next + uint32_t(below(6));
        m.byClient = below(3) ? s.me : 9; m.byName = below(2) ? "Ann" : "";
        s.paused = m.paused; s.pauseTick = m.tick;
        return to.in.push_back(encode(m));
    }
    case 11: case 12: {
        LivePatchMsg m;
        m.tick = below(4) ? s.pauseTick : s.next + uint32_t(below(4));
        m.byClient = below(2) ? s.me : 9;
        m.first = below(2) ? 0 : uint32_t(below(int(client.livePatchCommands()) + 2));
        for (int i = below(4); i > 0; --i) m.commands.push_back(edit(m.tick));
        return give(encode(m, true));
    }
    case 13: case 14: {
        if (s.pings.empty()) return;
        Writer w(Msg::Pong);
        w.u64(below(5) ? s.pings.back() : uint64_t(below(3000)));
        w.u32(uint32_t(below(100)));
        return give(w.buf);
    }
    case 15: { ClockRateMsg m; m.tick = s.next; m.rate = kClockRateOne / uint32_t(1 + below(3)); return give(encode(m, true)); }
    case 16: switch (below(6)) {
        case 0: { ErrorMsg m; m.code = ErrorCode::BadRequest; m.text = NetText("net.error.bad_request"); return give(encode(m)); }
        case 1: { PlayerStatusMsg m; m.slot = uint8_t(1 + below(3)); m.status = uint8_t(below(4)); return give(encode(m)); }
        case 2: { DesyncMsg m; m.tick = s.next; return give(encode(m)); }
        case 3: { MatchEndMsg m; m.result = below(3); m.ratingDelta = {{1, below(21) - 10}}; return give(encode(m)); }
        case 4: { ChatMsg m; m.from = 9; m.name = "Bob"; m.text = "hi"; return give(encode(Msg::ChatMsg, m)); }
        default: { Bytes b(size_t(1 + below(20)), 7); b[0] = uint8_t(Msg::VoiceRelayed); return give(b); }
    }
    default: { Writer w(Msg::SlotControl); const bool on = below(3); w.u32(on); if (on) w.u8(1); return give(w.buf); }
    }
}

void look(NetClient& c) {
    for (const NetEvent& e : c.takeEvents()) {
        add(int(e.kind)); add(e.text.key); add(e.value);
        for (auto& a : e.text.args) { add(a.name); add(a.isNum ? std::to_string(a.n) : a.text); }
        if (telling) std::printf("  says %d %s %d\n", int(e.kind), e.text.key.c_str(), e.value);
    }
    add(int(c.phase())); add(c.clientId()); add(int64_t(c.reconnectToken())); add(c.rttMs()); add(c.matchReady()); add(c.inMatch()); add(c.pausedByMe());
    add(c.canResumePause()); add(c.pauseReached()); add(c.livePatchTick()); add(int64_t(c.livePatchCommands())); add(c.livePatchPending());
    add(c.livePatchAcknowledged()); add(c.recoveryProbeDue()); add(c.suspended()); add(c.isHost());
    if (c.session()) { add(c.session()->tick()); add(c.session()->confirmedNext()); add(c.session()->atStop()); add(c.session()->broken()); add(c.session()->confirmedResult()); }
    if (telling && c.session()) std::printf("  tick %u of %u edits %zu\n", c.session()->tick(), c.session()->confirmedNext(), c.livePatchCommands());
}

void round(int number) {
    numbers.seed(uint64_t(number));
    uint64_t now = 5000;
    Server server;
    std::unique_ptr<Simulation> sim;
    line = nullptr;
    const auto open = [&]() -> std::unique_ptr<Conn> {
        if (!below(3)) { line = nullptr; return nullptr; }
        auto l = std::make_unique<Line>(server, below(9) ? ConnState::Connecting : ConnState::Closed);
        line = l.get();
        return l;
    };
    const uint64_t token = uint64_t(below(2));   // before open() for every compiler
    NetClient client(open(), {"Me", "game", 3}, token);
    if (below(5)) client.setReconnect(open, below(3) ? 120000 : 5000);
    if (below(2)) client.setResultReporter([] { return Bytes{1, 2, 3}; });
    if (below(2)) client.enableRecovery(4, 1, 2, nullptr);
    const int steps = 60 + below(300);
    for (int i = 0; i < steps; ++i) {
        now += uint64_t(below(12) ? 10 + below(60) : below(3000));
        for (int k = below(4); k > 0 && line && line->now == ConnState::Connected; --k) say(*line, server, client);
        if (line && !below(60)) line->now = ConnState::Closed;
        client.update(now);
        if (client.matchReady() && below(4)) {
            auto next = std::make_unique<Simulation>(client.simConfig(), std::make_unique<Game>());
            next->setup(Json::object(), Json::object());
            client.attach(*next);
            sim = std::move(next);
        }
        if (client.session() && below(3) == 0) { Command c; c.player = 1; c.param = below(50); c.type = 3; sim->submit(c); }
        switch (below(24)) {
        case 0: case 1: client.requestMarkupPause(true); break;
        case 2: case 3: client.requestMarkupPause(false); break;
        case 4: case 5: case 6: {
            std::vector<Command> edits;
            for (int k = below(4); k > 0; --k) edits.push_back(edit(0));
            if (!edits.empty() && !below(9)) edits[0].player = 1;
            add(client.commitLivePatch(edits));
            break;
        }
        case 7: client.suspend(now); break;
        case 8: case 9: client.resume(now, uint32_t(below(2) ? 3000 : 50)); break;
        case 10: if (!below(6)) { client.leaveMatch(); server.started = false; } break;
        case 11: { Bytes b(size_t(below(9)), 1); add(client.sendVoice(b)); Bytes got; while (client.recvVoice(got)) add(int64_t(got.size())); break; }
        case 12: client.chat("hello"); client.takeSlot(2); client.setReady(true); break;
        default: break;
        }
        add(client.advance(0.001 * below(120)));
        look(client);
        if (sim && client.session()) add(int64_t(sim->checksum()));
    }
}
} // namespace

// net_client [FIRST COUNT [x]]: the sum of each round, x: with all that the client sends and says.
int main(int argc, char** argv) {
    const int first = argc > 2 ? std::atoi(argv[1]) : 0, count = argc > 2 ? std::atoi(argv[2]) : 200;
    telling = argc > 3;
    for (int i = first; i < first + count; ++i) {
        round(i);
        if (argc > 2) std::printf("%d %016llx\n", i, (unsigned long long)sum);
    }
    const uint64_t want = 0x6d3f9c9873b7b226ull;
    std::printf("%016llx\n", (unsigned long long)sum);
    return argc > 2 || sum == want ? 0 : 1;
}
