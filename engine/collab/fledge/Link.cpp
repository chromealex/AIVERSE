// The C++ side of the connections in engine/fledge/collab_host.fdg and collab_guest.fdg: it moves their bytes.
#include "engine/collab/Link.h"
#include <algorithm>
#include "engine/collab/fledge/Held.h"
#include "engine/net/WebSocket.h"

namespace nemi::collab {

namespace {
const std::string kPrefix = "aiverse-collab:1:";
std::string bytes(const net::Key& key) { return {key.begin(), key.end()}; }
std::string bytes(const net::Bytes& m) { return {m.begin(), m.end()}; }
net::Bytes bytes(const std::string& m) { return {m.begin(), m.end()}; }
} // namespace

std::string Invite::text() const { return kPrefix + address + "#" + net::toHexString(key.data(), key.size()); }

bool Invite::parse(const std::string& text, Invite& out) {
    const size_t hash = text.rfind('#');
    if (text.rfind(kPrefix, 0) != 0 || hash == std::string::npos || hash <= kPrefix.size() || text.size() - hash - 1 != 64) return false;
    const auto key = net::keyFromHex(text.substr(hash + 1));
    if (!key || net::isZero(*key)) return false;
    out.address = text.substr(kPrefix.size(), hash - kPrefix.size());
    out.key = *key;
    return true;
}

Invite Invite::create(const std::string& address) { return {address, net::randomKey()}; }

net::Bytes sealFrame(const net::Key& key, const std::string& extra, char more, const std::string& part) {
    net::Nonce once;
    net::secureRandom(once.data(), once.size());
    const std::string k = bytes(key);
    const fledge::detail::ThreadMemory memory;
    return bytes(fledge::detail::text(nemi_fdg_collab_seal(given(k), given(extra), items(std::span(once)), more, given(part))));
}

bool openFrame(const net::Key& key, const std::string& extra, const net::Bytes& sealed, char& more, std::string& part) {
    const std::string k = bytes(key), m = bytes(sealed);
    const fledge::detail::ThreadMemory memory;
    const std::string plain = fledge::detail::text(nemi_fdg_collab_open(given(k), given(extra), given(m)));
    if (plain.empty()) return false;
    more = plain[0];
    part = plain.substr(1);
    return true;
}

// ---------------------------------------------------------------- host

HostServer::HostServer(const Json& document, const net::Key& key, Limits limits) : host_(document, bytes(key), limits) {}
HostServer::~HostServer() = default;

bool HostServer::listen(uint16_t port, bool loopbackOnly) {
#ifndef __EMSCRIPTEN__
    listener_ = std::make_unique<net::WsListener>();
    if (!listener_->open(port, loopbackOnly)) { listener_.reset(); return false; }
    return true;
#else
    (void)port; (void)loopbackOnly;
    return false;
#endif
}

uint16_t HostServer::port() const {
#ifndef __EMSCRIPTEN__
    return listener_ ? listener_->port() : 0;
#else
    return 0;
#endif
}

size_t HostServer::connections() const { return size_t(host_.state_->look(HostDo_STATE, host_.state_->facts).getInt("links")); }
size_t HostServer::refused() const { return size_t(host_.state_->look(HostDo_STATE, host_.state_->facts).getInt("refused")); }

void HostServer::addConn(std::unique_ptr<net::Conn> conn) {
    if (!conn) return;
    links_.push_back({nextId_++, std::move(conn)});
    host_.state_->change(HostDo_CONNECT, links_.back().id);
    send();
}

void HostServer::send() {
    for (const auto& s : host_.state_->take(host_)) {
        if (s.what == HostSay_RELAY_SEND || s.what == HostSay_RELAY_CLOSE) {
            if (relay_) relay_(s.text, s.what == HostSay_RELAY_CLOSE);
            continue;
        }
        for (Link& l : links_) {
            if (l.id != s.who || !l.conn) continue;
            if (s.what == HostSay_SEND) l.conn->send(bytes(s.text));
            else {
                l.conn->close();
                l.conn.reset();
            }
        }
    }
}

void HostServer::poll(uint64_t now) {
#ifndef __EMSCRIPTEN__
    if (listener_)
        for (auto& c : listener_->poll(now)) addConn(std::move(c));
#endif
    for (size_t i = 0; i < links_.size(); ++i) {
        if (!links_[i].conn) continue;
        links_[i].conn->update(now);
        net::Bytes msg;
        while (links_[i].conn && links_[i].conn->recv(msg)) {
            host_.state_->change(HostDo_HEAR, links_[i].id, now, bytes(msg));
            send();
        }
        if (links_[i].conn && links_[i].conn->state() == net::ConnState::Closed) {
            links_[i].conn.reset();
            host_.state_->change(HostDo_GONE, links_[i].id);
            send();
        }
    }
    for (Link& l : links_)
        if (l.conn) l.conn->update(now);   // flush what this poll queued
    std::erase_if(links_, [](const Link& l) { return !l.conn; });
}

// ---------------------------------------------------------------- participant

ParticipantLink::ParticipantLink(Client& client, Invite invite, Connect connect)
    : client_(client), invite_(std::move(invite)), connect_(std::move(connect)) {
    if (!connect_) connect_ = [](const std::string& address) { return net::connectTo(address); };
}

ParticipantLink::State ParticipantLink::state() const {
    const std::string at = client_.state_->look(GuestDo_STATE, client_.state_->facts).getStr("link");
    return at == "joined" ? State::Joined : at == "connecting" ? State::Connecting : State::Offline;
}
size_t ParticipantLink::reconnects() const { return size_t(client_.state_->look(GuestDo_STATE, client_.state_->facts).getInt("reconnects")); }

void ParticipantLink::deliver() {
    for (const auto& s : client_.state_->take()) {
        if (!conn_) return;
        if (s.what == GuestSay_SEND) conn_->send(bytes(s.text));
        else if (s.what == GuestSay_CLOSE) {
            conn_->close();
            conn_.reset();
        }
    }
}

void ParticipantLink::send(const std::string& line) {
    if (line.empty() || !conn_) return;
    client_.state_->change(GuestDo_SEND_LINE, 0, line);
    deliver();
}

void ParticipantLink::disconnect() {
    if (conn_) conn_->close();
    conn_.reset();
    client_.state_->change(GuestDo_STOP);
}

void ParticipantLink::poll(uint64_t now) {
    if (!conn_) {
        if (!client_.state_->held.ask(GuestDo_WANTED, int64_t(now), given({}), given({}))) return;
        conn_ = connect_(invite_.address);
        client_.state_->change(conn_ ? GuestDo_OPEN : GuestDo_LINK_LOST, now, conn_ ? bytes(invite_.key) : std::string());
        if (!conn_) return;
    }
    conn_->update(now);
    net::Bytes msg;
    while (conn_ && conn_->recv(msg)) {
        client_.state_->change(GuestDo_LINK_HEAR, now, bytes(msg));
        deliver();
    }
    if (!conn_) return;
    if (conn_->state() == net::ConnState::Closed) {
        conn_.reset();
        client_.state_->change(GuestDo_LINK_LOST, now);
        return;
    }
    conn_->update(now);
}

} // namespace nemi::collab
