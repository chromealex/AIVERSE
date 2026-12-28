#ifndef __EMSCRIPTEN__
#include "SecureUdp.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <map>
#include "LatestChannel.h"
#include "Reliable.h"
#include "engine/fledge/NetSecure.h"

namespace nemi::net {

namespace {
using namespace fledge::net;
constexpr size_t kMaxPending = 256;
constexpr uint64_t kPendingMs = 5000;
enum Inner : uint8_t { kReliable = 1, kLatest = 2, kBye = 3, kAccept = 4, kDatagram = 5 };

// Fresh keys for every handshake (the ticket keys only protect the challenge): sequence nonces then
// never repeat under one key, even when the same ticket reconnects many times.
Key deriveKey(const Key& base, bool toServer, uint32_t sid, std::span<const uint8_t, kSaltSize> salt) {
    const auto msg = keyMessage(toServer, sid, salt);
    auto h = keyedHash(base, msg.data(), msg.size(), 32);
    Key k; std::memcpy(k.data(), h.data(), 32);
    wipe(h.data(), h.size());
    return k;
}

// Encrypted packet: kind | sid | seq | cipher | mac (header authenticated as associated data). Opened where it is.
std::optional<Wire> openPacket(std::span<uint8_t> d, const Nonce& nonce, const Key& key) {
    if (d.size() < kPacketHead + kMacSize) return {};
    const auto body = d.subspan(kPacketHead, d.size() - kPacketHead - kMacSize);
    if (!aeadOpenHere(key, nonce, d.data(), kPacketHead, body.data(), body.size(), body.data() + body.size())) return {};
    return body;
}

struct Session {
    DatagramPort* port = nullptr;
    Address addr;
    uint32_t sid = 0;
    Key sendKey{}, recvKey{};
    uint64_t sendSeq = 0;
    ReplayWindow window;
    std::array<uint8_t, 16> cookie{};
    ReliableChannel chan;
    LatestChannel latest;
    DatagramInbox inbox;
    Bytes packet;               // the last one sent; its memory is for the next
    uint64_t lastHeard = 0;
    bool closed = false, accepted = false;
    SecureStats* stats = nullptr;
    uint64_t matchId = 0;
    std::string playerId;

    ~Session() { wipe(sendKey.data(), 32); wipe(recvKey.data(), 32); }

    void raw(const Bytes& b) {
        if (!port) return;
        port->sendTo(addr, b.data(), b.size());
        if (stats) { ++stats->packetsOut; stats->bytesOut += b.size(); }
    }
    void sendInner(uint8_t inner, const uint8_t* body, size_t n, uint8_t kind = kData) {
        const auto lock = packetLock(kind, sid, sendSeq++);
        packet.resize(kPacketHead + 1 + n + kMacSize);
        uint8_t* const plain = packet.data() + kPacketHead;
        std::memcpy(packet.data(), lock.head.data(), kPacketHead);
        plain[0] = inner;
        if (n) std::memcpy(plain + 1, body, n);
        aeadSealHere(sendKey, lock.nonce, lock.head.data(), kPacketHead, plain, 1 + n, plain + 1 + n);
        raw(packet);
    }
    void flush(uint64_t now) {
        auto strip = [&](uint8_t inner) {
            return [this, inner](const Bytes& b) { if (b.size() >= kPacketHeader) sendInner(inner, b.data() + kPacketHeader, b.size() - kPacketHeader); };
        };
        chan.flush(now, 0, strip(kReliable));
        latest.flush(0, strip(kLatest));
    }
    void bye() { if (!closed && accepted) for (int i = 0; i < 2; ++i) sendInner(kBye, nullptr, 0); closed = true; }
    // Payload of an authenticated packet.
    void deliver(Wire plain, uint64_t now) {
        lastHeard = now;
        chan.heard(now);
        if (plain.empty()) return;
        const auto body = plain.subspan(1);
        switch (plain[0]) {
        case kReliable: chan.onData(body, now); break;
        case kLatest: latest.receive(body); break;
        case kDatagram: inbox.push(body.data(), body.size()); break;
        case kBye: closed = true; break;
        default: break;
        }
    }
};

class SecureSessionConn : public Conn {
public:
    explicit SecureSessionConn(std::shared_ptr<Session> s) : s_(std::move(s)) {}
    void send(const Bytes& msg) override { if (!s_->closed) s_->chan.queue(msg); }
    void sendLatest(const Bytes& msg) override { if (!s_->closed) s_->latest.queue(msg); }
    bool recv(Bytes& msg) override { return s_->chan.recv(msg) || s_->latest.recv(msg); }
    bool sendDatagram(const Bytes& d) override {
        if (s_->closed || !s_->accepted || d.empty() || d.size() > kMaxConnDatagram) return false;
        s_->sendInner(kDatagram, d.data(), d.size());
        return true;
    }
    bool recvDatagram(Bytes& d) override { return s_->inbox.pop(d); }
    uint32_t rttMs() const override { return s_->chan.rttMs(); }
protected:
    std::shared_ptr<Session> s_;
};
} // namespace

// ---------------------------------------------------------------- client
namespace {
class SecureClientConn final : public SecureSessionConn {
public:
    SecureClientConn(std::unique_ptr<DatagramPort> port, const Address& server, const ClientTicket& t, SecureLinkConfig cfg)
        : SecureSessionConn(std::make_shared<Session>()), port_(std::move(port)), ticket_(t), cfg_(cfg) {
        s_->port = port_.get();
        s_->addr = server;
        s_->stats = &stats_;
        s_->chan.setRedundancy(cfg.redundancyMs);
        if (!port_ || request(ticket_.sealed).empty()) state_ = ConnState::Closed;
    }
    ~SecureClientConn() override { close(); }
    ConnState state() const override { return state_; }
    std::string describe() const override { return "secure udp " + s_->addr.str(); }
    void close() override {
        if (state_ == ConnState::Connected) s_->bye();
        s_->closed = true;
        state_ = ConnState::Closed;
        wipe(ticket_.claims.c2s.data(), 32); wipe(ticket_.claims.s2c.data(), 32);
    }

    void update(uint64_t now) override {
        if (state_ == ConnState::Closed) return;
        if (!started_) { started_ = now; s_->lastHeard = now; }
        uint8_t buf[2048];
        Address from;
        int n;
        while ((n = port_->recvFrom(from, buf, sizeof(buf))) >= 0) {
            if (!(from == s_->addr) || n < 1) continue;
            ++stats_.packetsIn; stats_.bytesIn += uint64_t(n);
            if (buf[0] == kChallenge && !accepted()) onChallenge({buf, size_t(n)});
            else if (buf[0] == kData && haveSession_) onData({buf, size_t(n)}, now);
        }
        if (s_->closed) { state_ = ConnState::Closed; return; }
        if (state_ == ConnState::Connecting) {
            if (now - started_ > cfg_.connectTimeoutMs) { state_ = ConnState::Closed; return; }
            if (now - lastTry_ >= cfg_.retryMs) { lastTry_ = now; haveSession_ ? sendResponse() : sendRequest(); }
            return;
        }
        if (s_->chan.failed() || now - s_->lastHeard > cfg_.silenceTimeoutMs) { state_ = ConnState::Closed; return; }
        s_->flush(now);
    }

private:
    bool accepted() const { return state_ == ConnState::Connected; }
    void sendRequest() { s_->raw(request(ticket_.sealed)); }
    void sendResponse() { s_->sendInner(0, s_->cookie.data(), 16, kResponse); }
    void onChallenge(Wire d) {
        // kind | sid | nonce24 | cipher(salt16 + cookie16) | mac
        const auto name = packetName(d);
        if (!name || d.size() != kChallengeHead + 24 + 32 + kMacSize) return;
        Nonce nonce; std::memcpy(nonce.data(), d.data() + kChallengeHead, 24);
        Bytes plain;
        if (!aeadOpen(ticket_.claims.s2c, nonce, d.data(), kChallengeHead, d.data() + 29, d.size() - 29, plain) || plain.size() != 32) { ++stats_.badPackets; return; }
        const uint32_t sid = name->session;
        if (haveSession_ && sid == s_->sid) return;   // resent challenge
        s_->sid = sid;
        const std::span<const uint8_t, kSaltSize> salt(plain.data(), kSaltSize);
        s_->sendKey = deriveKey(ticket_.claims.c2s, true, sid, salt);
        s_->recvKey = deriveKey(ticket_.claims.s2c, false, sid, salt);
        std::memcpy(s_->cookie.data(), plain.data() + 16, 16);
        s_->sendSeq = 0;
        s_->window = {};
        wipe(plain.data(), plain.size());
        haveSession_ = true;
        sendResponse();
    }
    void onData(std::span<uint8_t> d, uint64_t now) {
        const auto name = packetName(d);
        if (!name || name->session != s_->sid) return;
        const auto nonce = packetNew(s_->window, d);
        if (!nonce) { ++stats_.replays; return; }
        const auto plain = openPacket(d, *nonce, s_->recvKey);
        if (!plain) { ++stats_.badPackets; return; }
        s_->window.mark(name->number);
        if (state_ == ConnState::Connecting) { state_ = ConnState::Connected; s_->accepted = true; }
        s_->deliver(*plain, now);
    }

    std::unique_ptr<DatagramPort> port_;
    ClientTicket ticket_;
    SecureLinkConfig cfg_;
    SecureStats stats_;
    ConnState state_ = ConnState::Connecting;
    bool haveSession_ = false;
    uint64_t started_ = 0, lastTry_ = 0;
};
} // namespace

std::unique_ptr<Conn> connectSecure(std::unique_ptr<DatagramPort> port, const Address& server, const ClientTicket& ticket, SecureLinkConfig cfg) {
    return std::make_unique<SecureClientConn>(std::move(port), server, ticket, cfg);
}

std::unique_ptr<Conn> connectSecure(const ClientTicket& ticket, SecureLinkConfig cfg) {
    const auto colon = ticket.server.rfind(':');
    if (colon == std::string::npos) return nullptr;
    std::string host = ticket.server.substr(0, colon);
    if (host.size() > 2 && host.front() == '[' && host.back() == ']') host = host.substr(1, host.size() - 2);
    const int port = std::atoi(ticket.server.c_str() + colon + 1);
    Address a;
    if (port <= 0 || port > 65535 || !Address::resolve(host, uint16_t(port), a)) return nullptr;
    auto sock = openUdpPort(0, a.family());
    if (!sock) return nullptr;
    return connectSecure(std::move(sock), a, ticket, cfg);
}

// ---------------------------------------------------------------- server
namespace {
class SecurePeerConn final : public SecureSessionConn {
public:
    SecurePeerConn(std::shared_ptr<Session> s, SecureLinkConfig cfg) : SecureSessionConn(std::move(s)), cfg_(cfg) {}
    ~SecurePeerConn() override { close(); }
    ConnState state() const override { return s_->closed ? ConnState::Closed : ConnState::Connected; }
    std::string describe() const override { return "secure udp " + s_->addr.str() + " player " + s_->playerId; }
    void close() override { s_->bye(); }
    void update(uint64_t now) override {
        if (s_->closed || !s_->port) return;
        if (s_->chan.failed() || now - s_->lastHeard > cfg_.silenceTimeoutMs) { s_->closed = true; return; }
        s_->flush(now);
    }
private:
    SecureLinkConfig cfg_;
};

struct Pending {
    uint32_t sid = 0;
    Address addr;
    TicketClaims claims;
    std::array<uint8_t, 16> salt{}, cookie{};
    std::vector<uint8_t> ticketId;      // keyed hash of the sealed ticket: resend instead of a new handshake
    Bytes challenge;                    // the exact packet, resent on a repeated request
    uint64_t created = 0;
};
} // namespace

struct SecureListener::Impl {
    SecureServerConfig cfg;
    std::unique_ptr<DatagramPort> port;
    std::map<uint32_t, std::weak_ptr<Session>> sessions;
    std::map<uint32_t, Pending> pending;
    SecureStats stats;
    ~Impl() { for (auto& [id, w] : sessions) if (auto s = w.lock()) s->port = nullptr; }

    uint32_t newSid() {
        uint32_t s = 0;
        do secureRandom(&s, sizeof(s)); while (!s || sessions.count(s) || pending.count(s));
        return s;
    }
    void raw(const Address& to, const Bytes& b) { port->sendTo(to, b.data(), b.size()); ++stats.packetsOut; stats.bytesOut += b.size(); }

    void onRequest(Wire d, const Address& from, uint64_t now) {
        const auto asked = requestedTicket(d);
        if (!asked) { ++stats.badPackets; return; }
        const Bytes sealed(asked->begin(), asked->end());
        auto id = keyedHash(cfg.serverKey, sealed.data(), sealed.size(), 16);
        for (auto& [sid, p] : pending)
            if (p.addr == from && p.ticketId == id) { raw(from, p.challenge); return; }   // our challenge was lost
        auto claims = openTicket(cfg.serverKey, sealed, cfg.clock());
        if (!claims || (cfg.admit && !cfg.admit(*claims))) { ++stats.rejectedTickets; return; }
        if (pending.size() >= kMaxPending) {   // drop the oldest half-open handshake
            auto oldest = pending.begin();
            for (auto it = pending.begin(); it != pending.end(); ++it) if (it->second.created < oldest->second.created) oldest = it;
            pending.erase(oldest);
        }
        Pending p;
        p.sid = newSid(); p.addr = from; p.claims = *claims; p.ticketId = id; p.created = now;
        secureRandom(p.salt.data(), 16); secureRandom(p.cookie.data(), 16);
        const auto head = challengeHead(p.sid);
        Nonce nonce; secureRandom(nonce.data(), nonce.size());
        uint8_t plain[32]; std::memcpy(plain, p.salt.data(), 16); std::memcpy(plain + 16, p.cookie.data(), 16);
        Bytes c = aeadSeal(claims->s2c, nonce, head.data(), head.size(), plain, 32);
        p.challenge.assign(head.begin(), head.end());
        p.challenge.insert(p.challenge.end(), nonce.begin(), nonce.end());
        p.challenge.insert(p.challenge.end(), c.begin(), c.end());
        raw(from, p.challenge);
        pending.emplace(p.sid, std::move(p));
    }

    static bool rightCookie(const std::optional<Wire>& plain, const std::array<uint8_t, 16>& cookie) {
        return plain && plain->size() == 17 && equalBytes(plain->data() + 1, cookie.data(), 16);
    }

    void onResponse(std::span<uint8_t> d, const Address& from, uint64_t now, std::vector<SecureAccepted>& fresh) {
        const auto name = packetName(d);
        if (!name) return;
        const uint32_t sid = name->session;
        if (auto it = sessions.find(sid); it != sessions.end()) {   // our Accept was lost: say it again
            auto s = it->second.lock();
            if (!s || s->closed) return;
            const auto nonce = packetNew(s->window, d);
            const auto plain = nonce ? openPacket(d, *nonce, s->recvKey) : std::nullopt;
            if (!rightCookie(plain, s->cookie)) { ++stats.badPackets; return; }
            s->window.mark(name->number);
            s->lastHeard = now;
            s->sendInner(kAccept, nullptr, 0);
            return;
        }
        auto it = pending.find(sid);
        if (it == pending.end()) return;
        Pending& p = it->second;
        const Key c2s = deriveKey(p.claims.c2s, true, sid, p.salt);
        if (!rightCookie(openPacket(d, packetLock(d[0], sid, name->number).nonce, c2s), p.cookie)) { ++stats.badPackets; return; }
        if (sessions.size() >= cfg.maxSessions) return;
        // The same player again (new ticket handshake after a drop): the old link is dead.
        for (auto& [osid, w] : sessions)
            if (auto o = w.lock(); o && o->matchId == p.claims.matchId && o->playerId == p.claims.playerId) o->closed = true;
        auto s = std::make_shared<Session>();
        s->port = port.get(); s->addr = from; s->sid = sid; s->stats = &stats;
        s->sendKey = deriveKey(p.claims.s2c, false, sid, p.salt);
        s->recvKey = c2s;
        s->cookie = p.cookie;
        s->window.mark(name->number);
        s->lastHeard = now; s->accepted = true;
        s->matchId = p.claims.matchId; s->playerId = p.claims.playerId;
        s->chan.setRedundancy(cfg.link.redundancyMs);
        s->chan.heard(now);
        s->sendInner(kAccept, nullptr, 0);
        sessions[sid] = s;
        ++stats.handshakes;
        SecureAccepted a;
        a.claims = p.claims;
        wipe(a.claims.c2s.data(), 32); wipe(a.claims.s2c.data(), 32);   // the game never needs the keys
        a.conn = std::make_unique<SecurePeerConn>(s, cfg.link);
        fresh.push_back(std::move(a));
        pending.erase(it);
    }

    void onData(std::span<uint8_t> d, const Address& from, uint64_t now) {
        const auto name = packetName(d);
        if (!name) return;
        auto it = sessions.find(name->session);
        if (it == sessions.end()) return;
        auto s = it->second.lock();
        if (!s || s->closed) return;
        const auto nonce = packetNew(s->window, d);
        if (!nonce) { ++stats.replays; return; }
        const auto plain = openPacket(d, *nonce, s->recvKey);
        if (!plain) { ++stats.badPackets; return; }
        const bool newest = s->window.newest(name->number);
        s->window.mark(name->number);
        if (!(from == s->addr) && newest) { s->addr = from; ++stats.migrations; }   // NAT rebinding / network change
        s->deliver(*plain, now);
    }
};

SecureListener::SecureListener(SecureServerConfig cfg) : impl_(std::make_unique<Impl>()) { impl_->cfg = std::move(cfg); }
SecureListener::~SecureListener() = default;

bool SecureListener::open(uint16_t port, bool loopbackOnly) {
    auto p = openUdpPort(port, 0, loopbackOnly);
    if (!p) return false;
    impl_->port = std::move(p);
    return true;
}

void SecureListener::attach(std::unique_ptr<DatagramPort> port) { impl_->port = std::move(port); }
uint16_t SecureListener::port() const { return impl_->port ? impl_->port->localPort() : 0; }
const SecureStats& SecureListener::stats() const { return impl_->stats; }
size_t SecureListener::sessions() const {
    size_t n = 0;
    for (auto& [id, w] : impl_->sessions) if (auto s = w.lock(); s && !s->closed) ++n;
    return n;
}

std::vector<SecureAccepted> SecureListener::poll(uint64_t now) {
    std::vector<SecureAccepted> fresh;
    auto& I = *impl_;
    if (!I.port) return fresh;
    for (auto it = I.sessions.begin(); it != I.sessions.end();) it = it->second.expired() ? I.sessions.erase(it) : std::next(it);
    for (auto it = I.pending.begin(); it != I.pending.end();) it = now - it->second.created > kPendingMs ? I.pending.erase(it) : std::next(it);
    uint8_t buf[2048];
    Address from;
    int n;
    for (int budget = 0; budget < 8192 && (n = I.port->recvFrom(from, buf, sizeof(buf))) >= 1; ++budget) {
        ++I.stats.packetsIn; I.stats.bytesIn += uint64_t(n);
        switch (buf[0]) {
        case kPing:
            if (const auto answer = pong({buf, size_t(n)}, load_)) {
                ++I.stats.pings;
                I.port->sendTo(from, answer->data(), answer->size());
            }
            break;
        case kRequest: I.onRequest({buf, size_t(n)}, from, now); break;
        case kResponse: I.onResponse({buf, size_t(n)}, from, now, fresh); break;
        case kData: I.onData({buf, size_t(n)}, from, now); break;
        default: ++I.stats.badPackets; break;
        }
    }
    return fresh;
}

void sendBattlePing(DatagramPort& port, const Address& server, uint64_t nowMs) {
    const auto p = ping(nowMs);
    port.sendTo(server, p.data(), p.size());
}

bool readBattlePong(const uint8_t* d, size_t n, uint64_t nowMs, uint32_t& rttMs, uint8_t& load) {
    const auto late = answered({d, n}, nowMs);
    if (!late) return false;
    rttMs = *late; load = d[9];
    return true;
}

// ---------------------------------------------------------------- real UDP
namespace {
class UdpPort final : public DatagramPort {
public:
    bool open(uint16_t port, int family, bool loopbackOnly) { return sock_.open(port, family, loopbackOnly); }
    bool sendTo(const Address& to, const uint8_t* data, size_t n) override { return sock_.sendTo(to, data, n); }
    int recvFrom(Address& from, uint8_t* buf, size_t cap) override { return sock_.recvFrom(from, buf, cap); }
    uint16_t localPort() const override { return sock_.localPort(); }
private:
    UdpSocket sock_;
};
} // namespace

std::unique_ptr<DatagramPort> openUdpPort(uint16_t port, int family, bool loopbackOnly) {
    auto p = std::make_unique<UdpPort>();
    if (!p->open(port, family, loopbackOnly)) return nullptr;
    return p;
}

} // namespace nemi::net
#endif
