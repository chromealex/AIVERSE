#include "apps/place/PlaceLink.h"
#include <stdexcept>
#include "engine/net/SecureUdp.h"

namespace nemi::place {

LinkConfig linkConfig(const std::string& address, const std::optional<net::ClientTicket>& ticket, const std::string& guest, bool insecure) {
    LinkConfig c;
    c.guest = guest;
    std::string addr = address.empty() && ticket ? ticket->server : address;
    if (addr.empty()) throw std::runtime_error("no server address (--connect, or a ticket issued with --server)");
    if (addr.rfind("ws://", 0) == 0 || addr.rfind("wss://", 0) == 0) {
        c.gate = true;
        c.ticket = ticket;
        c.dial = [addr] { return net::connectWebSocket(addr); };
        return c;
    }
    if (addr.rfind("udp://", 0) == 0) addr = addr.substr(6);
    if (insecure) {
        c.gate = true;
        c.ticket = ticket;
        c.dial = [addr] { return net::connectTo("udp://" + addr); };
        return c;
    }
    if (!ticket) throw std::runtime_error("encrypted UDP needs a ticket (--ticket / --ticket-file); for a keyless dev server (serve --insecure) pass --insecure");
    net::ClientTicket t = *ticket;
    t.server = addr;
    c.dial = [t] { return net::connectSecure(t); };
    return c;
}

const char* linkStatusKey(LinkStatus s) {
    switch (s) {
    case LinkStatus::Connecting: return "place.link.connecting";
    case LinkStatus::Playing: return "place.link.playing";
    case LinkStatus::Unstable: return "place.link.unstable";
    case LinkStatus::Reconnecting: return "place.link.reconnecting";
    case LinkStatus::Suspended: return "place.link.suspended";
    case LinkStatus::Rejected: return "place.link.rejected";
    case LinkStatus::Replaced: return "place.link.replaced";
    }
    return "place.link.connecting";
}

PlaceLink::PlaceLink(LinkConfig config)
    : config_(std::move(config)), trip_(fledge::place::tripStart(config_.seed)),
      patience_{config_.unstableMs, config_.staleMs, config_.attemptTimeoutMs, config_.backoffMs, config_.backoffMaxMs, config_.resumeReconnectMs} {}
PlaceLink::~PlaceLink() = default;

void PlaceLink::hook() {
    // Chain the place notices in front of PlaceClient's own message handler.
    auto& r = client_->replica();
    auto previous = r.onMessage;
    r.onMessage = [this, previous](uint16_t channel, const net::Bytes& payload) {
        if (channel == kChannelNotice) {
            if (payload.size() == 1 && payload[0] == kNoticeReplaced) replaced_ = true;
            if (payload.size() == 1 && payload[0] == kNoticeResumed) resumed_ = true;
            return;
        }
        if (previous) previous(channel, payload);
    };
}

void PlaceLink::dialNow(uint64_t now) {
    fledge::place::tripDial(trip_, now);
    replaced_ = resumed_ = false;
    auto conn = config_.dial ? config_.dial() : nullptr;
    if (!conn) { lost(now, status()); return; }
    conn_ = conn.get();
    if (config_.gate) gate_ = std::make_unique<GateClient>(std::move(conn), config_.ticket, config_.guest);
    else { client_ = std::make_unique<PlaceClient>(std::move(conn), config_.client); hook(); }
}

void PlaceLink::lost(uint64_t now, LinkStatus next) {
    if (client_ && trip_.was) {   // keep the last world for drawing; the connection goes now
        if (conn_) conn_->close();
        client_->forgetPrivateState();
        stale_ = std::move(client_);
    }
    client_.reset();   // closes the connection
    gate_.reset();
    conn_ = nullptr;
    fledge::place::tripLost(trip_, patience_, now, int(next));
}

void PlaceLink::drop(uint64_t now) {
    if (over()) return;
    trip_.backoff = 0;
    lost(now, waiting());
}

void PlaceLink::pump(uint64_t now) {
    if (over() || trip_.suspendedAt) return;
    if (!gate_ && !client_) {
        if (now < trip_.retryAt) return;
        dialNow(now);
    }
    if (gate_) {
        auto st = gate_->poll(now);
        if (st == GateClient::State::Admitted) {
            client_ = std::make_unique<PlaceClient>(gate_->take(), config_.client);
            gate_.reset();
            hook();
        } else if (st == GateClient::State::Rejected) {
            reject_ = gate_->reason();
            lost(now, gateRejectFinal(reject_) ? LinkStatus::Rejected : waiting());
            return;
        } else if (now - trip_.attemptAt > config_.attemptTimeoutMs) {
            lost(now, waiting());
            return;
        }
    }
    if (!client_) return;
    if (replaced_) { lost(now, LinkStatus::Replaced); return; }
    switch (fledge::place::tripLook(trip_, patience_, {client_->replica().stats().snapshots, client_->stats().rttMs, client_->ready(),
                                                       client_->connected(), client_->replica().slot() != 0}, now)) {
    case fledge::place::Look::Began: stale_.reset(); break;
    case fledge::place::Look::Lost: lost(now, waiting()); break;
    case fledge::place::Look::GoOn: break;
    }
}

void PlaceLink::poll(uint64_t now) {
    pump(now);
    if (client_ && !trip_.suspendedAt) client_->poll(now);
}

void PlaceLink::update(uint64_t now, const Input& input) {
    pump(now);
    if (client_ && !trip_.suspendedAt) client_->update(now, input);
    if (config_.afterUpdate) config_.afterUpdate(*this,now);
}

void PlaceLink::suspend(uint64_t now) { fledge::place::tripSuspend(trip_, now); }

void PlaceLink::resume(uint64_t now) {
    if (!fledge::place::tripResume(trip_, patience_, now)) return;
    // The OS has probably killed the socket or the NAT mapping: do not wait for the stale timeout.
    lost(now, status());
    trip_.retryAt = now;
}

uint32_t PlaceLink::bestPingMs() const { return fledge::place::tripPing(trip_); }
}
