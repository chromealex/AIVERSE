// Pages of the sun for scenes with their own shaders and the draws that ask for pages (engine/render/SunVirtualShadows.h, SunShadowReceiverFeedback.h,
// VirtualShadowLocalFeedback.h; engine/fledge/shadow_tiles.fdg, shadow_seek.fdg): every call of the device is that of the old C++.
#include "engine/render/SunVirtualShadows.h"
#include "engine/render/VirtualShadowLocalFeedback.h"
#include "trace_device.h"
#include <chrono>
#include <cstdlib>
#include <random>

using namespace nemi;
using namespace nemi::render;

static std::mt19937 r(17);
static uint32_t below(uint32_t n) { return uint32_t(r() % n); }
static bool one(uint32_t n) { return below(n) == 0; }
static double real(double a, double b) { return a + (b - a) * (double(r() >> 8) / 16777216.); }
static mat4 view() {
    mat4 m{};
    for (float& f : m.m) f = float(real(-2, 2));
    return m;
}

struct Seen : TraceDevice {
    void rest(int tiles, int layers) {
        ++fence, completed = fence - 1;
        if (readings.empty() || ::one(3)) return;
        auto now = std::move(readings);
        readings.clear();
        for (auto& w : now) {
            gfx::TextureReadbackResult got;
            if (!::one(20)) {
                got.width = w.width, got.height = w.height, got.pixels.resize(size_t(w.width) * size_t(w.height) * 4);
                const uint32_t n = below(400);
                for (uint32_t i = 0; i < n; ++i) {
                    const uint32_t pixel = below(uint32_t(w.width * w.height)), x = below(9) + uint32_t(tiles) / 2 - 4, y = below(9) + uint32_t(tiles) / 2 - 4;
                    const int layer = int(below(uint32_t(layers)));
                    const uint32_t word = gfx::encodeVirtualTextureFeedback({0, int(x), int(y), layer});
                    for (int k = 0; k < 4; ++k) got.pixels[size_t(pixel) * 4 + size_t(k)] = uint8_t(word >> (8 * k));
                }
            }
            w.to(std::move(got));
        }
    }
    // The picture that is read back is never sampled, so its filter may differ (page_feedback.fdg).
    gfx::TextureHandle createTexture(const gfx::TextureDesc& d) override {
        gfx::TextureDesc same = d;
        if (d.width == 40 || d.width == 480) same.filter = gfx::Filter::Nearest;
        return TraceDevice::createTexture(same);
    }
    gfx::TextureHandle depth(int w, int h) {
        const int before = fails;
        fails = 0;
        gfx::TextureDesc d;
        d.width = w, d.height = h, d.format = gfx::PixelFormat::Depth, d.renderTarget = true;
        const auto t = createTexture(d);
        fails = before;
        return t;
    }
};

static uint64_t sun(int fails) {
    Seen d;
    for (int game = 0; game < 24; ++game) {
        SunVirtualShadows s;
        d.dice = uint32_t(game * 7919 + fails), d.fails = game % 3 ? 0 : fails;
        d.about.clipDepthZeroToOne = game & 1, d.about.renderTargetFlipY = game & 2;
        SunVirtualShadowsConfig c;
        c.pages = 1 + int(below(400)), c.pagesPerFrame = 1 + int(below(256));
        c.feedbackWidth = 40, c.feedbackHeight = 30, c.moving = game % 4 != 0;
        const bool made = s.initialize(d, c);
        d.note(made ? "made" : "not made");
        d.fails = fails;
        const auto depth = d.depth(64, 20);
        SunVirtualShadowsFrame f;
        for (int k = 0; made && k < 60; ++k) {
            f.eye.x += real(-2, 2), f.eye.z += real(-2, 2);
            if (one(30)) f.eye.x += 5000;
            if (one(15)) f.sun = {float(real(-1, 1)), 1, float(real(-1, 1))};
            if (one(40)) ++f.world;
            d.note("begin", {double(s.begin(d, f))});
            if (one(4)) {
                const double x = real(-9, 9), z = real(-9, 9), size = real(0, 9);
                s.changed({f.eye.x + x, 0, f.eye.z + z}, size);
            }
            std::vector<SunVirtualShadowMover> movers;
            for (uint32_t i = below(5); i; --i) {
                const double x = real(-30, 30), z = real(-30, 30), size = real(0, 3);
                movers.push_back({{f.eye.x + x, 0, f.eye.z + z}, size});
            }
            const SunVirtualShadows::Draw draw = [&](gfx::Device&, const SunVirtualShadowRegion& g) {
                d.note("region", {double(g.rect.x), double(g.rect.y), double(g.rect.w), double(g.rect.h), double(g.level), g.texel, double(g.moving), g.centreX, g.halfY}), d.bytes(g.clip.m, 64);
                return !one(uint32_t(fails ? 6 : 40));
            };
            const bool shown = s.render(d, draw, movers, one(5) ? SunVirtualShadows::Draw{} : draw);
            const auto& t = s.stats();
            d.note("stats", {double(shown), double(t.requests), double(t.resident), double(t.missing), double(t.drawn), double(t.regions), double(t.movingPages), double(t.movingRegions), double(t.merged),
                             double(t.deferred), double(t.bytes), double(t.steps), double(t.cuts), double(t.stepping), double(t.answered), t.coarser});
            s.bind(d, 3, 4, 1);
            const mat4 m = view();
            d.note("asked", {double(s.request(d, depth, m))});
            d.rest(kSunVsmPagesPerLevel, kSunVsmLevels);
        }
        d.readings.clear();
        s.releaseAfterIdle();
        d.destroyTexture(depth);
        d.note("gone", {double(d.buffers.size()), double(d.textures.size())});
    }
    std::printf("%016llx of %llu calls\n", (unsigned long long)d.hash, (unsigned long long)d.calls);
    return d.hash;
}

static uint64_t lamps(int fails) {
    Seen d;
    for (int game = 0; game < 30; ++game) {
        LocalShadowReceiverFeedback s;
        d.dice = uint32_t(game * 7919 + fails), d.fails = game % 3 ? 0 : fails;
        d.about.clipDepthZeroToOne = game & 1, d.about.renderTargetFlipY = game & 2;
        const bool made = s.initialize(d);
        d.note(made ? "made" : "not made");
        d.fails = fails;
        const int wide = 64 + int(below(900)), high = 20 + int(below(500));
        const auto depth = d.depth(wide, high);
        LocalShadowProjectionSet set;
        for (int i = 0; i < 16; ++i) {
            if (one(3)) continue;
            const VirtualShadowMapIdentity id{uint64_t(i + 1), 1, 1};
            const float3 at{float(i), 2, 0};
            if (localShadowSpotProjection(id, at, {0, -1, 0.1f}, 0.7f, 0.1f, 20, set.projections[size_t(i)])) set.frame.maps[size_t(i)] = id;
        }
        for (int k = 0; made && k < 12; ++k) {
            d.note("prepare", {double(s.prepare(set))});
            for (const auto& q : s.requests()) d.note("wish", {double(q.page.layer), double(q.page.x), double(q.page.y), double(q.priority)});
            const mat4 m = view();
            d.note("asked", {double(s.capture(depth, m)), double(s.stats().direct), double(s.stats().expanded), double(s.stats().capturedFence)});
            d.rest(kLocalShadowTiles, 16);
        }
        d.readings.clear();
        s.releaseAfterIdle();
        d.destroyTexture(depth);
        d.note("gone", {double(d.buffers.size()), double(d.textures.size())});
    }
    std::printf("%016llx of %llu calls\n", (unsigned long long)d.hash, (unsigned long long)d.calls);
    return d.hash;
}

int main() {
    const uint64_t a = sun(0), b = sun(60), c = lamps(0), e = lamps(60);
    if (std::getenv("NEMI_TIME")) {
        TraceDevice d;
        SunVirtualShadows s;
        SunVirtualShadowsConfig config;
        config.feedbackWidth = 40, config.feedbackHeight = 30;
        s.initialize(d, config);
        double best = 1e9;
        SunVirtualShadowsFrame f;
        for (int k = 0; k < 60; ++k) {
            const auto t = std::chrono::steady_clock::now();
            s.begin(d, f), s.changedAll();
            const auto draw = [](gfx::Device&, const SunVirtualShadowRegion&) { return true; };
            const SunVirtualShadowMover all{{}, 1e4};
            s.render(d, draw, std::span(&all, 1), draw);
            if (k > 9) best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count());
            d.completed = d.fence++;
        }
        std::printf("  a frame that draws %zu pages: %.3f us\n", s.stats().drawn, best);
        s.releaseAfterIdle();
    }
    if (a != 0x00393aeff25e8aaeull || b != 0x4aab05dac1cd0febull || c != 0xee0a883f812881afull || e != 0x7715713ff6da58d8ull) return std::puts("other calls than before"), 1;
    std::puts("ok");
}
