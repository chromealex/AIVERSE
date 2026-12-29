#include "VoiceRelayServer.h"
#ifndef __EMSCRIPTEN__
#include "VoiceWishes.h"
#include "engine/fledge/HeldObject.h"
#include <algorithm>

namespace nemi::voice {
using fledge::HeldObject;
using fledge::sameLayout;
using namespace nemi::fledge::detail;

uint64_t voiceCompatHash() {
    return net::compatibilityHash("aiverse-voice|wire:" + std::to_string(int(kVoiceWireVersion)));
}

net::ClientTicket issueVoiceTicket(const net::Key& relayKey, uint64_t room, const std::string& playerId, uint8_t team,
                                   const std::string& relayAddress, uint64_t ttlMs, uint64_t nowUnixMs) {
    net::TicketClaims c;
    c.matchId = room;
    c.playerId = playerId;
    c.slot = team ? team : 1;   // match tickets need a non-zero slot (openTicket); one team = the whole room
    c.compatHash = voiceCompatHash();
    c.expiresAtMs = nowUnixMs + ttlMs;
    return net::issueTicket(relayKey, c, relayAddress);
}

struct VoiceRelayServer::Object : HeldObject<fl_fn_RoomOp_long_long_ptr__long> {
    Object(VoiceRelayServer& server, const VoiceRelayServerConfig& c) : HeldObject(1 << 17, [&] {
        const auto ask = [](void* self, RoomAsk what, int64_t member, void* bytes, int64_t size) {
            const InMemory outside(nullptr);   // connections use Fledge too
            return static_cast<VoiceRelayServer*>(self)->ask(what, uint32_t(member), bytes, size);
        };
        const auto tell = [](void* self, int64_t id, int64_t room, int32_t team, void* name, int32_t size) {
            static_cast<Object*>(self)->members.push_back({uint32_t(id), uint64_t(room), {static_cast<const char*>(name), size_t(size)}, uint8_t(team), true});
        };
        const RelayRules rules{.radius = c.relay.proximityRadius, .rate = c.relay.maxPacketsPerSec, .burst = c.relay.burstPackets,
                               .watchers_talk = c.relay.spectatorsTalkToPlayers, .watchers_hear = c.relay.spectatorsHearPlayers};
        const auto most = [](uint32_t n) { return int32_t(std::min(n, 0x7fffffffu)); };
        return nemi_fdg_voice_rooms({ask, &server}, {tell, this}, rules, most(c.maxMembers), most(c.maxRoomSize), sameLayout<fl_arr_VoiceRoomCounts>(server.stats_),
                                    sameLayout<fl_arr_RelayTraffic>(server.voice_));
    }) {}
    // For the player who is named in a ticket.
    int64_t seat(RoomOp op, const net::TicketClaims& c, int64_t more) const { return call(op, int64_t(c.matchId), more, const_cast<char*>(c.playerId.data())); }
    std::vector<VoiceRelayMember> members;
};

VoiceRelayServer::VoiceRelayServer(VoiceRelayServerConfig cfg) : object_(std::make_unique<Object>(*this, cfg)), listener_([&] {
    net::SecureServerConfig sc;
    sc.serverKey = cfg.serverKey;
    sc.admit = [this](const net::TicketClaims& c) { return c.compatHash == voiceCompatHash() && object_->seat(RoomOp_MAY_COME, c, int64_t(c.playerId.size())) != 0; };
    sc.clock = cfg.clock;
    sc.link = cfg.link;
    sc.link.redundancyMs = 0;   // control messages are rare; voice itself is datagrams
    sc.maxSessions = cfg.maxMembers;
    return sc;
}()) {}

VoiceRelayServer::~VoiceRelayServer() = default;

bool VoiceRelayServer::open(uint16_t port, bool loopbackOnly) { return listener_.open(port, loopbackOnly); }
void VoiceRelayServer::attach(std::unique_ptr<net::DatagramPort> port) { listener_.attach(std::move(port)); }
uint16_t VoiceRelayServer::port() const { return listener_.port(); }
void VoiceRelayServer::setServerMuted(uint32_t member, bool muted) { object_->call(RoomOp_SILENT, member, muted, nullptr); }
bool VoiceRelayServer::kick(uint32_t member) { return object_->call(RoomOp_THROW_OUT, member, 0, nullptr) != 0; }

std::vector<VoiceRelayMember> VoiceRelayServer::members() const {
    object_->members.clear();
    object_->call(RoomOp_MEMBERS, 0, 0, nullptr);
    return std::move(object_->members);
}

void VoiceRelayServer::update(uint64_t nowMs) {
    for (auto& a : listener_.poll(nowMs)) {
        const auto id = object_->seat(RoomOp_COME, a.claims, int64_t(a.claims.playerId.size()) << 8 | a.claims.slot);
        auto& conn = conns_[uint32_t(id)];
        if (conn) conn->close();
        conn = std::move(a.conn);
        object_->call(RoomOp_WELCOMED, id, 0, nullptr);
    }
    object_->call(RoomOp_ROUND, int64_t(nowMs), 0, nullptr);
}

// What voice_rooms.fdg asks (RoomAsk).
int64_t VoiceRelayServer::ask(int what, uint32_t member, void* bytes, int64_t size) {
    const auto at = conns_.find(member);
    if (at == conns_.end()) return -1;
    net::Conn& conn = *at->second;
    const auto* first = static_cast<const uint8_t*>(bytes);
    switch (what) {
    case RoomAsk_TURN:
        conn.update(uint64_t(size));
        return conn.state() != net::ConnState::Closed;
    case RoomAsk_NEXT_FAST:
    case RoomAsk_NEXT:
        if (!(what == RoomAsk_NEXT ? conn.recv(message_) : conn.recvDatagram(message_))) return -1;
        std::copy_n(message_.data(), std::min(message_.size(), size_t(size)), static_cast<uint8_t*>(bytes));
        return int64_t(message_.size());
    case RoomAsk_SEND_FAST: message_.assign(first, first + size); return conn.sendDatagram(message_);
    case RoomAsk_SEND: conn.send(net::Bytes(first, first + size)); return 0;
    case RoomAsk_SHUT: conn.close(); conns_.erase(at); return 0;
    default: return 0;
    }
}

// ------------------------------------------------------------------ client
VoiceRelayClient::VoiceRelayClient(std::unique_ptr<net::Conn> conn) : conn_(std::move(conn)) {}

void VoiceRelayClient::update(uint64_t nowMs) {
    if (!conn_) return;
    conn_->update(nowMs);
    net::Bytes b;
    while (conn_->recvDatagram(b)) {
        if (in_.size() >= 256) in_.pop_front();
        in_.push_back(std::move(b));
    }
    while (conn_->recv(b)) {
        if (b.empty()) continue;
        if (net::peekType(b) == net::Msg::VoiceRelayed) {
            if (in_.size() >= 256) in_.pop_front();
            in_.emplace_back(b.begin() + 1, b.end());
        } else if (net::peekType(b) == net::Msg::VoiceControl) {
            ByteReader r(b.data() + 1, b.size() - 1);
            net::VoiceControlMsg m;
            if (net::decode(r, m) && m.op == net::VoiceOp::Welcome) localId_ = m.target;
        }
    }
}

void VoiceRelayClient::control(const net::VoiceControlMsg& m) {
    if (connected()) conn_->send(net::encode(m));
}

void VoiceRelayClient::subscribe(uint8_t channel, bool on) {
    net::VoiceControlMsg m;
    m.op = net::VoiceOp::Subscribe;
    m.target = channel;
    m.on = on ? 1 : 0;
    control(m);
}

VoiceLink VoiceRelayClient::link() {
    VoiceLink l;
    l.send = [this](const std::vector<uint8_t>& b) {
        if (!connected()) return false;
        if (conn_->sendDatagram(b)) return true;
        conn_->send(net::encodeVoiceMessage(net::Msg::Voice, b.data(), b.size()));
        return true;
    };
    l.recv = [this](std::vector<uint8_t>& b) {
        if (in_.empty()) return false;
        b = std::move(in_.front());
        in_.pop_front();
        return true;
    };
    askRelay(l, [this](const net::VoiceControlMsg& m) { control(m); });
    return l;
}

} // namespace nemi::voice
#endif
