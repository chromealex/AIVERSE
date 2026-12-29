// The rules are Fledge (engine/fledge/net_client.fdg); here are the connection, the messages and their texts, the session and the simulation.
#include "NetClient.h"
#include "LockstepMode.h"
#include <algorithm>
#include "../data/Json.h"
#include "../fledge/HeldObject.h"
#include "../sim/Replay.h"

namespace nemi::net {

namespace {
// ClientHeard and ClientEvent of net_client.fdg: they go through as numbers.
enum ClientHeard { ClientHeard_SILENCE, ClientHeard_OTHER, ClientHeard_WELCOME, ClientHeard_START, ClientHeard_PAUSING, ClientHeard_LIVE, ClientHeard_PONG };
enum ClientEvent { ClientEvent_CONNECTED, ClientEvent_LOST, ClientEvent_RETRYING, ClientEvent_STARTED, ClientEvent_PAUSED, ClientEvent_PATCHED, ClientEvent_UNSENT };
} // namespace

struct NetClient::Rules : fledge::HeldObject<fl_fn_ClientOp_long_long__long> {
    using HeldObject::HeldObject;
};

MapInfo describeMap(const std::string& gameDir, const std::string& mapFile, const std::string& rulesFile, const std::string& title) {
    MapInfo m;
    m.file = mapFile;
    m.title = title.empty() ? mapFile : title;
    const std::string mapPath = gameDir + "/" + mapFile, rulesPath = gameDir + "/" + rulesFile;
    m.dataHash = hashGameData(rulesPath, mapPath);
    Json map = Json::parseFile(mapPath);
    const Json& ps = map["players"];
    for (size_t i = 0; i < ps.size(); ++i) m.slotTeams.push_back(uint8_t(ps[i].getInt("team", int64_t(i + 1))));
    return m;
}

std::vector<MapInfo> describeGameMaps(const std::string& gameDir) {
    Json manifest = Json::parseFile(gameDir + "/game.json");
    const std::string rules = manifest.getStr("rules", "rules.json");
    std::vector<MapInfo> out;
    const Json& maps = manifest["maps"];
    for (size_t i = 0; i < maps.size(); ++i) out.push_back(describeMap(gameDir, maps[i].getStr("file"), rules, maps[i].getStr("title")));
    return out;
}

NetClient::NetClient(std::unique_ptr<Conn> conn, ClientIdentity id, uint64_t reconnectToken) : conn_(std::move(conn)), id_(std::move(id)) {
    static_assert(offsetof(Facts, token) == offsetof(ClientFacts, token) && offsetof(Facts, liveTick) == offsetof(ClientFacts, live_tick) &&
                  offsetof(Facts, toldCount) == offsetof(ClientFacts, told_count) && offsetof(Facts, phase) == offsetof(ClientFacts, phase) &&
                  offsetof(Facts, match) == offsetof(ClientFacts, match_on) && offsetof(Facts, orphaned) == offsetof(ClientFacts, orphaned));
    facts_.token = reconnectToken;
    if (!conn_) facts_.phase = int32_t(Phase::Disconnected);
    rules_ = std::make_unique<Rules>(4096, [&] {
        const auto asked = [](void* self, ClientAsk what, int64_t x, int64_t y) {
            const fledge::detail::InMemory outside(nullptr);
            return static_cast<NetClient*>(self)->ask(what, x, y);
        };
        return nemi_fdg_net_client({asked, this}, fledge::sameLayout<fl_arr_ClientFacts>(facts_));
    });
}

NetClient::NetClient(const std::string& address, ClientIdentity id, uint64_t reconnectToken)
    : NetClient(connectTo(address), std::move(id), reconnectToken) {
    if (conn_) setReconnect([address] { return connectTo(address); });
}

void NetClient::setReconnect(std::function<std::unique_ptr<Conn>()> connect, uint32_t reconnectWindowMs) {
    reconnect_ = std::move(connect);
    facts_.again = bool(reconnect_);
    facts_.window = reconnectWindowMs;
}

NetClient::~NetClient() { session_.reset(); if (conn_) conn_->close(); }

std::vector<NetEvent> NetClient::takeEvents() {
    std::vector<NetEvent> out(events_.begin(), events_.end());
    events_.clear();
    return out;
}

int64_t NetClient::tell(int op, int64_t x, int64_t y) {
    const int64_t r = rules_->call(ClientOp(op), x, y);
    if (thrown_) std::rethrow_exception(std::exchange(thrown_, nullptr));
    return r;
}

void NetClient::update(uint64_t now) { tell(ClientOp_UPDATE, int64_t(now)); }

int NetClient::advance(double seconds) {
    if (!session_) return 0;
    seconds_ = seconds;
    return int(tell(ClientOp_ADVANCE));
}

void NetClient::suspend(uint64_t now) { tell(ClientOp_SUSPEND, int64_t(now)); }
void NetClient::resume(uint64_t now, uint32_t reconnectAfterMs) { tell(ClientOp_RESUME, int64_t(now), reconnectAfterMs); }
void NetClient::requestMarkupPause(bool on) { tell(ClientOp_PAUSE, on); }

bool NetClient::commitLivePatch(const std::vector<Command>& commands) {
    if (!pausedByMe() || !pauseReached() || commands.empty() || commands.size() > kLivePatchMaxCommands) return false;
    for (auto& c : commands) if (c.player || c.type != kLiveEditCommand) return false;
    const int64_t first = tell(ClientOp_COMMIT, int64_t(commands.size()));
    live_.insert(live_.end(), commands.begin(), commands.end());
    sendLive(size_t(first));
    return true;
}

// The live commands of the stop tick from `first` on.
void NetClient::sendLive(size_t first) {
    LivePatchMsg m; m.tick = uint32_t(facts_.liveTick); m.byClient = clientId(); m.first = uint32_t(first);
    m.commands.assign(live_.begin() + std::ptrdiff_t(first), live_.end());
    send(encode(m, false));
}

void NetClient::takeLive(size_t from) {
    live_.resize(size_t(facts_.live));
    for (size_t i = 0; i < patch_.commands.size(); ++i) if (patch_.first + i >= from) live_[patch_.first + i] = patch_.commands[i];
}

void NetClient::confirm(const TickBatchMsg& m) {
    session_->confirm(m.first, m.count, m.commands);
    session_->serverTime(m.serverTick, rttMs(), uint64_t(facts_.now));
}

void NetClient::report() {
    if (reporter_) { ResultReportMsg rr; rr.tick = session_->resultTick(); rr.blob = reporter_(); send(encode(rr)); }
    MatchResultMsg m; m.tick = session_->resultTick(); m.result = session_->confirmedResult(); m.hash = session_->resultHash();
    send(encode(m));
}

int64_t NetClient::ask(int what, int64_t x, int64_t y) {
    if (thrown_) return 0;
    try {
        switch (ClientAsk(what)) {
        case ClientAsk_LINK: return conn_ ? 1 + int(conn_->state()) : 0;
        case ClientAsk_PUMP: conn_->update(uint64_t(x)); return 0;
        case ClientAsk_CUT: conn_->close(); conn_.reset(); return 0;
        case ClientAsk_RECONNECT: conn_ = reconnect_(); return bool(conn_);
        case ClientAsk_HELLO: {
            HelloMsg h; h.name = id_.name; h.gameId = id_.gameId; h.clientKey = id_.clientKey; h.reconnectToken = facts_.token;
            if (match_ && session_) { h.resumeSeed = match_->seed; h.resumeTick = session_->confirmedNext(); }
            send(encode(h));
            return 0;
        }
        case ClientAsk_RECEIVE: return receive();
        case ClientAsk_PING: { Writer w(Msg::Ping); w.u64(uint64_t(x)); send(w.buf); return 0; }
        case ClientAsk_EVENT: happened(int(x), int32_t(y)); return 0;
        case ClientAsk_AGAIN: session_->resendUnconfirmed(); return 0;
        case ClientAsk_STOP_AT: session_->setStopTick(uint32_t(x)); return 0;
        case ClientAsk_SIM_TICK: return sim_->tick();
        case ClientAsk_CONFIRMED: return session_->confirmedNext();
        case ClientAsk_STEP: return session_->update(seconds_, uint64_t(facts_.now));
        case ClientAsk_RESULT: return session_->confirmedResult();
        case ClientAsk_REPORT: report(); return 0;
        case ClientAsk_CLEAR_LIVE: live_.clear(); return 0;
        case ClientAsk_TAKE_LIVE: takeLive(size_t(x)); return 0;
        case ClientAsk_RUN_LIVE: return sim_->applyAgreedLiveCommands(std::vector<Command>(live_.begin() + std::ptrdiff_t(x), live_.end())) == LiveEditResult::Ok;
        case ClientAsk_SEND_LIVE: sendLive(0); return 0;
        case ClientAsk_SEND_PAUSE: { MarkupPauseMsg m; m.on = uint8_t(x); send(encode(m)); return 0; }
        case ClientAsk_SEND_AWAY: send(encodeAway(x != 0)); return 0;
        }
    } catch (...) { thrown_ = std::current_exception(); }
    return 0;
}

// What the rules say happened, with its text.
void NetClient::happened(int what, int32_t value) {
    using Kind = NetEvent::Kind;
    const std::string name = pausedBy_.empty() ? "@net.player.unnamed" : pausedBy_;   // resolved by the client with the slot argument
    switch (ClientEvent(what)) {
    case ClientEvent_CONNECTED: event(Kind::Connected, NetText("net.connected").str("server", serverName_), value); break;
    case ClientEvent_LOST: event(Kind::Disconnected, NetText("net.disconnected")); break;
    case ClientEvent_RETRYING: event(Kind::Reconnecting, NetText("net.reconnecting")); break;
    case ClientEvent_STARTED: event(Kind::MatchStarted); break;
    case ClientEvent_PAUSED:
        event(Kind::MatchPaused, NetText(!value ? "net.markup.resumed" : facts_.orphaned ? "net.markup.paused_orphaned" : "net.markup.paused").str("name", name)
              .num("slot", pauseSlot_), value);
        break;
    case ClientEvent_PATCHED:
        event(Kind::LivePatchApplied, NetText(value ? "net.markup.patch_applied" : "net.markup.patch_refused")
              .str("name", pause_ ? name : "@net.player.unnamed").num("slot", pause_ ? pause_->bySlot : 0), value);
        break;
    case ClientEvent_UNSENT: event(Kind::LivePatchApplied, NetText("net.markup.patch_unsent"), 0); break;
    }
}

// Reads one message. ClientHeard: what the rules must know of it; its numbers are in the facts.
int NetClient::receive() {
    Bytes b;
    if (!conn_ || !conn_->recv(b)) return ClientHeard_SILENCE;
    ByteReader r(b.data(), b.size());
    switch (Msg(r.u8())) {
    case Msg::Welcome: {
        WelcomeMsg m;
        if (!decode(r, m)) break;
        facts_.me = m.clientId; facts_.token = m.reconnectToken; serverName_ = m.serverName; queues_ = m.queues;
        facts_.told = m.resumed;
        return ClientHeard_WELCOME;
    }
    case Msg::Error: {
        ErrorMsg m;
        if (decode(r, m)) event(NetEvent::Kind::Error, m.text, int32_t(m.code));
        break;
    }
    case Msg::RoomList: decode(r, rooms_); break;
    case Msg::RoomState: {
        RoomStateMsg m;
        if (!decode(r, m)) break;
        if (m.id == 0) room_.reset(); else room_ = std::move(m);
        event(NetEvent::Kind::RoomChanged);
        break;
    }
    case Msg::QueueStatus: decode(r, queue_); event(NetEvent::Kind::QueueChanged); break;
    case Msg::MatchPayload: {
        MatchPayloadMsg m;
        if (decode(r, m)) payload_ = std::move(m);
        break;
    }
    case Msg::MatchStart: {
        MatchStartMsg m;
        if (!decode(r, m)) break;
        session_.reset();
        sim_ = nullptr;
        early_.clear();
        pause_.reset();   // a paused match sends its pause right after MatchStart
        earlyRate_.reset();
        match_ = std::move(m);
        facts_.slot = match_->localSlot;
        return ClientHeard_START;
    }
    case Msg::TickBatch: {
        TickBatchMsg m;
        if (!decode(r, m) || !match_) break;
        if (session_) confirm(m); else early_.push_back(std::move(m));
        break;
    }
    case Msg::SlotControl: {
        std::vector<uint8_t> slots;
        uint32_t n = r.u32();
        for (uint32_t i = 0; i < n && i < 64 && r.ok(); ++i) slots.push_back(r.u8());
        if (!r.ok() || !match_) break;
        match_->controlled = slots;
        if (session_) session_->setControlled(slots);
        event(NetEvent::Kind::ControlChanged);
        break;
    }
    case Msg::PlayerStatus: {
        PlayerStatusMsg m;
        if (!decode(r, m)) break;
        static const char* keys[] = {"net.player.back", "net.player.dropped", "net.player.left"};
        std::string name = "@net.player.unnamed";   // resolved by the client with the slot argument
        if (match_) for (auto& p : match_->players) if (p.slot == m.slot && !p.name.empty()) name = p.name;
        event(NetEvent::Kind::PlayerStatus, NetText(keys[std::min<uint8_t>(m.status, 2)]).str("name", name).num("slot", m.slot), m.slot);
        break;
    }
    case Msg::Desync: {
        DesyncMsg m;
        if (decode(r, m)) event(NetEvent::Kind::Desync, NetText("net.desync").num("tick", m.tick), int32_t(m.tick));
        break;
    }
    case Msg::MatchEnd: {
        MatchEndMsg m;
        if (!decode(r, m)) break;
        int32_t delta = 0;
        if (match_) for (auto& [s, d] : m.ratingDelta) if (s == match_->localSlot) delta = d;
        event(NetEvent::Kind::MatchEnded, m.reason, m.result);
        if (delta) event(NetEvent::Kind::RatingChanged, NetText(delta > 0 ? "net.rating_up" : "net.rating_down").num("delta", delta > 0 ? delta : -delta), delta);
        break;
    }
    case Msg::ChatMsg: {
        ChatMsg m;
        if (decode(r, m)) event(NetEvent::Kind::Chat, NetText("net.chat_line").str("name", m.name).str("text", m.text), int32_t(m.from));
        break;
    }
    case Msg::ClockRateSet: {   // the match clock changed speed (match modes): pace with it
        ClockRateMsg m;
        if (!decode(r, m)) break;
        if (session_) session_->clockRate(m.tick, m.rate, rttMs(), uint64_t(facts_.now));
        else earlyRate_ = m;   // before the session exists (resume / late spectator)
        break;
    }
    case Msg::VoiceRelayed:
        if (b.size() > 1 && b.size() <= kMaxConnDatagram + 1) {
            if (voiceIn_.size() >= 256) voiceIn_.pop_front();
            voiceIn_.emplace_back(b.begin() + 1, b.end());
        }
        break;
    case Msg::MatchPause: {   // a player's MARKUP paused the match (or it resumed)
        MatchPauseMsg m;
        if (!decode(r, m) || !match_) break;
        facts_.told = bool(pause_);
        pausedBy_ = m.byName;
        pauseSlot_ = m.bySlot;
        facts_.pause = m.paused; facts_.orphaned = m.orphaned; facts_.pauseTick = m.tick; facts_.pauseBy = m.byClient;
        if (m.paused) pause_ = std::move(m); else pause_.reset();
        return ClientHeard_PAUSING;
    }
    case Msg::LivePatchApply: {   // another player's accepted MARKUP edits, for the stop tick
        LivePatchMsg m;
        if (!decode(r, m) || !match_) break;
        patch_ = std::move(m);
        facts_.told = patch_.tick; facts_.toldBy = patch_.byClient; facts_.toldFirst = patch_.first; facts_.toldCount = int64_t(patch_.commands.size());
        return ClientHeard_LIVE;
    }
    case Msg::Pong: {
        facts_.told = int64_t(r.u64());
        r.u32(); // The server also echoes its nominal tick. TickBatch owns clock samples.
        if (!r.ok()) break;
        return ClientHeard_PONG;
    }
    default: break;
    }
    return ClientHeard_OTHER;
}

bool NetClient::sendVoice(const Bytes& packet) {
    if (!conn_ || phase() != Phase::Online || packet.empty() || packet.size() > kMaxConnDatagram) return false;
    if (conn_->sendDatagram(packet)) return true;
    conn_->send(encodeVoiceMessage(Msg::Voice, packet.data(), packet.size()));
    return true;
}

bool NetClient::recvVoice(Bytes& packet) {
    if (!voiceIn_.empty()) { packet = std::move(voiceIn_.front()); voiceIn_.pop_front(); return true; }
    return conn_ && conn_->recvDatagram(packet);
}

void NetClient::refreshRooms() { Writer w(Msg::ListRooms); w.str(id_.gameId); send(w.buf); }

void NetClient::createRoom(const std::string& name, const MapInfo& map, const RoomSettings& settings) {
    Writer w(Msg::CreateRoom); w.str(name); write(w, map); write(w, settings); send(w.buf);
}
void NetClient::joinRoom(uint32_t roomId, uint64_t myDataHash, bool spectator) {
    Writer w(Msg::JoinRoom); w.u32(roomId); w.u64(myDataHash); w.boolean(spectator); send(w.buf);
}
void NetClient::leaveRoom() { Writer w(Msg::LeaveRoom); send(w.buf); }
void NetClient::setMap(const MapInfo& map) { Writer w(Msg::SetMap); write(w, map); send(w.buf); }
void NetClient::setSettings(const RoomSettings& s) { Writer w(Msg::SetSettings); write(w, s); send(w.buf); }
void NetClient::takeSlot(uint8_t slot) { Writer w(Msg::TakeSlot); w.u8(slot); send(w.buf); }
void NetClient::setSlotKind(uint8_t slot, SlotKind kind) { Writer w(Msg::SetSlotKind); w.u8(slot); w.u8(uint8_t(kind)); send(w.buf); }
void NetClient::setReady(bool ready) { Writer w(Msg::SetReady); w.boolean(ready); send(w.buf); }
void NetClient::startMatch() { Writer w(Msg::StartMatch); send(w.buf); }
void NetClient::chat(const std::string& text) { ChatMsg m; m.text = text.substr(0, 500); send(encode(Msg::Chat, m)); }
void NetClient::joinQueue(const std::string& queueId, const std::vector<MapInfo>& maps) {
    Writer w(Msg::QueueJoin); w.str(queueId); w.u32(uint32_t(maps.size()));
    for (auto& m : maps) write(w, m);
    send(w.buf);
}
void NetClient::leaveQueue() { Writer w(Msg::QueueLeave); send(w.buf); }

SimConfig NetClient::simConfig() const {
    SimConfig c;
    c.role = WorldRole::LockstepPeer;
    if (match_) { c.seed = match_->seed; c.tickRate = match_->settings.tickRate; c.inputDelayTicks = match_->settings.inputDelay; }
    return c;
}

void NetClient::attach(Simulation& sim) {
    if (!match_) return;
    if (!lockstepSupported()) {   // float build: no session, a clear error instead of a later desync
        event(NetEvent::Kind::Error, NetText("net.error.numeric_mode"), int32_t(ErrorCode::NumericMode));
        facts_.pending = false;
        return;
    }
    if (!sim.canAttachSession(WorldRole::LockstepPeer)) {
        event(NetEvent::Kind::Error, NetText("net.error.bad_request"), int32_t(ErrorCode::BadRequest));
        facts_.pending = false;
        return;
    }
    // Humans' own names replace the map's; bots ("@net.bot") and unnamed players keep the map's names.
    for (auto& p : match_->players)
        if (auto* pi = sim.player(p.slot); pi && !p.name.empty() && p.name != "@net.bot") pi->name = p.name.rfind("@@", 0) == 0 ? p.name.substr(1) : p.name;
    SessionConfig cfg;
    cfg.inputDelay = match_->settings.inputDelay;
    cfg.rollbackWindow = match_->settings.rollbackWindow;
    cfg.checksumInterval = match_->settings.checksumInterval;
    cfg.retainCheckpoints = payload_ && recoveryId_ && recoveryId_ == payload_->matchId;
    if (cfg.retainCheckpoints && match_->resumed && recovery_ && recoverySeed_ == match_->seed) {
        SimSnapshot initial;
        sim.saveState(initial);
        sim.loadState(*recovery_);
        if (sim.checksum() != recoveryHash_) sim.loadState(initial); // replay the full history instead
    }
    recovery_.reset();
    sim_ = &sim;
    session_ = std::make_unique<RollbackSession>(
        sim, cfg, match_->localSlot ? match_->controlled : std::vector<uint8_t>{},
        [this](uint32_t tick, const std::vector<Command>& cmds) { InputFrameMsg f; f.tick = tick; f.commands = cmds; send(encode(f)); },
        [this](uint32_t tick, uint64_t hash) { ChecksumMsg c; c.tick = tick; c.hash = hash; send(encode(c)); });
    session_->setClockRateSender([this](uint32_t tick, uint32_t rate) { ClockRateMsg c; c.tick = tick; c.rate = rate; send(encode(c, false)); });
    for (auto& m : early_) confirm(m);
    early_.clear();
    if (earlyRate_) session_->clockRate(earlyRate_->tick, earlyRate_->rate, rttMs(), uint64_t(facts_.now));
    earlyRate_.reset();
    sim.setNetworkLiveEdits(true);   // agreed live commands (Stage 50) run in this session
    tell(ClientOp_ATTACHED);
}

void NetClient::leaveMatch() {
    payload_.reset();
    pause_.reset();
    session_.reset();
    sim_ = nullptr;
    match_.reset();
    early_.clear();
    tell(ClientOp_LEAVE);
    leaveRoom();
}

} // namespace nemi::net
