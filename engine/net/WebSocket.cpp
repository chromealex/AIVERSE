#include "WebSocket.h"
#include "engine/fledge/NetWeb.h"
#include "../data/Base64.h"
#include <algorithm>
#include <deque>
#include <random>
#include <utility>
#include "../sim/Command.h"
#ifndef __EMSCRIPTEN__
#include "Socket.h"
#else
#include <emscripten/websocket.h>
#endif

namespace nemi::net {
namespace web = nemi::fledge::web;

std::string websocketAccept(const std::string& key) { return web::acceptKey(key); }

#ifndef __EMSCRIPTEN__
// ---------------------------------------------------------------- native WebSocket connection
namespace {
constexpr uint64_t kHandshakeTimeoutMs = 10000;
constexpr uint64_t kPingMs = 5000, kSilenceTimeoutMs = 20000;

class WsConn final : public Conn {
public:
    // Server side: accepted socket, waiting for the HTTP upgrade request.
    WsConn(std::unique_ptr<TcpSocket> s, std::string peer) : sock_(std::move(s)), server_(true), peer_(std::move(peer)) {}
    // Client side.
    WsConn(const Address& to, std::string host, std::string path) : server_(false), peer_(to.str()), host_(std::move(host)), path_(std::move(path)) {
        sock_ = std::make_unique<TcpSocket>();
        if (!sock_->connect(to)) state_ = ConnState::Closed;
        std::random_device rd;
        uint8_t k[16];
        for (auto& b : k) b = uint8_t(rd());
        key_ = data::base64Encode(k, 16);
        maskRng_ = rd();
    }
    ~WsConn() override { close(); }

    void startAsClient() { phase_ = Phase::Connecting; }
    void send(const Bytes& msg) override { if (state_ != ConnState::Closed) { if (phase_ == Phase::Open) frame(2, msg.data(), msg.size()); else queued_.push_back(msg); } }
    bool recv(Bytes& msg) override {
        if (in_.empty()) return false;
        msg = std::move(in_.front()); in_.pop_front();
        return true;
    }
    ConnState state() const override { return state_; }
    std::string describe() const override { return "ws " + peer_; }
    uint32_t rttMs() const override { return rtt_; }
    void close() override {
        if (state_ == ConnState::Closed) return;
        if (phase_ == Phase::Open) { uint8_t code[2] = {0x03, 0xE8}; frame(8, code, 2); writeOut(); }
        state_ = ConnState::Closed;
        sock_.reset();
    }

    void update(uint64_t now) override {
        if (state_ == ConnState::Closed) return;
        if (!started_) { started_ = now; lastHeard_ = now; }
        if (!server_ && phase_ == Phase::Connecting) {
            int c = sock_->pollConnected();
            if (c < 0) { fail(); return; }
            if (c == 0) { if (now - started_ > kHandshakeTimeoutMs) fail(); return; }
            const std::string req = web::question(host_, path_, key_);
            out_.insert(out_.end(), req.begin(), req.end());
            phase_ = Phase::Handshake;
        }
        uint8_t buf[16384];
        for (;;) {
            int n = sock_->recv(buf, sizeof(buf));
            if (n < 0) { fail(); return; }
            if (n == 0) break;
            inBuf_.insert(inBuf_.end(), buf, buf + n);
            lastHeard_ = now;
            if (inBuf_.size() > kMaxMessageSize + 64) { fail(); return; }
        }
        if (phase_ == Phase::Handshake && !handshake()) { if (state_ != ConnState::Closed && now - started_ > kHandshakeTimeoutMs) fail(); }
        if (phase_ == Phase::Open) {
            if (!parseFrames(now)) { fail(); return; }
            if (now - lastPing_ >= kPingMs) { lastPing_ = now; pingSent_ = now; uint8_t p[8]; for (int i = 0; i < 8; ++i) p[i] = uint8_t(now >> (8 * i)); frame(9, p, 8); }
            if (now - lastHeard_ > kSilenceTimeoutMs) { fail(); return; }
        }
        writeOut();
    }

private:
    enum class Phase { Connecting, Handshake, Open };

    void fail() { state_ = ConnState::Closed; sock_.reset(); }

    bool handshake() {
        const size_t end = web::headEnd(inBuf_);
        if (!end) { if (inBuf_.size() > 8192) fail(); return false; }
        const std::string head(inBuf_.begin(), inBuf_.begin() + long(end - 2));
        inBuf_.erase(inBuf_.begin(), inBuf_.begin() + long(end));
        bool good = false;
        if (server_) {
            const std::string reply = web::answer(head, good);
            out_.insert(out_.end(), reply.begin(), reply.end());
            if (!good) writeOut();
        } else good = web::agreed(head, key_);
        if (!good) { fail(); return false; }
        phase_ = Phase::Open;
        state_ = ConnState::Connected;
        for (auto& m : queued_) frame(2, m.data(), m.size());
        queued_.clear();
        return true;
    }

    void frame(int code, const uint8_t* data, size_t n) {
        const auto bytes = web::frame(code, {data, n}, server_, maskRng_);
        out_.insert(out_.end(), bytes.begin(), bytes.end());
    }

    bool parseFrames(uint64_t now) {
        for (const auto& f : web::frames(inBuf_, server_, reading_)) {
            const uint8_t* payload = inBuf_.data() + f.start;
            switch (f.kind) {
            case web::FrameKind::Close: state_ = ConnState::Closed; sock_.reset(); return true;
            case web::FrameKind::Ping: frame(10, payload, size_t(f.size)); break;
            case web::FrameKind::Pong: if (f.size == 8 && pingSent_) rtt_ = uint32_t(now - pingSent_); break;
            case web::FrameKind::Text:
            case web::FrameKind::Bytes: msg_.clear(); [[fallthrough]];
            case web::FrameKind::More:
                msg_.insert(msg_.end(), payload, payload + f.size);
                if (f.last) in_.push_back(std::exchange(msg_, {}));
                break;
            case web::FrameKind::Other: break;
            }
        }
        inBuf_.erase(inBuf_.begin(), inBuf_.begin() + reading_.used);
        return !reading_.damaged;
    }

    void writeOut() {
        if (!sock_) return;
        while (!out_.empty()) {
            int n = sock_->send(out_.data(), out_.size());
            if (n < 0) { fail(); return; }
            if (n == 0) break;
            out_.erase(out_.begin(), out_.begin() + n);
        }
        if (out_.size() > kMaxMessageSize * 4) fail(); // peer stopped reading
    }

    std::unique_ptr<TcpSocket> sock_;
    bool server_;
    std::string peer_, host_, path_, key_;
    Phase phase_ = Phase::Handshake;
    ConnState state_ = ConnState::Connecting;
    Bytes inBuf_, out_, msg_;
    std::deque<Bytes> in_;
    std::vector<Bytes> queued_;
    uint64_t started_ = 0, lastHeard_ = 0, lastPing_ = 0, pingSent_ = 0;
    uint32_t rtt_ = 0, maskRng_ = 1;
    web::Reading reading_;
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
        if (handshaking_.size() < 1024) handshaking_.push_back(std::make_unique<WsConn>(std::move(s), from.str()));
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
    auto c = std::make_unique<WsConn>(a, rest, path);
    c->startAsClient();
    return c;
}

#else
// ---------------------------------------------------------------- browser WebSocket (Emscripten)
namespace {
class BrowserWsConn final : public Conn {
public:
    explicit BrowserWsConn(const std::string& url) : url_(url) {
        EmscriptenWebSocketCreateAttributes attr;
        emscripten_websocket_init_create_attributes(&attr);
        attr.url = url_.c_str();
        attr.createOnMainThread = EM_TRUE;
        ws_ = emscripten_websocket_new(&attr);
        if (ws_ <= 0) { state_ = ConnState::Closed; return; }
        emscripten_websocket_set_onopen_callback(ws_, this, [](int, const EmscriptenWebSocketOpenEvent*, void* u) -> EM_BOOL {
            auto* self = static_cast<BrowserWsConn*>(u);
            self->state_ = ConnState::Connected;
            for (auto& m : self->queued_) emscripten_websocket_send_binary(self->ws_, m.data(), uint32_t(m.size()));
            self->queued_.clear();
            return EM_TRUE;
        });
        emscripten_websocket_set_onmessage_callback(ws_, this, [](int, const EmscriptenWebSocketMessageEvent* e, void* u) -> EM_BOOL {
            auto* self = static_cast<BrowserWsConn*>(u);
            if (!e->isText) self->in_.emplace_back(e->data, e->data + e->numBytes);
            return EM_TRUE;
        });
        emscripten_websocket_set_onclose_callback(ws_, this, [](int t, const EmscriptenWebSocketCloseEvent* e, void* u) -> EM_BOOL {
            static_cast<BrowserWsConn*>(u)->state_ = ConnState::Closed; (void)t; (void)e; return EM_TRUE; });
        emscripten_websocket_set_onerror_callback(ws_, this, [](int t, const EmscriptenWebSocketErrorEvent* e, void* u) -> EM_BOOL {
            static_cast<BrowserWsConn*>(u)->state_ = ConnState::Closed; (void)t; (void)e; return EM_TRUE; });
    }
    ~BrowserWsConn() override { close(); if (ws_ > 0) emscripten_websocket_delete(ws_); }
    void send(const Bytes& msg) override {
        if (state_ == ConnState::Connected) emscripten_websocket_send_binary(ws_, const_cast<uint8_t*>(msg.data()), uint32_t(msg.size()));
        else if (state_ == ConnState::Connecting) queued_.push_back(msg);
    }
    bool recv(Bytes& msg) override { if (in_.empty()) return false; msg = std::move(in_.front()); in_.pop_front(); return true; }
    void update(uint64_t) override {}
    ConnState state() const override { return state_; }
    void close() override { if (state_ != ConnState::Closed && ws_ > 0) emscripten_websocket_close(ws_, 1000, "bye"); state_ = ConnState::Closed; }
    std::string describe() const override { return "ws " + url_; }

private:
    std::string url_;
    EMSCRIPTEN_WEBSOCKET_T ws_ = 0;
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
