#pragma once
// Game thread only. No raw errors, paths, player IDs, screen parameters or save data.
// GPU-TWIN: exempt — bounded control flow and journal I/O.
// SIMD: exempt — sparse transitions, no bulk computation.
#include <chrono>
#include <cstdio>
#include <string>
#include <vector>
#include <unistd.h>
#if defined(__ANDROID__)
#include <android/log.h>
#endif

namespace aiverse::platform::startup {
struct Mark {
    std::string stage, screen;
    int ms, sequence, detail;
    long long launch;
};
using Sink = void (*)(const Mark&, bool previous, int exitReason);
struct Trace {
    using Clock = std::chrono::steady_clock;
    Clock::time_point begin = Clock::now();
    // Per-run correlation only. Never send the PID used for Android exit lookup.
    long long launch = std::chrono::duration_cast<std::chrono::microseconds>(begin.time_since_epoch()).count();
    std::string file, screen;
    int sequence = 0;
    Sink sink = nullptr;
    int (*exitReason)(int) = nullptr;
    bool enabled = false, denied = false, awaitingRender = false, awaitingPresent = false, first = true;
    std::vector<Mark> pending;

    static bool token(const std::string& s) {
        return !s.empty() && s.size() <= 40 &&
            s.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-") == std::string::npos;
    }
    void publish(const Mark& m) {
        if (!file.empty()) {
            const auto temp = file + ".tmp";
            if (auto* f = std::fopen(temp.c_str(), "w")) {
                const int n = std::fprintf(f, "%d %s %s %d %d %d %lld\n", int(getpid()), m.stage.c_str(),
                                           m.screen.c_str(), m.ms, m.sequence, m.detail, m.launch);
                if (std::fclose(f) == 0 && n > 0) std::rename(temp.c_str(), file.c_str());
            }
        }
        sink(m, false, 0);
    }
    void consent(Sink next) {
        if (!next) {
            denied = true;
            sink = nullptr;
            pending.clear();
            if (!file.empty()) std::remove(file.c_str());
            return;
        }
        if (sink || !enabled) return;
        denied = false;
        sink = next;
        if (auto* f = file.empty() ? nullptr : std::fopen(file.c_str(), "r")) {
            int pid, ms, seq, detail;
            long long run;
            char a[41], b[41];
            if (std::fscanf(f,"%d %40s %40s %d %d %d %lld",&pid,a,b,&ms,&seq,&detail,&run)==7 &&
                token(a) && token(b) && pid > 0 && seq > 0 && seq <= 48 && ms >= 0 && ms <= 120000)
                sink({a,b,ms,seq,detail,run}, true, exitReason ? exitReason(pid) : 0);
            std::fclose(f);
        }
        for (auto& m : pending) publish(m);
        pending.clear();
    }
    void mark(const char* stage, int detail = 0) {
        if (!enabled || denied || sequence >= 48) return;
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now()-begin).count();
        if (ms > 120000) return;
        Mark m{stage,screen.empty() ? "-" : screen,int(ms),++sequence,detail,launch};
#if defined(__ANDROID__)
        __android_log_print(ANDROID_LOG_INFO,"AIVERSE","[startup] %d %s %s %dms detail=%d",
                            sequence, stage, m.screen.c_str(), m.ms, detail);
#endif
        if (sink) publish(m); else pending.push_back(m);
    }
    void renderBegin() {
        if (awaitingRender) mark("screen_render");
    }
    void renderEnd(bool drew) {
        if (!awaitingRender) return;
        awaitingRender = false;
        awaitingPresent = drew;
        mark(drew ? "screen_drawn" : "screen_empty");
    }
    void presented() {
        if (first) { first = false; mark("first_present"); }
        if (awaitingPresent) { awaitingPresent = false; mark("screen_present"); }
    }
};
inline Trace& trace() { static Trace value; return value; }
}
