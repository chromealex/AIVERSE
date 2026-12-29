// Game-side network client: connection, lobby, matchmaking queue, and the match itself.
//
// Typical use (the game owns the Simulation; this class never loads content):
//   NetClient net(connectTo("play.example.com"), {"Alex", "com.aiverse.ironandgold", key});
//   each frame: net.update(nowMs());
//   lobby:      net.rooms(), net.createRoom(...), net.joinRoom(...), net.joinQueue("1v1", maps) ...
//   match:      if (net.matchReady()) { build sim from net.match().map.file, sim.setup(...);
//                                       net.attach(*sim); }
//               each frame: net.advance(dt)   (instead of sim.advance(dt))
//               the UI keeps calling sim.submit(cmd) with cmd.player = net.match().localSlot.
#pragma once
#include <deque>
#include <exception>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "BattleProtocol.h"
#include "Conn.h"
#include "Protocol.h"
#include "Rollback.h"

namespace nemi::net {

// Describe a map of a local game folder for the lobby/queue (reads the map's player slots and
// hashes rules + map exactly like replays do).
MapInfo describeMap(const std::string& gameDir, const std::string& mapFile, const std::string& rulesFile = "rules.json",
                    const std::string& title = "");
// Every map listed in the game's game.json.
std::vector<MapInfo> describeGameMaps(const std::string& gameDir);

struct ClientIdentity {
    std::string name;
    std::string gameId;        // game.json "id": rooms and queues only show matching games
    uint64_t clientKey = 0;    // stable per install; keys the matchmaking rating
};

// Something for the UI. `text` is a localization key with arguments (net::translate() in
// NetLocalize.h); it is empty when the event needs no message.
struct NetEvent {
    enum class Kind { Connected, Disconnected, Reconnecting, Error, Chat, RoomChanged, QueueChanged, MatchStarted, PlayerStatus, Desync,
                      MatchEnded, RatingChanged, ControlChanged,
                      MatchPaused,     // value: 1 paused, 0 resumed (matchPause() has who and at which tick)
                      LivePatchApplied };   // value: 1 another player's edits applied at the stop tick, 0 refused (desync follows)
    Kind kind;
    NetText text;
    int32_t value = 0;   // error code, result (MatchEnded), player slot, rating delta ...
};

class NetClient {
public:
    enum class Phase { Connecting, Online, Reconnecting, Disconnected };

    NetClient(std::unique_ptr<Conn> conn, ClientIdentity id, uint64_t reconnectToken = 0);
    // Connects to an address (see connectTo) and reconnects to it by itself after a drop.
    NetClient(const std::string& address, ClientIdentity id, uint64_t reconnectToken = 0);
    // How to open a new connection after a drop. With it, a lost connection does not end the session:
    // the client retries for reconnectWindowMs and, if the match is still running on the server, only
    // the input confirmed since the drop is sent (the Simulation keeps running, nothing is rebuilt).
    void setReconnect(std::function<std::unique_ptr<Conn>()> connect, uint32_t reconnectWindowMs = 120000);
    ~NetClient();

    void update(uint64_t now);
    std::vector<NetEvent> takeEvents();

    Phase phase() const { return Phase(facts_.phase); }
    // A quiet managed relay warrants a ticket poll, never a speculative disconnect.
    bool recoveryProbeDue() const {
        return recoveryId_ && session_ && phase() == Phase::Online && facts_.now - facts_.lastMessage >= 1200;
    }
    uint32_t clientId() const { return uint32_t(facts_.me); }
    uint64_t reconnectToken() const { return facts_.token; }   // keep it to resume after a drop
    // Prefer transport timing. Browser WebSockets expose only application-level ping replies.
    uint32_t rttMs() const {
        if (!conn_) return 0;
        const uint32_t transport = conn_->rttMs();
        return transport ? transport : uint32_t(facts_.turn);
    }
    const std::string& serverName() const { return serverName_; }

    // ---- lobby
    const std::vector<QueueInfo>& queues() const { return queues_; }
    const std::vector<RoomSummary>& rooms() const { return rooms_; }
    const std::optional<RoomStateMsg>& room() const { return room_; }
    bool isHost() const { return room_ && room_->hostId == clientId(); }
    const QueueStatusMsg& queueStatus() const { return queue_; }

    void refreshRooms();
    void createRoom(const std::string& name, const MapInfo& map, const RoomSettings& settings = {});
    void joinRoom(uint32_t roomId, uint64_t myDataHash, bool spectator = false);
    void leaveRoom();
    void setMap(const MapInfo& map);                 // host
    void setSettings(const RoomSettings& s);         // host
    void takeSlot(uint8_t slot);                     // 0 = become a spectator
    void setSlotKind(uint8_t slot, SlotKind kind);   // host: open / bot / closed
    void setReady(bool ready);
    void startMatch();                               // host
    void chat(const std::string& text);
    void joinQueue(const std::string& queueId, const std::vector<MapInfo>& maps);
    void leaveQueue();

    // ---- match
    bool matchReady() const { return facts_.pending && !session_; }   // MatchStart received, sim not attached yet
    bool inMatch() const { return bool(match_); }
    const MatchStartMsg& match() const { return *match_; }
    // Sets player names from the lobby and starts driving the sim. The sim must be freshly set up
    // from match().map with simConfig(), and must outlive the attachment: destroy the NetClient
    // or call leaveMatch() before destroying the Simulation.
    void attach(Simulation& sim);
    void enableRecovery(uint64_t id, uint64_t seed, uint64_t hash, std::shared_ptr<const SimSnapshot> snapshot) {
        recoveryId_ = id; recoverySeed_ = seed; recoveryHash_ = hash; recovery_ = std::move(snapshot);
    }
    int advance(double seconds);
    void leaveMatch();                               // also detaches
    RollbackSession* session() { return session_.get(); }
    // ---- MARKUP pause (docs/markup.md "Multiplayer"): a player pauses the match for everyone; every client stops
    // at the same tick. Only the pausing client may resume, or any player once it has left (orphaned()).
    void requestMarkupPause(bool on);
    // Voice chat (docs/voice-chat.md). Bytes are VoicePackets (engine/voice/VoiceFormat.h); the client never decodes
    // them. sendVoice uses the connection's datagram path, or Msg::Voice where the transport has none (WebSocket).
    // recvVoice returns relayed packets from either path. voiceControl drives the server relay (mute, block,
    // whisper, pose, channels; ServerMute from the room host only). Voice is presentation only.
    bool sendVoice(const Bytes& packet);
    bool recvVoice(Bytes& packet);
    void voiceControl(const VoiceControlMsg& m) { send(encode(m)); }
    const std::optional<MatchPauseMsg>& matchPause() const { return pause_; }
    bool pausedByMe() const { return pause_ && pause_->byClient == clientId(); }
    bool canResumePause() const { return pause_ && (pausedByMe() || (pause_->orphaned && match_ && match_->localSlot)); }
    // Every client is at the stop tick: the shown frame is the same for all players.
    bool pauseReached() const { return pause_ && session_ && session_->atStop(); }
    // LivePatch in the paused match (Stage 50): the pausing client sends the live commands its accepted edit
    // recorded at the stop tick; the other players apply them there (advance()) before the match runs on.
    bool commitLivePatch(const std::vector<Command>& commands);
    uint32_t livePatchTick() const { return uint32_t(facts_.liveTick); }
    size_t livePatchCommands() const { return size_t(facts_.live); }
    bool livePatchPending() const { return facts_.liveRun < facts_.live; }
    bool livePatchAcknowledged() const { return facts_.liveKnown >= facts_.live; }   // pauser: the server has every edit
    // SimConfig matching the match (seed, tick rate, input delay).
    SimConfig simConfig() const;

    // ---- hosted battles (docs/battle-net.md)
    // Start payload of a hosted battle (players, loadouts, game data); null for lobby matches.
    // Arrives right before MatchStart, so it is there when matchReady() turns true.
    const MatchPayloadMsg* matchPayload() const { return payload_ ? &*payload_ : nullptr; }
    // Called when the match result is confirmed, right before it is reported: the game's
    // deterministic outcome bytes (same on every client), which the server hands to meta.
    void setResultReporter(std::function<Bytes()> reporter) { reporter_ = std::move(reporter); }
    // Mobile app lifecycle (platform FocusLost / FocusGained). suspend(): tell the server we are
    // away so nobody waits for our input. resume(): after a long absence (the OS has likely killed
    // the socket or the NAT mapping) reconnect right away; the match then resumes with a delta and
    // the session fast-forwards within its catch-up budget per frame.
    void suspend(uint64_t now);
    void resume(uint64_t now, uint32_t reconnectAfterMs = 3000);
    bool suspended() const { return facts_.suspended != 0; }

private:
    // ClientFacts of engine/fledge/net_client.fdg, which has the rules.
    struct Facts {
        int64_t now = 0, lastMessage = 0;
        int64_t suspended = 0;       // since when, 0: no
        uint64_t token = 0;
        int64_t window = 120000;     // how long a new connection is tried
        int64_t me = 0, slot = 0;
        int64_t turn = 0;            // there and back, ms
        int64_t pauseTick = 0, pauseBy = 0;
        int64_t liveTick = UINT32_MAX, live = 0, liveRun = 0, liveKnown = 0;   // live commands of the stop tick: all, ran here, the server has
        int64_t told = 0, toldBy = 0, toldFirst = 0, toldCount = 0;            // of the message that was read
        int32_t phase = 0;
        bool match = false, session = false, pending = false, again = false, pause = false, orphaned = false;
    };
    struct Rules;
    int64_t tell(int op, int64_t x = 0, int64_t y = 0);
    int64_t ask(int what, int64_t x, int64_t y);
    int receive();
    void happened(int what, int32_t value);
    void takeLive(size_t from);
    void sendLive(size_t first);
    void confirm(const TickBatchMsg& m);
    void report();
    void send(const Bytes& b) { if (conn_) conn_->send(b); }
    void event(NetEvent::Kind k, NetText text = {}, int32_t v = 0) { events_.push_back({k, std::move(text), v}); }

    std::unique_ptr<Conn> conn_;
    ClientIdentity id_;
    std::function<std::unique_ptr<Conn>()> reconnect_;
    std::string serverName_;
    std::vector<QueueInfo> queues_;
    std::vector<RoomSummary> rooms_;
    std::optional<RoomStateMsg> room_;
    QueueStatusMsg queue_;
    std::deque<NetEvent> events_;

    std::optional<MatchStartMsg> match_;
    uint64_t recoveryId_ = 0, recoverySeed_ = 0, recoveryHash_ = 0;
    std::shared_ptr<const SimSnapshot> recovery_;
    std::vector<TickBatchMsg> early_;               // confirmed input that arrived before attach()
    std::optional<ClockRateMsg> earlyRate_;         // Msg::ClockRateSet before attach()
    Simulation* sim_ = nullptr;
    std::unique_ptr<RollbackSession> session_;
    double seconds_ = 0;                            // while advance() runs
    std::optional<MatchPayloadMsg> payload_;
    std::optional<MatchPauseMsg> pause_;            // the match is paused (Msg::MatchPause)
    std::string pausedBy_;                          // and by whom, also when it ends
    int pauseSlot_ = 0;
    LivePatchMsg patch_;                            // the message that was read
    std::vector<Command> live_;                     // Stage 50: live commands of the stop tick
    std::deque<Bytes> voiceIn_;                     // Msg::VoiceRelayed (no datagram path)
    std::function<Bytes()> reporter_;
    Facts facts_;
    std::exception_ptr thrown_;                     // by the game or a callback: not through the code of Fledge
    std::unique_ptr<Rules> rules_;
};

} // namespace nemi::net
