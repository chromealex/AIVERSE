// The host of the desk of a battle server: connections, the clock and the folders of games. The requests are Fledge
// (engine/fledge/battle_control.fdg).
#include "BattleControl.h"

#include <algorithm>
#include <cstring>

#include "../../fledge/Call.h"
#include "../NetClient.h"
#include "../Protocol.h"
#ifndef __EMSCRIPTEN__
#include "../Socket.h"
#endif

namespace nemi::net {
using namespace nemi::fledge::detail;

namespace {
Items bytesOf(std::string_view s) { return items(std::span(reinterpret_cast<const uint8_t*>(s.data()), s.size())); }
void put(ByteWriter& w, const Bytes& b) {
    w.u32(uint32_t(b.size()));
    w.buf.insert(w.buf.end(), b.begin(), b.end());
}

// As battle_control.fdg reads them (_get_reports).
std::string lettersOf(const std::vector<MatchReport>& all) {
    ByteWriter w;
    for (const MatchReport& r : all) {
        w.u64(r.matchId); w.u32(uint32_t(r.result)); w.str(r.reason.key); w.u32(r.endTick); w.u64(r.endHash); w.u64(r.durationMs);
        w.u8(r.verified); w.u8(r.desync); w.u8(r.aborted); w.u8(r.consensus); put(w, r.report); w.str(r.replayPath);
        w.u32(uint32_t(r.players.size()));
        for (const auto& p : r.players) {
            w.str(p.playerId); w.u8(p.slot); w.u8(p.team); w.u8(p.joined); w.u8(p.left); w.u8(p.connectedAtEnd); w.u32(p.droppedCommands);
            put(w, p.report);
        }
    }
    return {w.buf.begin(), w.buf.end()};
}
} // namespace

std::string signControl(const Key& key, const std::string& json) {
    const BriefMemory memory;
    return text(nemi_fdg_battle_sign(items(std::span(key)), given(json)));
}

bool verifyControl(const Key& key, const std::string& line, std::string& json) {
    const BriefMemory memory;
    const int32_t from = nemi_fdg_battle_signed(items(std::span(key)), bytesOf(line));
    if (from) json = line.substr(size_t(from));
    return from != 0;
}

struct BattleControl::Net {
    void* memory = nemi_fdg_memory_new(16384);
    fl_fn_ControlAsk_long_long_ptr__long desk{};
    BattleControl& own;
    std::string answer;   // to the last question
#ifndef __EMSCRIPTEN__
    TcpListener listener;
    struct Peer { std::unique_ptr<TcpSocket> sock; std::string in, out; };
    std::vector<Peer> peers;
#endif

    explicit Net(BattleControl& c) : own(c) {
        const InMemory here(memory);
        desk = nemi_fdg_battle_desk();
    }
    ~Net() { nemi_fdg_memory_free(static_cast<fl_memory*>(memory)); }

    fl_fn_ControlAsk_long_long_ptr__long ask() {
        return {[](void* self, ControlAsk what, int64_t x, int64_t y, void* p) { return static_cast<Net*>(self)->asked(what, x, y, static_cast<uint8_t*>(p)); }, this};
    }
    fl_fn_void__arr_u8 read() {
        return {[](void* self) -> fl_arr_u8 { return bytesOf(static_cast<Net*>(self)->answer); }, this};
    }

    int64_t asked(ControlAsk what, int64_t x, int64_t y, uint8_t* p) {
        Server& server = own.server_;
        switch (what) {
        case ControlAsk_CLOCK: { const InMemory usual(nullptr); return int64_t(own.cfg_.clock()); }
        case ControlAsk_HOSTED: return server.operate(ServerOp_HOSTED, 0, {}, answer);
        case ControlAsk_ALLOCATE: return server.operate(ServerOp_ALLOCATE, 0, {p, size_t(x)}, answer);
        case ControlAsk_CHECKPOINT: return server.operate(ServerOp_CHECKPOINT, x, {}, answer);
        case ControlAsk_RELEASE: return server.releaseMatch(uint64_t(x));
        case ControlAsk_EXPIRE: server.expireHostedLease(uint64_t(x)); return 0;
        case ControlAsk_STATS: {
            const ServerStats s = server.stats();
            const uint64_t n[8] = {s.clients, s.rooms, s.activeMatches, s.queued, s.matchesStarted, s.matchesFinished, s.desyncs, s.verdicts};
            answer.assign(reinterpret_cast<const char*>(n), sizeof(n));
            return 0;
        }
        case ControlAsk_REPORTS: answer = lettersOf(server.takeReports()); return 0;
        case ControlAsk_MAP: return map(ByteReader(p, size_t(x)));
        default: { const InMemory here(memory); return desk.fn(desk.ctx, what, x, y, p); }
        }
    }

    int64_t map(ByteReader r) {
        const std::string game = r.str(), file = r.str();
        const auto dir = own.gameDirs_.find(game);
        if (dir == own.gameDirs_.end()) return 0;
        const InMemory usual(nullptr);
        try {
            ByteWriter w;
            write(w, describeMap(dir->second, file));
            answer.assign(w.buf.begin(), w.buf.end());
            return 1;
        } catch (const std::exception& e) { answer = e.what(); }
        return 2;
    }
};

BattleControl::BattleControl(Server& server, BattleControlConfig cfg, std::map<std::string, std::string> gameDirs)
    : server_(server), cfg_(std::move(cfg)), gameDirs_(std::move(gameDirs)), net_(std::make_unique<Net>(*this)) {}
BattleControl::~BattleControl() = default;

uint32_t BattleControl::running() const {
    const BriefMemory memory;
    return uint32_t(nemi_fdg_battle_running(net_->ask(), net_->read()));
}

std::string BattleControl::handleLine(const std::string& line) {
    const BriefMemory memory;
    return text(nemi_fdg_battle_answer(bytesOf(line), items(std::span(cfg_.controlKey)), cfg_.maxMatches, cfg_.clockSkewMs,
                                       given(cfg_.publicAddress), net_->ask(), net_->read()));
}

#ifndef __EMSCRIPTEN__
bool BattleControl::listen(uint16_t port, bool loopbackOnly, std::string* error) {
    if (!net_->listener.listen(port, loopbackOnly)) { if (error) *error = "cannot bind control port " + std::to_string(port); return false; }
    return true;
}
uint16_t BattleControl::port() const { return net_->listener.localPort(); }

void BattleControl::update(uint64_t) {
    {
        const BriefMemory memory;
        nemi_fdg_battle_expire(net_->ask());
    }
    auto& N = *net_;
    while (auto s = N.listener.accept()) { if (N.peers.size() < 16) N.peers.push_back({std::move(s), {}, {}}); }
    for (auto& p : N.peers) {
        uint8_t buf[4096];
        int n;
        while (p.sock && (n = p.sock->recv(buf, sizeof(buf))) > 0) p.in.append(reinterpret_cast<char*>(buf), size_t(n));
        if (p.sock && n < 0) p.sock.reset();
        if (p.in.size() > (1u << 20)) p.sock.reset();     // a line that big is not ours
        size_t nl;
        while (p.sock && (nl = p.in.find('\n')) != std::string::npos) {
            std::string line = p.in.substr(0, nl);
            p.in.erase(0, nl + 1);
            if (!line.empty() && line.back() == '\r') line.pop_back();
            p.out += handleLine(line) + "\n";
        }
        while (p.sock && !p.out.empty()) {
            int w = p.sock->send(reinterpret_cast<const uint8_t*>(p.out.data()), p.out.size());
            if (w < 0) { p.sock.reset(); break; }
            if (w == 0) break;
            p.out.erase(0, size_t(w));
        }
    }
    N.peers.erase(std::remove_if(N.peers.begin(), N.peers.end(), [](auto& p) { return !p.sock; }), N.peers.end());
}
#else
void BattleControl::update(uint64_t) {}
#endif

} // namespace nemi::net
