// Pages of shadows on the graphics card (engine/render/VirtualShadowDepthAtlas.h, engine/fledge/shadow_atlas.fdg): every call of the device is that
// of the old C++.
#include "engine/render/SunShadowDepthAtlas.h"
#include "engine/render/VirtualShadowLocalPages.h"
#include "trace_device.h"
#include <chrono>
#include <cstdlib>
#include <random>

using namespace nemi;
using namespace nemi::render;

static std::mt19937 r(11);
static uint32_t below(uint32_t n) { return uint32_t(r() % n); }
static bool one(uint32_t n) { return below(n) == 0; }
static double real(double a, double b) { return a + (b - a) * (double(r() >> 8) / 16777216.); }

struct Timed : TraceDevice {
    std::vector<uint64_t> open;
    bool beginGpuScope(uint64_t tag) override { return note("begin scope", {double(tag)}), good() ? (open.push_back(tag), true) : false; }
    void rest() {
        ++fence;
        if (!::one(5)) completed = fence - 1 - below(uint32_t(std::min<uint64_t>(fence - 1, 3)));
        if (::one(400)) fence += 300, completed = fence - 1;
        if (open.empty() || !::one(3)) return;
        const double ms = ::one(5) ? -1. : real(0, 9);
        times.push_back({open.back(), ms, !::one(5)}), open.pop_back();
    }
};

struct Sun {
    using Atlas = SunShadowDepthAtlas;
    SunVsmFrame frame() {
        const double x = real(-3, 3), y = real(-3, 3);
        return SunVsmFrame::at(x, y, 1 + below(12) / 11);
    }
    SunVsmRequest want(const SunVsmFrame& f) {
        const double x = real(-3, 3), y = real(-3, 3);
        const int level = int(below(kSunVsmLevels));
        return {f.pageAt(x, y, level), int(below(5))};
    }
    SunVsmBounds area(const SunVsmFrame&) {
        const double x = real(-3, 3), y = real(-3, 3), w = real(one(20) ? -1 : 0, 0.5);
        return {x, y, x + w, y + w};
    }
    void tell(TraceDevice& d, const SunVsmRasterPage& p) { d.note("page", {double(p.page.level), double(p.page.x), double(p.page.y), p.lightPlane.minX, p.lightPlane.maxY, double(p.rect.x), double(p.rect.y), double(p.rect.w)}); }
};
struct Lamps {
    using Atlas = LocalShadowDepthAtlas;
    LocalShadowFrame frame() {
        LocalShadowFrame f;
        for (int i = 0; i < 16; ++i)
            if (!one(4)) f.maps[size_t(i)].light = uint64_t(i + 1), f.maps[size_t(i)].lifetime = 1, f.maps[size_t(i)].projectionRevision = 1 + below(9) / 8;
        return f;
    }
    LocalShadowRequest want(const LocalShadowFrame& f) {
        const double x = real(0, 0.05), y = real(0, 0.05);
        const int layer = int(below(16));
        return {f.pageAt(layer, x, y), int(below(5))};
    }
    LocalShadowBounds area(const LocalShadowFrame& f) {
        const double x = real(0, 1), y = real(0, 0.1), w = real(0, 0.04);
        const auto& map = f.maps[below(16)];
        return {map.valid() ? map : VirtualShadowMapIdentity{99, 1, 1}, x, y, x + w, y + w};
    }
    void tell(TraceDevice& d, const VirtualShadowRasterPage<LocalShadowPage, LocalShadowBounds>& p) {
        d.note("page", {double(p.page.layer), double(p.page.x), double(p.page.y), p.lightPlane.minX, p.lightPlane.maxY, double(p.rect.x), double(p.rect.y), double(p.rect.w)});
    }
};

template <class Kind> static uint64_t games(int fails) {
    Timed d;
    Kind kind;
    for (int game = 0; game < 50; ++game) {
        typename Kind::Atlas atlas;
        d.dice = uint32_t(game * 7919 + fails), d.fails = game % 4 ? 0 : fails;
        const int size = int(one(9) ? below(5000) : 1 + below(300));
        const bool made = atlas.initialize(d, size);
        d.note(made ? "made" : "not made");
        if (made) d.note("size", {double(atlas.stats().poolCapacity), double(atlas.stats().tableBytes), double(atlas.stats().chargedBytes)});
        d.fails = fails;
        auto frame = kind.frame();
        for (int k = 0; made && k < 40; ++k) {
            if (one(6)) frame = kind.frame();
            std::vector<typename Kind::Atlas::Request> wants;
            for (uint32_t i = below(120); i; --i) wants.push_back(kind.want(frame));
            std::vector<typename Kind::Atlas::Change> changes;
            for (uint32_t i = one(3) ? below(4) : 0; i; --i) {
                const auto a = kind.area(frame), b = kind.area(frame);
                changes.push_back({a, b});
            }
            std::vector<std::decay_t<decltype(kind.area(frame))>> closed;
            for (uint32_t i = one(5) ? below(4) : 0; i; --i) closed.push_back(kind.area(frame));
            const typename Kind::Atlas::DrawPage draw = [&](gfx::Device& same, const auto& p) {
                if (&same != &d) throw 1;
                kind.tell(d, p);
                if (one(uint32_t(fails ? 9 : 90))) throw std::runtime_error("no page");
                return !one(uint32_t(fails ? 9 : 90));
            };
            d.healthy = !(fails && one(40));
            const size_t budget = below(40);
            const bool all = one(30);
            const auto b = atlas.update(frame, wants, budget, changes, all, one(30) ? typename Kind::Atlas::DrawPage{} : draw, closed);
            const auto& s = atlas.stats();
            d.note("binding", {double(b.valid()), double(b.atlas.id), double(b.table.id), double(b.layout.columns), double(b.layout.rows), double(b.frameFence), double(atlas.depthForReadback().id)});
            d.note("stats", {double(s.residentPages), double(s.pendingPages), double(s.requests), double(s.requestMisses), double(s.jobsScheduled), double(s.pagesRendered), double(s.pagesFailed), double(s.pagesPublished),
                             double(s.deferred), double(s.invalidRequests), double(s.tableUploadBytes), double(s.excludedRequests), double(s.evictions), double(s.tableReady), double(s.sampleable), double(s.gpuTimingValid),
                             double(s.gpuTimingFence), s.gpuMs});
            d.rest();
        }
        d.healthy = true, d.completed = d.fence++;
        atlas.releaseAfterIdle();
        d.note("gone", {double(d.buffers.size()), double(d.textures.size())});
    }
    std::printf("%016llx of %llu calls\n", (unsigned long long)d.hash, (unsigned long long)d.calls);
    return d.hash;
}

static void sizes() {
    TraceDevice d;
    for (int n = -2; n < 4100; ++n) {
        const auto l = VirtualShadowAtlasLayout::make(n);
        d.note("size", {double(l.capacity), double(l.columns), double(l.rows)});
    }
    if (d.hash != 0x0f1ff90fe429fc05ull) std::puts("other sizes than before"), std::exit(1);
}

int main() {
    sizes();
    const uint64_t a = games<Sun>(0), b = games<Sun>(60), c = games<Lamps>(0), e = games<Lamps>(60);
    if (std::getenv("NEMI_TIME")) {
        TraceDevice d;
        SunShadowDepthAtlas atlas;
        atlas.initialize(d, 256);
        const auto frame = SunVsmFrame::at(0, 0, 1);
        std::vector<SunVsmRequest> wants;
        for (int i = 0; i < 256; ++i) wants.push_back({frame.pageAt(sunVsmPageSpan(0) * (i % 16 + 0.5), sunVsmPageSpan(0) * (i / 16 + 0.5), 0), 1});
        double best = 1e9;
        for (int k = 0; k < 50; ++k) {
            const auto t = std::chrono::steady_clock::now();
            atlas.update(frame, wants, 256, {}, true, [](gfx::Device&, const SunVsmRasterPage&) { return true; });
            best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count());
            d.completed = d.fence++;
        }
        std::printf("  256 pages drawn: %.3f us\n", best);
        atlas.releaseAfterIdle();
    }
    if (a != 0x9998e08a0077f470ull || b != 0xca3454f42cafe6efull || c != 0x08fa6158b26eab12ull || e != 0xd57a97ddb9e50828ull) return std::puts("other calls than before"), 1;
    std::puts("ok");
}
