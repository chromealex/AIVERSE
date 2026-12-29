// The C++ side of engine/fledge/collab_relay.fdg, and of the relay in collab_host.fdg: it moves their bytes.
#include "engine/collab/Relay.h"
#include <algorithm>
#include "engine/collab/fledge/Held.h"
#include "engine/net/WebSocket.h"

namespace nemi::collab {
namespace {
std::string bytes(const net::Bytes& m) { return {m.begin(), m.end()}; }
net::Bytes bytes(const std::string& m) { return {m.begin(), m.end()}; }
} // namespace

bool validRoom(const std::string& room) { return nemi_fdg_collab_is_room(given(room)); }

bool parseRelayAddress(const std::string& address, std::string& wsUrl, std::string& room) {
    const fledge::detail::ThreadMemory memory;
    const std::string both = fledge::detail::text(nemi_fdg_collab_relay_address(given(address)));
    const size_t gap = both.rfind(' ');
    if (gap == std::string::npos) return false;
    wsUrl = both.substr(0, gap);
    room = both.substr(gap + 1);
    return true;
}

std::string newRoomId() {
    const auto k = net::randomKey();
    return net::toHexString(k.data(), 16);
}

// ---------------------------------------------------------------- relay server

struct RelayServer::State {
    struct Said { RelaySay what; int who, n; std::string text; };
    using Function = decltype(nemi_fdg_collab_relay(0, 0, 0, 0, {}, {}));
    explicit State(const RelayLimits& l)
        : held([this, l](const std::string& saved) {
              const auto say = [](void* to, RelaySay what, int32_t who, int32_t n, fl_str text) {
                  static_cast<State*>(to)->said.push_back({what, who, n, fledge::detail::text(text)});
              };
              return nemi_fdg_collab_relay(int32_t(l.maxRooms), int32_t(l.maxChannelsPerRoom), int32_t(l.maxMessageBytes), int64_t(l.helloTimeoutMs), given(saved), {say, this});
          }) {}
    void change(RelayDo what, int who, uint64_t now, std::string_view text = {}) {
        held.change(what, int32_t(who), int64_t(now), given(text));
        if (!ask(RelayDo_IS_LARGE)) return;
        ask(RelayDo_SAVE);
        const std::string saved = std::move(said.back().text);
        said.pop_back();
        held.renew(saved);
    }
    size_t ask(RelayDo what) const { return size_t(held.ask(what, 0, int64_t(0), given({}))); }

    std::vector<Said> said;
    Held<Function> held;
};

RelayServer::RelayServer(RelayLimits limits) : state_(std::make_unique<State>(limits)) {}
RelayServer::~RelayServer() = default;

bool RelayServer::listen(uint16_t port, bool loopbackOnly) {
    auto l = std::make_unique<net::WsListener>();
    if (!l->open(port, loopbackOnly)) return false;
    listener_ = std::move(l);
    return true;
}
uint16_t RelayServer::port() const { return listener_ ? listener_->port() : 0; }
size_t RelayServer::rooms() const { return state_->ask(RelayDo_ROOMS); }
size_t RelayServer::channels() const { return state_->ask(RelayDo_CHANNELS); }
size_t RelayServer::refused() const { return state_->ask(RelayDo_REFUSED); }

void RelayServer::addConn(std::unique_ptr<net::Conn> conn) {
    if (!conn) return;
    visitors_.push_back({nextId_++, std::move(conn)});
    state_->change(RelayDo_ARRIVED, visitors_.back().id, 0);
}

void RelayServer::deliver(const net::Bytes& heard) {
    for (const auto& s : std::exchange(state_->said, {})) {
        const auto to = std::find_if(visitors_.begin(), visitors_.end(), [&](const Visitor& v) { return v.id == s.who; });
        if (to == visitors_.end() || to->closed) continue;
        if (s.what == RelaySay_CLOSE) {
            to->conn->close();
            to->closed = true;
        } else if (s.what == RelaySay_SEND) {
            to->conn->send(bytes(s.text));
        } else if (s.what == RelaySay_PASS) {
            to->conn->send(net::Bytes(heard.begin() + s.n, heard.end()));
        } else {
            net::Bytes m;
            m.reserve(heard.size() + 5);
            m.push_back('D');
            for (int shift = 24; shift >= 0; shift -= 8) m.push_back(uint8_t(uint32_t(s.n) >> shift));
            m.insert(m.end(), heard.begin(), heard.end());
            to->conn->send(m);
        }
    }
}

void RelayServer::poll(uint64_t now) {
    if (listener_)
        for (auto& c : listener_->poll(now)) addConn(std::move(c));
    for (size_t i = 0; i < visitors_.size(); ++i) {
        visitors_[i].conn->update(now);
        net::Bytes msg;
        while (!visitors_[i].closed && visitors_[i].conn->recv(msg)) {
            state_->change(RelayDo_HEAR, visitors_[i].id, now, {reinterpret_cast<const char*>(msg.data()), msg.size()});
            deliver(msg);
        }
        if (!visitors_[i].closed && visitors_[i].conn->state() == net::ConnState::Closed) {
            visitors_[i].closed = true;
            state_->change(RelayDo_GONE, visitors_[i].id, now);
            deliver({});
        }
    }
    state_->change(RelayDo_TICK, 0, now);
    deliver({});
    for (Visitor& v : visitors_) v.conn->update(now);   // also sends the last words to those who are closed
    std::erase_if(visitors_, [](const Visitor& v) { return v.closed; });
}

// ---------------------------------------------------------------- host side

RelayHost::RelayHost(HostServer& server, std::string wsUrl, std::string room, Connect connect)
    : server_(server), url_(std::move(wsUrl)), room_(std::move(room)), connect_(std::move(connect)) {
    if (!connect_) connect_ = [](const std::string& a) { return net::connectTo(a); };
    server_.relay_ = [this](const std::string& m, bool close) {
        if (!conn_) return;
        if (!close) {
            conn_->send(bytes(m));
            return;
        }
        conn_->close();
        conn_.reset();
    };
}

RelayHost::~RelayHost() {
    if (conn_) lost(0, "");
    server_.relay_ = nullptr;
}

bool RelayHost::registered() const { return server_.host_.state_->look(HostDo_STATE, server_.host_.state_->facts).getBool("registered"); }
std::string RelayHost::error() const { return server_.host_.state_->look(HostDo_STATE, server_.host_.state_->facts).getStr("relayError"); }
size_t RelayHost::reconnects() const { return size_t(server_.host_.state_->look(HostDo_STATE, server_.host_.state_->facts).getInt("relayLost")); }

void RelayHost::lost(uint64_t now, const std::string& why) {
    if (conn_) conn_->close();
    conn_.reset();
    server_.host_.state_->change(HostDo_RELAY_GONE, 0, now, why);
    server_.send();
}

void RelayHost::poll(uint64_t now) {
    auto& host = *server_.host_.state_;
    if (!conn_) {
        if (!host.held.ask(HostDo_RELAY_WANTED, 0, int64_t(now), given({}))) return;
        conn_ = connect_(url_);
        if (!conn_) {
            lost(now, "cannot reach the relay");
            return;
        }
        host.change(HostDo_RELAY_OPEN, 0, now, room_);
        server_.send();
    }
    conn_->update(now);
    net::Bytes msg;
    while (conn_ && conn_->recv(msg)) {
        host.change(HostDo_RELAY_HEAR, 0, now, bytes(msg));
        server_.send();
    }
    if (!conn_) return;
    conn_->update(now);
    if (conn_->state() == net::ConnState::Closed) lost(now, registered() ? "relay connection lost" : "cannot reach the relay");
}

std::unique_ptr<net::Conn> connectViaRelay(const std::string& address, const ParticipantLink::Connect& dial) {
    std::string url, room;
    if (!parseRelayAddress(address, url, room)) return nullptr;
    auto conn = dial ? dial(url) : net::connectTo(url);
    if (!conn) return nullptr;
    const fledge::detail::ThreadMemory memory;
    conn->send(bytes(fledge::detail::text(nemi_fdg_collab_relay_hello(given("join"), given(room)))));
    return conn;
}

} // namespace nemi::collab
