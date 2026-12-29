// What the users of a device share, in Fledge (engine/fledge/gpu_budget.fdg, gpu_times.fdg): random work whose results are those of the C++
// before, as hashes. With `times`: what the calls cost.
#include "engine/gfx/GpuAllocationBudget.h"
#include "engine/gfx/GpuBackgroundWorkBudget.h"
#include "engine/gfx/GpuPresentationWorkBudget.h"
#include "engine/gfx/GpuTimingRouter.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <optional>
#include <utility>
#include <vector>

using namespace nemi::gfx;

namespace {

struct Random {
    uint64_t s;
    uint32_t next() { s = s * 6364136223846793005ULL + 1442695040888963407ULL; return uint32_t(s >> 33); }
    int below(int n) { return int(next() % uint32_t(n)); }
    bool one(int in) { return below(in) == 0; }
};

struct Hash {
    uint64_t h = 14695981039346656037ULL;
    void add(uint64_t v) { h = (h ^ v) * 1099511628211ULL; h ^= h >> 29; }
    void add(const GpuTimingRouter::Sample& s) {
        uint64_t bits;
        std::memcpy(&bits, &s.milliseconds, 8);
        add(s.tag); add(bits); add(uint64_t(s.valid));
    }
    void add(const std::vector<GpuTimingRouter::Sample>& list) {
        add(uint64_t(list.size()));
        for (const auto& s : list) add(s);
    }
};

struct Device {
    struct Time { uint64_t tag; double milliseconds; bool valid; };
    bool agrees = true;
    uint64_t next = 1, done = 0;
    std::vector<uint64_t> tags;
    std::vector<Time> ready;
    bool timeGpuFrame(uint64_t tag) { if (agrees) tags.push_back(tag); return agrees; }
    bool beginGpuScope(uint64_t tag) { return timeGpuFrame(tag); }
    std::vector<Time> takeGpuTimings() { return std::exchange(ready, {}); }
    std::vector<Time> takeGpuScopeTimings() { return std::exchange(ready, {}); }
    uint64_t gpuSubmissionFence() const { return next; }
    uint64_t gpuCompletedFence() const { return done; }
};

uint64_t frames() {
    Hash h;
    Random r{1};
    for (int round = 0; round < 60; ++round) {
        GpuTimingRouter router;
        Device d;
        std::vector<uint32_t> clients{0, 77};
        const size_t most = r.one(3) ? 40 : 6;
        for (int step = 0; step < 600; ++step) {
            d.agrees = !r.one(8);
            const uint32_t client = clients[size_t(r.below(int(clients.size())))];
            const uint64_t tag = uint64_t(r.below(6)) * (r.one(2) ? 1 : 0x4000000000000001ULL);
            const int what = r.below(10);
            if (what == 0 && (clients.size() < most || r.one(9))) {
                const auto s = router.subscribe();
                h.add(uint64_t(s));
                if (s) clients.push_back(s);
            } else if (what == 1 && r.one(6)) {
                router.unsubscribe(client);
            } else if (what == 2) {
                router.cancel(client, tag);
            } else if (what < 7) {
                h.add(uint64_t(router.request(d, client, tag)));
            } else if (what < 9) {
                for (int m = r.below(5); m > 0 && !d.tags.empty(); --m) {
                    const size_t i = size_t(r.below(int(d.tags.size())));
                    const uint64_t spoiled = r.one(20) ? uint64_t(r.below(8)) : 0;
                    const double ms = r.next() * 1e-7;
                    d.ready.push_back({d.tags[i] ^ spoiled, ms, !r.one(5)});
                    if (!r.one(9)) d.tags.erase(d.tags.begin() + long(i));
                }
                router.poll(d);
            } else if (r.one(12)) {
                h.add(router.take(client));
            }
            for (size_t n : {router.subscribers(), router.pendingRequests(), router.unownedResults(), router.droppedResults()}) h.add(uint64_t(n));
        }
        for (uint32_t client : clients) h.add(router.take(client));
    }
    return h.h;
}

uint64_t parts() {
    Hash h;
    Random r{2};
    for (int round = 0; round < 60; ++round) {
        GpuScopeTimingRouter router;
        Device d;
        for (int step = 0; step < 600; ++step) {
            d.agrees = !r.one(8);
            const uint64_t tag = d.tags.empty() ? 5 : d.tags[size_t(r.below(int(d.tags.size())))];
            const int what = r.below(8);
            if (what == 0) {
                d.next += uint64_t(r.below(9));
            } else if (what == 1) {
                d.done = r.one(15) ? d.next + uint64_t(r.below(400)) : d.next - 1;
            } else if (what < 4) {
                const uint64_t next = d.next;
                if (r.one(20)) d.next = 0;
                h.add(router.begin(d));
                d.next = next;
            } else if (what == 4) {
                if (r.one(5)) router.cancel(tag);
            } else if (what == 5) {
                for (int m = r.below(6); m > 0; --m) {
                    const double ms = r.next() * 1e-7;
                    d.ready.push_back({r.one(4) ? uint64_t(r.below(50)) : tag, ms, !r.one(4)});
                }
                router.poll(d);
            } else if (what == 6) {
                const auto s = router.take(tag);
                h.add(uint64_t(s.has_value()));
                if (s) h.add(*s);
            } else if (r.one(40)) {
                h.add(router.takeLegacy());
            }
            h.add(uint64_t(router.pending()));
        }
        h.add(router.takeLegacy());
    }
    return h.h;
}

uint64_t memory() {
    Hash h;
    Random r{3};
    for (int round = 0; round < 80; ++round) {
        GpuAllocationBudget budget(r.one(3) ? 0 : size_t(1 + r.below(5000)));
        int device, other;
        uint64_t fence = 1;
        for (int step = 0; step < 500; ++step) {
            const int what = r.below(7);
            const size_t bytes = budget.stats().limit && r.one(60) ? ~size_t(0) : size_t(r.below(900));
            if (what < 3) {
                h.add(uint64_t(budget.reserve(bytes)));
            } else if (what < 5) {
                const uint64_t until = r.one(9) ? 0 : r.one(30) ? GpuAllocationBudget::unknownFence : fence + uint64_t(r.below(20));
                budget.retire(r.one(3) ? bytes : size_t(r.next()) % (budget.stats().active + 3), until);
            } else if (what == 5) {
                fence += uint64_t(r.below(9));
                budget.collect(r.one(40) ? ~uint64_t(0) : fence);
            } else if (r.one(20)) {
                budget.setLimit(size_t(1 + r.below(5000)));
            } else if (r.one(60)) {
                h.add(uint64_t(budget.bind(&device)));
                h.add(uint64_t(budget.bind(&other)));
                if (r.one(3)) budget.closeDevice(&device);
            }
            const auto s = budget.stats();
            for (uint64_t n : {uint64_t(s.limit), uint64_t(s.active), uint64_t(s.retiring), uint64_t(s.peak), s.denied}) h.add(n);
        }
    }
    return h.h;
}

uint64_t work() {
    Hash h;
    Random r{4};
    for (int round = 0; round < 80; ++round) {
        GpuBackgroundWorkBudget background;
        GpuPresentationWorkBudget picture;
        uint64_t frame = 1, fence = 1;
        for (int step = 0; step < 600; ++step) {
            frame += uint64_t(r.below(4));
            fence += uint64_t(r.below(3));
            const uint64_t f = r.one(30) ? frame - 1 : frame, now = f + fence, done = r.one(10) ? now : now - 1 - uint64_t(r.below(2));
            const uint64_t amount = uint64_t(r.below(66000)), bytes = uint64_t(r.below(530000));
            h.add(uint64_t(background.reserve(f, now, done, amount, bytes)));
            const auto s = background.stats();
            for (uint64_t n : {s.accepted, s.invalid, s.busy, s.cadence, s.exhausted, s.lastFrame, s.lastFence}) h.add(n);
            const uint32_t items = uint32_t(r.below(18)), ranges = uint32_t(r.below(r.one(8) ? 260 : 20));
            auto w = GpuPresentationWorkBudget::plan(items, ranges, r.one(30) ? ~uint64_t(0) : uint64_t(r.below(20000)));
            if (r.one(30)) w.rangePairs = ~uint64_t(0);
            h.add(uint64_t(picture.reserve(f, now, done, w)));
            const auto u = picture.used();
            for (uint64_t n : {uint64_t(u.items), uint64_t(u.commandSlots), u.nodeVisits, u.rangePairs}) h.add(n);
        }
    }
    return h.h;
}

template<class F> void measure(const char* name, F f) {
    double best = 1e9;
    for (int k = 0; k < 20; ++k) {
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < 20000; ++i) f(uint64_t(i));
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() / 20000);
    }
    std::printf("%-28s %7.1f ns\n", name, best);
}

void times() {
    Device d;
    GpuTimingRouter router;
    const auto a = router.subscribe(), b = router.subscribe();
    measure("frame times of two clients", [&](uint64_t i) {
        d.tags.clear();
        router.request(d, a, i);
        router.request(d, b, i);
        d.ready = {{d.tags[0], 1, true}, {d.tags[1], 1, true}};
        router.poll(d);
        router.take(a);
        router.take(b);
    });
    GpuScopeTimingRouter scopes;
    measure("times of two parts", [&](uint64_t i) {
        d.tags.clear();
        d.next = i + 2;
        d.done = i + 1;
        const uint64_t first = scopes.begin(d), second = scopes.begin(d);
        d.ready = {{first, 1, true}, {second, 1, true}};
        scopes.poll(d);
        scopes.take(first);
        scopes.take(second);
    });
    GpuAllocationBudget budget(size_t(1) << 20);
    uint64_t fence = 3;
    measure("memory of two buffers", [&](uint64_t) {
        budget.collect(++fence - 3);
        budget.reserve(1000);
        budget.reserve(2000);
        budget.retire(1000, fence);
        budget.retire(2000, fence);
    });
    GpuBackgroundWorkBudget background;
    measure("work in the background", [&](uint64_t i) { background.reserve(i + 1, i + 1, i, 5, 5); });
    GpuPresentationWorkBudget picture;
    const auto plan = GpuPresentationWorkBudget::plan(2, 4, 100);
    measure("work for the picture", [&](uint64_t i) { picture.reserve(i + 1, i + 1, i, plan); });
}

} // namespace

int main(int argc, char** argv) {
    if (argc > 1 && !std::strcmp(argv[1], "times")) { times(); return 0; }
    const struct { const char* name; uint64_t is, was; } results[] = {
        {"frames", frames(), 0x54986d6cb03e5b67}, {"parts", parts(), 0x4a87f3d0123d8b4b}, {"memory", memory(), 0x4d5eacf702a4a0f9}, {"work", work(), 0xbe20a22cafa8900c}};
    int bad = 0;
    for (const auto& r : results) {
        if (r.is == r.was) continue;
        ++bad;
        std::printf("%s: %016llx, not %016llx\n", r.name, (unsigned long long)r.is, (unsigned long long)r.was);
    }
    if (!bad) std::puts("gpu shares ok");
    return bad ? 1 : 0;
}
