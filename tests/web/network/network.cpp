// The network of the web build in a real browser: requests (engine/system/http/HttpWeb.cpp), sockets (engine/net/WebSocket.cpp) and gRPC
// (engine/grpc/WebTransport.cpp) against tests/web/network/run.mjs. Every case prints a line, that run.mjs compares with what it wants.
#include "engine/grpc/Transport.h"
#include "engine/net/WebSocket.h"
#include "engine/pack/Chunks.h"
#include "engine/pack/http/HttpRequest.h"

#include <emscripten.h>

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <map>
#include <sstream>

EM_JS_DEPS(nemi_network_test, "$stringToUTF8,$UTF8ToString");

namespace nemi::net { std::unique_ptr<Conn> connectTo(const std::string& address); }

namespace {
using namespace nemi;
std::string host;                         // "127.0.0.1:port"
std::map<std::string, std::string> lines; // by name of the case: they end in any order
int open_ = 0;

uint32_t digest(const std::string& s) { uint32_t h = 2166136261u; for (const char c : s) h = (h ^ uint8_t(c)) * 16777619u; return h; }
void say(const std::string& name, const std::string& what) { lines[name] += what + ";"; }

void ask(const std::string& name, const std::string& path, void (*change)(pack::HttpCall&) = nullptr) {
    pack::HttpCall call;
    call.url = "http://" + host + path;
    if (change) change(call);
    ++open_;
    const bool begun = pack::httpRequest(call, [name](pack::HttpReply r) {
        std::string heads;
        for (const char* key : {"content-type", "x-echo", "x-two"}) heads += "|" + pack::headerValue(r.headers, key);
        char out[400];
        std::snprintf(out, sizeof out, "%d late %d body %zu %08x heads %s error '%s'", r.status, r.timeout, r.body.size(), digest(r.body), heads.c_str(), r.error.c_str());
        say(name, out);
        --open_;
    });
    if (!begun) { say(name, "refused"); --open_; }
}

struct Got { std::string name; std::unique_ptr<pack::Download> download; std::string path; bool over = false; };
std::vector<Got> downloads;
void download(const std::string& name, const std::string& path) {
    std::string error;
    downloads.push_back({name, pack::fetchHttp("http://" + host + path, "/" + name, error), "/" + name});
    ++open_;
}

struct Talk { std::string name; std::unique_ptr<net::Conn> conn; int step = 0; };
std::vector<Talk> talks;
void talk(const std::string& name, const std::string& url) {
    talks.push_back({name, net::connectTo(url)});
    talks.back().conn->send({1, 2, 3});      // waits for the connection
    ++open_;
}

struct Sink final : grpc::detail::StreamSink {
    std::string name;
    std::unique_ptr<grpc::detail::TransportStream> stream;
    int messages = 0;
    void onHeaders(grpc::Metadata m) override {
        std::string own;
        for (const auto& [k, v] : m) if (k.rfind("x-", 0) == 0) own += k + "=" + v + " ";
        say(name, "heads " + own);
    }
    void onMessage(std::string m) override { ++messages; say(name, "message " + std::to_string(m.size()) + " " + std::to_string(digest(m))); }
    void onClose(grpc::Status s) override { say(name, "end " + std::to_string(int(s.code)) + " '" + s.message + "'"); --open_; }
};
std::vector<std::unique_ptr<Sink>> sinks;
std::unique_ptr<grpc::detail::Transport> calls, others;
void rpc(const std::string& name, const std::string& path, bool unary, grpc::detail::Transport& by, int count) {
    auto s = std::make_unique<Sink>();
    s->name = name;
    grpc::detail::StreamRequest ask;
    ask.path = path;
    ask.unary = unary;
    ask.headers = {{"x-token", "seven"}};
    s->stream = by.open(ask, s.get());
    for (int i = 0; i < count; ++i) s->stream->send(std::string(size_t(i) * 700, char('a' + i)));
    s->stream->halfClose();
    ++open_;
    sinks.push_back(std::move(s));
}

double start = 0;
void frame() {
    for (auto& d : downloads) {
        if (d.over || !d.download->done()) continue;
        d.over = true;
        std::stringstream text;
        text << std::ifstream(d.path, std::ios::binary).rdbuf();
        say(d.name, std::string(d.download->ok() ? "ok" : "bad") + " " + std::to_string(d.download->bytes()) + " " + std::to_string(digest(text.str())) + " '" + d.download->error() + "'");
        --open_;
    }
    for (auto& t : talks) {
        if (t.step < 0) continue;
        t.conn->update(0);
        net::Bytes m;
        while (t.conn->recv(m)) {
            say(t.name, "got " + std::to_string(m.size()) + " " + std::to_string(digest(std::string(m.begin(), m.end()))));
            if (++t.step == 1) t.conn->send(net::Bytes(70000, 9));
            if (t.step == 2) t.conn->send({});
            if (t.step == 3) t.conn->send({'b', 'y', 'e'});    // the server closes at that
        }
        if (t.conn->state() == net::ConnState::Closed) { say(t.name, "closed " + t.conn->describe().substr(0, 5)); t.step = -1; --open_; }
    }
    calls->poll(0);
    others->poll(0);
    if (open_ && emscripten_get_now() - start < 20000) return;
    emscripten_cancel_main_loop();
    std::string all;
    for (const auto& [name, line] : lines) all += name + ": " + line + "\n";
    EM_ASM({ window.nemiResult = UTF8ToString($0); }, all.c_str());
}
} // namespace

int main() {
    char from[64];
    EM_ASM({ stringToUTF8(location.host, $0, 64); }, from);
    host = from;
    ask("plain", "/text");
    ask("empty", "/nothing");
    ask("missing", "/missing");
    ask("moved", "/moved");
    ask("big", "/big");
    ask("slow", "/slow", [](pack::HttpCall& c) { c.timeoutMs = 300; });
    ask("dead", "/dead");
    ask("bad address", "", [](pack::HttpCall& c) { c.url = "http://127.0.0.1:1/x"; });
    ask("post", "/echo", [](pack::HttpCall& c) { c.method = "POST"; c.headers = {{"X-Echo", "yes"}, {"Content-Type", "a/b"}}; c.body = std::string("\0\1\xff\x80 body", 9); });
    ask("put without body", "/echo", [](pack::HttpCall& c) { c.method = "PUT"; });
    ask("get with body", "/echo", [](pack::HttpCall& c) { c.body = "ignored"; });
    ask("head", "/text", [](pack::HttpCall& c) { c.method = "HEAD"; });
    ask("strict", "/text", [](pack::HttpCall& c) { c.maxReplyBytes = 1000; });
    ask("strict post", "/echo", [](pack::HttpCall& c) { c.maxReplyBytes = 1000; c.method = "POST"; c.body = "abc"; c.headers = {{"X-Echo", "yes"}}; });
    ask("strict length", "/big", [](pack::HttpCall& c) { c.maxReplyBytes = 1000; });
    ask("strict pieces", "/pieces", [](pack::HttpCall& c) { c.maxReplyBytes = 50000; });
    ask("strict pieces fit", "/pieces", [](pack::HttpCall& c) { c.maxReplyBytes = 60000; });
    ask("strict moved", "/moved", [](pack::HttpCall& c) { c.maxReplyBytes = 1000; c.forbidRedirects = true; });
    ask("strict follows", "/moved", [](pack::HttpCall& c) { c.maxReplyBytes = 1000; });
    ask("strict slow", "/slow", [](pack::HttpCall& c) { c.maxReplyBytes = 1000; c.timeoutMs = 300; });
    ask("strict without limit", "/text", [](pack::HttpCall& c) { c.forbidRedirects = true; });
    ask("strict head", "/text", [](pack::HttpCall& c) { c.maxReplyBytes = 1000; c.method = "HEAD"; });
    ask("bad head", "/text", [](pack::HttpCall& c) { c.maxReplyBytes = 1000; c.headers = {{"a b", "c"}}; });
    download("chunk", "/big");
    download("lost", "/missing");
    download("gone", "/slow");
    downloads.back().download.reset();   // stopped on the way
    downloads.pop_back();
    --open_;
    talk("socket", "ws://" + host + "/talk");
    talk("socket of a host", host);
    talk("no socket", "ws://127.0.0.1:1/");
    grpc::ChannelConfig config;
    grpc::Target target;
    grpc::parseTarget("http://" + host, target);
    calls = grpc::detail::makeGrpcWebTransport(config, target);
    config.webSocketForUnary = true;
    others = grpc::detail::makeGrpcWebTransport(config, target);
    rpc("rpc", "/rpc/echo", true, *calls, 1);
    rpc("rpc of two", "/rpc/echo", true, *calls, 3);
    rpc("rpc lost", "/missing", true, *calls, 1);
    rpc("rpc dead", "/dead", true, *calls, 1);
    rpc("stream", "/rpc/stream", false, *calls, 4);
    rpc("one over a stream", "/rpc/stream", true, *others, 1);
    rpc("stream cut", "/rpc/cut", false, *calls, 1);
    start = emscripten_get_now();
    emscripten_set_main_loop(frame, 0, 0);
}
