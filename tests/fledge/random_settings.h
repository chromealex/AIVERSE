// Random settings as JSON, for the tests of animation, and how long things take.
#pragma once
#include "model_digest.h"
#include <algorithm>
#include <chrono>
#include <cstdio>

namespace modeldigest {
inline std::string quoted(const std::string& s) { return "\"" + s + "\""; }
inline float in(float low, float high) { return low + (unit() + 1) * .5f * (high - low); }
inline bool rare = false; // whether the settings may have faults
inline bool truths = true; // whether a number may be written as true
inline bool fault(int n = 60) { return rare && !below(n); }

// The members of one object. `some` leaves a member out half of the time.
struct Object {
    std::string text;
    void add(const std::string& key, const std::string& value) { text += (text.empty() ? "" : ",") + quoted(key) + ":" + value; }
    void some(const char* key, const std::string& value) { if (below(2)) add(key, value); }
    void number(const char* key, float low, float high) {
        some(key, fault() ? below(3) ? "-1" : below(2) ? "\"a\"" : "1e30" : truths && !below(20) ? "true" : modeldigest::number(in(low, high)));
    }
    std::string done() const { return "{" + text + "}"; }
};

template <class F> std::string list(int n, F&& f) {
    std::string out = "[";
    for (int i = 0; i < n; ++i) out += (i ? "," : "") + f(i);
    return out + "]";
}

inline std::string truth() { return below(2) ? "true" : "false"; }

template <class F> void time(const char* name, int times, F&& f) {
    double best = 1e9;
    for (int round = 0; round < 7; ++round) {
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() / times);
    }
    std::printf("%-12s %9.0f ns\n", name, best);
}
} // namespace modeldigest
