// Connections over UDP, open (Udp.h) and encrypted (SecureUdp.h). What they say and when is Fledge (engine/fledge/net_end.fdg for one
// end, net_door.fdg for a server that lets clients in); here are the sockets, the addresses and the random bytes.
#ifndef __EMSCRIPTEN__
#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <map>
#include <utility>
#include "engine/core/Random.h"
#include "engine/fledge/HeldObject.h"
#include "engine/fledge/NetSecure.h"
#include "engine/net/SecureUdp.h"
#include "engine/net/Udp.h"

namespace nemi::net {
namespace {
using namespace fledge::detail;
using fledge::HeldObject;

constexpr EndTimes kPlainTimes{10000, 250, 10000};
EndTimes timesOf(const SecureLinkConfig& c) { return {c.connectTimeoutMs, c.retryMs, c.silenceTimeoutMs}; }

UdpTestFaults g_faults;
Random g_faultRng;

constexpr size_t kAddress = 132;   // ADDRESS in net_door.fdg
static_assert(offsetof(Address, len) == 128);

// The locks of net_end.fdg: key, nonce, open bytes and how many.
struct Lock {
    Key key;
    Nonce nonce;
    uint8_t open[13], size;
};
static_assert(sizeof(Lock) == 70);

// What the asks of both have in common; `key` is a lock or a key.
void hide(void* data, void* key, int64_t n) {
    const auto& l = *static_cast<const Lock*>(key);
    aeadSealHere(l.key, l.nonce, l.open, l.size, static_cast<uint8_t*>(data), size_t(n));
}
bool show(void* data, void* key, int64_t n) {
    const auto& l = *static_cast<const Lock*>(key);
    return aeadOpenHere(l.key, l.nonce, l.open, l.size, static_cast<uint8_t*>(data), size_t(n));
}
void hash(void* data, void* key, int64_t n) {
    auto h = keyedHash(*static_cast<const Key*>(key), static_cast<const uint8_t*>(data), size_t(n), 32);
    std::memcpy(data, h.data(), 32);
    wipe(h.data(), h.size());
}

struct Door;

struct EndSetup {
    EndKind kind;
    DatagramPort* port;
    Address address;
    uint32_t token = 0;
    uint64_t now = 0;
    uint32_t repeatMs = 0;
    EndTimes times = kPlainTimes;
    std::span<const uint8_t> secrets = {}, ticket = {};
};

class End final : public Conn {
public:
    End(const EndSetup& s, uint32_t id, std::string name, Door* door = nullptr, std::unique_ptr<DatagramPort> own = {})
        : own_(std::move(own)), port_(s.port), address_(s.address), name_(std::move(name)), door_(door), id_(id),
          plain_(s.kind == EndKind_CLIENT || s.kind == EndKind_PEER), object_(8192, [&] {
              const auto ask = [](void* self, EndAsk what, void* p, void* q, int64_t n) {
                  const InMemory outside(nullptr);
                  return static_cast<End*>(self)->ask(what, p, q, n);
              };
              return nemi_fdg_net_end({ask, this}, s.kind, s.token, int64_t(s.now), s.repeatMs, s.times, items(s.secrets), items(s.ticket), facts_, facts_ + 5);
          }) {}
    ~End() override;

    void send(const Bytes& m) override { if (m.size() <= kMaxMessageSize) object_.call(EndOp_SAY, int64_t(m.size()), 0, at(m)); }
    void sendLatest(const Bytes& m) override { if (m.size() <= kMaxMessageSize) object_.call(EndOp_NEWS, int64_t(m.size()), 0, at(m)); }
    bool recv(Bytes& m) override { return take(EndOp_TAKE, facts_[0] != 0, facts_[1], m); }
    bool sendDatagram(const Bytes& d) override { return port_ && object_.call(EndOp_DATAGRAM, int64_t(d.size()), 0, at(d)) != 0; }
    bool recvDatagram(Bytes& d) override { return take(EndOp_PICK, facts_[6] != 0, facts_[6], d); }
    void update(uint64_t now) override { if (port_) object_.call(EndOp_UPDATE, int64_t(now), 0, nullptr); }
    void close() override { object_.call(EndOp_CLOSE, 0, 0, nullptr); }
    ConnState state() const override { return ConnState(facts_[5]); }
    uint32_t rttMs() const override { return uint32_t(facts_[2]); }
    std::string describe() const override { return (plain_ ? "udp " : "secure udp ") + address_.str() + name_; }

    int64_t arrive(void* packet, int64_t n, uint64_t now) { return object_.call(EndOp_ARRIVE, n, int64_t(now), packet); }
    void shut() { object_.call(EndOp_SHUT, 0, 0, nullptr); }
    void doorIsGone() { door_ = nullptr; port_ = nullptr; }
    Address& address() { return address_; }

private:
    static void* at(const Bytes& b) { return const_cast<uint8_t*>(b.data()); }
    bool take(EndOp op, bool any, int32_t size, Bytes& out) {
        if (!any) return false;
        out.resize(size_t(size));
        object_.call(op, 0, 0, out.data());
        return true;
    }
    int64_t ask(EndAsk what, void* p, void* q, int64_t n);

    std::unique_ptr<DatagramPort> own_;
    DatagramPort* port_;
    Address address_;
    std::string name_;
    Door* door_;
    uint32_t id_;   // of the door
    bool plain_;
    int32_t facts_[7] = {};   // READY, SIZE, ROUND, UNANSWERED and FAILED in net_channel.fdg, STATE and PICKS in net_end.fdg
    HeldObject<fl_fn_EndOp_long_long_ptr__long> object_;
};

// A server. The ends that it let in belong to others.
struct Door {
    std::unique_ptr<DatagramPort> port;
    std::map<uint32_t, End*> ends;
    std::vector<std::unique_ptr<Conn>> plain;
    std::vector<SecureAccepted> safe;
    SecureServerConfig cfg;
    SecureStats stats;
    uint64_t now = 0;
    HeldObject<fl_fn_DoorOp_long_long__long> object;

    explicit Door(bool encrypted, SecureServerConfig config = {}) : cfg(std::move(config)), object(65536, [&] {
        const auto ask = [](void* self, DoorAsk what, int64_t x, void* p, void* q, int64_t n) {
            const InMemory outside(nullptr);
            return static_cast<Door*>(self)->ask(what, x, p, q, n);
        };
        return nemi_fdg_net_door({ask, this}, encrypted, int32_t(std::min(cfg.maxSessions, 0x7fffffffu)), fledge::sameLayout<fl_arr_DoorCounts>(stats));
    }) {}
    ~Door() { for (auto& [id, end] : ends) end->doorIsGone(); }

    void poll(uint64_t time, uint8_t load) {
        now = time;
        if (port) object.call(DoorOp_POLL, int64_t(now), load);
    }
    End* find(int64_t id) const { const auto it = ends.find(uint32_t(id)); return it == ends.end() ? nullptr : it->second; }
    int64_t ask(DoorAsk what, int64_t x, void* p, void* q, int64_t n);
    void come(uint32_t id, uint32_t token, const Address& from, const uint8_t* secrets);
    bool admit(const uint8_t* sealed, size_t n, void* seat);
};

End::~End() {
    close();
    if (!door_) return;
    door_->ends.erase(id_);
    door_->object.call(DoorOp_GONE, id_, 0);
}

int64_t End::ask(EndAsk what, void* p, void* q, int64_t n) {
    switch (what) {
    case EndAsk_SEND:
        if (!port_ || (plain_ && g_faults.dropPercent && g_faultRng.below(100) < g_faults.dropPercent)) return 0;
        port_->sendTo(address_, static_cast<const uint8_t*>(p), size_t(n));
        if (door_) { ++door_->stats.packetsOut; door_->stats.bytesOut += uint64_t(n); }
        return 1;
    case EndAsk_NEXT:
        for (Address from;;) {
            const int size = port_->recvFrom(from, static_cast<uint8_t*>(p), size_t(n));
            if (size < 0 || from == address_) return size;
        }
    case EndAsk_LOCK: hide(p, q, n); return 1;
    case EndAsk_OPEN: return show(p, q, n);
    case EndAsk_HASH: hash(p, q, n); return 1;
    default: return 0;
    }
}

// What a sealed ticket says, as net_door.fdg keeps it until the player comes.
struct Seat {
    uint64_t match, expires, build;
    Key c2s, s2c;
    uint8_t slot, size;
    char name[70];
};
static_assert(sizeof(Seat) == 160);

bool Door::admit(const uint8_t* sealed, size_t n, void* to) {
    auto c = openTicket(cfg.serverKey, Bytes(sealed, sealed + n), cfg.clock());
    if (!c || (cfg.admit && !cfg.admit(*c))) return false;
    Seat s{c->matchId, c->expiresAtMs, c->compatHash, c->c2s, c->s2c, c->slot, uint8_t(c->playerId.size()), {}};
    std::copy(c->playerId.begin(), c->playerId.end(), s.name);
    std::memcpy(to, &s, sizeof(s));
    wipe(&s, sizeof(s));
    wipe(c->c2s.data(), 32);
    wipe(c->s2c.data(), 32);
    return true;
}

void Door::come(uint32_t id, uint32_t token, const Address& from, const uint8_t* secrets) {
    constexpr size_t kSecrets = 88;
    EndSetup setup{EndKind_PEER, port.get(), from, token, now};
    TicketClaims claims;   // without the keys: the game never needs them
    if (secrets) {
        Seat s;
        std::memcpy(&s, secrets + kSecrets, sizeof(s));
        claims.matchId = s.match;
        claims.expiresAtMs = s.expires;
        claims.compatHash = s.build;
        claims.slot = s.slot;
        claims.playerId.assign(s.name, s.size);
        wipe(&s, sizeof(s));
        setup.kind = EndKind_SAFE_PEER;
        setup.token = id;
        setup.repeatMs = cfg.link.redundancyMs;
        setup.times = timesOf(cfg.link);
        setup.secrets = {secrets, kSecrets};
    }
    auto end = std::make_unique<End>(setup, id, secrets ? " player " + claims.playerId : "", this);
    ends[id] = end.get();
    if (secrets) safe.push_back({std::move(end), std::move(claims)});
    else plain.push_back(std::move(end));
}

int64_t Door::ask(DoorAsk what, int64_t x, void* p, void* q, int64_t n) {
    auto* const bytes = static_cast<uint8_t*>(p);
    const auto address = [&] { Address a; std::memcpy(static_cast<void*>(&a), q, kAddress); return a; };
    switch (what) {
    case DoorAsk_NEXT: {
        Address from;
        const int size = port->recvFrom(from, bytes, size_t(n));
        std::memcpy(q, &from, kAddress);
        return size;
    }
    case DoorAsk_SEND: port->sendTo(address(), bytes, size_t(n)); return 1;
    case DoorAsk_ARRIVE: {
        End* const end = find(x);
        if (!end) return 0;
        const auto news = end->arrive(p, n, now);
        if (news == 2)   // NEWEST in net_end.fdg: another network, or a new number at the router
            if (const Address from = address(); !(from == end->address())) { end->address() = from; ++stats.migrations; }
        return news;
    }
    case DoorAsk_SHUT: if (End* const end = find(x)) end->shut(); return 0;
    case DoorAsk_COME: come(uint32_t(x), uint32_t(x >> 32), address(), p == q ? nullptr : bytes); return 0;
    case DoorAsk_ADMIT: return admit(bytes, size_t(n), q);
    case DoorAsk_NAME: {
        const auto id = keyedHash(cfg.serverKey, bytes, size_t(n), 16);
        std::memcpy(q, id.data(), 16);
        return 1;
    }
    case DoorAsk_RANDOM: secureRandom(p, size_t(n)); return 1;
    case DoorAsk_LOCK: hide(p, q, n); return 1;
    case DoorAsk_OPEN: return show(p, q, n);
    case DoorAsk_HASH: hash(p, q, n); return 1;
    default: return 0;
    }
}
} // namespace

void setUdpTestFaults(UdpTestFaults f) { g_faults = f; g_faultRng.reseed(f.seed); }

std::unique_ptr<Conn> connectUdp(const std::string& host, uint16_t port) {
    Address server;
    if (!Address::resolve(host, port, server)) return nullptr;
    uint32_t token = 0;
    while (!token) secureRandom(&token, sizeof(token));
    auto socket = openUdpPort(0, server.family());
    DatagramPort* const way = socket.get();
    auto end = std::make_unique<End>(EndSetup{EndKind_CLIENT, way, server, token}, 0, "", nullptr, std::move(socket));
    if (!way) end->shut();
    return end;
}

std::unique_ptr<Conn> connectSecure(std::unique_ptr<DatagramPort> port, const Address& server, const ClientTicket& ticket, SecureLinkConfig cfg) {
    DatagramPort* const way = port.get();
    uint8_t keys[64];
    std::copy(ticket.claims.c2s.begin(), ticket.claims.c2s.end(), keys);
    std::copy(ticket.claims.s2c.begin(), ticket.claims.s2c.end(), keys + 32);
    auto end = std::make_unique<End>(EndSetup{EndKind_SAFE_CLIENT, way, server, 0, 0, cfg.redundancyMs, timesOf(cfg), keys, ticket.sealed}, 0, "", nullptr, std::move(port));
    wipe(keys, sizeof(keys));
    if (!way) end->shut();
    return end;
}

std::unique_ptr<Conn> connectSecure(const ClientTicket& ticket, SecureLinkConfig cfg) {
    const auto colon = ticket.server.rfind(':');
    if (colon == std::string::npos) return nullptr;
    std::string host = ticket.server.substr(0, colon);
    if (host.size() > 2 && host.front() == '[' && host.back() == ']') host = host.substr(1, host.size() - 2);
    const int port = std::atoi(ticket.server.c_str() + colon + 1);
    Address server;
    if (port <= 0 || port > 65535 || !Address::resolve(host, uint16_t(port), server)) return nullptr;
    auto socket = openUdpPort(0, server.family());
    return socket ? connectSecure(std::move(socket), server, ticket, cfg) : nullptr;
}

struct UdpListener::Impl : Door {
    Impl() : Door(false) {}
};
UdpListener::UdpListener() : impl_(std::make_unique<Impl>()) {}
UdpListener::~UdpListener() = default;
bool UdpListener::open(uint16_t port, bool loopbackOnly) { return (impl_->port = openUdpPort(port, 0, loopbackOnly)) != nullptr; }
uint16_t UdpListener::port() const { return impl_->port ? impl_->port->localPort() : 0; }
std::vector<std::unique_ptr<Conn>> UdpListener::poll(uint64_t now) {
    impl_->poll(now, 0);
    return std::exchange(impl_->plain, {});
}

struct SecureListener::Impl : Door {
    explicit Impl(SecureServerConfig cfg) : Door(true, std::move(cfg)) {}
};
SecureListener::SecureListener(SecureServerConfig cfg) : impl_(std::make_unique<Impl>(std::move(cfg))) {}
SecureListener::~SecureListener() = default;
bool SecureListener::open(uint16_t port, bool loopbackOnly) {
    auto opened = openUdpPort(port, 0, loopbackOnly);
    if (!opened) return false;
    impl_->port = std::move(opened);
    return true;
}
void SecureListener::attach(std::unique_ptr<DatagramPort> port) { impl_->port = std::move(port); }
uint16_t SecureListener::port() const { return impl_->port ? impl_->port->localPort() : 0; }
const SecureStats& SecureListener::stats() const { return impl_->stats; }
size_t SecureListener::sessions() const {
    return size_t(std::ranges::count_if(impl_->ends, [](const auto& e) { return e.second->state() != ConnState::Closed; }));
}
std::vector<SecureAccepted> SecureListener::poll(uint64_t now) {
    impl_->poll(now, load_);
    return std::exchange(impl_->safe, {});
}

void sendBattlePing(DatagramPort& port, const Address& server, uint64_t nowMs) {
    const auto p = fledge::net::ping(nowMs);
    port.sendTo(server, p.data(), p.size());
}

bool readBattlePong(const uint8_t* d, size_t n, uint64_t nowMs, uint32_t& rttMs, uint8_t& load) {
    const auto late = fledge::net::answered({d, n}, nowMs);
    if (!late) return false;
    rttMs = *late;
    load = d[9];
    return true;
}

namespace {
class UdpPort final : public DatagramPort {
public:
    bool open(uint16_t port, int family, bool loopbackOnly) { return socket_.open(port, family, loopbackOnly); }
    bool sendTo(const Address& to, const uint8_t* data, size_t n) override { return socket_.sendTo(to, data, n); }
    int recvFrom(Address& from, uint8_t* buf, size_t cap) override { return socket_.recvFrom(from, buf, cap); }
    uint16_t localPort() const override { return socket_.localPort(); }

private:
    UdpSocket socket_;
};
} // namespace

std::unique_ptr<DatagramPort> openUdpPort(uint16_t port, int family, bool loopbackOnly) {
    auto p = std::make_unique<UdpPort>();
    if (!p->open(port, family, loopbackOnly)) return nullptr;
    return p;
}

} // namespace nemi::net
#endif
