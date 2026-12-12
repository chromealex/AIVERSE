// Client of the online backend (docs/online-backend.md): accounts, cloud saves, leaderboards and matchmaking over
// HTTPS/JSON against tools/online/server.py or any server that speaks the same protocol.
//
//   online::OnlineClient online("https://play.example.com");          // platform HTTP stack (pack::httpRequest)
//   online.onSession = [&](const online::Session& s) { secureStore(s.toJson()); };   // the token is a secret
//   online.signInGuest(deviceSecret, [](const online::Reply& r) { ... });
//   online.storeSave(save, done);  online.loadSave("slot1", loaded);  online.joinQueue("duel", compatKey, done);
//   every frame: online.pump();    // completions run here, on the owning (UI / host) thread
//
// What it composes: matchmaking hands out the sealed match tickets of engine/net/MatchTicket.h, which the game passes
// to net::joinBattle() (engine/net/BattleJoin.h); leaderboards and the rest of the meta game are the meta service
// (engine/meta), reachable through metaTransport() with the same session. Cloud saves carry the numeric-mode mark of the
// build that wrote them (engine/core/NumericMode.h); loadSave() refuses a save this build cannot read.
//
// Host code only: never call from simulation ticks; nothing here touches ECS state. No threads of its own.
// GPU-TWIN: exempt — network I/O and control code, no bulk computation (docs/online-backend.md).
#pragma once
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

#include "engine/core/NumericMode.h"
#include "engine/data/Json.h"
#include "engine/meta/Protocol.h"
#include "engine/net/MatchTicket.h"
#include "engine/pack/http/HttpRequest.h"

namespace aiverse::online {

// One finished request. status 0: no HTTP answer (code "transport"); otherwise the server's status and, for errors,
// its machine-readable code ("session", "conflict", "numeric_mode", "name_taken", "throttled", ...).
struct Reply {
    int status = 0;
    std::string code, detail;
    Json data = Json::object();
    bool ok() const { return status >= 200 && status < 300; }
};
using Done = std::function<void(const Reply&)>;

// How requests leave the process. The default is the platform HTTP stack; tests and hosts with their own networking
// pass another (completion may be called from any thread: OnlineClient queues it for pump()).
using Transport = std::function<void(const pack::HttpCall&, std::function<void(pack::HttpReply)>)>;
Transport platformTransport();

struct Session {
    std::string account, name, display, token;
    bool guest = false;
    int64_t expires = 0;                         // unix seconds
    bool valid() const { return !token.empty(); }
    Json toJson() const;                         // to persist in the host's secure storage
    static Session fromJson(const Json& j);
};

struct CloudSave {
    std::string slot;
    int64_t revision = 0;                        // storeSave: the revision this save replaces (0 = new slot)
    std::string data;                            // the game's save bytes
    NumericMode numericMode = kNumericMode;      // of the build that wrote `data`
    uint32_t format = 0;                         // the game's save format version
    std::string build, label, sha256;
    int64_t updated = 0;
    uint64_t size = 0;
};

// The save-mode rule of engine/core/Archive.h: a build reads saves of its own mode, and a float build also reads
// deterministic saves (Q47.16 converts exactly); a deterministic build refuses float saves.
bool saveReadable(NumericMode saved, NumericMode build = kNumericMode, std::string* why = nullptr);

// Header of a Simulation::serialize() save: format version and numeric mode (versions before 15 are deterministic).
struct SaveHeader {
    uint32_t version = 0;
    NumericMode numericMode = NumericMode::Deterministic;
};
std::optional<SaveHeader> inspectSimulationSave(std::string_view bytes);
// A CloudSave for a Simulation save: format and numeric mode from its header, build from the caller.
std::optional<CloudSave> cloudSaveFromSimulation(std::string slot, std::string bytes, std::string build = {}, std::string label = {});

struct MatchStatus {
    std::string request, queue, state;           // state: "" | waiting | matched | cancelled | expired
    std::string match, server, ticket;           // when matched (ticket: ClientTicket::encode(), a secret)
    int slot = 0, team = 0, waitedSec = 0, inQueue = 0;
    Json players = Json::array();                // [{slot, team, display}]
};

class OnlineClient {
public:
    explicit OnlineClient(std::string baseUrl, Transport transport = platformTransport());
    ~OnlineClient();
    OnlineClient(const OnlineClient&) = delete;
    OnlineClient& operator=(const OnlineClient&) = delete;

    const std::string& baseUrl() const { return base_; }
    // Called after every sign-in / register / logout / rejected session, on the owning thread: persist or wipe it.
    std::function<void(const Session&)> onSession;

    // --- accounts
    void setSession(Session s) { session_ = std::move(s); }
    const Session& session() const { return session_; }
    bool signedIn() const { return session_.valid(); }
    static std::string newDeviceSecret();        // 43 random base64url characters; keep it on the device
    void signInGuest(const std::string& deviceSecret, Done done = {});
    // Creates a name + password account, or links the signed-in guest to it (same account id, saves and ratings).
    void registerAccount(const std::string& name, const std::string& password, Done done = {});
    void login(const std::string& name, const std::string& password, Done done = {});
    void logout(Done done = {});
    void me(Done done);

    // --- cloud saves
    void listSaves(Done done);
    // Reply.code "numeric_mode" (status 200 kept) when this build cannot read the stored save; the CloudSave still
    // carries its metadata so the game can explain it.
    void loadSave(const std::string& slot, std::function<void(const Reply&, const CloudSave&)> done);
    // save.revision is the revision being replaced (0 for a new slot). A conflict answers 409 with data.current.
    void storeSave(const CloudSave& save, Done done = {});
    void deleteSave(const std::string& slot, int64_t revision, Done done = {});

    // --- leaderboards (the meta service's boards)
    void leaderboard(const std::string& board, int limit, Done done);
    // Only for boards whose server config allows client scores; game servers submit with an authority credential.
    void submitScore(const std::string& board, int64_t score, const std::string& operation, Done done = {});

    // --- matchmaking
    // compatibilityKey: net::compatibilityKey(appVersion, protocol, mapId) of this build ("|numeric:float" in a float
    // build, which lockstep queues refuse with code "numeric_mode").
    void joinQueue(const std::string& queue, const std::string& compatibilityKey, Done done = {});
    void pollMatch(Done done = {});              // call every 1-3 s while match().state == "waiting"
    void cancelMatch(Done done = {});
    void rating(const std::string& queue, Done done);
    const MatchStatus& match() const { return match_; }
    std::optional<net::ClientTicket> matchTicket() const;

    // The meta service's /rpc with this session, for meta::RemoteBackend / meta::Client (profiles, economy, chat ...).
    meta::RemoteBackend::Transport metaTransport();

    void pump();                                 // runs finished requests' callbacks on this thread
    size_t pending() const;

private:
    struct Queue;
    void call(const std::string& method, const std::string& path, const Json* body, std::function<void(Reply)> done);
    void authCall(const std::string& path, Json body, Done done);
    void applyMatch(const Json& data);
    std::string base_;
    Transport transport_;
    Session session_;
    MatchStatus match_;
    std::shared_ptr<Queue> queue_;
};

} // namespace aiverse::online
