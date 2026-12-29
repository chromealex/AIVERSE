#include "apps/place/PlaceAdmission.h"
#include <algorithm>
#include <cstring>

namespace nemi::place {
namespace door = fledge::place;
namespace {
const char kProofLabel[] = "aiverse-place-gate-v1";

std::vector<uint8_t> proofOf(const net::Key& c2s, const std::array<uint8_t, 32>& nonce) {
    std::vector<uint8_t> msg(kProofLabel, kProofLabel + sizeof(kProofLabel) - 1);
    msg.insert(msg.end(), nonce.begin(), nonce.end());
    return net::keyedHash(c2s, msg.data(), msg.size(), 32);
}

}

net::ClientTicket placeTicket(const net::Key& key, const std::string& player, double seconds, const std::string& server) {
    net::TicketClaims c;
    c.matchId = kPlaceMatch;
    c.playerId = player;
    c.slot = 1;   // tickets need a slot; a place assigns its own
    c.expiresAtMs = net::unixMs() + uint64_t(std::max(1.0, seconds) * 1000);
    return net::issueTicket(key, c, server);
}

const char* gateRejectText(GateReject r) {
    switch (r) {
    case GateReject::None: return "none";
    case GateReject::BadTicket: return "invalid or expired ticket";
    case GateReject::NeedTicket: return "the server needs a ticket";
    case GateReject::WrongPlace: return "ticket for another server";
    case GateReject::RateLimited: return "too many connection attempts";
    case GateReject::BadHello: return "malformed hello";
    case GateReject::Timeout: return "hello timeout";
    }
    return "unknown";
}

bool RateLimiter::allow(const std::string& key, uint64_t now) {
    if (now - lastSweep_ > 60000 || buckets_.size() > 8192) {   // forget idle sources (their bucket is full again)
        lastSweep_ = now;
        std::erase_if(buckets_, [&](const auto& b) { return door::full(b.second, rate_, burst_, now); });
    }
    return door::may(buckets_.try_emplace(key, door::Bucket{burst_, now}).first->second, rate_, burst_, now);
}

std::string sourceOf(const net::Conn& c) { return door::source(c.describe()); }

net::Bytes gateHello(const std::string& guest, const net::Bytes& sealed) { return door::hello(guest, sealed); }

PlaceGate::PlaceGate(GateConfig config) : config_(std::move(config)), limiter_(config_.hellosPerSecond, config_.helloBurst) {}

void PlaceGate::reject(Pending& p, GateReject why, uint64_t now) {
    const uint8_t reason[] = {uint8_t(why)};
    p.conn->send(door::message(door::kReject, reason));
    p.conn->update(now);
    p.closeAt = now + 1000;   // closing at once could drop the reason in flight
    switch (why) {
    case GateReject::BadTicket: case GateReject::WrongPlace: ++stats_.badTicket; break;
    case GateReject::NeedTicket: ++stats_.needTicket; break;
    case GateReject::RateLimited: ++stats_.rateLimited; break;
    case GateReject::Timeout: ++stats_.timeouts; break;
    default: ++stats_.badHello; break;
    }
}

void PlaceGate::add(std::unique_ptr<net::Conn> conn, uint64_t now) {
    if (!conn) return;
    Pending p;
    p.conn = std::move(conn);
    p.since = now;
    if (!limiter_.allow(sourceOf(*p.conn), now)) reject(p, GateReject::RateLimited, now);
    if (pending_.size() >= config_.maxPending) { pending_.front().conn->close(); pending_.pop_front(); }
    pending_.push_back(std::move(p));
}

std::vector<GateAdmitted> PlaceGate::poll(uint64_t now) {
    std::vector<GateAdmitted> out;
    for (auto& p : pending_) {
        p.conn->update(now);
        if (p.closeAt) {
            if (now >= p.closeAt || p.conn->state() == net::ConnState::Closed) { p.conn->close(); p.conn.reset(); }
            continue;
        }
        if (p.conn->state() == net::ConnState::Closed) { p.conn.reset(); continue; }
        net::Bytes m;
        if (!p.conn->recv(m)) {
            if (now - p.since > config_.timeoutMs) reject(p, GateReject::Timeout, now);
            continue;
        }
        GateAdmitted a;
        if (!p.challenged) {
            // hello: magic, version, guest name, sealed ticket part
            const door::Hello hello = door::readHello(m);
            if (!hello.good) { reject(p, GateReject::BadHello, now); continue; }
            if (!config_.key) {
                a.guest = true;
                const std::string guest = door::guestName({reinterpret_cast<const char*>(m.data()) + 5, size_t(hello.name)});
                a.player = "guest-" + (guest.empty() ? std::to_string(++guests_) : guest);
                ++stats_.guests;
            } else {
                const net::Bytes sealed(m.begin() + hello.ticket, m.end());
                if (sealed.empty()) { reject(p, GateReject::NeedTicket, now); continue; }
                auto claims = net::openTicket(*config_.key, sealed, config_.clock());
                if (!claims) { reject(p, GateReject::BadTicket, now); continue; }
                if (claims->matchId != kPlaceMatch) { reject(p, GateReject::WrongPlace, now); continue; }
                p.claims = *claims;
                p.challenged = true;
                net::secureRandom(p.nonce.data(), p.nonce.size());
                p.conn->send(door::message(door::kChallenge, p.nonce));
                continue;
            }
        } else {
            auto want = proofOf(p.claims.c2s, p.nonce);
            bool ok = door::isProof(m, want.size()) && net::equalBytes(m.data() + 3, want.data(), want.size());
            net::wipe(p.claims.c2s.data(), 32);
            net::wipe(p.claims.s2c.data(), 32);
            if (!ok) { reject(p, GateReject::BadTicket, now); continue; }
            a.player = p.claims.playerId;
        }
        net::Bytes named{uint8_t(std::min<size_t>(a.player.size(), 255))};
        named.insert(named.end(), a.player.begin(), a.player.begin() + named[0]);
        p.conn->send(door::message(door::kAdmit, named));
        a.conn = std::move(p.conn);
        ++stats_.admitted;
        out.push_back(std::move(a));
    }
    pending_.erase(std::remove_if(pending_.begin(), pending_.end(), [](const Pending& p) { return !p.conn; }), pending_.end());
    return out;
}

GateClient::GateClient(std::unique_ptr<net::Conn> conn, const std::optional<net::ClientTicket>& ticket, const std::string& guest)
    : conn_(std::move(conn)) {
    if (!conn_) { state_ = State::Rejected; reason_ = GateReject::Timeout; return; }
    if (ticket) c2s_ = ticket->claims.c2s;
    conn_->send(gateHello(guest, ticket ? ticket->sealed : net::Bytes{}));
}

GateClient::~GateClient() {
    if (c2s_) net::wipe(c2s_->data(), 32);
}

GateClient::State GateClient::poll(uint64_t now) {
    if (state_ != State::Waiting || !conn_) return state_;
    conn_->update(now);
    net::Bytes m;
    while (state_ == State::Waiting && conn_->recv(m)) {
        const door::Reply said = door::reply(m, c2s_.has_value());
        if (said.kind == door::kChallenge) {
            std::array<uint8_t, 32> nonce;
            std::memcpy(nonce.data(), m.data() + 3, 32);
            conn_->send(door::message(door::kProof, proofOf(*c2s_, nonce)));
        } else if (said.kind == door::kAdmit) {
            player_.assign(m.begin() + 4, m.end());
            state_ = State::Admitted;   // the rest of the stream is the replica's
        } else {
            reason_ = GateReject(said.reason);
            state_ = State::Rejected;
        }
    }
    if (state_ == State::Waiting && conn_->state() == net::ConnState::Closed) { state_ = State::Rejected; reason_ = GateReject::Timeout; }
    return state_;
}
}
