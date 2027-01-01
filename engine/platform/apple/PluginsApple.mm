// Plugins on iOS and macOS: classes from Info.plist "NemiPlugins". Their calls, answers and JSON are Fledge (apple/plugins.fdg in fledge); this file is
// Objective-C++ because only that catches the exceptions of a plugin.
#include "engine/platform/Plugins.h"
#include "engine/platform/apple/fledge/AppleMemory.h"

#import "NemiPlugin.h"

#include <string>

namespace {
using nemi::platform::apple::Memory;

fl_str given(const std::string& s) { return {s.data(), int64_t(s.size())}; }
std::string text(fl_str s) { return {s.ptr, size_t(s.len)}; }

struct Host {   // struct NemiApplePlugins of fledge/head.c
    void (*answered)(int64_t, bool, const char*, int64_t) = [](int64_t call, bool ok, const char* t, int64_t n) {
        nemi::plugins::detail::completeCall(uint64_t(call), ok, {t, size_t(n)});
    };
    void* (*call)(void*, void*, void*, void*) = [](void* plugin, void* method, void* args, void* reply) -> void* {
        @try {
            [(__bridge id<NemiPlugin>)plugin call:(__bridge NSString*)method args:(__bridge NSDictionary*)args reply:(__bridge NemiPluginReply*)reply];
        } @catch (NSException* e) {
            return (__bridge void*)(e.reason ?: @"");
        }
        return nullptr;
    };
};

void* calls() {
    static const Host host;
    static void* const it = nemi_apple_fdg_plugin_start(const_cast<Host*>(&host));
    return it;
}

struct AppleBackend : nemi::plugins::detail::Backend {
    bool available(const std::string& name) override { const Memory memory; return nemi_apple_fdg_plugin_available(given(name)); }
    void call(const std::string& name, const std::string& method, const std::string& args, uint64_t callId) override {
        const Memory memory;
        nemi_apple_fdg_plugin_call(calls(), given(name), given(method), const_cast<char*>(args.data()), int64_t(args.size()), int64_t(callId));
    }
};
AppleBackend g_backend;

// Installed when the runtime loads; the Apple platform files run before any plugin call.
struct Install { Install() { nemi::plugins::detail::setBackend(&g_backend); } } g_install;
} // namespace

void NemiPluginEmit(NSString* plugin, NSString* event, id data) {
    const Memory memory;
    nemi_apple_fdg_plugin_event((__bridge void*)plugin, (__bridge void*)event, (__bridge void*)data,
                                {[](void*, fl_str p, fl_str e, fl_str d) { nemi::plugins::emit(text(p), text(e), text(d)); }, nullptr});
}

id NemiPluginPresentingViewController(void) { return (__bridge id)nemi_apple_fdg_plugin_presenter(); }
