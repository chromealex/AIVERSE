// Browser transport (Emscripten): gRPC-Web unary calls through fetch() and streams through the
// browser WebSocket with the cs-grpc-bridge-v1 sub-protocol, both from engine/platform/web/fledge. TLS, HTTP/2 and connection
// reuse are the browser's. Results arrive from the browser event loop and are queued until Transport::poll().
// The server must allow CORS for the request headers and expose grpc-status / grpc-message.
#ifdef __EMSCRIPTEN__
#include "Tls.h"
#include "Transport.h"
#include "engine/platform/web/fledge/Web.h"
#include <algorithm>
#include <memory>

namespace nemi::grpc::detail {
namespace {

struct BrowserCall final : web::Socket {
    ~BrowserCall() override { close(); }

    StreamSink *sink = nullptr;
    StreamRequest req;
    bool ws = false;
    bool started = false;
    bool over = false;
    bool halfClose = false;
    std::string body;               // unary request (framed)
    web::Request fetch;
    bool fetchDone = false;
    web::Answer answer;
    // websocket
    bool open = false;
    std::vector<std::string> outbox; // binary messages queued before onopen
    std::string inbound;            // received bytes not yet processed
    bool peerClosed = false;
    bool headersSeen = false;
    Deframer deframer;

  private:
    void opened() override { open = true; }
    void *room(size_t size) override {
        const size_t before = inbound.size();
        inbound.resize(before + size);
        return inbound.data() + before;
    }
    void message() override {}
    void closed() override { peerClosed = true; }
};

class BrowserStream final : public TransportStream {
  public:
    explicit BrowserStream(std::shared_ptr<BrowserCall> c) : c_(std::move(c)) {}
    ~BrowserStream() override {
        c_->sink = nullptr;
        c_->fetch.drop();
        c_->close();
        c_->over = true;
    }
    void send(std::string_view m) override {
        if (c_->over)
            return;
        if (!c_->ws) {
            frameMessage(c_->body, m);
            return;
        }
        std::string framed;
        frameMessage(framed, m);
        c_->outbox.push_back(std::move(framed));
    }
    void halfClose() override {
        if (c_->over || c_->halfClose)
            return;
        c_->halfClose = true;
        if (c_->ws)
            c_->outbox.push_back(std::string("\x80\0\0\0\0", 5));
    }

  private:
    std::shared_ptr<BrowserCall> c_;
};

class BrowserTransport final : public Transport {
  public:
    BrowserTransport(const ChannelConfig &cfg, const Target &t) : cfg_(cfg), target_(t) {}

    std::unique_ptr<TransportStream> open(const StreamRequest &req, StreamSink *sink) override {
        auto c = std::make_shared<BrowserCall>();
        c->sink = sink;
        c->req = req;
        c->ws = !req.unary || cfg_.webSocketForUnary;
        calls_.push_back(c);
        return std::make_unique<BrowserStream>(c);
    }

    void poll(uint64_t) override {
        web::breathe();
        auto calls = calls_;
        for (auto &c : calls)
            if (!c->over && c->sink)
                c->ws ? pollWs(*c) : pollFetch(*c);
        calls_.erase(std::remove_if(calls_.begin(), calls_.end(), [](const auto &c) { return c->over || !c->sink; }),
                     calls_.end());
    }
    std::string lastError() const override { return lastError_; }

  private:
    std::string url(bool ws) const {
        const char *scheme = ws ? (target_.tls ? "wss://" : "ws://") : (target_.tls ? "https://" : "http://");
        return scheme + target_.authority();
    }
    void finish(BrowserCall &c, Status s) {
        if (c.over)
            return;
        c.over = true;
        if (!s.ok())
            lastError_ = s.message;
        if (c.sink)
            c.sink->onClose(std::move(s));
    }

    void pollFetch(BrowserCall &c) {
        if (!c.started && c.halfClose) {
            c.started = true;
            web::Question ask;
            ask.url = url(false) + c.req.path;
            ask.method = "POST";
            ask.heads = {"Content-Type", "application/grpc-web", "Accept", "application/grpc-web", "X-Grpc-Web", "1"};
            for (const auto &[k, v] : c.req.headers) {
                ask.heads.push_back(k);
                ask.heads.push_back(v);
            }
            ask.body = c.body;
            c.fetch.start(ask, [&c](web::Answer a) {
                c.answer = std::move(a);
                c.fetchDone = true;
            });
            return;
        }
        if (!c.fetchDone)
            return;
        if (c.answer.status == 0)
            return finish(c, {StatusCode::Unavailable, "network error (CORS or connection refused)", {}});
        Heard h = heardWeb(parseHeaderBlock(c.answer.heads), c.answer.status, nullptr);
        if (!h.goesOn)
            return finish(c, std::move(h.status));
        if (c.sink)
            c.sink->onHeaders(h.heads);
        Deframer d;
        d.feed(c.answer.body);
        std::string msg, err;
        for (;;) {
            const auto r = d.next(msg, &err);
            if (r == Deframer::Result::Message) {
                if (c.sink)
                    c.sink->onMessage(std::move(msg));
                continue;
            }
            if (r == Deframer::Result::Block) {
                return finish(c, heardEnd(parseHeaderBlock(msg), "trailers without grpc-status"));
            }
            if (r == Deframer::Result::Error)
                return finish(c, {StatusCode::Internal, err, {}});
            break;
        }
        finish(c, heardEnd(h.heads, "response without grpc-status", true));
    }

    void pollWs(BrowserCall &c) {
        if (!c.started) {
            c.started = true;
            if (!c.connect(url(true) + c.req.path, "cs-grpc-bridge-v1"))
                return finish(c, {StatusCode::Unavailable, "cannot create WebSocket", {}});
            std::string block, first;
            writeHeaderBlock(c.req.headers, block);
            frameMessage(first, block, 0x80);
            c.outbox.insert(c.outbox.begin(), std::move(first));
            return;
        }
        if (c.open) {
            for (auto &m : c.outbox)
                c.Socket::send(m.data(), m.size());
            c.outbox.clear();
        }
        if (!c.inbound.empty()) {
            c.deframer.feed(c.inbound);
            c.inbound.clear();
            std::string msg, err;
            for (;;) {
                const auto r = c.deframer.next(msg, &err);
                if (r == Deframer::Result::NeedMore)
                    break;
                if (r == Deframer::Result::Error)
                    return finish(c, {StatusCode::Internal, err, {}});
                if (r == Deframer::Result::Message) {
                    if (c.sink)
                        c.sink->onMessage(std::move(msg));
                    continue;
                }
                Heard h = heardBridge(parseHeaderBlock(msg), c.headersSeen);
                if (!h.goesOn)
                    return finish(c, std::move(h.status));
                c.headersSeen = true;
                if (c.sink)
                    c.sink->onHeaders(std::move(h.heads));
            }
        }
        if (c.peerClosed)
            finish(c, {StatusCode::Unavailable, "WebSocket closed before trailers", {}});
    }

    ChannelConfig cfg_;
    Target target_;
    std::vector<std::shared_ptr<BrowserCall>> calls_;
    std::string lastError_;
};

} // namespace

std::unique_ptr<Transport> makeGrpcWebTransport(const ChannelConfig &cfg, const Target &target) {
    return std::make_unique<BrowserTransport>(cfg, target);
}
std::unique_ptr<Transport> makeHttp2Transport(const ChannelConfig &cfg, const Target &target) {
    return makeGrpcWebTransport(cfg, target);
}

const char *tlsBackendName() { return "browser"; }
bool tlsAvailable() { return true; }
std::unique_ptr<TlsEngine> createTlsClient(const TlsConfig &, const std::string &, const std::vector<std::string> &,
                                           std::string *error) {
    if (error)
        *error = "the browser owns TLS";
    return nullptr;
}
std::unique_ptr<TlsEngine> createTlsServer(const std::string &, const std::string &, const std::vector<std::string> &,
                                           std::string *error) {
    if (error)
        *error = "the browser owns TLS";
    return nullptr;
}

} // namespace nemi::grpc::detail
#endif
