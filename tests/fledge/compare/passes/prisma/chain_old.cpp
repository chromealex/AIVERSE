// Old C++ of the chain with a recorder instead of a device; comparison only.
#include "engine/render/PrismaFrame.h"
#include <cmath>
#include <cstring>
#include <algorithm>
#include "chain_case.h"
namespace oldchain {
using namespace nemi; using namespace nemi::render;
struct SimpleU { float px[4]; float p0[4]; float sun[4]; };
struct ExposureMeterU { float px[4], p0[4], sun[4], region[4], regionBox[4]; };
struct ExtraU { float px[4], p0[4], p1[4], p2[4], p3[4]; float rest[36]; };
static void put(float* d, float a, float b, float c, float e) { d[0] = a; d[1] = b; d[2] = c; d[3] = e; }
struct Tex { int role = -2; bool valid() const { return role != -2; } };
struct Target { Tex tex; int w = 0, h = 0; };
enum { kPrefilter, kDown, kUp, kBlur, kShaftsPre, kShafts, kFxaa, kDepthOfField, kExposureLog, kExposureReduce, kExposureAdapt, kFlareGhost = 17, kHistogram = 23, kHistogramResolve = 24 };
enum { kBloomDown = 10, kBloomUp = 20, kTilt0 = 30, kTilt1 = 31, kShaft0 = 40, kShaft1 = 41, kExposureMip = 80, kFlare0 = 63, kFlare1, kFlare2, kStreak0, kStreak1, kHalo0, kHalo1, kHistogramBins = 150, kHistogramMean = 151 };
struct Id { int v; bool valid() const { return true; } };
struct Pipes { int operator[](int i) const { return i; } };
#define COMMON \
    const Pipes pipes_; const int set = 0; struct { void setGpuPassLabel(const char*) {} } dev; (void)dev; \
    const auto target = [](int, int role, int w, int h) { return Target{{role}, std::max(w, 1), std::max(h, 1)}; }; \
    const auto program = [](int p) { return Id{p}; }; const auto depthFor = [](int, int, int) { return Id{0}; }; (void)depthFor; \
    const auto draw = [&](int, const Target& dst, int pipe, const void* u, size_t size, std::initializer_list<std::pair<int, Tex>> tex) { \
        Rec r; r.v[0] = pipe, r.v[1] = dst.tex.role, r.v[2] = dst.w, r.v[3] = dst.h, r.v[4] = r.v[5] = -2; for (auto& [slot, t] : tex) r.v[4 + slot] = t.role; \
        std::memcpy(r.n, u, std::min(size, sizeof r.n)); out.push_back(r); };

Picture picture(const ChainCase& k) {
    std::vector<Rec> out; COMMON
    const auto& active = k.active; const auto& f = k; const PrismaQuality quality_ = k.quality; const float flip = k.flip ? 1.f : 0.f; const int w = k.w, h = k.h; const Target src{{-1}, w, h};
    auto find = [&](PrismaType t) -> const PrismaEffect* { for (auto* e : active) if (e->type == t) return e; return nullptr; };
    dev.setGpuPassLabel("post.bloom");
    // ---- bloom: prefilter -> dual-filter down chain -> up chain
    Tex bloomTex;
    float bloomNorm = 1;
    const PrismaEffect* bloom = find(PrismaType::Bloom);
    if (bloom && program(kPrefilter).valid() && program(kDown).valid() && program(kUp).valid()) {
        const BloomPlan plan = bloomPlan(quality_);
        const char* chainFlag = (const char*)nullptr;
        const bool chainEnabled = chainFlag && std::strcmp(chainFlag, "1") == 0;
        const char* poolFlag = (const char*)nullptr;
        const bool pooledBloom = chainEnabled && poolFlag && std::strcmp(poolFlag, "1") == 0;
        std::vector<Target> down;
        int lw = std::max(1, w / plan.startDiv), lh = std::max(1, h / plan.startDiv);
        for (int i = 0; i < plan.levels && lw >= 2 && lh >= 2; ++i, lw /= 2, lh /= 2) {
            if (pooledBloom) {
                Target descriptor;
                descriptor.w = lw; descriptor.h = lh;
                down.push_back(descriptor);
            } else {
                down.push_back(target(set, kBloomDown + i, lw, lh));
            }
        }
        if (!down.empty()) {
            // Stage 16: opt-in complete Bloom graph. All physical textures
            // remain in the existing per-viewport Sized cache; the graph
            // handles pass dependencies/order, not cross-frame ownership.
            const bool bloomChainHandled = false;
if (!bloomChainHandled) {
            if (pooledBloom) for (size_t i = 0; i < down.size(); ++i)
                down[i] = target(set, kBloomDown + static_cast<int>(i),
                                 down[i].w, down[i].h);
            SimpleU u{};
            const float spread = float(plan.startDiv) * 0.5f;
            put(u.px, spread / float(w), spread / float(h), flip, 0);
            put(u.p0, bloom->get("threshold"), bloom->get("knee"), 0, 0);
            // Stage 15: optionally route bloom's *first* prefilter pass
            // through the same graph/RHI contract used by experimental FXAA.
            // The remaining bloom down/up passes keep the existing path.
            const bool bloomGraphDrawn = false;
if (!bloomGraphDrawn)
                draw(set, down[0], pipes_[kPrefilter], &u, sizeof u, {{0, src.tex}});
            for (size_t i = 1; i < down.size(); ++i) {
                put(u.px, 1.0f / float(down[i - 1].w), 1.0f / float(down[i - 1].h), flip, 0);
                draw(set, down[i], pipes_[kDown], &u, sizeof u, {{0, down[i - 1].tex}});
            }
            const float scatter = 0.3f + 0.7f * bloom->get("radius");
            Target low = down.back();
            for (int i = int(down.size()) - 2; i >= 0; --i) {
                const Target up = target(set, kBloomUp + i, down[size_t(i)].w, down[size_t(i)].h);
                put(u.px, 1.0f / float(low.w), 1.0f / float(low.h), flip, 0);
                put(u.p0, scatter, 0, 0, 0);
                draw(set, up, pipes_[kUp], &u, sizeof u, {{0, low.tex}, {1, down[size_t(i)].tex}});
                low = up;
            }
            bloomTex = low.tex;
            bloomNorm = 0;
            for (size_t k = 0; k < down.size(); ++k) bloomNorm += std::pow(scatter, float(k));
            } // legacy Bloom chain
        }
    }

    dev.setGpuPassLabel("post.lens");
    // ---- 2026-11-22: lens flare ghosts, anamorphic streaks, halation. Each takes its own
    // bright pass of the current image and is added in the final composite (HDR: before
    // tone mapping), so lens dirt can modulate flare and bloom together.
    Tex flareTex, streakTex, haloTex;
    if (const PrismaEffect* fl = find(PrismaType::LensFlare);
        fl && fl->get("intensity") > 0 && src.tex.valid() &&
        program(kPrefilter).valid() && program(kFlareGhost).valid() && program(kBlur).valid()) {
        const FlarePlan plan = flarePlan(quality_);
        const int fw = std::max(2, w / plan.div), fh = std::max(2, h / plan.div);
        const Target a = target(set, kFlare0, fw, fh), b = target(set, kFlare1, fw, fh), c = target(set, kFlare2, fw, fh);
        if (a.tex.valid() && b.tex.valid() && c.tex.valid()) {
            SimpleU pre{};
            put(pre.px, 0.5f / float(fw), 0.5f / float(fh), flip, 0);
            put(pre.p0, fl->get("threshold"), 0.5f, 0, 0);
            draw(set, a, pipes_[kPrefilter], &pre, sizeof pre, {{0, src.tex}});
            ExtraU g{};
            put(g.px, 1.0f / float(fw), 1.0f / float(fh), flip, 0);
            put(g.p0, std::round(fl->get("ghosts")), fl->get("ghostSpacing"), fl->get("halo"), fl->get("haloWidth"));
            put(g.p1, fl->get("chromatic"), float(w) / float(h), 0, 0);
            draw(set, b, pipes_[kFlareGhost], &g, sizeof g, {{0, a.tex}});
            for (int i = 0; i < plan.blurPasses; ++i) {
                SimpleU bh{};
                put(bh.px, 1.0f / float(fw), 1.0f / float(fh), flip, 0);
                put(bh.p0, 1.5f, 0, 0, 0);
                draw(set, c, pipes_[kBlur], &bh, sizeof bh, {{0, b.tex}});
                put(bh.p0, 0, 1.5f, 0, 0);
                draw(set, b, pipes_[kBlur], &bh, sizeof bh, {{0, c.tex}});
            }
            flareTex = b.tex;
        }
    }
    if (const PrismaEffect* st = find(PrismaType::AnamorphicStreaks);
        st && st->get("intensity") > 0 && src.tex.valid() && program(kPrefilter).valid() && program(kBlur).valid()) {
        const StreakPlan plan = streakPlan(quality_);
        const int sw = std::max(2, w / plan.div), sh = std::max(2, h / (plan.div * 2));
        const Target a = target(set, kStreak0, sw, sh), b = target(set, kStreak1, sw, sh);
        if (a.tex.valid() && b.tex.valid()) {
            SimpleU pre{};
            put(pre.px, 0.5f / float(sw), 0.5f / float(sh), flip, 0);
            put(pre.p0, st->get("threshold"), 0.5f, 0, 0);
            draw(set, a, pipes_[kPrefilter], &pre, sizeof pre, {{0, src.tex}});
            // Horizontal only, the spread doubles each pass (tripling left gaps between the
            // five taps and smeared the whole row): streaks of ~2^passes * 6 texels.
            const float base = 0.6f + 2.4f * st->get("length");
            Target from = a, to = b;
            for (int i = 0; i < plan.passes; ++i) {
                SimpleU bu{};
                put(bu.px, 1.0f / float(sw), 1.0f / float(sh), flip, 0);
                put(bu.p0, base * std::pow(2.0f, float(i)) * (float(sw) / 480.0f + 0.5f), 0, 0, 0);
                draw(set, to, pipes_[kBlur], &bu, sizeof bu, {{0, from.tex}});
                std::swap(from, to);
            }
            streakTex = from.tex;
        }
    }
    if (const PrismaEffect* ha = find(PrismaType::Halation);
        ha && ha->get("intensity") > 0 && src.tex.valid() && program(kPrefilter).valid() && program(kBlur).valid()) {
        const int hw = std::max(2, w / 2), hh = std::max(2, h / 2);
        const Target a = target(set, kHalo0, hw, hh), b = target(set, kHalo1, hw, hh);
        if (a.tex.valid() && b.tex.valid()) {
            SimpleU pre{};
            put(pre.px, 0.5f / float(hw), 0.5f / float(hh), flip, 0);
            put(pre.p0, ha->get("threshold"), 0.6f, 0, 0);
            draw(set, a, pipes_[kPrefilter], &pre, sizeof pre, {{0, src.tex}});
            const float spread = 0.8f + 4.0f * ha->get("radius");
            SimpleU bu{};
            put(bu.px, 1.0f / float(hw), 1.0f / float(hh), flip, 0);
            put(bu.p0, spread, 0, 0, 0);
            draw(set, b, pipes_[kBlur], &bu, sizeof bu, {{0, a.tex}});
            put(bu.p0, 0, spread, 0, 0);
            draw(set, a, pipes_[kBlur], &bu, sizeof bu, {{0, b.tex}});
            haloTex = a.tex;
        }
    }

    dev.setGpuPassLabel("post.tiltShift");
    // ---- tilt-shift: downsample + one separable gaussian (H, V)
    Tex tiltTex;
    const PrismaEffect* tilt = find(PrismaType::TiltShift);
    if (tilt && program(kDown).valid() && program(kBlur).valid()) {
        const BlurPlan plan = tiltBlurPlan(quality_);
        const Target a = target(set, kTilt0, w / plan.div, h / plan.div), b = target(set, kTilt1, w / plan.div, h / plan.div);
        SimpleU u{};
        put(u.px, float(plan.div) * 0.5f / float(w), float(plan.div) * 0.5f / float(h), flip, 0);
        const SimpleU downU = u;
        const float spread = (0.5f + 2.0f * tilt->get("blur")) * (plan.div == 2 ? 2.0f : 1.0f);   // same radius on screen
        put(u.px, 1.0f / float(a.w), 1.0f / float(a.h), flip, 0);
        // A stretched five-tap kernel duplicates thin HDR highlights. Sample
        // contiguous texel pairs in both axes at the requested standard deviation.
        const float sigma = 1.7f * spread;
        put(u.p0, 1, 0, sigma, 0);
        const SimpleU horizontalU = u;
        put(u.p0, 0, 1, sigma, 0);
        const SimpleU verticalU = u;

        const bool graphHandled = false;
if (!graphHandled) {
            draw(set, a, pipes_[kDown], &downU, sizeof downU, {{0, src.tex}});
            draw(set, b, pipes_[kBlur], &horizontalU, sizeof horizontalU, {{0, a.tex}});
            draw(set, a, pipes_[kBlur], &verticalU, sizeof verticalU, {{0, b.tex}});
            tiltTex = a.tex;
        }
    }

    dev.setGpuPassLabel("post.sunShafts");
    // ---- sun shafts: from the sun on screen, or (top-down cameras rarely see the sun) from a point
    // just past the screen edge in the direction the sunlight comes from
    Tex shaftTex;
    float shaftColor[3] = {0, 0, 0};
    const PrismaEffect* shafts = find(PrismaType::SunShafts);
    if (shafts && program(kShaftsPre).valid() && program(kShafts).valid()) {
        const float3 sd = normalize(f.lighting.sunDir);
        const float4 c = f.viewProj * float4{sd.x, sd.y, sd.z, 0.0f};   // direction: the sun at infinity
        float nx = 0, ny = 0;
        bool placed = false;
        if (c.w > 1e-4f && std::max(std::fabs(c.x / c.w), std::fabs(c.y / c.w)) < 1.3f) { nx = c.x / c.w; ny = c.y / c.w; placed = true; }
        else {
            const mat4 inv = f.viewProj.inverse();
            const float4 m = inv * float4{0, 0, 0.5f, 1};
            if (std::fabs(m.w) > 1e-6f) {
                const float3 p0{m.x / m.w, m.y / m.w, m.z / m.w};
                const float3 p1 = p0 + sd * std::max(1.0f, length(p0 - f.cameraPos) * 0.25f);
                const float4 a0 = f.viewProj * float4{p0.x, p0.y, p0.z, 1}, a1 = f.viewProj * float4{p1.x, p1.y, p1.z, 1};
                if (a0.w > 1e-4f && a1.w > 1e-4f) {
                    float dx = a1.x / a1.w - a0.x / a0.w, dy = a1.y / a1.w - a0.y / a0.w;
                    const float l = std::sqrt(dx * dx + dy * dy);
                    if (l > 1e-5f) { nx = dx / l * 1.35f; ny = dy / l * 1.35f; placed = true; }
                }
            }
        }
        // a sun far outside the frustum to the side fades out instead of streaking from the screen edge (#477)
        const float vis = placed ? std::clamp(f.lighting.sunIntensity, 0.0f, 1.0f) * std::clamp(sd.y * 4.0f + 0.2f, 0.0f, 1.0f) *
                                   shaftsOffscreenFade(c.x, c.y, c.w) : 0.0f;
        {
            if (vis > 0.01f) {
                const ShaftsPlan plan = shaftsPlan(quality_);
                float sx = nx * 0.5f + 0.5f, sy = ny * 0.5f + 0.5f;
                if (flip > 0.5f) sy = 1.0f - sy;
                const Target a = target(set, kShaft0, w / plan.div, h / plan.div), b = target(set, kShaft1, w / plan.div, h / plan.div);
                SimpleU u{};
                const float spread = float(plan.div) * 0.5f;
                put(u.px, spread / float(w), spread / float(h), flip, 0);
                put(u.p0, shafts->get("threshold"), 0, 0, 0);
                put(u.sun, sx, sy, 0, float(w) / float(h));
                const SimpleU prefilterU = u;
                put(u.px, 1.0f / float(a.w), 1.0f / float(a.h), flip, 0);
                put(u.p0, float(plan.samples), 0.3f + 0.6f * shafts->get("length"), 0.97f, 1.6f);
                const SimpleU radialU = u;
                const bool shaftGraphHandled = false;
if (!shaftGraphHandled) {
                    draw(set, a, pipes_[kShaftsPre], &prefilterU,
                         sizeof prefilterU, {{0, src.tex}});
                    draw(set, b, pipes_[kShafts], &radialU,
                         sizeof radialU, {{0, a.tex}});
                    shaftTex = b.tex;
                }
                const float* col = shafts->color("color");
                const float k = shafts->get("intensity") * vis;
                for (int i = 0; i < 3; ++i) shaftColor[i] = col[i] * k;
            }
        }
    }


    return {out, {bloomTex.role, flareTex.role, streakTex.role, haloTex.role, tiltTex.role, shaftTex.role}, bloomNorm, {shaftColor[0], shaftColor[1], shaftColor[2]}};
}
std::vector<Rec> meter(const PrismaEffect& e, int w, int h, bool flipped, const Prisma::ExposureMeterRegion& meterRegion, bool histogramRequested, int& last) {
    std::vector<Rec> out; COMMON
    const auto* autoEffect = &e; const float flip = flipped ? 1.f : 0.f; const bool regionRequested = meterRegion.enabled; const Target scene{{-1}, w, h}; bool histogramEncoded = false; const auto resetAutoExposure = [](int) {}; const int viewId_ = 0;
    {
        Tex source = scene.tex;
        Tex histogramSource;
        int histogramW = 0, histogramH = 0;
        int pw = w, ph = h;
        bool valid = source.valid();
        for (int level = 0; valid && (pw > 1 || ph > 1) && level < 15; ++level) {
            // 4:1 per axis where the source allows it: the four taps sit one source texel from the
            // block centre, so each bilinear fetch averages a 2x2 quad and one pass covers 4x4 texels
            // (half the passes of a 2:1 pyramid; each tiny pass costs a render-pass round trip).
            // The luminance pass takes log2 of those 2x2 radiance means (a metering-only bias).
            const int fx = pw >= 4 ? 4 : 2, fy = ph >= 4 ? 4 : 2;
            const int nextW = std::max(1, (pw + fx - 1) / fx);
            const int nextH = std::max(1, (ph + fy - 1) / fy);
            const Target mip = target(set, kExposureMip + level, nextW, nextH);
            if (!mip.tex.valid() || !depthFor(set, nextW, nextH).valid()) {
                valid = false;
                break;
            }
            ExposureMeterU measure{};
            put(measure.px, float(fx / 2) / float(pw), float(fy / 2) / float(ph), flip, 0);
            if (level == 0) {
                put(measure.p0, autoEffect->get("centerWeight"),
                    autoEffect->get("centerRadius"),
                    autoEffect->get("highlightRejection"),
                    meterRegion.outsideWeight);
                put(measure.sun, autoEffect->get("minMeterLogL"),
                    autoEffect->get("maxMeterLogL"),
                    autoEffect->get("highlightStartEV"),
                    autoEffect->get("highlightSoftnessEV"));
                put(measure.region, meterRegion.centerX,
                    meterRegion.centerY,
                    regionRequested ? meterRegion.radius : -1.0f,
                    meterRegion.feather);
                put(measure.regionBox, meterRegion.halfWidth,
                    meterRegion.halfHeight, meterRegion.box ? 1.0f : 0.0f, 0);
            }
            draw(set, mip, pipes_[level == 0 ? kExposureLog : kExposureReduce],
                 &measure, level == 0 ? sizeof measure : sizeof(SimpleU),
                 {{0, source}});
            source = mip.tex;
            // First pyramid level that fits 64 x 64 feeds the histogram.
            if (histogramRequested && !histogramSource.valid() && nextW <= 64 && nextH <= 64) {
                histogramSource = mip.tex; histogramW = nextW; histogramH = nextH;
            }
            pw = nextW; ph = nextH;
        }
        // A 1x1 scene input still needs logarithmic luminance encoding.
        if (valid && pw == w && ph == h) {
            const Target mip = target(set, kExposureMip, 1, 1);
            if (mip.tex.valid() && depthFor(set, 1, 1).valid()) {
                ExposureMeterU measure{};
                put(measure.px, 1, 1, flip, 0);
                put(measure.p0, autoEffect->get("centerWeight"),
                    autoEffect->get("centerRadius"),
                    autoEffect->get("highlightRejection"),
                    meterRegion.outsideWeight);
                put(measure.sun, autoEffect->get("minMeterLogL"),
                    autoEffect->get("maxMeterLogL"),
                    autoEffect->get("highlightStartEV"),
                    autoEffect->get("highlightSoftnessEV"));
                put(measure.region, meterRegion.centerX,
                    meterRegion.centerY,
                    regionRequested ? meterRegion.radius : -1.0f,
                    meterRegion.feather);
                put(measure.regionBox, meterRegion.halfWidth,
                    meterRegion.halfHeight, meterRegion.box ? 1.0f : 0.0f, 0);
                draw(set, mip, pipes_[kExposureLog], &measure, sizeof measure,
                     {{0, scene.tex}});
                source = mip.tex;
            } else valid = false;
        }
        // Avoid allocating or writing exposure history after a failed
        // mip reduction: a partially encoded pyramid must not be sampled.
        valid = valid && pw == 1 && ph == 1;
        if (!valid) {
            resetAutoExposure(viewId_);
        } else {
        if (histogramRequested && histogramSource.valid() &&
            program(kHistogram).valid() && program(kHistogramResolve).valid()) {
            const Target bins = target(set, kHistogramBins, 64, 1);
            const Target mean = target(set, kHistogramMean, 1, 1);
            if (bins.tex.valid() && mean.tex.valid()) {
                ExtraU hx{};
                put(hx.px, 1.0f / 64.0f, 1.0f, flip, 0);
                put(hx.p0, float(histogramW), float(histogramH),
                    autoEffect->get("minMeterLogL"), autoEffect->get("maxMeterLogL"));
                draw(set, bins, pipes_[kHistogram], &hx, sizeof hx, {{0, histogramSource}});
                ExtraU rx{};
                put(rx.px, 1.0f, 1.0f, flip, 0);
                put(rx.p0, autoEffect->get("histogramLow"), autoEffect->get("histogramHigh"), 0, 0);
                draw(set, mean, pipes_[kHistogramResolve], &rx, sizeof rx, {{0, bins.tex}});
                source = mean.tex;
                histogramEncoded = true;
            }
        }
        last = source.role; }
    (void)histogramEncoded; }

    return out;
}
}
