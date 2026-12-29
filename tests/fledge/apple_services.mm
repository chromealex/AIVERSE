// Web requests, downloads and plugins of macOS (engine/platform/apple/fledge: http.fdg, plugins.fdg) against a server and a plugin of the test itself. The
// text is the one that the Objective-C++ of before 6.0.0 gave. `--print` shows it, `--time` measures requests.
#include "engine/pack/Chunks.h"
#include "engine/pack/http/HttpRequest.h"
#include "engine/platform/Platform.h"
#include "engine/platform/Plugins.h"
#import "engine/platform/apple/NemiPlugin.h"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <thread>

using namespace nemi;

namespace {
std::string g_said;

void say(const std::string& line) { g_said += line + "\n"; }

std::string file(int size) {
    std::string s(size_t(size), ' ');
    for (int i = 0; i < size; i++) s[size_t(i)] = char('a' + (i * 7 + i / 26) % 26);
    return s;
}

// ---- the server: one answer for a connection
void serve(int c) {
    std::string in;
    char buf[4096];
    size_t head;
    while ((head = in.find("\r\n\r\n")) == std::string::npos) {
        const ssize_t n = recv(c, buf, sizeof buf, 0);
        if (n <= 0) { close(c); return; }
        in.append(buf, size_t(n));
    }
    const auto header = [&](const char* name) {
        const size_t at = in.find(std::string("\r\n") + name + ": ");
        if (at == std::string::npos || at > head) return std::string();
        const size_t from = at + 4 + std::strlen(name);
        return in.substr(from, in.find("\r\n", from) - from);
    };
    const size_t size = size_t(std::atoi(header("Content-Length").c_str()));
    while (in.size() < head + 4 + size) {
        const ssize_t n = recv(c, buf, sizeof buf, 0);
        if (n <= 0) break;
        in.append(buf, size_t(n));
    }
    const std::string path = in.substr(in.find(' ') + 1, in.find(' ', in.find(' ') + 1) - in.find(' ') - 1);
    std::string status = "200 OK", more, body;
    size_t sent = std::string::npos;   // how much of the body is sent
    if (path == "/echo") body = in.substr(0, in.find(' ')) + " a=" + header("X-A") + " cookie=" + header("Cookie") + " range=" + header("Range") + " body=" + in.substr(head + 4), more = "X-Reply: one two\r\nSet-Cookie: k=v\r\n";
    else if (path == "/big") body = file(300000);
    else if (path == "/empty") status = "204 No Content";
    else if (path == "/redirect") status = "302 Found", more = "Location: /echo\r\n";
    else if (path == "/gone") status = "404 Not Found", body = "no such thing";
    else if (path == "/slow") std::this_thread::sleep_for(std::chrono::milliseconds(1500)), body = "late";
    else if (path == "/cut") body = file(5000), sent = 1000;
    else if (path == "/file" || path == "/whole") {
        body = file(200000);
        const std::string r = header("Range");
        const size_t from = path == "/file" && r.rfind("bytes=", 0) == 0 ? size_t(std::atoll(r.c_str() + 6)) : 0;
        if (from >= body.size()) status = "416 Range Not Satisfiable", body = "";
        else if (from) more = "Content-Range: bytes " + std::to_string(from) + "-199999/200000\r\n", body = body.substr(from), status = "206 Partial Content";
    }
    std::string out = "HTTP/1.1 " + status + "\r\n" + more + "Connection: close\r\n";
    if (path != "/empty") out += "Content-Length: " + std::to_string(body.size()) + "\r\n";
    out += "\r\n" + body.substr(0, sent);
    for (size_t at = 0; at < out.size();) {
        const ssize_t n = send(c, out.data() + at, out.size() - at, 0);
        if (n <= 0) break;
        at += size_t(n);
    }
    close(c);
}

int startServer() {
    const int s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    bind(s, reinterpret_cast<sockaddr*>(&a), sizeof a);
    listen(s, 64);
    socklen_t n = sizeof a;
    getsockname(s, reinterpret_cast<sockaddr*>(&a), &n);
    std::thread([s] {
        signal(SIGPIPE, SIG_IGN);
        for (int c; (c = accept(s, nullptr, nullptr)) >= 0;) std::thread(serve, c).detach();
    }).detach();
    return ntohs(a.sin_port);
}

// ---- requests

pack::HttpReply ask(const pack::HttpCall& call) {
    pack::HttpReply got;
    std::atomic<int> times{0};
    pack::httpRequest(call, [&](pack::HttpReply r) { got = std::move(r); times++; });
    while (!times) usleep(200);
    return got;
}

void requests(const std::string& at) {
    const auto show = [](const char* what, const pack::HttpReply& r) {
        const std::string body = r.body.size() > 200 ? std::to_string(r.body.size()) + (r.body == file(int(r.body.size())) ? " right" : " wrong") : r.body;
        say(std::string(what) + ": " + std::to_string(r.status) + " '" + body + "' reply '" + pack::headerValue(r.headers, "x-reply") + "' headers " +
            std::to_string(!r.headers.empty()) + " timeout " + std::to_string(r.timeout) + " error " + (r.error == "request failed" || r.error == "response limit exceeded" || r.error.rfind("bad URL", 0) == 0 ? r.error : std::to_string(!r.error.empty())));
    };
    for (const bool bounded : {false, true}) {
        pack::HttpCall c;
        c.maxReplyBytes = bounded ? 250000 : 0;
        const auto get = [&](const char* path) { c.url = at + path; return ask(c); };
        show("get", get("/echo"));
        show("big", get("/big"));
        show("empty", get("/empty"));
        show("redirect", get("/redirect"));
        c.forbidRedirects = true;
        show("stay", get("/redirect"));
        c.forbidRedirects = false;
        show("gone", get("/gone"));
        show("cut", get("/cut"));
        c.timeoutMs = 400;
        show("slow", get("/slow"));
        c.timeoutMs = 5000;
        c.method = "POST", c.body = std::string("b\0dy \xd1\x84", 7), c.headers = {{"X-A", "1 2"}, {"Content-Type", "text/plain"}};
        show("post", get("/echo"));
        c.method = "PUT", c.body.clear();
        show("put", get("/echo"));
        c.url = "http://127.0.0.1:1/";
        show("nobody", ask(c));
        c.url = "";
        show("no address", ask(c));
    }
}

void downloads(const std::string& at) {
    const std::string to = std::string([NSTemporaryDirectory() UTF8String]) + "nemi_services_" + std::to_string(getpid());
    const auto get = [&](const char* what, const char* path, int have, const std::string& dest) {
        if (have >= 0) std::ofstream(dest, std::ios::binary) << file(have);
        else unlink(dest.c_str());
        std::string error;
        const auto d = pack::fetchHttp(at + path, dest, error);
        if (!d) { say(std::string(what) + ": none"); return; }
        while (!d->done()) usleep(500);
        std::ifstream f(dest, std::ios::binary);
        const std::string now{std::istreambuf_iterator<char>(f), {}};
        const std::string e = d->error();
        say(std::string(what) + ": ok " + std::to_string(d->ok()) + " file " + std::to_string(now.size()) + (now == file(int(now.size())) ? " right" : " wrong") + " error " +
            (e.rfind("HTTP", 0) == 0 ? e : e.rfind("cannot write", 0) == 0 ? "cannot write" : std::to_string(!e.empty())));
    };
    get("new", "/file", -1, to);
    get("rest", "/file", 70000, to);
    get("all there", "/file", 200000, to);
    get("no ranges", "/whole", 70000, to);
    get("gone", "/gone", 100, to);
    get("cut", "/cut", 0, to);
    get("no folder", "/file", -1, "/no/such/folder/x");
    unlink(to.c_str());
}

// ---- plugins

void plugin(const char* name, const char* method, const std::string& args) {
    static std::atomic<int> waiting{0};
    waiting = 1;
    std::string line = std::string(name) + "." + method + ": available " + std::to_string(plugins::available(name));
    plugins::call(name, method, args, [&](const plugins::Result& r) { line += std::string(r.ok ? " ok " : " fail ") + (r.ok ? r.data : r.error); waiting--; });
    for (int i = 0; waiting > 0 && i < 500; i++) {
        [[NSRunLoop mainRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.002]];
        plugins::pump();
    }
    say(line);
}
} // namespace

@interface NemiGoodPlugin : NSObject <NemiPlugin>
@end
@implementation NemiGoodPlugin { int _calls; }
- (void)call:(NSString*)method args:(NSDictionary*)args reply:(NemiPluginReply*)reply {
    _calls++;
    if ([method isEqual:@"echo"]) [reply ok:@[@(_calls), @(NSThread.isMainThread), args]];
    else if ([method isEqual:@"nothing"]) [reply ok:nil];
    else if ([method isEqual:@"null"]) [reply ok:NSNull.null];
    else if ([method isEqual:@"text"]) [reply ok:@"\u0434\u0430 \"\""];
    else if ([method isEqual:@"fail"]) [reply fail:@"cancelled"];
    else if ([method isEqual:@"fail empty"]) [reply fail:@""];
    else if ([method isEqual:@"throw"]) [NSException raise:@"Test" format:@"broken %d", 5];
    else if ([method isEqual:@"twice"]) { [reply ok:@1]; [reply fail:@"second"]; [reply ok:@2]; }
    else if ([method isEqual:@"event"]) { NemiPluginEmit(@"good", @"moved", @[@1, @"b"]); [reply ok:@YES]; }
    else dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 20 * NSEC_PER_MSEC), dispatch_get_global_queue(0, 0), ^{ [reply ok:method]; });
}
@end

int nemiMain(int argc, char** argv) {
    const std::string mode = argc > 1 ? argv[1] : "";
    const std::string at = "http://127.0.0.1:" + std::to_string(startServer());
    if (mode == "--time") {
        pack::HttpCall c;
        for (const char* path : {"/echo", "/big"}) {
            c.url = at + path;
            double best = 1e9;
            for (int round = 0; round < 10; round++) {
                const auto t = std::chrono::steady_clock::now();
                for (int i = 0; i < 100; i++) ask(c);
                best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count() / 100);
            }
            std::printf("%s %.1f us\n", path, best);
        }
        return 0;
    }
    requests(at);
    downloads(at);
    plugins::configure(R"({"good":{},"absent":{},"wrong":{},"number":{},"unknown":{}})");
    plugins::addListener("good", [](const std::string& event, const std::string& json) { say("event " + event + " " + json); });
    plugin("good", "echo", "{\"a\":[1,2.5,\"x\"]}");
    plugin("good", "echo", "[1]");
    plugin("good", "echo", "not json");
    for (const char* m : {"nothing", "null", "text", "fail", "fail empty", "throw", "twice", "event", "later"}) plugin("good", m, "{}");
    for (const char* n : {"absent", "wrong", "number", "unknown"}) plugin(n, "x", "{}");
    say("page " + std::to_string(NemiPluginPresentingViewController() != nil));
    if (mode == "--print") { std::fputs(g_said.c_str(), stdout); return 0; }
    uint64_t sum = 14695981039346656037ull;
    for (const char c : g_said) sum = (sum ^ uint8_t(c)) * 1099511628211ull;
    constexpr uint64_t kSum = 0;
    std::printf("web and plugins of macOS: %016llx %s\n", (unsigned long long)sum, sum == kSum ? "ok" : "is not the one of before");
    return sum != kSum;
}
