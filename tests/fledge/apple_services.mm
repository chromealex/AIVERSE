// Web requests, downloads and plugins of macOS (engine/platform/apple/fledge: http.fdg, plugins.fdg) against a server and a plugin of the test itself. The
// text is the one that the Objective-C++ of before 6.0.0 gave. `--print` shows it, `--time` measures requests.
#include "engine/platform/Platform.h"
#include "engine/platform/Plugins.h"
#import "engine/platform/apple/NemiPlugin.h"
#include "tests/fledge/web_server.h"

using namespace nemi;

namespace {
using namespace web;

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
        measure(at);
        return 0;
    }
    requests(at);
    downloads(at, std::string([NSTemporaryDirectory() UTF8String]) + "nemi_services_" + std::to_string(getpid()));
    plugins::configure(R"({"good":{},"absent":{},"wrong":{},"number":{},"unknown":{}})");
    plugins::addListener("good", [](const std::string& event, const std::string& json) { say("event " + event + " " + json); });
    plugin("good", "echo", "{\"a\":[1,2.5,\"x\"]}");
    plugin("good", "echo", "[1]");
    plugin("good", "echo", "not json");
    for (const char* m : {"nothing", "null", "text", "fail", "fail empty", "throw", "twice", "event", "later"}) plugin("good", m, "{}");
    for (const char* n : {"absent", "wrong", "number", "unknown"}) plugin(n, "x", "{}");
    say("page " + std::to_string(NemiPluginPresentingViewController() != nil));
    if (mode == "--print") { std::fwrite(g_said.data(), 1, g_said.size(), stdout); return 0; }
    uint64_t sum = 14695981039346656037ull;
    for (const char c : g_said) sum = (sum ^ uint8_t(c)) * 1099511628211ull;
    constexpr uint64_t kSum = 0xcb2b005269b152bb;
    std::printf("web and plugins of macOS: %016llx %s\n", (unsigned long long)sum, sum == kSum ? "ok" : "is not the one of before");
    return sum != kSum;
}
