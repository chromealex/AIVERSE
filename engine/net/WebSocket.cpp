// WebSocket. What an end says and when is Fledge (engine/fledge/net_ws.fdg); here are the sockets, addresses and random bytes. The
// browser has its own (engine/platform/web/fledge).
#include "WebSocket.h"
#include "engine/fledge/NetWeb.h"
#ifndef __EMSCRIPTEN__
#include <algorithm>
#include <random>
#include <utility>
#include "Socket.h"
#include "engine/data/Base64.h"
#include "engine/fledge/HeldObject.h"
#else
#include <deque>
#include "engine/platform/web/fledge/Web.h"
#endif

namespace nemi::net {
namespace web = nemi::fledge::web;

std::string websocketAccept(const std::string& key) { return web::acceptKey(key); }

#ifndef __EMSCRIPTEN__
// ---------------------------------------------------------------- native WebSocket connection
namespace {
using namespace fledge::detail;

class WsConn final : public Conn {
public:
    // Of a server: a socket that waits for the question to upgrade.
    WsConn(std::unique_ptr<TcpSocket> socket, const Address& from) : WsConn(std::move(socket), from, "", "", "", 1, false) {}
    // Of a client.
    static std::unique_ptr<WsConn> dial(const Address& to, const std::string& host, const std::string& path) {
        auto socket = std::make_unique<TcpSocket>();
        const bool dead = !socket->connect(to);
        std::random_device random;
        uint8_t key[16];
        for (auto& b : key) b = uint8_t(random());
        return std::unique_ptr<WsConn>(new WsConn(std::move(socket), to, host, path, data::base64Encode(key, 16), random(), dead));
    }
    ~WsConn() override { close(); }

    void send(const Bytes& m) override { object_.call(WsOp_SAY, int64_t(m.size()), const_cast<uint8_t*>(m.data())); }
    bool recv(Bytes& m) override {
        if (facts_[1] < 0) return false;
        m.resize(size_t(facts_[1]));
        object_.call(WsOp_TAKE, 0, m.data());
        return true;
    }
    void update(uint64_t now) override { object_.call(WsOp_UPDATE, int64_t(now), nullptr); }
    void close() override { object_.call(WsOp_CLOSE, 0, nullptr); }
    ConnState state() const override { return ConnState(facts_[0]); }
    uint32_t rttMs() const override { return uint32_t(facts_[2]); }
    std::string describe() const override { return "ws " + peer_; }

private:
    WsConn(std::unique_ptr<TcpSocket> socket, const Address& other, const std::string& host, const std::string& path, const std::string& key,
           uint32_t masks, bool dead)
        : socket_(std::move(socket)), peer_(other.str()), object_(4096, [&] {
              const auto ask = [](void* self, WsAsk what, void* p, int64_t n) {
                  const InMemory outside(nullptr);
                  return static_cast<WsConn*>(self)->ask(what, static_cast<uint8_t*>(p), n);
              };
              return nemi_fdg_net_ws({ask, this}, given(host), given(path), given(key), masks, dead, facts_);
          }) {}

    int64_t ask(WsAsk what, uint8_t* p, int64_t n) {
        switch (what) {
        case WsAsk_REACHED: return socket_->pollConnected();
        case WsAsk_READ: return socket_->recv(p, size_t(n));
        case WsAsk_WRITE: return socket_->send(p, size_t(n));
        case WsAsk_DROP: socket_.reset(); break;
        }
        return 0;
    }

    std::unique_ptr<TcpSocket> socket_;
    std::string peer_;
    int32_t facts_[3] = {};   // STATE, SIZE and ROUND in net_ws.fdg
    fledge::HeldObject<fl_fn_WsOp_long_ptr__long> object_;
};
} // namespace

WsListener::WsListener() = default;
WsListener::~WsListener() = default;
bool WsListener::open(uint16_t port, bool loopbackOnly) { listener_ = std::make_unique<TcpListener>(); return listener_->listen(port, loopbackOnly); }
uint16_t WsListener::port() const { return listener_ ? listener_->localPort() : 0; }

std::vector<std::unique_ptr<Conn>> WsListener::poll(uint64_t now) {
    std::vector<std::unique_ptr<Conn>> ready;
    if (!listener_) return ready;
    Address from;
    for (int i = 0; i < 64; ++i) {
        auto s = listener_->accept(&from);
        if (!s) break;
        if (handshaking_.size() < 1024) handshaking_.push_back(std::make_unique<WsConn>(std::move(s), from));
    }
    for (auto& c : handshaking_) {
        c->update(now);
        if (c->state() == ConnState::Connected) ready.push_back(std::move(c));
    }
    handshaking_.erase(std::remove_if(handshaking_.begin(), handshaking_.end(),
                                      [](auto& c) { return !c || c->state() == ConnState::Closed; }), handshaking_.end());
    return ready;
}

std::unique_ptr<Conn> connectWebSocket(const std::string& url) {
    // ws://host[:port][/path]; wss needs TLS which the native client does not implement.
    std::string rest = url;
    if (rest.rfind("ws://", 0) == 0) rest = rest.substr(5);
    else if (rest.find("://") != std::string::npos) return nullptr;
    std::string path = "/";
    if (size_t slash = rest.find('/'); slash != std::string::npos) { path = rest.substr(slash); rest = rest.substr(0, slash); }
    std::string host;
    uint16_t port = kDefaultWsPort;
    if (!web::splitHost(rest, host, port)) return nullptr;
    Address a;
    if (!Address::resolve(host, port, a)) return nullptr;
    return WsConn::dial(a, rest, path);
}

#else
// ---------------------------------------------------------------- browser WebSocket (Emscripten)
namespace {
class BrowserWsConn final : public Conn, nemi::web::Socket {
public:
    explicit BrowserWsConn(const std::string& url) : url_(url) {
        if (!connect(url)) state_ = ConnState::Closed;
    }
    ~BrowserWsConn() override { close(); }
    void send(const Bytes& msg) override {
        if (state_ == ConnState::Connected) Socket::send(msg.data(), msg.size());
        else if (state_ == ConnState::Connecting) queued_.push_back(msg);
    }
    bool recv(Bytes& msg) override { if (in_.empty()) return false; msg = std::move(in_.front()); in_.pop_front(); return true; }
    void update(uint64_t) override { nemi::web::breathe(); }
    ConnState state() const override { return state_; }
    void close() override { Socket::close("bye"); state_ = ConnState::Closed; }
    std::string describe() const override { return "ws " + url_; }

private:
    void opened() override {
        state_ = ConnState::Connected;
        for (const auto& m : queued_) Socket::send(m.data(), m.size());
        queued_.clear();
    }
    void* room(size_t size) override { return in_.emplace_back(size).data(); }
    void message() override {}
    void closed() override { state_ = ConnState::Closed; }

    std::string url_;
    ConnState state_ = ConnState::Connecting;
    std::deque<Bytes> in_;
    std::vector<Bytes> queued_;
};
} // namespace

std::unique_ptr<Conn> connectWebSocket(const std::string& url) { return std::make_unique<BrowserWsConn>(url); }
std::unique_ptr<Conn> connectUdp(const std::string&, uint16_t) { return nullptr; }
#endif

std::unique_ptr<Conn> connectTo(const std::string& address) {
    if (address.rfind("ws://", 0) == 0 || address.rfind("wss://", 0) == 0) return connectWebSocket(address);
    const std::string rest = address.rfind("udp://", 0) == 0 ? address.substr(6) : address;
#ifdef __EMSCRIPTEN__
    return connectWebSocket("ws://" + rest);
#else
    std::string host;
    uint16_t port = kDefaultUdpPort;
    return web::splitHost(rest, host, port) ? connectUdp(host, port) : nullptr;
#endif
}

} // namespace nemi::net
