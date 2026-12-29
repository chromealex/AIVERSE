// What stays in the memory of a server that lives long: bytes per call.
#include "engine/net/server/Server.h"
#include "engine/voice/VoiceFormat.h"
#include <cstdio>
#include <malloc.h>
#include <deque>
#include <functional>
#include <unistd.h>
#include <fstream>
using namespace nemi; using namespace nemi::net;
struct Wire { std::deque<Bytes> in; size_t out = 0; uint32_t room = 0; bool closed = false; };
struct Line : Conn {
    std::shared_ptr<Wire> w; explicit Line(std::shared_ptr<Wire> x) : w(x) {}
    void send(const Bytes& m) override { ++w->out; if (peekType(m) == Msg::RoomState) { RoomStateMsg s; ByteReader r(m.data() + 1, m.size() - 1); if (decode(r, s)) w->room = s.id; } }
    bool recv(Bytes& m) override { if (w->in.empty()) return false; m = std::move(w->in.front()); w->in.pop_front(); return true; }
    void update(uint64_t) override {}
    ConnState state() const override { return w->closed ? ConnState::Closed : ConnState::Connected; }
    void close() override { w->closed = true; }
    std::string describe() const override { return "x"; }
};
static size_t rss() { std::ifstream f("/proc/self/statm"); size_t a, b; f >> a >> b; return b * 4096; }
static void measure(const char* name, int n, const std::function<void(int)>& f) {
    if (std::getenv("ONLY") && std::string(std::getenv("ONLY")) != name) return;
    for (int i = 0; i < n / 4; ++i) f(i);
    const size_t a = rss(), h = mallinfo2().uordblks + mallinfo2().hblkhd;
    for (int i = 0; i < n; ++i) f(i);
    std::printf("%-28s %8.2f bytes a call, %.2f by malloc\n", name, double(rss() - a) / n, double(mallinfo2().uordblks + mallinfo2().hblkhd - h) / n);
}
int main() {
    ServerConfig c; c.log = false; c.maxClients = 1000000; c.reconnectGraceSec = 1;
    c.voice = true;
    QueueConfig q; q.id = "q"; q.teams = 2; q.teamSize = 1; c.queues = {q};
    uint64_t now = 1000;
    { Server s(c); measure("empty update", 400000, [&](int) { s.update(now += 5); }); measure("stats", 400000, [&](int) { s.stats(); }); measure("rating", 400000, [&](int k) { s.rating("q", uint64_t(k % 9)); });
      measure("hosted list", 400000, [&](int) { s.hostedMatches(); }); measure("busy", 400000, [&](int) { s.busy(); }); }
    Server s(c);
    std::vector<std::shared_ptr<Wire>> w;
    MapInfo map; map.file = "m"; map.title = "t"; map.dataHash = 9; map.slotTeams = {1, 2};
    const auto enter = [&](int k) { auto x = std::make_shared<Wire>(); s.addConnection(std::make_unique<Line>(x)); HelloMsg h; h.name = "n" + std::to_string(k); h.gameId = "g"; h.clientKey = uint64_t(k + 1); x->in.push_back(encode(h)); return x; };
    for (int k = 0; k < 4; ++k) w.push_back(enter(k));
    const auto up = [&] { s.update(now += 5); };
    up();
    measure("idle clients", 400000, [&](int) { up(); });
    const auto say = [&](int k, Writer m) { w[size_t(k)]->in.push_back(m.buf); };
    measure("ping", 200000, [&](int) { Writer m(Msg::Ping); m.u64(1); say(0, m); up(); });
    measure("list of rooms", 100000, [&](int) { Writer m(Msg::ListRooms); m.str(""); say(0, m); up(); });
    measure("come and go", 100000, [&](int k) { auto x = enter(k + 9); up(); x->closed = true; up(); now += 1100; up(); });
    measure("queue and leave", 100000, [&](int) { Writer m(Msg::QueueJoin); m.str("q"); m.u32(1); write(m, map); say(0, m); up(); say(0, Writer(Msg::QueueLeave)); up(); });
    const auto start = [&] {
        { Writer m(Msg::CreateRoom); m.str("r"); write(m, map); write(m, RoomSettings{}); say(0, m); } up();
        { Writer m(Msg::JoinRoom); m.u32(w[0]->room); m.u64(9); m.u8(0); say(1, m); } up();
        for (int k = 0; k < 2; ++k) { Writer m(Msg::SetReady); m.u8(1); say(k, m); } up();
    };
    const auto leave = [&] { say(0, Writer(Msg::LeaveRoom)); say(1, Writer(Msg::LeaveRoom)); up(); };
    measure("room and out", std::atoi(std::getenv("N")), [&](int) { start(); leave(); });
    measure("chat", 100000, [&](int) { ChatMsg m; m.text = "hello"; w[0]->in.push_back(encode(Msg::Chat, m)); up(); });
    start();
    measure("chat in a room", 100000, [&](int) { ChatMsg m; m.text = "hello"; w[0]->in.push_back(encode(Msg::Chat, m)); up(); });
    measure("settings", 100000, [&](int) { Writer m(Msg::SetSettings); write(m, RoomSettings{}); say(0, m); up(); });
    measure("map", 100000, [&](int) { Writer m(Msg::SetMap); write(m, map); say(0, m); up(); });
    measure("slots", 100000, [&](int k) { Writer m(Msg::TakeSlot); m.u8(uint8_t(1 + k % 2)); say(1, m); up(); });
    measure("voice", 100000, [&](int k) { voice::VoicePacket v; v.speaker = 1; v.seq = uint16_t(k); v.payload = Bytes(40); Bytes b; voice::encodeVoicePacket(v, b); w[0]->in.push_back(encodeVoiceMessage(Msg::Voice, b.data(), b.size())); now += 20; up(); });
    leave();
    measure("whole matches", 20000, [&](int) {
        start(); say(0, Writer(Msg::StartMatch)); up();
        for (int k = 0; k < 2; ++k) for (uint32_t t = 2; t < 6; ++t) { InputFrameMsg f; f.tick = t; Command x; x.type = 1; x.player = uint8_t(k + 1); f.commands = {x}; w[size_t(k)]->in.push_back(encode(f)); }
        now += 400; up();
        for (int k = 0; k < 2; ++k) w[size_t(k)]->in.push_back(encode(MatchResultMsg{3, 1, 5}));
        up(); leave();
    });
    measure("reservations", 50000, [&](int k) { Reservation r; r.externalId = "e" + std::to_string(k); r.gameId = "g"; r.mapFile = "m"; r.joinTimeoutSec = 1; r.seats = {{1, false, "", 5}, {2, true, "", 0}}; s.reserve(r); now += 2000; up(); });
    measure("hosted", 50000, [&](int k) { MatchAllocation a; a.matchId = uint64_t(k + 1); a.gameId = "g"; a.compatKey = "c"; a.map = map; MatchAllocation::Player p; p.playerId = "x"; p.info.slot = 1; a.players = {p}; s.allocateMatch(a); up(); s.hostedCheckpoint(a.matchId); s.releaseMatch(a.matchId); up(); s.takeReports(); });
    std::printf("messages %zu %zu\n", w[0]->out, w[1]->out);
}
