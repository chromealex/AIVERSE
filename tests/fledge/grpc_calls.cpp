// The calls of a gRPC channel over HTTP/2, gRPC-Web and the WebSocket bridge (engine/fledge/grpc_calls.fdg, grpc_answer.fdg) against a played
// server that answers well, wrongly, late, in pieces or not at all: what both sides heard gives the sum of the C++ of before.
#include "engine/grpc/ByteStream.h"
#include "engine/grpc/Http1.h"
#include "engine/grpc/Http2.h"
#include "engine/grpc/Transport.h"
#include "engine/net/Socket.h"

#include <cstdio>
#include <cstdlib>
#include <map>
#include <random>

using namespace nemi::grpc;

namespace {
std::mt19937_64 numbers;
uint64_t sum = 1469598103934665603ull;
bool telling = false;

int below(int n) { return int(numbers() % uint64_t(n)); }
void add(int64_t x) { sum = (sum ^ uint64_t(x)) * 1099511628211ull; }
void add(std::string_view s) {
    add(int64_t(s.size()));
    for (const char c : s) add(c);
}
void tell(const char* who, int64_t id, std::string_view what) {
    add(std::string_view(who)); add(id); add(what);
    if (telling) std::printf("  %s %d %.*s\n", who, int(id), int(what.size()), what.data());
}
std::string flat(const Metadata& md) {
    std::string s;
    for (const auto& [k, v] : md) s += k + "=" + v + ";";
    return s;
}

std::string framed(std::string_view m, uint8_t flags = 0) {
    std::string s;
    detail::frameMessage(s, m, flags);
    return s;
}
std::string some(int most) {
    std::string s(size_t(below(most)), 'a');
    for (char& c : s) c = char(below(256));
    return s;
}

// What a server says at the end.
Metadata lastHeads(bool good) {
    Metadata md;
    if (below(3) == 0) md.emplace_back("x-end", "e" + std::to_string(below(9)));
    if (below(5) == 0) md.emplace_back("data-bin", base64Encode(some(9)));
    if (below(25)) md.emplace_back("grpc-status", good ? "0" : below(9) ? std::to_string(below(18)) : "odd");
    if (!good && below(3)) md.emplace_back("grpc-message", below(2) ? "went%20wrong%C3%A9%" : "bad");
    if (below(12) == 0) md.emplace_back("grpc-retry-pushback-ms", below(3) ? std::to_string(below(300)) : "-1");
    return md;
}
std::string block(const Metadata& md) {
    std::string s;
    for (const auto& [k, v] : md) s += k + ": " + v + "\r\n";
    return s;
}

struct Wire;
struct H2End final : h2::Connection::Handler {
    Wire& w;
    h2::Connection link;
    std::map<uint32_t, detail::Deframer> calls;
    explicit H2End(Wire& wire) : w(wire), link(false, this) {}
    void onHeaders(uint32_t sid, hpack::HeaderList heads, bool end) override;
    void onData(uint32_t sid, std::string_view data, bool end) override;
    void onReset(uint32_t sid, uint32_t code) override { tell("reset", sid, std::to_string(code)); calls.erase(sid); }
    void onGoaway(uint32_t, uint32_t, const std::string&) override {}
    void answer(uint32_t sid);
};

struct Wire { // a connection as the server sees it
    int opensAt = 0, polls = 0;
    bool refused = false, web = false, closes = false, bridge = false, upgraded = false, silent = false;
    std::string up, down;
    std::unique_ptr<H2End> h2;
    http1::Parser parser{false};
    detail::Deframer frames;
    bool talked = false;

    void hear() {
        if (!web) {
            if (!h2) { h2 = std::make_unique<H2End>(*this); h2->link.start(down); }
            if (!up.empty()) h2->link.receive(up, down);
            h2->link.flush(down);
            return;
        }
        if (upgraded) return hearBridge();
        if (up.empty()) return;
        const auto r = parser.feed(up, true);
        if (r == http1::Parser::Result::NeedMore) return;
        auto& m = parser.message();
        if (m.method == "GET") return upgrade(m);
        if (r == http1::Parser::Result::Head && parser.feed(up) != http1::Parser::Result::Complete) return;
        tell("post", 0, m.target + " " + flat(m.headers) + m.body);
        post();
        parser = http1::Parser(false);
    }
    void upgrade(const http1::Message& m) {
        Metadata heads;
        std::string key;
        for (const auto& kv : m.headers) if (kv.first == "sec-websocket-key") key = kv.second; else heads.push_back(kv);
        tell("upgrade", 0, m.target + " " + flat(heads));
        switch (below(12)) {
        case 0: down += "HTTP/1.1 503 Busy\r\ncontent-length: 0\r\n\r\n"; return;
        case 1: down += "HTTP/1.1 101 Go\r\nupgrade: websocket\r\nsec-websocket-accept: no\r\nsec-websocket-protocol: cs-grpc-bridge-v1\r\n\r\n"; return;
        case 2: down += "HTTP/1.1 101 Go\r\nupgrade: websocket\r\nsec-websocket-accept: " + ws::acceptFor(key) + "\r\n\r\n"; return;
        case 3: down += "what\r\n\r\n"; return;
        case 4: closes = true; return;
        default: break;
        }
        down += "HTTP/1.1 101 Go\r\nupgrade: websocket\r\nsec-websocket-accept: " + ws::acceptFor(key) + "\r\nsec-websocket-protocol: cs-grpc-bridge-v1\r\n\r\n";
        upgraded = true;
        if (below(3) == 0) talk();
    }
    void say(std::string_view bytes) {
        if (below(6) == 0) ws::writeFrame(down, ws::Ping, "p", false);
        while (!bytes.empty()) {   // in any pieces
            const size_t n = below(2) ? bytes.size() : 1 + size_t(below(int(bytes.size())));
            ws::writeFrame(down, ws::Binary, bytes.substr(0, n), false);
            bytes.remove_prefix(n);
        }
    }
    void talk() {
        if (talked) return;
        talked = true;
        if (below(12) == 0) return void(silent = true);
        if (below(6)) say(framed(block({{"x-first", "1"}}), 0x80));
        for (int i = below(4); i > 0; --i) say(framed(some(30)));
        switch (below(14)) {
        case 0: ws::writeFrame(down, ws::Close, "\x03\xe8", false); return;
        case 1: closes = true; return;
        case 2: say(framed("x", 1)); return;
        case 3: down += "\xff\xff\xff\xff"; return;
        case 4: return;
        default: say(framed(block(lastHeads(below(3) != 0)), 0x80));
        }
    }
    void hearBridge() {
        ws::Frame f;
        while (ws::readFrame(up, f, true) > 0) {
            if (f.opcode != ws::Binary) { tell("frame", f.opcode, f.payload); continue; }
            frames.feed(f.payload);
            std::string m;
            for (;;) {
                const auto r = frames.next(m, nullptr);
                if (r == detail::Deframer::Result::NeedMore || r == detail::Deframer::Result::Error) break;
                tell(r == detail::Deframer::Result::Block ? "block" : "message", 0, m);
                if (r == detail::Deframer::Result::Message && below(3) == 0 && !talked) say(framed(m));
                if (r == detail::Deframer::Result::Block && m.empty()) talk();
            }
        }
    }
    void post() {
        const int what = below(16);
        if (what == 0) return;
        if (what == 1) { closes = true; return; }
        if (what == 2) { down += "nonsense\r\n\r\n"; return; }
        std::string body;
        const bool good = below(3) != 0;
        for (int i = good ? 1 : below(3); i > 0; --i) body += framed(some(40));
        if (what == 3) body += framed(some(5));
        if (what == 4) body += framed("x", 1);
        if (what == 5) body += std::string("\0\0\0", 3);
        else if (what != 6) body += framed(block(lastHeads(good)), 0x80);
        std::string heads;
        if (what == 6 && below(3)) heads += block(lastHeads(good));
        if (below(4) == 0) heads += "x-some: thing\r\n";
        if (below(15)) heads += "Content-Type: application/grpc-web+proto\r\n";
        else if (below(2)) heads += "Content-Type: text/html\r\n";
        const int status = below(9) ? 200 : below(2) ? 503 : 404;
        if (below(3) == 0) heads += "Connection: close\r\n";
        down += "HTTP/1.1 " + std::to_string(status) + " So it is\r\n" + heads;
        if (below(5) == 0) { down += "\r\n" + body; closes = true; return; }
        if (below(3)) down += "Content-Length: " + std::to_string(body.size()) + "\r\n\r\n" + body;
        else {
            char size[16];
            std::snprintf(size, sizeof size, "%zx\r\n", body.size());
            down += "Transfer-Encoding: chunked\r\n\r\n" + (body.empty() ? std::string() : size + body + "\r\n") + "0\r\n\r\n";
        }
    }
};

void H2End::onHeaders(uint32_t sid, hpack::HeaderList heads, bool end) {
    tell("ask", sid, flat(heads));
    calls[sid];
    if (end || below(8) == 0) answer(sid);
}
void H2End::onData(uint32_t sid, std::string_view data, bool end) {
    const auto it = calls.find(sid);
    if (it == calls.end()) return;
    it->second.feed(data);
    std::string m;
    while (it->second.next(m, nullptr) == detail::Deframer::Result::Message) tell("message", sid, m);
    if (end) answer(sid);
}
void H2End::answer(uint32_t sid) {
    if (!calls.erase(sid)) return;
    const int what = below(20);
    const bool good = below(3) != 0;
    if (what == 0) return;
    if (what == 1) { w.closes = true; return; }
    if (what == 2) { const uint32_t codes[] = {2, 7, 8, 11}; return link.reset(sid, codes[below(4)], w.down); }
    if (what == 3) {
        const char* why = below(2) ? "later" : "";
        return link.goaway(uint32_t(below(12)), why, w.down);
    }
    hpack::HeaderList first{{":status", what == 4 ? "503" : what == 5 ? "404" : "200"}};
    if (what != 6) first.emplace_back("content-type", "application/grpc+proto");
    if (below(4) == 0) first.emplace_back("info-bin", base64Encode(some(7)));
    if (what == 7 || (what < 6 && below(2))) {
        for (auto& kv : lastHeads(good)) first.push_back(kv);
        return link.sendHeaders(sid, first, true, w.down);
    }
    link.sendHeaders(sid, first, false, w.down);
    std::string body;
    for (int i = good ? 1 : below(4); i > 0; --i) body += framed(some(60));
    if (what == 8) body += framed("x", 1);
    if (what == 9) body += std::string("\0\0", 2);
    if (what == 10) body += framed("more");
    link.sendData(sid, body, what == 11, w.down);
    if (what == 11 || what == 12) return;
    link.sendHeaders(sid, lastHeads(good), true, w.down);
}

std::map<const detail::ByteStream*, std::unique_ptr<Wire>> wires;
int links = 0;
} // namespace

// The connection of the transports, played.
namespace nemi::grpc::detail {
ByteStream::ByteStream(std::unique_ptr<net::TcpSocket> socket, std::unique_ptr<TlsEngine> tls) : socket_(std::move(socket)), tls_(std::move(tls)) {}
ByteStream::~ByteStream() { wires.erase(this); }
std::unique_ptr<ByteStream> ByteStream::connect(const std::string& host, uint16_t port, bool tls, const TlsConfig&, const std::vector<std::string>& alpn, uint64_t,
                                                uint32_t timeoutMs) {
    tell("connect", port, host + (tls ? " tls " : " ") + alpn[0] + std::to_string(timeoutMs));
    std::unique_ptr<ByteStream> s(new ByteStream);
    auto w = std::make_unique<Wire>();
    w->web = alpn[0] != "h2";
    w->opensAt = below(3);
    w->refused = below(12) == 0;
    wires[s.get()] = std::move(w);
    ++links;
    return s;
}
void ByteStream::fail(std::string why) { error_ = std::move(why); state_ = State::Failed; }
void ByteStream::write(std::string_view bytes) { if (state_ == State::Open) wires[this]->up.append(bytes); }
void ByteStream::close() { state_ = State::Closed; }
ByteStream::State ByteStream::poll(uint64_t) {
    Wire& w = *wires[this];
    if (state_ == State::Connecting && w.polls++ >= w.opensAt) {
        if (w.refused) fail("connection refused"); else state_ = State::Open;
    }
    if (state_ != State::Open) return state_;
    w.hear();
    const size_t n = below(3) ? w.down.size() : size_t(below(int(w.down.size()) + 1));
    inbox_.append(w.down, 0, n);
    w.down.erase(0, n);
    if (w.closes && w.down.empty()) peerClosed_ = true;
    return state_;
}
} // namespace nemi::grpc::detail

namespace {
struct Client {
    std::unique_ptr<Channel> channel;
    std::vector<Call> calls;
    std::vector<std::shared_ptr<detail::CallCore>> streams;
};

const MethodInfo kOne{"/test.Echo/One", MethodKind::Unary}, kMany{"/test.Echo/Many", MethodKind::Bidi};
int asked = 0;

void unary(Client& c);
void stream(Client& c) {
    CallOptions o;
    if (below(4) == 0) o.timeoutMs = uint32_t(1 + below(600));
    const int id = ++asked;
    RawStreamHandlers h;
    h.onHeaders = [id](const Metadata& md) { tell("heads", id, flat(md)); };
    h.onMessage = [id](std::string m) { tell("got", id, m); return below(30) != 0; };
    h.onFinish = [id](const Status& s) { tell("end", id, s.str() + " " + flat(s.trailers)); };
    c.streams.push_back(c.channel->stream(kMany, o, h));
}
void unary(Client& c) {
    CallOptions o;
    if (below(3) == 0) o.timeoutMs = uint32_t(1 + below(600));
    o.throttle = below(4) != 0;
    o.retry = below(5) != 0;
    if (below(4) == 0) o.metadata = {{"X-Mine", "v"}, {"te", "no"}, {"k-bin", std::string("\0\1\2", 3)}};
    const int id = ++asked;
    c.calls.push_back(c.channel->unary(kOne, some(20), o, [id, &c](const Status& s, std::string m) {
        tell("done", id, s.str() + " " + flat(s.trailers) + " " + m);
        if (below(8) == 0 && asked < 200) unary(c);
        if (below(20) == 0 && !c.calls.empty()) c.calls[size_t(below(int(c.calls.size())))].cancel();
    }));
}

void round(int number) {
    numbers.seed(uint64_t(number));
    asked = 0;
    uint64_t now = 1000;
    auto gate = std::make_shared<CallGate>(1 + below(2));
    Client clients[2];
    for (Client& c : clients) {
        ChannelConfig g;
        g.target = below(30) ? (below(4) ? "http://host:50051" : "http://host/pre") : "nowhere";
        g.protocol = below(2) ? Protocol::Http2 : Protocol::GrpcWeb;
        g.webSocketForUnary = below(3) == 0;
        if (below(3)) g.gate = gate;
        g.retry.maxAttempts = 1 + below(4);
        g.retry.initialBackoffMs = uint32_t(below(100));
        if (below(2)) g.retry.retryOn = {StatusCode::Unavailable, StatusCode::Internal, StatusCode::ResourceExhausted};
        g.nowMs = [&now] { return now; };
        if (below(3) == 0) g.authToken = [] { return below(4) ? "token" + std::to_string(below(9)) : std::string(); };
        c.channel = std::make_unique<Channel>(std::move(g));
    }
    const int steps = 20 + below(120);
    for (int i = 0; i < steps; ++i) {
        now += uint64_t(below(8) ? below(20) : below(500));
        Client& c = clients[below(2)];
        switch (below(9)) {
        case 0: case 1: unary(c); break;
        case 2: stream(c); break;
        case 3: case 4: if (!c.streams.empty()) {
            const std::string m = some(25);   // drawn in this order by every compiler
            add(c.channel->streamWrite(c.streams[size_t(below(int(c.streams.size())))], m));
        } break;
        case 5: if (!c.streams.empty()) c.channel->streamWritesDone(c.streams[size_t(below(int(c.streams.size())))]); break;
        case 6: if (!c.calls.empty() && !below(3)) c.calls[size_t(below(int(c.calls.size())))].cancel(); break;
        case 7: if (!c.streams.empty() && !below(3)) Call(c.streams[size_t(below(int(c.streams.size())))]).cancel(); break;
        default: if (!below(20)) c.channel->cancelAll(); break;
        }
        for (Client& each : clients) {
            if (below(8)) each.channel->poll();
            add(int64_t(each.channel->activeCalls()));
            add(each.channel->lastTransportError());
        }
        add(gate->running()); add(int64_t(gate->waiting()));
    }
    if (below(2)) for (int i = 0; i < 40; ++i) { now += 50; for (Client& c : clients) c.channel->poll(); }
    for (Client& c : clients) c.channel.reset();
    add(gate->running()); add(int64_t(gate->waiting())); add(int64_t(wires.size()));
}
} // namespace

// grpc_calls [FIRST COUNT [x]]: the sum of each round, x: with all that both sides heard.
int main(int argc, char** argv) {
    const int first = argc > 2 ? std::atoi(argv[1]) : 0, count = argc > 2 ? std::atoi(argv[2]) : 300;
    telling = argc > 3;
    for (int i = first; i < first + count; ++i) {
        round(i);
        if (argc > 2) std::printf("%d %016llx\n", i, (unsigned long long)sum);
    }
    const uint64_t want = 0x00ece38e722130cbull;
    std::printf("%016llx\n", (unsigned long long)sum);
    return argc > 2 || sum == want ? 0 : 1;
}
