// The host of the server of matches. All that the server decides and keeps is Fledge (engine/fledge/match_server.fdg), an object in a memory
// of its own; here are its connections, the files of replays, the arbiter's threads and the callbacks of the game.
#include "Server.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <future>
#include <random>

#include "../../core/Hash.h"
#include "../../data/Json.h"
#include "../../fledge/Call.h"
#include "../../sim/Replay.h"
#include "../LockstepMode.h"
#ifndef __EMSCRIPTEN__
#include "../Udp.h"
#include "../WebSocket.h"
#endif

namespace nemi::net {
using namespace nemi::fledge::detail;

namespace {
RoomSettings settingsFrom(const Json& j, RoomSettings s = {}) {
    s.tickRate = uint32_t(j.getInt("tickRate", s.tickRate));
    s.inputDelay = uint32_t(j.getInt("inputDelay", s.inputDelay));
    s.rollbackWindow = uint32_t(j.getInt("rollbackWindow", s.rollbackWindow));
    s.lagToleranceMs = uint32_t(j.getInt("lagToleranceMs", s.lagToleranceMs));
    s.checksumInterval = uint32_t(j.getInt("checksumInterval", s.checksumInterval));
    s.spectatorDelayTicks = uint32_t(j.getInt("spectatorDelayTicks", s.spectatorDelayTicks));
    s.allowSpectators = j.getBool("allowSpectators", s.allowSpectators);
    return s;
}

void bytesTo(ByteWriter& w, const Bytes& b) {
    w.u32(uint32_t(b.size()));
    w.buf.insert(w.buf.end(), b.begin(), b.end());
}
Bytes bytesFrom(ByteReader& r) {
    const std::string s = r.str();
    return Bytes(s.begin(), s.end());
}

// A match as match_end.fdg writes it for its host.
struct Told {
    uint32_t room = 0;
    std::string gameId, mapFile, externalId;
    uint64_t dataHash = 0, seed = 0, endHash = 0, startMs = 0, endMs = 0;
    uint32_t tickRate = 0, inputDelay = 0, checksumInterval = 0, endTick = 0;
    int32_t result = 0;
    bool verified = false, desync = false;
    std::vector<ExternalSeatResult> seats;
    std::vector<std::pair<uint32_t, uint64_t>> agreed;
    std::vector<Command> commands;

    explicit Told(ByteReader r) {
        room = r.u32(); gameId = r.str(); mapFile = r.str(); dataHash = r.u64(); seed = r.u64();
        tickRate = r.u32(); inputDelay = r.u32(); checksumInterval = r.u32();
        result = int32_t(r.u32()); endTick = r.u32(); endHash = r.u64(); verified = r.u8(); desync = r.u8();
        startMs = r.u64(); endMs = r.u64(); externalId = r.str();
        seats.resize(r.u32());
        for (auto& s : seats) { s.slot = r.u8(); s.team = r.u8(); s.bot = r.u8(); s.joined = !s.bot; s.userId = r.u64(); }
        agreed.resize(r.u32());
        for (auto& [tick, hash] : agreed) { tick = r.u32(); hash = r.u64(); }
        commands.resize(r.u32());
        for (Command& c : commands) c = readCommand(r);
    }
};
} // namespace

ServerConfig loadServerConfig(const Json& j) {
    ServerConfig c;
    c.name = j.getStr("name", c.name);
    c.udpPort = uint16_t(j.getInt("udpPort", c.udpPort));
    c.wsPort = uint16_t(j.getInt("wsPort", c.wsPort));
    c.replayDir = j.getStr("replays", "");
    c.ratingsFile = j.getStr("ratings", "");
    c.maxClients = uint32_t(j.getInt("maxClients", c.maxClients));
    c.reconnectGraceSec = uint32_t(j.getInt("reconnectGraceSec", c.reconnectGraceSec));
    c.log = j.getBool("log", true);
    c.surrenderCommand = uint16_t(j.getInt("surrenderCommand", 0));
    for (auto& [id, dir] : j["games"].members()) c.gameDirs[id] = dir.str();
    if (const Json& v = j["voice"]; v.isObject()) {
        c.voice = v.getBool("enabled", true);
        c.voiceRelay.proximityRadius = float(v.getInt("proximityRadius", int64_t(c.voiceRelay.proximityRadius)));
        c.voiceRelay.maxPacketsPerSec = uint32_t(std::clamp<int64_t>(v.getInt("maxPacketsPerSec", c.voiceRelay.maxPacketsPerSec), 10, 200));
        c.voiceRelay.spectatorsTalkToPlayers = v.getBool("spectatorsTalkToPlayers", false);
        c.voiceRelay.spectatorsHearPlayers = v.getBool("spectatorsHearPlayers", true);
    }
    const RoomSettings defaults = settingsFrom(j["defaults"]);
    const Json& qs = j["queues"];
    for (size_t i = 0; i < qs.size(); ++i) {
        const Json& q = qs[i];
        QueueConfig qc;
        qc.id = q.getStr("id", "queue" + std::to_string(i + 1));
        qc.title = q.getStr("title", qc.id);
        qc.teams = uint8_t(std::clamp<int64_t>(q.getInt("teams", 2), 2, 16));
        qc.teamSize = uint8_t(std::clamp<int64_t>(q.getInt("teamSize", 1), 1, 16));
        qc.settings = settingsFrom(q, defaults);
        qc.botFillSec = uint32_t(q.getInt("botFillSec", 0));
        qc.ratingRange = uint32_t(q.getInt("ratingRange", qc.ratingRange));
        qc.ratingWidenPerSec = uint32_t(q.getInt("ratingWidenPerSec", qc.ratingWidenPerSec));
        c.queues.push_back(qc);
    }
    return c;
}

RoomSettings battleSettings(uint32_t tickRate) {
    RoomSettings s;
    s.tickRate = tickRate ? tickRate : 20;
    s.inputDelay = 1;                                    // local hero reacts next tick; prediction hides the rest
    // Run ahead of confirmation for RTT + jitter + one resend: 150 ms RTT + 60 ms jitter + 50 ms
    // at 20 Hz is ~6 ticks; 12 leaves room for loss bursts without stalling the local player.
    s.rollbackWindow = std::max<uint32_t>(8, s.tickRate * 600 / 1000);
    s.lagToleranceMs = 250;                              // a lossy player delays others' confirmation by at most this
    s.checksumInterval = std::max<uint32_t>(1, s.tickRate);   // desync check every second
    s.spectatorDelayTicks = s.tickRate * 3;
    s.allowSpectators = false;
    return s;
}

struct Server::Impl {
    ServerConfig cfg;
#ifndef __EMSCRIPTEN__
    UdpListener udp;
    WsListener ws;
#endif
    bool listening = false;
    std::map<uint32_t, std::unique_ptr<Conn>> conns;
    uint32_t heardId = 0;                   // the last connection that was asked for, and it
    Conn* heard = nullptr;
    std::unique_ptr<Conn> arriving;         // gets its number from the object
    std::string arrivingName;
    std::map<uint32_t, std::unique_ptr<ConfirmedSystemInput>> machines;   // by room
    std::map<int64_t, std::future<ArbiterResult>> verdicts;
    std::vector<MatchReport> reports;
    std::string lastReplayPath;
    std::mt19937_64 rng{std::random_device{}()};
    uint64_t now = 0;
    voice::VoiceRelay voice;
    std::vector<uint32_t> present;          // who may talk now
    Bytes kept;                             // what goes to the object with AGAIN
    Bytes out;                              // a message on its way
    std::string letter;                     // what an operation gave back
    void* memory = nullptr;
    fl_fn_ServerOp_long_long_ptr__long object{};
#ifndef __EMSCRIPTEN__
    std::unique_ptr<SecureListener> secure;
    std::function<uint64_t()> ticketClock = unixMs;
#endif

    explicit Impl(ServerConfig c) : cfg(std::move(c)) {
        ByteWriter w;
        w.str(cfg.name);
        w.u32(uint32_t(cfg.log) | uint32_t(lockstepSupported()) << 1 | uint32_t(cfg.hostedOnly) << 2 | uint32_t(cfg.voice) << 3 | uint32_t(bool(cfg.arbiter)) << 4 |
              uint32_t(bool(cfg.systemInputFactory)) << 5 | uint32_t(!cfg.replayDir.empty()) << 6);
        w.u32(cfg.systemInputType); w.u32(cfg.maxClients); w.u32(cfg.reconnectGraceSec); w.u32(cfg.surrenderCommand); w.str(cfg.ratingsFile);
        w.u32(uint32_t(cfg.queues.size()));
        for (const QueueConfig& q : cfg.queues) {
            w.str(q.id); w.str(q.title); w.u8(q.teams); w.u8(q.teamSize); write(w, q.settings);
            w.u32(q.botFillSec); w.u32(q.ratingRange); w.u32(q.ratingWidenPerSec);
        }
        memory = nemi_fdg_memory_new(65536);
        const InMemory here(memory);
        object = nemi_fdg_match_server(items(std::span(w.buf)), {[](void* self, ServerAsk what, int64_t x, int64_t y, void* p) {
            const InMemory usual(nullptr);   // a connection and what the game does may be Fledge too
            return static_cast<Impl*>(self)->asked(what, x, y, static_cast<uint8_t*>(p));
        }, this});
    }
    ~Impl() {
        verdicts.clear();   // waits for the threads: they use cfg
        call(ServerOp_SAVE);
        nemi_fdg_memory_free(static_cast<fl_memory*>(memory));
        conns.clear();      // before the listeners
    }

    int64_t call(ServerOp op, int64_t x = 0, int64_t y = 0, const void* p = nullptr) {
        const InMemory here(memory);
        return object.fn(object.ctx, op, x, y, const_cast<void*>(p));
    }
    int64_t call(ServerOp op, const ByteWriter& w) {
        letter.clear();
        return call(op, int64_t(w.buf.size()), 0, w.buf.data());
    }

    void print(std::string_view line) const {
        std::fprintf(stdout, "[%8.1f] %.*s\n", double(now) / 1000.0, int(line.size()), line.data());
        std::fflush(stdout);
    }

    Conn* conn(uint32_t id) {
        if (id == heardId) return heard;
        const auto it = conns.find(id);
        heardId = id;
        heard = it == conns.end() ? nullptr : it->second.get();
        return heard;
    }
    void changed() { heardId = 0; heard = nullptr; }

    int64_t keep(Bytes b) {
        kept = std::move(b);
        return int64_t(kept.size());
    }

    // What the object wants. x: a person, a room or another number.
    int64_t asked(ServerAsk what, int64_t x, int64_t y, uint8_t* p) {
        const auto bytes = [&] { return std::span<const uint8_t>(p, size_t(y)); };
        switch (what) {
        case ServerAsk_SEND: if (Conn* c = conn(uint32_t(x))) { out.assign(p, p + y); c->send(out); } return 0;
        case ServerAsk_CLOSE: if (Conn* c = conn(uint32_t(x))) c->close(); return 0;
        case ServerAsk_FORGET: conns.erase(uint32_t(x)); changed(); return 0;
        case ServerAsk_MOVE: {
            const auto from = conns.find(uint32_t(y));
            if (from == conns.end()) return 0;
            std::unique_ptr<Conn> c = std::move(from->second);
            conns.erase(from);
            conns[uint32_t(x)] = std::move(c);
            changed();
            return 0;
        }
        case ServerAsk_PUMP: if (Conn* c = conn(uint32_t(x))) c->update(now); return 0;
        case ServerAsk_CLOSED: { Conn* c = conn(uint32_t(x)); return !c || c->state() == ConnState::Closed; }
        case ServerAsk_HEAR: {
            Conn* c = conn(uint32_t(x));
            if (!c || !c->recv(kept)) return -1;
            if (int64_t(kept.size()) <= y && !kept.empty()) std::memcpy(p, kept.data(), kept.size());
            return int64_t(kept.size());
        }
        case ServerAsk_AGAIN: if (!kept.empty()) std::memcpy(p, kept.data(), std::min(kept.size(), size_t(y))); return 0;
        case ServerAsk_LOG: print({reinterpret_cast<const char*>(p), size_t(y)}); return 0;
        case ServerAsk_RANDOM: return int64_t(rng());
        case ServerAsk_VOICE_BEGIN: voice.setSettings(cfg.voiceRelay); present.clear(); return 0;
        case ServerAsk_VOICE_HERE: voice.addMember(uint32_t(x), uint32_t(y >> 9), uint8_t(y >> 1), y & 1); present.push_back(uint32_t(x)); return 0;
        case ServerAsk_VOICE_END:
            std::sort(present.begin(), present.end());
            for (const uint32_t id : voice.memberIds()) if (!std::binary_search(present.begin(), present.end(), id)) voice.removeMember(id);
            return 0;
        case ServerAsk_VOICE_HEAR: {
            Bytes b;
            for (int n = 0; n < 256; ++n) {
                Conn* c = conn(uint32_t(x));
                if (!c || !c->recvDatagram(b)) break;
                talk(uint32_t(x), b);
            }
            return 0;
        }
        case ServerAsk_VOICE_PACKET: talk(uint32_t(x), bytes().subspan(1)); return 0;
        case ServerAsk_VOICE_WISH: wish(uint32_t(x), ByteReader(p + 1, size_t(y) - 1)); return 0;
        case ServerAsk_TICKET: {
            TicketInfo info;
            if (!cfg.ticketCheck || !cfg.ticketCheck(std::string(reinterpret_cast<const char*>(p), size_t(y)), info)) return 0;
            ByteWriter w;
            w.str(info.externalId); w.u64(info.userId); w.u8(info.spectator); w.str(info.name);
            return keep(std::move(w.buf));
        }
        case ServerAsk_STARTED: if (cfg.onExternalMatchStarted) cfg.onExternalMatchStarted(std::string(reinterpret_cast<const char*>(p), size_t(y))); return 0;
        case ServerAsk_ENDED: ended(Told(ByteReader(p, size_t(y)))); return 0;
        case ServerAsk_CANCELLED: cancelled(ByteReader(p, size_t(y))); return 0;
        case ServerAsk_REPORT: report(ByteReader(p, size_t(y))); return 0;
        case ServerAsk_REPLAY: lastReplayPath = saveReplay(Told(ByteReader(p, size_t(y)))); return 0;
        case ServerAsk_ARBITER: {
            Told t(ByteReader(p, size_t(y)));
            ArbiterJob job;
            job.gameId = t.gameId; job.mapFile = t.mapFile; job.dataHash = t.dataHash; job.seed = t.seed;
            job.tickRate = t.tickRate; job.inputDelay = t.inputDelay; job.endTick = t.endTick;
            job.commands = std::move(t.commands); job.checkpoints = std::move(t.agreed);
            // A long match takes seconds to simulate: never on the thread of the network.
            verdicts[x] = std::async(std::launch::async, cfg.arbiter, std::move(job));
            return 0;
        }
        case ServerAsk_VERDICT: return verdict(x);
        case ServerAsk_MACHINE: return machine(uint32_t(x), ByteReader(p, size_t(y)));
        case ServerAsk_MACHINE_TAKE: return machineTake(uint32_t(x), uint32_t(y));
        case ServerAsk_MACHINE_HEARS: return machineHears(uint32_t(x), ByteReader(p, size_t(y)));
        case ServerAsk_MACHINE_SUM: {
            const auto it = machines.find(uint32_t(x));
            if (it == machines.end()) return 0;
            try {
                const auto expected = it->second->checksumAt(uint32_t(y));
                if (!expected || *expected == ByteReader(p, 8).u64()) return 1;
            } catch (...) {}
            machines.erase(it);
            return 0;
        }
        case ServerAsk_MACHINE_GONE: machines.erase(uint32_t(x)); return 0;
        case ServerAsk_LETTER: letter.assign(reinterpret_cast<const char*>(p), size_t(y)); return 0;
        }
        return 0;
    }

    // ---- voices (docs/voice-chat.md): the server passes packets on, it never decodes or stores them
    void talk(uint32_t from, std::span<const uint8_t> packet) {
        voice.route(from, packet, now, [&](uint32_t listener, std::span<const uint8_t> bytes) {
            Conn* l = conn(listener);
            if (l && !l->sendDatagram(Bytes(bytes.begin(), bytes.end()))) l->send(encodeVoiceMessage(Msg::VoiceRelayed, bytes.data(), bytes.size()));
        });
    }
    void wish(uint32_t from, ByteReader r) {
        VoiceControlMsg m;
        if (!decode(r, m)) return;
        switch (m.op) {
        case VoiceOp::Mute: voice.setMuted(from, m.target, m.on); break;
        case VoiceOp::Block: voice.setBlocked(from, m.target, m.on); break;
        case VoiceOp::Whisper: voice.setWhisperTarget(from, m.on ? m.target : 0); break;
        case VoiceOp::Pose: voice.setPose(from, float(m.xCm) / 100.f, float(m.yCm) / 100.f, float(m.zCm) / 100.f); break;
        case VoiceOp::ClearPose: voice.clearPose(from); break;
        case VoiceOp::Subscribe: if (m.target <= 255) voice.subscribe(from, uint8_t(m.target), m.on); break;
        case VoiceOp::ServerMute: voice.setServerMuted(m.target, m.on); break;   // only the host of a room gets here
        case VoiceOp::Welcome: break;   // relay -> client only
        }
    }

    // ---- a machine that plays along
    int64_t machine(uint32_t room, ByteReader r) {
        if (!cfg.systemInputType || cfg.systemInputType == kSetSeatController || cfg.systemInputType == kLiveEditCommand) return 0;
        ConfirmedInputContext c;
        c.roomId = room;
        c.seed = r.u64(); c.gameId = r.str();
        if (!read(r, c.map)) return 0;
        // The rules come as they are, not made sane as those of a player.
        c.settings.tickRate = r.u32(); c.settings.inputDelay = r.u32(); c.settings.rollbackWindow = r.u32(); c.settings.lagToleranceMs = r.u32();
        c.settings.checksumInterval = r.u32(); c.settings.spectatorDelayTicks = r.u32(); c.settings.allowSpectators = r.u8();
        c.players.resize(r.u32());
        for (MatchPlayer& p : c.players) { p.slot = r.u8(); p.team = r.u8(); p.kind = SlotKind(r.u8()); p.clientId = r.u32(); p.name = r.str(); }
        try {
            auto m = cfg.systemInputFactory(c);
            if (!m) return 0;
            const std::vector<uint8_t> slots = m->systemOwnedSlots();
            machines[room] = std::move(m);
            return keep(slots) + 1;
        } catch (const std::exception& e) {
            if (cfg.log) print("room #" + std::to_string(room) + " system input disabled: " + e.what());
        } catch (...) {
            if (cfg.log) print("room #" + std::to_string(room) + " system input disabled");
        }
        return 0;
    }
    int64_t machineTake(uint32_t room, uint32_t tick) {
        const auto it = machines.find(room);
        if (it == machines.end()) return -1;
        try {
            const std::optional<Command> c = it->second->take(tick);
            if (!c) return 0;
            ByteWriter w;
            writeCommand(w, *c);
            return keep(std::move(w.buf));
        } catch (...) {}
        return -1;
    }
    int64_t machineHears(uint32_t room, ByteReader r) {
        const auto it = machines.find(room);
        if (it == machines.end()) return 0;
        const uint32_t tick = r.u32();
        std::vector<Command> batch(r.u32());
        for (Command& c : batch) c = readCommand(r);
        try {
            if (it->second->observe(tick, batch)) return 1;
        } catch (...) {}
        machines.erase(it);
        return 0;
    }

    // ---- results
    int64_t verdict(int64_t id) {
        const auto it = verdicts.find(id);
        if (it != verdicts.end() && it->second.wait_for(std::chrono::seconds(0)) != std::future_status::ready) return 0;
        ArbiterResult res;
        if (it != verdicts.end()) {
            try { res = it->second.get(); } catch (const std::exception& e) { res.error = e.what(); }
            verdicts.erase(it);
        }
        ByteWriter w;
        w.u8(res.ok); w.u32(uint32_t(res.result)); w.u32(res.tick); w.u64(res.hash); w.u32(res.mismatchTick); w.str(res.error);
        return keep(std::move(w.buf));
    }

    void ended(Told t) {
        if (!cfg.onExternalMatchEnd) return;
        ExternalMatchEnd e;
        e.externalId = t.externalId; e.started = true; e.result = t.result; e.endTick = t.endTick; e.endHash = t.endHash;
        e.startMs = t.startMs; e.endMs = t.endMs; e.verified = t.verified; e.desync = t.desync; e.replayFile = lastReplayPath;
        e.gameId = t.gameId; e.mapFile = t.mapFile; e.seed = t.seed; e.dataHash = t.dataHash; e.tickRate = t.tickRate; e.inputDelay = t.inputDelay;
        e.commands = std::move(t.commands); e.seats = std::move(t.seats);
        cfg.onExternalMatchEnd(e);
    }
    void cancelled(ByteReader r) {
        if (!cfg.onExternalMatchEnd) return;
        ExternalMatchEnd e;
        e.externalId = r.str(); e.reason = r.str(); e.endMs = r.u64();
        e.seats.resize(r.u32());
        for (size_t k = 0; k < e.seats.size(); ++k) {
            ExternalSeatResult& s = e.seats[k];
            s.slot = uint8_t(k + 1); s.team = r.u8(); s.bot = r.u8(); s.joined = r.u8(); s.userId = r.u64();
        }
        cfg.onExternalMatchEnd(e);
    }

    void report(ByteReader r) {
        MatchReport rep;
        rep.matchId = r.u64(); rep.result = int32_t(r.u32()); rep.reason = NetText(r.str()); rep.endTick = r.u32(); rep.endHash = r.u64(); rep.durationMs = r.u64();
        rep.verified = r.u8(); rep.desync = r.u8(); rep.aborted = r.u8();
        rep.players.resize(r.u32());
        const Bytes* first = nullptr;
        rep.consensus = true;
        for (MatchReport::Player& p : rep.players) {
            p.playerId = r.str(); p.slot = r.u8(); p.team = r.u8(); p.joined = r.u8(); p.left = r.u8(); p.connectedAtEnd = r.u8(); p.droppedCommands = r.u32();
            p.report = bytesFrom(r);
            if (p.report.empty()) continue;
            if (first && *first != p.report) rep.consensus = false;
            first = &p.report;
        }
        rep.consensus = rep.consensus && first;
        if (rep.consensus) rep.report = *first;
        rep.replayPath = std::exchange(lastReplayPath, {});
        reports.push_back(rep);
        if (cfg.onMatchReport) cfg.onMatchReport(rep);
    }

    std::string saveReplay(Told t) const {
        Replay rep;
        std::string dir;
        if (auto it = cfg.gameDirs.find(t.gameId); it != cfg.gameDirs.end()) dir = it->second + "/";
        rep.module = "game";
        std::string rules = "rules.json";
        try {
            if (!dir.empty()) {
                Json manifest = Json::parseFile(dir + "game.json");
                rep.module = manifest.getStr("module", "game");
                rules = manifest.getStr("rules", rules);
            }
        } catch (const std::exception&) {}
        rep.rulesPath = dir + rules;
        rep.mapPath = dir + t.mapFile;
        rep.dataHash = t.dataHash; rep.seed = t.seed; rep.tickRate = t.tickRate; rep.inputDelay = t.inputDelay;
        rep.endTick = t.endTick; rep.finalChecksum = t.endHash; rep.checksumInterval = t.checksumInterval;
        rep.commands = std::move(t.commands); rep.checksums = std::move(t.agreed);
        std::error_code ec;
        std::filesystem::create_directories(cfg.replayDir, ec);
        const std::time_t at = std::time(nullptr);
        char stamp[32];
        std::strftime(stamp, sizeof(stamp), "%Y%m%d-%H%M%S", std::gmtime(&at));
        const std::string path = cfg.replayDir + "/" + stamp + "-room" + std::to_string(t.room) + (t.desync ? "-desync" : "") + ".rpl";
        if (!rep.save(path)) return {};
        if (cfg.log) print("replay " + path);
        return path;
    }

    void add(std::unique_ptr<Conn> c, const TicketClaims* claims) {
        ByteWriter w;
        if (claims) {
            Hasher key;
            key.bytes(claims->playerId.data(), claims->playerId.size());
            w.u64(claims->matchId); w.str(claims->playerId); w.u64(key.value());
        }
        const auto id = uint32_t(call(ServerOp_ADD, w));
        if (!id) { c->close(); return; }
        if (cfg.log) print("conn #" + std::to_string(id) + " " + c->describe());
        conns[id] = std::move(c);
        changed();
    }
    bool answer(bool good, std::string* error) const {
        if (!good && error) *error = letter;
        return good;
    }
};

Server::Server(ServerConfig cfg) : impl_(std::make_unique<Impl>(std::move(cfg))) {}
Server::~Server() = default;

bool Server::listen(std::string* error) {
#ifndef __EMSCRIPTEN__
    auto& i = *impl_;
    if (i.cfg.udpPort && !i.udp.open(i.cfg.udpPort)) { if (error) *error = "cannot bind UDP port " + std::to_string(i.cfg.udpPort); return false; }
    if (i.cfg.wsPort && !i.ws.open(i.cfg.wsPort)) { if (error) *error = "cannot bind TCP port " + std::to_string(i.cfg.wsPort); return false; }
    i.listening = true;
    return true;
#else
    if (error) *error = "no server on the web build";
    return false;
#endif
}

uint16_t Server::udpPort() const {
#ifndef __EMSCRIPTEN__
    return impl_->cfg.udpPort ? impl_->udp.port() : 0;
#else
    return 0;
#endif
}
uint16_t Server::wsPort() const {
#ifndef __EMSCRIPTEN__
    return impl_->cfg.wsPort ? impl_->ws.port() : 0;
#else
    return 0;
#endif
}

void Server::addConnection(std::unique_ptr<Conn> c) { impl_->add(std::move(c), nullptr); }
void Server::addSecureConnection(std::unique_ptr<Conn> c, const TicketClaims& claims) { impl_->add(std::move(c), &claims); }

void Server::update(uint64_t now) {
    auto& i = *impl_;
    i.now = now;
#ifndef __EMSCRIPTEN__
    if (i.listening) {
        if (i.cfg.udpPort) for (auto& c : i.udp.poll(now)) addConnection(std::move(c));
        if (i.cfg.wsPort) for (auto& c : i.ws.poll(now)) addConnection(std::move(c));
    }
    if (i.secure) {
        i.secure->setLoad(uint8_t(std::min<size_t>(100, size_t(stats().clients) * 100 / std::max<uint32_t>(1, i.cfg.maxClients))));
        for (auto& a : i.secure->poll(now)) addSecureConnection(std::move(a.conn), a.claims);
    }
#endif
    i.call(ServerOp_UPDATE, int64_t(now));
}

bool Server::busy() const { return impl_->call(ServerOp_BUSY) != 0; }

ServerStats Server::stats() const {
    uint64_t n[8]{};
    impl_->call(ServerOp_STATS, 0, 0, n);
    ServerStats s;
    s.clients = uint32_t(n[0]); s.rooms = uint32_t(n[1]); s.activeMatches = uint32_t(n[2]); s.queued = uint32_t(n[3]);
    s.matchesStarted = uint32_t(n[4]); s.matchesFinished = uint32_t(n[5]); s.desyncs = uint32_t(n[6]); s.verdicts = uint32_t(n[7]);
    return s;
}

int Server::rating(const std::string& queueId, uint64_t clientKey) const {
    return int(impl_->call(ServerOp_RATING, int64_t(clientKey), int64_t(queueId.size()), queueId.data()));
}

bool Server::reserve(Reservation r, std::string* error) {
    ByteWriter w;
    w.str(r.externalId); w.str(r.gameId); w.str(r.mapFile); write(w, r.settings); w.u32(r.joinTimeoutSec); w.u8(r.fillMissingWithBots);
    w.u32(uint32_t(r.seats.size()));
    for (const ReservedSeat& s : r.seats) { w.u8(s.team); w.u8(s.bot); w.str(s.name); w.u64(s.userId); }
    return impl_->answer(impl_->call(ServerOp_RESERVE, w) != 0, error);
}
size_t Server::reservations() const { return size_t(impl_->call(ServerOp_RESERVED)); }

bool Server::allocateMatch(const MatchAllocation& a, std::string* error) {
    ByteWriter w;
    w.u64(a.matchId); w.str(a.compatKey); w.u64(compatibilityHash(a.compatKey)); w.str(a.mapId); w.u64(a.seed); bytesTo(w, a.gameData);
    w.u32(a.joinTimeoutMs); w.u32(a.maxDurationSec); w.u32(a.maxCommandsPerTick); w.str(a.gameId); write(w, a.map); write(w, a.settings);
    w.u32(uint32_t(a.allowedCommands.size()));
    for (const uint16_t c : a.allowedCommands) w.u16(c);
    w.u32(uint32_t(a.players.size()));
    for (const auto& p : a.players) { w.str(p.playerId); w.u8(p.info.slot); w.u8(p.info.team); w.u8(uint8_t(p.info.kind)); w.str(p.info.name); bytesTo(w, p.info.loadout); }
    w.u8(a.restore.has_value());
    if (a.restore) {
        const MatchAllocation::Checkpoint& c = *a.restore;
        w.u32(c.tick); w.u64(c.hash); w.u64(c.elapsedMs); w.u64(c.seed); w.str(c.compat); w.u32(uint32_t(c.history.size()));
        for (const Command& x : c.history) writeCommand(w, x);
    }
    return impl_->answer(impl_->call(ServerOp_ALLOCATE, w) != 0, error);
}

// GPU-TWIN: exempt — copy an agreed prefix of the relay log for signed control I/O.
std::optional<MatchAllocation::Checkpoint> Server::hostedCheckpoint(uint64_t id) const {
    impl_->letter.clear();
    impl_->call(ServerOp_CHECKPOINT, int64_t(id));
    if (impl_->letter.empty()) return {};
    ByteReader r(reinterpret_cast<const uint8_t*>(impl_->letter.data()), impl_->letter.size());
    MatchAllocation::Checkpoint c;
    c.seed = r.u64(); c.compat = r.str(); c.tick = r.u32(); c.hash = r.u64(); c.elapsedMs = r.u64();
    c.history.resize(r.u32());
    for (Command& x : c.history) x = readCommand(r);
    return c;
}

bool Server::admits(const TicketClaims& c) const {
    ByteWriter w;
    w.u64(c.matchId); w.u8(c.slot); w.u64(c.compatHash); w.str(c.playerId);
    return impl_->call(ServerOp_ADMITS, w) != 0;
}

std::vector<HostedMatchInfo> Server::hostedMatches() const {
    impl_->letter.clear();
    impl_->call(ServerOp_HOSTED);
    ByteReader r(reinterpret_cast<const uint8_t*>(impl_->letter.data()), impl_->letter.size());
    std::map<uint64_t, HostedMatchInfo> all;   // by number; the newest counts
    while (!r.atEnd()) {
        HostedMatchInfo h;
        h.matchId = r.u64(); h.phase = r.u8(); h.joined = r.u32(); h.expected = r.u32(); h.tick = r.u32(); h.ageMs = r.u64();
        all[h.matchId] = h;
    }
    std::vector<HostedMatchInfo> list;
    for (const auto& [id, h] : all) list.push_back(h);
    return list;
}

std::vector<MatchReport> Server::takeReports() { return std::exchange(impl_->reports, {}); }

void Server::expireHostedLease(uint64_t matchId) {
    const size_t count = impl_->reports.size();
    impl_->call(ServerOp_EXPIRE, int64_t(matchId));
    if (impl_->reports.size() > count && impl_->reports.back().matchId == matchId) impl_->reports.pop_back();   // no result for the players
}
bool Server::releaseMatch(uint64_t matchId) { return impl_->call(ServerOp_RELEASE, int64_t(matchId)) != 0; }

int64_t Server::operate(int32_t op, int64_t x, std::span<const uint8_t> letter, std::string& answer) {
    impl_->letter.clear();
    const int64_t done = impl_->call(ServerOp(op), letter.empty() ? x : int64_t(letter.size()), 0, letter.data());
    answer = std::move(impl_->letter);
    return done;
}

const voice::VoiceRelay& Server::voiceRelay() const { return impl_->voice; }

#ifndef __EMSCRIPTEN__
namespace {
SecureServerConfig secureConfig(const Server& server, const std::function<uint64_t()>& clock, uint32_t most, const Key& key, SecureLinkConfig link) {
    SecureServerConfig sc;
    sc.serverKey = key;
    sc.admit = [&server](const TicketClaims& c) { return server.admits(c); };
    sc.clock = [&clock] { return clock(); };
    sc.link = link;
    sc.maxSessions = most;
    return sc;
}
} // namespace

bool Server::listenSecure(uint16_t port, const Key& serverKey, bool loopbackOnly, std::string* error) {
    auto l = std::make_unique<SecureListener>(secureConfig(*this, impl_->ticketClock, impl_->cfg.maxClients, serverKey, {}));
    if (!l->open(port, loopbackOnly)) { if (error) *error = "cannot bind secure UDP port " + std::to_string(port); return false; }
    impl_->secure = std::move(l);
    return true;
}

void Server::attachSecure(std::unique_ptr<DatagramPort> port, const Key& serverKey, SecureLinkConfig link) {
    auto l = std::make_unique<SecureListener>(secureConfig(*this, impl_->ticketClock, impl_->cfg.maxClients, serverKey, link));
    l->attach(std::move(port));
    impl_->secure = std::move(l);
}

uint16_t Server::securePort() const { return impl_->secure ? impl_->secure->port() : 0; }
SecureStats Server::secureStats() const { return impl_->secure ? impl_->secure->stats() : SecureStats{}; }
void Server::setTicketClock(std::function<uint64_t()> clock) { impl_->ticketClock = std::move(clock); }
#endif

} // namespace nemi::net
