// The client of the online service (Online.h). What is asked and what an answer means is Fledge (engine/fledge/online.fdg); here are the
// ways out, the callbacks and what a game reads.
#include "Online.h"

#include <array>
#include <chrono>
#include <mutex>
#include <thread>
#include <utility>
#include <vector>
#include "engine/core/SaveFormat.h"
#include "engine/fledge/Call.h"
#include "engine/meta/Encoding.h"
#include "engine/net/Crypto.h"
#include "engine/net/SecureUdp.h"

namespace nemi::online {
using namespace fledge::detail;
namespace {
constexpr bool kFloats = kNumericMode == NumericMode::Float;
NumericMode modeOf(bool floats) { return floats ? NumericMode::Float : NumericMode::Deterministic; }

// What a function of online.fdg gives: texts, and numbers beside them.
struct Facts {
    const BriefMemory memory;
    std::array<int64_t, 5> n{};
    std::vector<std::string> s;
    template <class Read> explicit Facts(Read read) { s = texts(read(items(std::span(n)))); }
};

Session sessionOf(const std::string& body) {
    Facts f([&](auto n) { return nemi_fdg_online_session(given(body), n); });
    return {std::move(f.s[0]), std::move(f.s[1]), std::move(f.s[2]), std::move(f.s[3]), f.n[0] != 0, f.n[1]};
}
} // namespace

Transport platformTransport() {
    return [](const pack::HttpCall& call, std::function<void(pack::HttpReply)> done) {
        auto shared = std::make_shared<std::function<void(pack::HttpReply)>>(std::move(done));
        if (!pack::httpRequest(call, [shared](pack::HttpReply r) { (*shared)(std::move(r)); })) {
            pack::HttpReply r;
            r.error = "this build has no HTTP stack";
            (*shared)(std::move(r));
        }
    };
}

Json Session::toJson() const {
    Json j = Json::object();
    j.set("account", Json::string(account));
    j.set("name", Json::string(name));
    j.set("display", Json::string(display));
    j.set("token", Json::string(token));
    j.set("guest", Json::fromBool(guest));
    j.set("expires", Json::number(expires));
    return j;
}

Session Session::fromJson(const Json& j) { return sessionOf(j.dump(-1)); }

bool saveReadable(NumericMode saved, NumericMode build, std::string* why) {
    const BriefMemory memory;
    std::string wrong = text(nemi_fdg_online_unreadable(saved == NumericMode::Float, build == NumericMode::Float));
    if (wrong.empty()) return true;
    if (why) *why = std::move(wrong);
    return false;
}

std::optional<SaveHeader> inspectSimulationSave(std::string_view b) {
    const BriefMemory memory;
    const int64_t head = nemi_fdg_online_save_header(items(std::span(reinterpret_cast<const uint8_t*>(b.data()), std::min(b.size(), size_t(21)))), kSimulationSaveMagic);
    if (head < 0) return std::nullopt;
    return SaveHeader{uint32_t(head >> 1), modeOf(head & 1)};
}

std::optional<CloudSave> cloudSaveFromSimulation(std::string slot, std::string bytes, std::string build, std::string label) {
    const auto h = inspectSimulationSave(bytes);
    if (!h) return std::nullopt;
    CloudSave s;
    s.slot = std::move(slot);
    s.data = std::move(bytes);
    s.numericMode = h->numericMode;
    s.format = h->version;
    s.build = std::move(build);
    s.label = std::move(label);
    return s;
}

// Completions arrive on transport threads; pump() runs them on the owner. Shared so late completions after the
// client is gone land in a queue nobody reads.
struct OnlineClient::Queue {
    std::mutex mutex;
    std::vector<std::function<void()>> ready;
    size_t inFlight = 0;
    bool probing = false;  // accessed only on the owning thread

    // A completion without a request before it.
    void add(std::function<void()> done) {
        std::lock_guard lock(mutex);
        ++inFlight;
        ready.push_back(std::move(done));
    }
};

OnlineClient::OnlineClient(std::string baseUrl, Transport transport)
    : base_(std::move(baseUrl)), transport_(std::move(transport)), queue_(std::make_shared<Queue>()) {
    while (!base_.empty() && base_.back() == '/') base_.pop_back();
}

OnlineClient::~OnlineClient() = default;

std::string OnlineClient::newDeviceSecret() {
    uint8_t bytes[32];
    net::secureRandom(bytes, sizeof(bytes));
    std::string s = meta::enc::base64(bytes, sizeof(bytes), true, false);
    net::wipe(bytes, sizeof(bytes));
    return s;
}

// `done` gets the answer and its text, from which the functions of online.fdg read.
void OnlineClient::call(int what, std::vector<std::string> words, std::function<void(Reply, const std::string&)> done, int64_t n, int64_t format) {
    pack::HttpCall c;
    {
        const BriefMemory memory;
        auto r = texts(nemi_fdg_online_request(OnlineCall(what), GivenTexts(words), n, format));
        c.method = std::move(r[0]);
        c.url = base_ + r[1];
        c.body = std::move(r[2]);
    }
    c.timeoutMs = 20000;
    c.forbidRedirects = true;            // a redirect must not carry the bearer token elsewhere
    c.maxReplyBytes = 8u << 20;
    c.headers.push_back({"Accept", "application/json"});
    if (session_.valid()) c.headers.push_back({"Authorization", "Bearer " + session_.token});
    if (!c.body.empty()) c.headers.push_back({"Content-Type", "application/json"});
    std::weak_ptr<Queue> weak = queue_;
    {
        std::lock_guard lock(queue_->mutex);
        ++queue_->inFlight;
    }
    transport_(c, [weak, done = std::move(done)](pack::HttpReply r) mutable {
        auto q = weak.lock();
        if (!q) return;
        Facts f([&](auto n) { return nemi_fdg_online_answer(r.status, r.timeout, given(r.error), given(r.body), n); });
        Reply reply{int(f.n[0]), std::move(f.s[0]), std::move(f.s[1]), f.n[1] ? Json::parse(r.body) : Json::object()};
        std::lock_guard lock(q->mutex);
        q->ready.push_back([done = std::move(done), reply = std::move(reply), body = std::move(r.body)]() mutable { done(std::move(reply), body); });
    });
}

void OnlineClient::call(int what, std::vector<std::string> words, Done done, int64_t n) {
    call(what, std::move(words), [done = std::move(done)](Reply r, const std::string&) { if (done) done(r); }, n, 0);
}

void OnlineClient::pump() {
    std::vector<std::function<void()>> ready;
    {
        std::lock_guard lock(queue_->mutex);
        ready.swap(queue_->ready);
        queue_->inFlight -= std::min(queue_->inFlight, ready.size());
    }
    for (auto& f : ready) f();
}

size_t OnlineClient::pending() const {
    std::lock_guard lock(queue_->mutex);
    return queue_->inFlight;
}

// The token stays in session(); callers persist it through onSession.
bool OnlineClient::enter(Reply& r, const std::string& body) {
    if (!r.ok()) return false;
    Session s = sessionOf(body);
    if (!s.valid()) return false;
    session_ = std::move(s);
    r.data.erase("token");
    if (onSession) onSession(session_);
    return true;
}

void OnlineClient::signInGuest(const std::string& deviceSecret, Done done) {
    call(OnlineCall_GUEST, {deviceSecret}, [this, done = std::move(done)](Reply r, const std::string& body) {
        enter(r, body);
        if (done) done(r);
    });
}

void OnlineClient::registerAccount(const std::string& name, const std::string& password, Done done) {
    call(OnlineCall_REGISTER, {name, password}, [this, done = std::move(done)](Reply r, const std::string& body) {
        enter(r, body);
        if (done) done(r);
    });
}

void OnlineClient::login(const std::string& name, const std::string& password, Done done) {
    const Session keep = std::exchange(session_, {});   // a login never sends another account's token
    call(OnlineCall_LOGIN, {name, password}, [this, keep, done = std::move(done)](Reply r, const std::string& body) {
        if (!enter(r, body) && !session_.valid()) session_ = keep;
        if (done) done(r);
    });
}

void OnlineClient::logout(Done done) {
    call(OnlineCall_LOGOUT, {}, [this, done = std::move(done)](Reply r, const std::string&) {
        session_ = {};
        match_ = {};
        party_ = {};
        if (onSession) onSession(session_);
        if (done) done(r);
    });
}

void OnlineClient::me(Done done) {
    call(OnlineCall_ME, {}, [this, done = std::move(done)](Reply r, const std::string&) {
        if (r.status == 401) { session_ = {}; if (onSession) onSession(session_); }
        if (done) done(r);
    });
}

void OnlineClient::listSaves(Done done) { call(OnlineCall_SAVES, {}, std::move(done)); }

void OnlineClient::loadSave(const std::string& slot, std::function<void(const Reply&, const CloudSave&)> done) {
    call(OnlineCall_LOAD, {slot}, [done = std::move(done)](Reply r, const std::string& body) {
        CloudSave s;
        if (r.ok()) {
            Facts f([&](auto n) { return nemi_fdg_online_save(given(body), n); });
            s.slot = std::move(f.s[0]), s.build = std::move(f.s[1]), s.label = std::move(f.s[2]), s.sha256 = std::move(f.s[3]);
            s.revision = f.n[0], s.updated = f.n[1], s.size = uint64_t(f.n[2]), s.format = uint32_t(f.n[3]);
            s.numericMode = modeOf(f.n[4] != 0);
            auto bytes = meta::enc::unbase64(r.data.getStr("data"));
            if (!bytes) { r.status = 502; r.code = "invalid"; r.detail = "save data is not base64"; }
            else s.data.assign(bytes->begin(), bytes->end());
            r.data.erase("data");
            if (r.ok() && !saveReadable(s.numericMode, modeOf(kFloats), &r.detail)) { r.code = "numeric_mode"; s.data.clear(); }
        }
        if (done) done(r, s);
    });
}

void OnlineClient::storeSave(const CloudSave& save, Done done) {
    call(OnlineCall_STORE, {save.slot, meta::enc::base64(save.data), numericModeName(save.numericMode), save.build, save.label},
         [done = std::move(done)](Reply r, const std::string&) { if (done) done(r); }, save.revision, save.format);
}

void OnlineClient::deleteSave(const std::string& slot, int64_t revision, Done done) { call(OnlineCall_ERASE, {slot}, std::move(done), revision); }
void OnlineClient::leaderboard(const std::string& board, int limit, Done done) { call(OnlineCall_BOARD, {board}, std::move(done), limit); }
void OnlineClient::submitScore(const std::string& board, int64_t score, const std::string& operation, Done done) {
    call(OnlineCall_SCORE, {board, operation}, std::move(done), score);
}

void OnlineClient::applyMatch(const Reply& r, const std::string& body) {
    if (!r.ok()) return;
    Facts f([&](auto n) { return nemi_fdg_online_match(given(body), n); });
    if (f.s[0].empty()) return;
    const Json& players = r.data["players"];
    match_ = {std::move(f.s[0]), std::move(f.s[1]), std::move(f.s[2]), std::move(f.s[3]), std::move(f.s[4]), std::move(f.s[5]),
              int(f.n[0]), int(f.n[1]), int(f.n[2]), int(f.n[3]), players.isArray() ? players : Json::array()};
}

#ifndef __EMSCRIPTEN__
// GPU-TWIN: exempt — bounded network I/O on public game ports.
static Json measureHosts(const Json& nodes) {
    struct Probe {
        Json node;
        net::Address address;
        std::unique_ptr<net::DatagramPort> socket;
    };
    std::vector<Probe> probes;
    for (const auto& node : nodes.items()) {
        const auto endpoint = node.getStr("address");
        const auto colon = endpoint.rfind(':');
        const int port = colon == std::string::npos ? 0 : nemi_fdg_online_port(given(endpoint), int32_t(colon));
        net::Address address;
        if (!port || !net::Address::resolve(endpoint.substr(0, colon), uint16_t(port), address)) continue;
        if (auto sock = net::openUdpPort(0, address.family())) probes.push_back({node, address, std::move(sock)});
    }
    std::vector<int32_t> best(probes.size());
    const BriefMemory memory;
    nemi_fdg_online_measure(items(std::span(best)), {[](void*) { return int64_t(net::nowMs()); }, nullptr},
        {[](void* list, int32_t i) {
            auto& p = (*static_cast<std::vector<Probe>*>(list))[size_t(i)];
            net::sendBattlePing(*p.socket, p.address, net::nowMs());
        }, &probes},
        {[](void* list, int32_t i) {
            auto& p = (*static_cast<std::vector<Probe>*>(list))[size_t(i)];
            uint8_t bytes[64], load;
            uint32_t ms;
            net::Address from;
            const int n = p.socket->recvFrom(from, bytes, sizeof(bytes));
            return n > 0 && from == p.address && net::readBattlePong(bytes, size_t(n), net::nowMs(), ms, load) ? int32_t(std::min(ms, 1000u)) : -1;
        }, &probes},
        {[](void*) { std::this_thread::sleep_for(std::chrono::milliseconds(2)); }, nullptr});
    Json samples = Json::array();
    for (size_t i = 0; i < probes.size(); ++i) if (best[i] < 1000) {
        probes[i].node.set("ms", Json::number(int64_t(best[i])));
        samples.push(std::move(probes[i].node));
    }
    return samples;
}
#endif

void OnlineClient::probeRegions(const std::string& queue, Done done) {
    const auto refuse = [this, &done](const char* code) { queue_->add([done, code] { if (done) done({0, code, {}, Json::object()}); }); };
#ifdef __EMSCRIPTEN__
    (void)queue;
    refuse("unsupported");
#else
    if (queue_->probing) return refuse("busy");
    queue_->probing = true;
    done = [this, callback = std::move(done)](const Reply& r) {
        queue_->probing = false;
        if (callback) callback(r);
    };
    call(OnlineCall_PROBES, {queue}, [this, token = session_.token, queue, done](Reply r, const std::string&) {
        if (!r.ok()) return done(r);
        auto nodes = r.data["nodes"];
        if (!nodes.isArray() || nodes.items().size() > 16 || token != session_.token) {
            r.status = 409;
            r.code = "invalid_probes";
            return done(r);
        }
        auto finish = [this, token, queue, done](const Json& samples) {
            if (session_.token != token) return done({0, "session_changed", {}, Json::object()});
            call(OnlineCall_LATENCY, {queue, samples.dump(-1)}, done);
        };
        std::weak_ptr<Queue> weak = queue_;
        std::lock_guard lock(queue_->mutex);
        ++queue_->inFlight;
        auto worker = [weak, nodes = std::move(nodes), finish] {
            auto samples = measureHosts(nodes);
            if (auto q = weak.lock()) {
                std::lock_guard guard(q->mutex);
                q->ready.push_back([finish, samples = std::move(samples)] { finish(samples); });
            }
        };
        try {
            std::thread(std::move(worker)).detach();
        } catch (const std::system_error&) {
            queue_->ready.push_back([done] { done({0, "probe_unavailable", {}, Json::object()}); });
        }
    });
#endif
}

void OnlineClient::joinQueue(const std::string& queue, const std::string& compatibilityKey, Done done) {
    call(OnlineCall_QUEUE, {queue, compatibilityKey}, [this, done = std::move(done)](Reply r, const std::string& body) {
        applyMatch(r, body);
        if (done) done(r);
    });
}

void OnlineClient::pollMatch(Done done) {
    if (match_.request.empty()) {
        if (done) done({400, "invalid", "not in a queue", Json::object()});
        return;
    }
    call(OnlineCall_POLL, {match_.request}, [this, done = std::move(done)](Reply r, const std::string& body) {
        applyMatch(r, body);
        if (done) done(r);
    });
}

void OnlineClient::cancelMatch(Done done) {
    if (match_.request.empty()) { if (done) done({200, {}, {}, Json::object()}); return; }
    call(OnlineCall_CANCEL, {match_.request}, [this, done = std::move(done)](Reply r, const std::string& body) {
        if (r.ok() && r.data.getStr("state") == "cancelled") match_.state = "cancelled";
        else applyMatch(r, body);
        if (done) done(r);
    });
}

void OnlineClient::rating(const std::string& queue, Done done) { call(OnlineCall_RATING, {queue}, std::move(done)); }

void OnlineClient::partyCall(int what, std::vector<std::string> words, Done done) {
    call(what, std::move(words), [this, done = std::move(done)](Reply r, const std::string& body) {
        if (r.ok()) {
            PartyStatus p;
            Facts f([&](auto n) {
                return nemi_fdg_online_party(given(body), {[](void* list, fl_str account, fl_str display, bool leader, bool ready) {
                    static_cast<std::vector<PartyMember>*>(list)->push_back({text(account), text(display), leader, ready});
                }, &p.members}, n);
            });
            p.party = std::move(f.s[0]), p.leader = std::move(f.s[1]), p.code = std::move(f.s[2]);
            p.listingRoom = std::move(f.s[3]), p.listingQueue = std::move(f.s[4]);
            p.request = std::move(f.s[5]), p.requestQueue = std::move(f.s[6]), p.requestState = std::move(f.s[7]);
            p.maxSize = int(f.n[0]), p.voice = f.n[1] != 0;
            // The leader queued the party: adopt the request so pollMatch() follows it on this member too.
            if (!p.request.empty() && p.request != match_.request) {
                match_ = {};
                match_.request = p.request, match_.queue = p.requestQueue, match_.state = p.requestState;
            }
            party_ = std::move(p);
        }
        if (done) done(r);
    });
}

void OnlineClient::createParty(const std::string& key, Done done) { partyCall(OnlineCall_PARTY_NEW, {key}, std::move(done)); }
void OnlineClient::joinParty(const std::string& code, const std::string& key, Done done) { partyCall(OnlineCall_PARTY_JOIN, {key, code}, std::move(done)); }
void OnlineClient::setPartyListing(const std::string& queue, Done done) { partyCall(OnlineCall_PARTY_LISTING, {queue}, std::move(done)); }
void OnlineClient::browseRooms(const std::string& queue, const std::string& key, Done done) { call(OnlineCall_PARTY_BROWSE, {key, queue}, std::move(done)); }
void OnlineClient::enterRoom(const std::string& room, const std::string& key, Done done) { partyCall(OnlineCall_PARTY_ENTER, {key, room}, std::move(done)); }
void OnlineClient::setPartyReady(const std::string& key, Done done) { partyCall(OnlineCall_PARTY_READY, {key}, std::move(done)); }
void OnlineClient::leaveParty(Done done) { partyCall(OnlineCall_PARTY_LEAVE, {}, std::move(done)); }
void OnlineClient::kickFromParty(const std::string& account, Done done) { partyCall(OnlineCall_PARTY_KICK, {account}, std::move(done)); }
void OnlineClient::promoteInParty(const std::string& account, Done done) { partyCall(OnlineCall_PARTY_PROMOTE, {account}, std::move(done)); }
void OnlineClient::newPartyCode(Done done) { partyCall(OnlineCall_PARTY_CODE, {}, std::move(done)); }
void OnlineClient::refreshParty(Done done) { partyCall(OnlineCall_PARTY, {}, std::move(done)); }

void OnlineClient::partyVoiceTicket(std::function<void(const Reply&, const VoiceTicket&)> done) {
    call(OnlineCall_PARTY_VOICE, {}, [done = std::move(done)](Reply r, const std::string& body) {
        VoiceTicket t;
        if (r.ok()) {
            Facts f([&](auto n) { return nemi_fdg_online_voice(given(body), n); });
            t = {std::move(f.s[0]), std::move(f.s[1]), std::move(f.s[2]), std::move(f.s[3]), int(f.n[0])};
            if (!t.decode()) { r.status = 502; r.code = "invalid"; r.detail = "the online server sent an unreadable voice ticket"; }
        }
        if (done) done(r, t);
    });
}

std::optional<net::ClientTicket> OnlineClient::matchTicket() const {
    if (match_.state != "matched" || match_.ticket.empty()) return std::nullopt;
    return net::ClientTicket::decode(match_.ticket);
}

meta::RemoteBackend::Transport OnlineClient::metaTransport() {
    return [this](const meta::ServiceRequest& req, meta::Backend::Callback cb) {
        // Runs in this client's pump(); RemoteBackend queues it again for its own pump on the same thread.
        call(OnlineCall_SERVICE, {req.service, req.action, req.operation, req.arguments.dump(-1)}, [cb = std::move(cb)](const Reply& r) {
            if (r.status == 0 || r.status >= 500) { cb(meta::transportFailure(r.detail)); return; }
            meta::ServiceReply out;
            if (!r.ok()) { out.result = {meta::Code::Denied, r.detail}; cb(out); return; }
            out.result = {meta::Code(replyInt(r.data, "code", int64_t(meta::Code::Invalid))), r.data.getStr("detail")};
            out.data = r.data["data"].isObject() ? r.data["data"] : Json::object();
            cb(out);
        });
    };
}

} // namespace nemi::online
