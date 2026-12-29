// The lobby, queues, ratings, reservations, hosted matches, checkpoints, voices and damaged messages, at random: every byte that the server
// sends and every line of its log. Usage: lobby [rounds] [first seed]
#include "engine/net/server/Server.h"
#include "engine/net/server/BattleControl.h"
#include "engine/data/Json.h"
#include "engine/net/Crypto.h"
#include "engine/net/BattleProtocol.h"
#include "engine/net/MatchTicket.h"
#include "engine/voice/VoiceFormat.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <deque>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <random>
#include <set>
#include <sys/resource.h>
#include <unistd.h>
extern "C" void __attribute__((weak)) nemi_srv_on_error(void (*)(void*, const char*), void*);
using namespace nemi;
using namespace nemi::net;

static unsigned seedOfAll = 5;
extern "C" time_t time(time_t* t) { static time_t now = 1600000000; ++now; if (t) *t = now; return now; }
unsigned int std::random_device::_M_getval() { return seedOfAll; }   // the same tokens in both servers

namespace {
FILE* tr = std::getenv("TR") ? std::fopen(std::getenv("TR"), "w") : nullptr;
uint64_t sum = 1469598103934665603ull;
void add(const char* what, uint64_t x) { if (tr) std::fprintf(tr, "%s %llx\n", what, (unsigned long long)x); for (int i = 0; i < 8; ++i) sum = (sum ^ (x >> (i * 8) & 255)) * 1099511628211ull; }
void add(const char* what, const uint8_t* p, size_t n) { if (tr) { std::fprintf(tr, "%s ", what); for (size_t i = 0; i < n; ++i) std::fprintf(tr, "%02x", p[i]); std::fputs("\n", tr); } for (size_t i = 0; i < n; ++i) sum = (sum ^ p[i]) * 1099511628211ull; }
void add(const char* what, const Bytes& b) { add(what, b.data(), b.size()); }
void add(const char* what, const std::string& s) { if (tr) std::fprintf(tr, "%s '%s'\n", what, s.c_str()); for (char x : s) sum = (sum ^ uint8_t(x)) * 1099511628211ull; }
std::mt19937 g(1);
const int damage = std::getenv("DAMAGE") ? std::atoi(std::getenv("DAMAGE")) : 60;
int R(int n) { return int(g() % uint32_t(n)); }

struct Wire { std::deque<Bytes> in, out, din, dout; bool closed = false, datagrams = false; int id = 0; };
struct Line : Conn {
    std::shared_ptr<Wire> w;
    explicit Line(std::shared_ptr<Wire> x) : w(std::move(x)) {}
    void send(const Bytes& m) override { if (!w->closed) w->out.push_back(m); }
    bool recv(Bytes& m) override { if (w->in.empty()) return false; m = std::move(w->in.front()); w->in.pop_front(); return true; }
    bool sendDatagram(const Bytes& b) override { if (!w->datagrams) return false; if (!w->closed) w->dout.push_back(b); return true; }
    bool recvDatagram(Bytes& b) override { if (w->din.empty()) return false; b = std::move(w->din.front()); w->din.pop_front(); return true; }
    void update(uint64_t) override {}
    ConnState state() const override { return w->closed ? ConnState::Closed : ConnState::Connected; }
    void close() override { w->closed = true; }
    std::string describe() const override { return "line " + std::to_string(w->id); }
};
struct Person {
    std::shared_ptr<Wire> wire;
    uint64_t token = 0, seed = 0;
    uint32_t id = 0, confirmed = 0, frame = 0, room = 0, agreed = 0;
    RoomSettings rules;
    std::vector<uint8_t> slots;
    uint8_t slot = 0;
    bool playing = false;
    std::string account, game;
    uint64_t match = 0; uint8_t seat = 0; std::string compat;
};
std::vector<MapInfo> maps;
MapInfo someMap() { return maps[size_t(R(int(maps.size())))]; }
std::string word() {
    static const char* w[] = {"", "a", "Боец", "a\"b\\", "name with spaces", "\n\t", "@net.bot", "x\xff\xfe", "ключ"};
    std::string s = w[R(9)];
    if (R(12) == 0) s += std::string(size_t(R(120)), 'z');
    return s;
}
RoomSettings someRules(bool wild = false) {
    RoomSettings s;
    if (!wild) { s.tickRate = uint32_t(1 + R(60)); s.inputDelay = uint32_t(R(9)); s.rollbackWindow = uint32_t(R(20)); s.lagToleranceMs = uint32_t(R(400)); s.checksumInterval = uint32_t(1 + R(40)); s.spectatorDelayTicks = uint32_t(R(60)); s.allowSpectators = R(4) != 0; return s; }
    s.tickRate = R(8) ? uint32_t(10 + R(3) * 10) : uint32_t(R(300));
    s.inputDelay = R(8) ? uint32_t(1 + R(4)) : g(); s.rollbackWindow = R(8) ? uint32_t(R(9)) : g();
    s.lagToleranceMs = R(8) ? uint32_t(R(400)) : g(); s.checksumInterval = R(8) ? uint32_t(5 + R(30)) : uint32_t(R(3));
    s.spectatorDelayTicks = R(8) ? uint32_t(R(60)) : g(); s.allowSpectators = R(4) != 0;
    return s;
}
Command someCommand(uint8_t slot) {
    Command c;
    c.type = uint16_t(1 + R(6)); c.player = slot; c.param = R(100);
    for (int n = R(4); n; --n) c.units.push_back({uint32_t(R(100)), 1});
    if (R(3) == 0) c.args = {R(1000), R(7)};
    return c;
}

struct World {
    ServerConfig cfg;
    std::unique_ptr<Server> server;
    std::deque<Person> people;
    uint64_t now = 1000, messages = 0, nextMatch = 1;
    int lines = 0;
    std::vector<MatchAllocation> allocated;
    std::vector<Reservation> reserved;
    std::vector<MatchAllocation::Checkpoint> saved;
    std::vector<MatchAllocation> savedFor;
    std::unique_ptr<BattleControl> control;
    Key key{};
    uint64_t clock = 1800000000000ull, letters = 0;
    std::vector<std::pair<std::string, std::string>> history;   // match, checkpoint as JSON
    std::string lastLine;

    static std::string mess(std::string s) {   // damaged
        static const char* c[] = {"\"", "{", "]", ",", "0", "-", "9e9", "null", "99999999999999999999", "\\u12", "\xff", " ", ":", "1.5"};
        for (int k = 1 + R(2); k; --k) {
            const size_t at = size_t(R(int(s.size()) + 1));
            if (R(2)) s.insert(at, c[R(14)]); else s.erase(at, size_t(R(5)));
        }
        return s;
    }
    static std::string quoted(const std::string& s) { return Json::string(s).dump(-1); }
    static std::string number(uint64_t v) { const int k = R(12); return k < 5 ? "\"" + std::to_string(v) + "\"" : k < 9 ? std::to_string(v) : k == 9 ? "\" +" + std::to_string(v) + "x\"" : k == 10 ? "-" + std::to_string(v) : std::to_string(v) + ".9"; }
    static std::string hex(int n) { std::string s; for (int i = 0; i < n; ++i) s += "0123456789abcdefABCDEF"[R(22)]; return R(30) ? s : s + (R(2) ? "0" : "zz"); }
    static std::string maybe(const char* name, int64_t v) { return R(3) ? "" : std::string("\"") + name + "\":" + (R(20) ? std::to_string(v) : R(2) ? "null" : "\"7\"") + ","; }
    std::string matchText(uint64_t id, uint64_t seed, const std::string& compat) {
        std::string s = "{\"matchId\":" + (id == nextMatch - 1 ? std::to_string(id) : number(id)) + ",\"gameId\":\"" + (R(3) ? "g" : R(2) ? "h" : "here") + "\",\"compatKey\":" + quoted(compat) + ",\"seed\":\"" + std::to_string(seed) + "\",";
        if (R(2)) s += "\"mapId\":" + quoted(word()) + ",";
        s += maybe("tickRate", R(5) ? 5 + R(60) : R(9) ? R(3000) : 65536 * R(2)) + maybe("inputDelay", R(5)) + maybe("rollbackWindow", R(20)) + maybe("lagToleranceMs", R(500));
        s += maybe("joinTimeoutMs", R(9000)) + maybe("maxDurationSec", 5 + R(60)) + maybe("maxCommandsPerTick", R(5));
        if (R(2)) s += R(2) ? "\"allowedCommands\":[1,2,5]," : "\"allowedCommands\":[65537,2.5,\"3\",5]," ;
        if (R(2)) s += "\"gameData\":\"" + hex(2 * R(30)) + "\",";
        const MapInfo m = someMap();
        const int kind = R(12);
        if (kind == 0) s += "\"map\":\"" + std::string(R(2) ? "small.json" : "broken.json") + "\",";
        else if (kind != 1) {
            s += "\"map\":{\"file\":" + quoted(m.file) + (R(2) ? ",\"title\":" + quoted(m.title) : "") + ",\"dataHash\":\"" + (R(2) ? "0x" : "") + hex(1 + R(18)) + "\",\"slotTeams\":[";
            for (size_t i = 0; i < m.slotTeams.size(); ++i) s += (i ? "," : "") + std::to_string(m.slotTeams[i]);
            s += "]},";
        }
        s += "\"players\":[";
        bool more = false;
        for (size_t i = 0; i < m.slotTeams.size(); ++i) {
            if (R(15) == 0) continue;
            if (more) s += ",";
            more = true;
            s += "{\"slot\":" + std::to_string(R(60) ? int(i) + 1 : R(300));
            if (R(3)) s += ",\"team\":" + std::to_string(1 + R(3));
            if (R(4) == 0) s += ",\"bot\":true"; else if (R(60)) s += ",\"playerId\":" + quoted(R(30) ? "id" + std::to_string(i) : word());
            if (R(3)) s += ",\"name\":" + quoted(word());
            if (R(3) == 0) s += ",\"loadout\":\"" + hex(2 * R(9)) + "\"";
            s += "}";
        }
        return s + "]}";
    }
    // Lines of a matchmaker, good and bad.
    void ask() {
        std::string op, more;
        const int what = R(20);
        uint64_t id = R(8) ? uint64_t(R(int(nextMatch) + 1)) : nextMatch;
        const std::string owner = R(20) ? "o" + std::to_string(R(2)) : R(2) ? "" : std::string(size_t(60 + R(10)), 'o');
        const std::string until = ",\"owner\":\"" + owner + "\",\"until\":" + number(clock + now + uint64_t(R(20) ? 1000 + R(7000) : R(20000)));
        MatchAllocation a;
        if (what < 7) {
            op = R(2) ? "allocate" : "allocate-leased";
            id = R(9) ? nextMatch++ : R(3) ? nextMatch - 1 : 0;
            uint64_t seed = R(3) ? uint64_t(1 + R(99)) : R(2) ? 0 : 18446744073709551615ull;
            std::string compat = R(20) ? "c" + std::to_string(R(3)) : "", go;
            if (!history.empty() && R(3) == 0) {
                Json cp = Json::parse(history[size_t(R(int(history.size())))].second);
                if (R(9)) { seed = std::strtoull(cp.getStr("seed").c_str(), nullptr, 10); compat = cp.getStr("compatKey"); cp.set("matchId", Json::string(std::to_string(id))); }
                if (R(6) == 0) { std::string h = cp.getStr("history"); if (!h.empty()) { h[size_t(R(int(h.size())))] = "0123456789abcdefg"[R(17)]; if (R(4) == 0) h.resize(size_t(R(int(h.size())))); } cp.set("history", Json::string(h)); }
                if (R(20) == 0) cp.set("tick", Json::number(int64_t(R(300))));
                if (R(20) == 0) cp.set("hash", Json::string("0" + cp.getStr("hash")));
                if (R(20) == 0) cp.set("elapsedMs", Json::number(int64_t(R(300000))));
                go = ",\"checkpoint\":" + cp.dump(-1);
            }
            more = ",\"match\":" + matchText(id, seed, compat) + go + (op.size() > 8 ? until : "");
        } else if (what < 10) { op = "renew"; more = ",\"matchId\":" + number(id) + until; }
        else if (what < 14) { op = "checkpoint"; more = ",\"matchId\":" + number(id); }
        else if (what < 15) { op = "release"; more = ",\"matchId\":" + number(id); }
        else if (what < 17) op = "status";
        else if (what < 19) op = "reports";
        else op = word();
        std::string line = "{\"op\":" + quoted(op) + ",\"ts\":" + (R(40) ? std::to_string(clock + now + uint64_t(R(60000)) - 30000) : number(R(2) ? clock + now - 30001 : 18446744073709551615ull)) +
                           ",\"nonce\":" + (R(30) ? "\"n" + std::to_string(R(20) ? ++letters : letters) + "\"" : R(2) ? "\"\"" : quoted(std::string(size_t(60 + R(8)), 'n'))) + more + "}";
        if (R(15) == 0) line = mess(line);
        Key k = key;
        if (R(40) == 0) k[3] ^= 1;
        line = signControl(k, line);
        if (R(50) == 0) line = mess(line);
        if (R(50) == 0) line = lastLine;
        lastLine = line;
        add("line", line);
        const std::string got = control->handleLine(line);
        add("answer", got);
        std::string text;
        add("signed", verifyControl(key, got, text)); add("text", text);
        add("running", control->running());
        const Json r = Json::parse(text);
        if (r.has("history")) history.emplace_back(std::to_string(id), r.dump(-1));
        else if (r["checkpoint"].has("history")) history.emplace_back(std::to_string(id), r["checkpoint"].dump(-1));
        if (r.getBool("ok") && what < 7) {
            const Json q = Json::parse(line.substr(65));
            for (auto& p : q["match"]["players"].items()) if (!p.getBool("bot") && R(6)) {
                people.emplace_back();
                Person& x = people.back();
                x.account = p.getStr("playerId"); x.match = std::strtoull(r.getStr("matchId").c_str(), nullptr, 10); x.seat = uint8_t(p.getInt("slot")); x.compat = q["match"].getStr("compatKey"); x.game = "g";
                link(x);
            }
        }
    }

    void to(Person& p, Bytes b) {
        if (R(damage) == 0 && !b.empty() && Msg(b[0]) != Msg::QueueJoin) {   // the old one took the maps before the damage   // damaged on the way
            if (R(2)) b.resize(size_t(R(int(b.size()) + 1)));
            else for (int k = 1 + R(3); k; --k) b[size_t(R(int(b.size())))] = uint8_t(R(3) ? R(256) : R(2) * 255);
            add("damaged", b);
        }
        p.wire->in.push_back(std::move(b));
    }
    void link(Person& p) {
        p.wire = std::make_shared<Wire>();
        p.wire->id = ++lines; p.wire->datagrams = R(2);
        if (p.match) {
            TicketClaims c;
            c.matchId = p.match; c.playerId = p.account; c.slot = p.seat; c.compatHash = compatibilityHash(p.compat);
            add("admits", server->admits(c));
            server->addSecureConnection(std::make_unique<Line>(p.wire), c);
        } else server->addConnection(std::make_unique<Line>(p.wire));
        HelloMsg h;
        h.name = word(); h.gameId = p.game; h.clientKey = 7 + uint64_t(R(12)); h.reconnectToken = R(6) ? p.token : uint64_t(R(3));
        if (R(40) == 0) h.protocol = uint32_t(R(5));
        if (p.playing && R(4)) { h.resumeSeed = p.seed; h.resumeTick = p.confirmed + uint32_t(R(20) == 0 ? R(500) : 0); }
        else { p.confirmed = 0; p.frame = 0; }
        if (R(30)) to(p, encode(h));
    }
    void hear(Person& p) {
        for (auto& b : p.wire->dout) add("datagram", b);
        p.wire->dout.clear();
        while (!p.wire->out.empty()) {
            const Bytes b = std::move(p.wire->out.front());
            p.wire->out.pop_front();
            ++messages;
            add("message", b);
            ByteReader r(b.data(), b.size());
            const Msg type = Msg(r.u8());
            if (type == Msg::Welcome) { WelcomeMsg w; decode(r, w); p.token = w.reconnectToken; p.id = w.clientId; }
            if (type == Msg::MatchStart) {
                MatchStartMsg m; decode(r, m);
                if (!p.playing || m.seed != p.seed) p.agreed = 0;
                p.seed = m.seed; p.slots = m.controlled; p.slot = m.localSlot; p.playing = true; p.confirmed = 0; p.rules = m.settings;
                p.frame = std::max(p.frame, m.settings.inputDelay);
            }
            if (type == Msg::RoomState) { RoomStateMsg m; decode(r, m); p.room = m.id; if (!m.id) p.playing = false; }
            if (type == Msg::TickBatch) { TickBatchMsg m; decode(r, m); p.confirmed = std::max(p.confirmed, m.first + m.count); }
            if (type == Msg::SlotControl) { p.slots.clear(); for (uint32_t n = r.u32(); n; --n) p.slots.push_back(r.u8()); }
            if (type == Msg::MatchEnd) p.playing = false;
        }
        if (p.wire->closed && !p.wire->id) return;
        add("open", !p.wire->closed);
    }
    void step(uint64_t ms) {
        now += ms;
        server->update(now);
        while (server->busy()) { ::usleep(9000); server->update(now); }
        for (auto& p : people) hear(p);
    }
    std::vector<MapInfo> own() { std::vector<MapInfo> v; for (auto& m : maps) if (R(3)) v.push_back(m); return v; }
    void queue(Person& p, const std::string& id) {
        Writer w(Msg::QueueJoin);
        w.str(id);
        const auto v = own();
        w.u32(uint32_t(v.size()));
        for (auto& m : v) write(w, m);
        to(p, w.buf);
    }
    void lobby(Person& p) {
        const auto simple = [&](Msg m) { return Writer(m); };
        switch (R(22)) {
        case 0: to(p, simple(Msg::ListRooms).buf); break;
        case 1: { Writer w(Msg::CreateRoom); w.str(word()); write(w, someMap()); write(w, someRules(true)); to(p, w.buf); break; }
        case 2: case 3: case 4: { Writer w(Msg::JoinRoom); w.u32(uint32_t(1 + R(12))); w.u64(R(8) ? 99 : 98); w.u8(uint8_t(R(3) == 0)); to(p, w.buf); break; }
        case 5: if (R(4) == 0) to(p, simple(Msg::LeaveRoom).buf); break;
        case 6: { Writer w(Msg::SetMap); write(w, someMap()); to(p, w.buf); break; }
        case 7: { Writer w(Msg::SetSettings); write(w, someRules(true)); to(p, w.buf); break; }
        case 8: { Writer w(Msg::TakeSlot); w.u8(uint8_t(R(6))); to(p, w.buf); break; }
        case 9: case 10: { Writer w(Msg::SetSlotKind); w.u8(uint8_t(R(6))); w.u8(uint8_t(R(5))); to(p, w.buf); break; }
        case 11: case 12: case 13: { Writer w(Msg::SetReady); w.u8(uint8_t(R(5) != 0)); to(p, w.buf); break; }
        case 14: case 15: to(p, simple(Msg::StartMatch).buf); break;
        case 16: { ChatMsg m; m.name = word(); m.text = word(); if (R(20) == 0) m.text = std::string(2000, 'q'); to(p, encode(Msg::Chat, m)); break; }
        case 17: case 18: queue(p, R(8) ? cfg.queues.empty() ? "x" : cfg.queues[size_t(R(int(cfg.queues.size())))].id : word()); break;
        case 19: if (!reserved.empty()) { auto& r = reserved[size_t(R(int(reserved.size())))]; queue(p, "ticket:" + r.externalId + "/" + std::to_string(R(6)) + (R(5) ? "" : "/w")); } break;
        case 20: if (R(3) == 0) to(p, simple(Msg::QueueLeave).buf); break;
        case 21: { Writer w(Msg::Ping); w.u64(g()); to(p, w.buf); break; }
        }
    }
    void play(Person& p) {
        const uint32_t reach = p.confirmed + p.rules.inputDelay + p.rules.rollbackWindow;
        for (int n = 3; n && p.frame <= reach; --n) {
            InputFrameMsg f;
            f.tick = p.frame++;
            for (int k = R(5) == 0 ? 1 + R(4) : 0; k; --k) f.commands.push_back(someCommand(p.slots.empty() || R(9) == 0 ? uint8_t(R(9)) : p.slots[size_t(R(int(p.slots.size())))]));
            to(p, encode(f));
        }
        const uint32_t every = std::max(1u, p.rules.checksumInterval);
        for (int n = 0; p.slot && n < 20 && p.agreed + every <= p.confirmed; ++n) { p.agreed += every; to(p, encode(ChecksumMsg{p.agreed, p.agreed * 77ull + (R(900) == 0)})); }
        const int what = R(700);
        if (what < 8) to(p, encode(MatchResultMsg{p.confirmed, R(4) ? 1 : R(4) - 1, 1234}));
        else if (what < 12) { for (auto& o : people) if (o.playing && o.room == p.room) to(o, encode(MatchResultMsg{p.confirmed, 1 + int(p.room) % 2, 1234})); }
        else if (what < 18) { ResultReportMsg m; m.tick = p.confirmed; m.blob = Bytes(size_t(R(5)), uint8_t(R(2))); to(p, encode(m)); }
        else if (what < 20) to(p, encode(MarkupPauseMsg{uint8_t(R(2))}));
        else if (what < 22) to(p, encodeAway(R(2)));
        else if (what < 24) to(p, Writer(Msg::LeaveRoom).buf);
    }
    void talk(Person& p) {
        voice::VoicePacket v;
        v.speaker = p.id; v.channel = uint8_t(R(3) ? R(4) : 16 + R(3)); v.seq = uint16_t(now / 20); v.payload = Bytes(size_t(R(60)), 3);
        Bytes b;
        voice::encodeVoicePacket(v, b);
        if (R(3) == 0) { VoiceControlMsg m; m.op = VoiceOp(1 + R(8)); m.target = uint32_t(R(3) ? 1 + R(20) : 16 + R(3)); m.on = uint8_t(R(3) != 0); m.xCm = R(9000); m.zCm = R(9000); to(p, encode(m)); }
        if (p.wire->datagrams) p.wire->din.push_back(b); else to(p, encodeVoiceMessage(Msg::Voice, b.data(), b.size()));
    }
    void order() {   // what the owner of the server does
        std::string error;
        const int what = R(20);
        if (what < 6) {
            Reservation r;
            r.externalId = "x" + std::to_string(R(30)); r.gameId = R(9) ? "g" : ""; const MapInfo m = someMap(); r.mapFile = R(9) ? m.file : ""; r.settings = someRules();
            r.joinTimeoutSec = uint32_t(1 + R(20)); r.fillMissingWithBots = R(2);
            for (size_t k = 0; k < m.slotTeams.size() + (R(9) == 0); ++k) r.seats.push_back({m.slotTeams[k % m.slotTeams.size()], R(4) == 0, word(), uint64_t(R(6))});
            add("reserve", server->reserve(r, &error));
            reserved.push_back(r);
        } else if (what < 11) {
            MatchAllocation a;
            a.matchId = R(9) ? nextMatch++ : R(3) ? nextMatch - 1 : 0;   // in order: the old one goes by number, the new one by age
            a.gameId = "g"; a.compatKey = R(20) ? "c" + std::to_string(R(3)) : ""; a.mapId = word(); a.map = someMap(); a.settings = someRules();
            a.seed = R(2) ? uint64_t(1 + R(99)) : 0; a.gameData = Bytes(size_t(R(40)), 9); a.joinTimeoutMs = uint32_t(R(9000)); a.maxDurationSec = uint32_t(R(3) ? 5 + R(60) : 0);
            a.maxCommandsPerTick = uint32_t(R(4)); if (R(2)) a.allowedCommands = {1, 2, 5};
            for (int i = 0; i < a.map.players(); ++i) {
                if (R(12) == 0) continue;
                MatchAllocation::Player p;
                p.info.slot = uint8_t(R(40) ? i + 1 : R(8)); p.info.team = a.map.slotTeams[size_t(i)]; p.info.kind = R(4) ? SlotKind::Human : SlotKind::Bot; p.info.name = word(); p.info.loadout = Bytes(size_t(R(9)), 1);
                if (p.info.kind == SlotKind::Human && R(40)) p.playerId = "id" + std::to_string(R(50) ? i : 0);
                a.players.push_back(p);
            }
            if (!saved.empty() && R(2)) {
                const size_t k = size_t(R(int(saved.size())));
                const uint64_t id = a.matchId;
                a = savedFor[k]; a.matchId = id; a.seed = saved[k].seed; a.restore = saved[k];
                if (R(5) == 0 && !a.restore->history.empty()) a.restore->history[size_t(R(int(a.restore->history.size())))].tick = uint32_t(R(400));
            }
            const bool good = server->allocateMatch(a, &error);
            add("allocate", good);
            if (good) {
                allocated.push_back(a);
                for (auto& p : a.players) if (p.info.kind == SlotKind::Human && R(6)) {
                    people.emplace_back();
                    Person& q = people.back();
                    q.account = p.playerId; q.match = a.matchId; q.seat = p.info.slot; q.compat = a.compatKey; q.game = "g";
                    link(q);
                }
            }
        } else if (!allocated.empty()) {
            const MatchAllocation& a = allocated[size_t(R(int(allocated.size())))];
            if (what == 11) add("release", server->releaseMatch(a.matchId));
            else if (what == 12) server->expireHostedLease(a.matchId);
            else if (auto cp = server->hostedCheckpoint(a.matchId)) {
                add("checkpoint", cp->tick); add("hash", cp->hash); add("elapsed", cp->elapsedMs); add("seed", cp->seed); add("compat", cp->compat);
                ByteWriter w; for (auto& c : cp->history) writeCommand(w, c);
                add("history", w.buf);
                saved.push_back(*cp); savedFor.push_back(a);
            } else add("checkpoint", 0);
        }
        add("error", error);
    }
    void look() {
        const ServerStats s = server->stats();
        for (const uint32_t v : {s.clients, s.rooms, s.activeMatches, s.queued, s.matchesStarted, s.matchesFinished, s.desyncs, s.verdicts}) add("stats", v);
        add("waiting", server->reservations());
        for (auto& h : server->hostedMatches()) { add("hosted", h.matchId); add("phase", h.phase); add("joined", h.joined); add("expected", h.expected); add("tick", h.tick); add("age", h.ageMs); }
        for (auto& r : server->takeReports()) report("taken", r);
        for (auto& q : cfg.queues) for (int k = 0; k < 3; ++k) add("rating", uint64_t(server->rating(q.id, 7 + uint64_t(R(14)))));
        const auto& v = server->voiceRelay();
        add("members", v.members()); for (const uint32_t id : v.memberIds()) add("member", id);
    }
    static void report(const char* what, const MatchReport& r) {
        add(what, r.matchId);
        for (const uint64_t v : {uint64_t(r.result), uint64_t(r.endTick), r.endHash, r.durationMs, uint64_t(r.desync), uint64_t(r.aborted), uint64_t(r.verified), uint64_t(r.consensus), uint64_t(!r.replayPath.empty())}) add("r", v);
        add("reason", r.reason.key); for (auto& a : r.reason.args) { add("arg", a.name); add("arg", a.text); add("arg", uint64_t(a.n)); add("arg", a.isNum); } add("blob", r.report);
        for (auto& p : r.players) { add("player", p.playerId); add("report", p.report); for (const uint64_t v : {uint64_t(p.slot), uint64_t(p.team), uint64_t(p.left), uint64_t(p.joined), uint64_t(p.connectedAtEnd), uint64_t(p.droppedCommands)}) add("p", v); }
    }
};

struct Machine : ConfirmedSystemInput {
    uint32_t seen = 0;
    std::optional<Command> take(uint32_t tick) override {
        if (tick % 5) return {};
        if (tick == 300) throw 1;
        Command c; c.type = 77; c.args = {int64_t(tick), int64_t(seen)};
        return c;
    }
    bool observe(uint32_t, std::span<const Command> batch) override { seen += uint32_t(batch.size()); return true; }
};

uint64_t round(int k) {
    World W;
    namespace fs = std::filesystem;
    const std::string dir = "run";
    fs::remove_all(dir); fs::create_directories(dir);
    seedOfAll = uint32_t(k + 5);
    ServerConfig& c = W.cfg;
    c.name = "S"; c.log = !std::getenv("QUIET"); c.maxClients = uint32_t(R(4) ? 100 : 6); c.reconnectGraceSec = uint32_t(1 + R(8)); c.surrenderCommand = uint16_t(R(2) ? 6 : 0);
    c.hostedOnly = R(8) == 0; c.voice = R(3) != 0; c.voiceRelay.spectatorsTalkToPlayers = R(2);
    if (R(2)) { c.ratingsFile = dir + "/ratings.txt"; std::ofstream(c.ratingsFile) << "q1:0000000000000007 1200 3\nq1:0000000000000009 -50 2\nbroken\nq2:000000000000000a 1500 7 more\n  q2:000000000000000b   900\t4\r\nz 5\n"; }
    if (R(2)) c.replayDir = dir + "/replays";
    for (int q = R(4); q; --q) {
        QueueConfig x;
        x.id = "q" + std::to_string(q); x.title = "Q"; x.teams = uint8_t(2 + R(2)); x.teamSize = uint8_t(1 + R(2)); x.settings = someRules(); x.botFillSec = uint32_t(R(3) ? R(10) : 0);
        x.ratingRange = uint32_t(R(300)); x.ratingWidenPerSec = uint32_t(R(40));
        c.queues.push_back(x);
    }
    if (R(2)) c.arbiter = [](const ArbiterJob& j) {
        ::usleep(3000);   // never ready in the update that asks
        ArbiterResult r;
        if (j.endTick % 5 == 0) { r.error = "no data"; return r; }
        if (j.endTick % 5 == 1) throw std::runtime_error("broken");
        r.ok = true; r.result = int(j.endTick % 4) - 1; r.tick = j.endTick / 2; r.hash = j.commands.size() * 1000 + j.checkpoints.size(); r.mismatchTick = j.endTick % 7 ? 0 : 5;
        return r;
    };
    if (R(3) == 0) {
        c.systemInputType = uint16_t(R(5) ? 77 : 0x7fff);
        c.systemInputFactory = [](const ConfirmedInputContext& x) -> std::unique_ptr<ConfirmedSystemInput> {
            add("machine", x.roomId); add("seed", x.seed); add("game", x.gameId); add("map", x.map.file); add("title", x.map.title); add("teams", x.map.slotTeams);
            const RoomSettings& s = x.settings;
            for (const uint32_t v : {s.tickRate, s.inputDelay, s.rollbackWindow, s.lagToleranceMs, s.checksumInterval, s.spectatorDelayTicks, uint32_t(s.allowSpectators)}) add("rule", v);
            for (auto& p : x.players) { add("seat", p.slot); add("team", p.team); add("kind", uint64_t(p.kind)); add("who", p.clientId); add("name", p.name); }
            if (x.roomId % 5 == 0) throw std::runtime_error("none today");
            if (x.roomId % 5 == 1) return nullptr;
            return std::make_unique<Machine>();
        };
    }
    if (R(5)) c.ticketCheck = [&W](const std::string& t, TicketInfo& i) {
        const auto cut = t.find('/');
        if (cut == t.npos) return false;
        i.externalId = t.substr(0, cut); i.userId = uint64_t(std::atoi(t.c_str() + cut + 1)); i.spectator = t.size() > 2 && t.back() == 'w'; i.name = i.spectator ? "eye" : "";
        return i.userId != 5;
    };
    c.onMatchReport = [](const MatchReport& r) { World::report("told", r); };
    c.onExternalMatchStarted = [](const std::string& id) { add("started", id); };
    c.onExternalMatchEnd = [](const ExternalMatchEnd& e) {
        add("ended", e.externalId); add("reason", e.reason); add("game", e.gameId); add("map", e.mapFile); add("replay", !e.replayFile.empty());
        for (const uint64_t v : {uint64_t(e.started), uint64_t(e.result), uint64_t(e.endTick), e.endHash, e.startMs, e.endMs, uint64_t(e.verified), uint64_t(e.desync), e.seed, e.dataHash, uint64_t(e.tickRate), uint64_t(e.inputDelay)}) add("e", v);
        for (auto& s : e.seats) for (const uint64_t v : {uint64_t(s.slot), uint64_t(s.team), s.userId, uint64_t(s.bot), uint64_t(s.joined)}) add("s", v);
        ByteWriter w; for (auto& x : e.commands) writeCommand(w, x);
        add("commands", w.buf);
    };
    maps.clear();
    for (int m = 2 + R(5); m; --m) {
        MapInfo x;
        x.file = "maps/" + std::to_string(R(9)) + ".json"; x.title = word(); x.dataHash = R(6) ? 99 : 98;
        const int n = 1 + R(6), teams = 1 + R(3);
        for (int i = 0; i < n; ++i) x.slotTeams.push_back(uint8_t(1 + i % teams));
        maps.push_back(x);
    }
    W.server = std::make_unique<Server>(c);
    BattleControlConfig bc;
    for (size_t i = 0; i < bc.controlKey.size(); ++i) W.key[i] = bc.controlKey[i] = uint8_t(i * 7 + 1);
    bc.maxMatches = uint32_t(1 + R(12)); bc.publicAddress = "192.0.2.5:270"; bc.clock = [&W] { return W.clock + W.now; };
    { std::ofstream(dir + "/rules.json") << "{}"; std::ofstream(dir + "/small.json") << R"({"players":[{"team":2},{},{"team":1}]})"; std::ofstream(dir + "/broken.json") << "{\"players\":"; }
    W.control = std::make_unique<BattleControl>(*W.server, bc, std::map<std::string, std::string>{{"here", dir}});
    for (int n = 3 + R(12); n; --n) { W.people.emplace_back(); W.people.back().game = R(8) ? "g" : "h"; W.link(W.people.back()); }
    const int length = std::getenv("LENGTH") ? std::atoi(std::getenv("LENGTH")) : 300 + R(900);
    for (int t = 0; t < length; ++t) {
        for (size_t i = 0; i < W.people.size(); ++i) {
            Person& p = W.people[i];
            if (p.wire->closed) { if (R(40) == 0) W.link(p); continue; }
            if (p.playing) W.play(p); else if (R(4) == 0) W.lobby(p);
            if (c.voice && R(6) == 0) W.talk(p);
            if (R(500) == 0) p.wire->closed = true;
            if (R(3000) == 0) W.to(p, Bytes(size_t(R(3)), uint8_t(R(256))));
        }
        if (R(15) == 0) W.order();
        if (R(15) == 0) W.ask();
        if (R(4) == 0) W.control->update(W.now);
        if (R(20) == 0) W.look();
        W.step(uint64_t(R(50) ? 5 + R(60) : R(3000)));
    }
    W.server->update(W.now);
    W.look();
    W.control.reset();
    W.server.reset();
    if (!c.ratingsFile.empty()) { std::ifstream f(c.ratingsFile); add("ratings", std::string(std::istreambuf_iterator<char>(f), {})); }
    std::multiset<std::string> files;
    if (!c.replayDir.empty() && fs::exists(c.replayDir)) for (auto& e : fs::directory_iterator(c.replayDir)) {
        std::ifstream f(e.path(), std::ios::binary);
        files.insert(e.path().filename().string().substr(15) + std::string(std::istreambuf_iterator<char>(f), {}));
    }
    for (auto& f : files) add("file", reinterpret_cast<const uint8_t*>(f.data()), f.size());
    fs::remove_all(dir);
    return W.messages;
}
} // namespace

int main(int argc, char** argv) {
    if (nemi_srv_on_error) nemi_srv_on_error([](void*, const char* e) { std::fprintf(stderr, "ERROR %.600s\n", e); }, nullptr);
    const std::string place = std::filesystem::temp_directory_path() / ("lobby" + std::to_string(::getpid()));
    std::filesystem::create_directories(place);
    std::filesystem::current_path(place);
    const int rounds = argc > 1 ? std::atoi(argv[1]) : 40, first = argc > 2 ? std::atoi(argv[2]) : 0;
    uint64_t n = 0;
    double spent = 0;
    for (int k = first; k < first + rounds; ++k) {
        g.seed(uint32_t(k));
        std::printf("round %d\n", k);
        const auto t0 = std::chrono::steady_clock::now();
        n += round(k);
        spent += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        std::printf("round %d 0x%016llx\n", k, (unsigned long long)sum);
    }
    std::filesystem::current_path("/");
    std::filesystem::remove_all(place);
    rusage u{}; getrusage(RUSAGE_SELF, &u);
    std::fprintf(stderr, "%llu messages, %.0f ms, %ld MB\n", (unsigned long long)n, spent, u.ru_maxrss / 1024);
}
