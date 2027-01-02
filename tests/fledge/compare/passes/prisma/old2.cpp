// Old C++ of the frame numbers, for comparison only.
#include "frame_case.h"
#include <cmath>
#include <map>
#include <algorithm>
#include <cstring>
#include <cstdint>
namespace old {
using namespace nemi::render;
inline PrismaUnderwaterState advancePrismaUnderwater(
        PrismaUnderwaterState state,PrismaUnderwater target,float seconds) {
    const float dt=std::isfinite(seconds)?std::clamp(seconds,0.f,0.25f):0.f;
    const float alpha=1.f-std::exp(-dt*6.f);
    auto smooth=[alpha](float& v,float goal){v+=alpha*(goal-v);};
    auto finite=[](float v,float lo,float hi) {
        return std::isfinite(v)?std::clamp(v,lo,hi):lo;
    };
    if(target.submerged!=state.wasSubmerged && dt>0.f)
        state.crossing=1.f;
    state.wasSubmerged=target.submerged;
    state.crossing*=std::exp(-dt*8.f);
    const float opacity=target.surfaceBlend>=0.f ?
        finite(target.surfaceBlend,0.f,1.f) : (target.submerged?1.f:0.f);
    smooth(state.blend,opacity);
    state.surfaceBlend=opacity;
    if(target.submerged || opacity>0.f) {
        smooth(state.tintR,finite(target.tintR,0.f,1.f));
        smooth(state.tintG,finite(target.tintG,0.f,1.f));
        smooth(state.tintB,finite(target.tintB,0.f,1.f));
        smooth(state.absorption,finite(target.absorption,0.f,4.f));
        smooth(state.depthMetres,finite(target.depthMetres,0.f,10000.f));
        // Signed distance is required by the depth compositor to clip each
        // scene ray against the water plane instead of tinting air segments.
        state.surfaceOffset=finite(target.surfaceOffset,-10000.f,10000.f);
        smooth(state.distortion,finite(target.distortion,0.f,1.f));
        smooth(state.scattering,finite(target.scattering,0.f,1.f));
    }
    if(state.blend<0.0001f && state.crossing<0.0001f && !target.submerged)
        state={};
    return state;
}

// Fraction of a camera-to-scene segment below the water plane.
// a/b are signed (surfaceY - endpointY). Handles partial crossings in
// either direction, a fully submerged ray, and a fully airborne ray.
inline float prismaUnderwaterRayFraction(float a,float b) {
    if(!std::isfinite(a)||!std::isfinite(b))return 0.f;
    if(a>=0.f&&b>=0.f)return 1.f;
    if(a<=0.f&&b<=0.f)return 0.f;
    return std::clamp(std::max(a,b)/(std::abs(a)+std::abs(b)),0.f,1.f);
}


// Explicit mobile-friendly quality policy: no extra scene passes or textures.
inline PrismaUnderwaterBudget prismaUnderwaterBudget(PrismaQuality quality) {
    switch(quality) {
        case PrismaQuality::Off:return {};
        case PrismaQuality::Low:return {0.2f,0.25f,0.3f,1};
        case PrismaQuality::Medium:return {0.6f,0.7f,0.7f,2};
        case PrismaQuality::High:return {1.f,1.f,1.f,3};
    }
    return {};
}

inline PrismaLensWaterState advancePrismaLensWater(
        PrismaLensWaterState state,bool submerged,float seconds,float drySeconds) {
    const float dt=std::isfinite(seconds)?std::clamp(seconds,0.f,.25f):0.f;
    const float dry=std::isfinite(drySeconds)?std::clamp(drySeconds,.1f,30.f):4.f;
    if(submerged){state={1,0,true};return state;}
    if(state.submerged){state.age=0;state.wetness=1;state.submerged=false;}
    if(state.wetness>0){state.age+=dt;state.wetness=std::clamp(1-state.age/dry,0.f,1.f);}
    if(state.wetness<=0)state={};
    return state;
}
struct Scale {
    float scale = 1.0f;
    uint64_t lastCompletedFence = 0;
    bool lastSampleSourceScoped = false; // query sequence and GPU fence are different domains
    unsigned slowSamples = 0, fastSamples = 0, cooldown = 0;
    bool initialized = false;

    void reset(float authoredScale) {
        scale = quantize(authoredScale);
        slowSamples = fastSamples = cooldown = 0;
        lastCompletedFence = 0;
        lastSampleSourceScoped = false;
        initialized = true;
    }
    static float quantize(float s) {
        return std::round(std::clamp(s,0.5f,1.0f)*16.0f)/16.0f;
    }
    // 'ceiling' is an author-chosen renderScale. The controller never raises
    // fidelity beyond it and never drops below the configured floor.
    // The token must represent a new actual GPU completion: a confirmed
    // full-frame GPU fence, or a new completed GL33 scoped query sequence.
    // Duplicate/queued CPU frame updates never advance the controller.
    bool observe(double gpuMs, uint64_t completedFence, float targetGpuMs,
                 float floor, float ceiling, bool memoryPressure = false,
                 bool scopedSample = false,
                 uint8_t viewPriority = 128) {
        if (!initialized) reset(ceiling);
        // A scoped query sequence may start at 1 while the whole-frame
        // GPU fence is already large. Never compare tokens from these
        // distinct domains or the policy can stall permanently.
        if (lastSampleSourceScoped != scopedSample) {
            lastCompletedFence = 0;
            slowSamples = fastSamples = 0;
            lastSampleSourceScoped = scopedSample;
        }
        const float hi=quantize(ceiling);
        const float lo=std::min(hi,quantize(floor));
        scale=std::clamp(scale,lo,hi);
        // A completed scoped GPU query has its own monotonic sample
        // sequence; whole-frame fallback uses a genuine completed GPU fence.
        // Memory pressure alone may step DOWN only with a fresh verified GPU
        // completion; it never promotes quality without valid GPU timing.
        if (!completedFence || completedFence<=lastCompletedFence ||
            !std::isfinite(targetGpuMs) || targetGpuMs<4.0f ||
            targetGpuMs>50.0f) return false;
        const bool validMs=std::isfinite(gpuMs) && gpuMs>0.0 && gpuMs<=250.0;
        if (!validMs && !memoryPressure) return false;
        lastCompletedFence=completedFence;
        if (cooldown) { --cooldown; slowSamples=fastSamples=0; return false; }
        // 15% slowdown is required for a downward step, but recovery
        // requires 20% GPU headroom for considerably longer.
        if (memoryPressure || (validMs && gpuMs>double(targetGpuMs)*1.15)) {
            ++slowSamples; fastSamples=0;
        } else if (validMs && gpuMs<double(targetGpuMs)*0.80) {
            ++fastSamples;slowSamples=0;
        } else { slowSamples=fastSamples=0; }
        // Under global memory pressure, low-priority views yield first;
        // persistent GPU slowness still reduces any view after 12 samples.
        const bool gpuSlow=validMs && gpuMs>double(targetGpuMs)*1.15;
        const unsigned pressureThreshold =
            viewPriority<85 ? 6u : viewPriority<170 ? 12u : 30u;
        const unsigned slowThreshold=memoryPressure && !gpuSlow ?
            pressureThreshold : 12u;
        float next=scale;
        if (slowSamples>=slowThreshold) next=std::max(lo,scale-1.0f/16.0f);
        if (fastSamples>=36) next=std::min(hi,scale+1.0f/16.0f);
        if (next==scale) return false;
        scale=next;
        cooldown=48;
        slowSamples=fastSamples=0;
        return true;
    }
};
enum : uint32_t {
    kPfPixelate = 1u << 0, kPfCa = 1u << 1, kPfSharpen = 1u << 2, kPfTilt = 1u << 3, kPfBloom = 1u << 4,
    kPfShafts = 1u << 5, kPfGrade = 1u << 6, kPfLut = 1u << 7, kPfPosterize = 1u << 8, kPfVignette = 1u << 9,
    kPfGrain = 1u << 10, kPfFade = 1u << 11, kPfLetterbox = 1u << 12,
    kPfAutoExposure = 1u << 13,
    kPfUnderwater = 1u << 14, kPfUnderwaterDepth = 1u << 15, kPfLensWater = 1u << 16, kPfWaterline = 1u << 17,
    kPfDistort = 1u << 18, kPfHaze = 1u << 19, kPfShock = 1u << 20, kPfFlare = 1u << 21, kPfDirtTex = 1u << 22,
    kPfStreaks = 1u << 23, kPfHalation = 1u << 24,
};
struct CompositeU {
    float px[4], grade0[4], grade1[4], lift[4], gamma[4], gain[4], filt[4], vig[4], bloom[4], shafts[4], tilt[4], fade[4], lut[4], lbox[4], graphFrame[4], underwater0[4], underwater1[4], underwater2[4], inverseViewProj0[4], inverseViewProj1[4], inverseViewProj2[4], inverseViewProj3[4], underwaterCamera[4], lensWater0[4], lensWater1[4], lensWater2[4], waterline0[4], waterline1[4];
    // 2026-11-22: lensDistortion, heatHaze + shockwaves, lensFlare (+ dirt), anamorphicStreaks, halation.
    float distort0[4], distort1[4], haze[4], shock0[4], shock1[4], shock2[4], shock3[4], shockS[4], flare[4], streaks[4], halation[4];
};
void put(float* d, float a, float b, float c, float e) { d[0] = a; d[1] = b; d[2] = c; d[3] = e; }
struct Tex { bool ok = false; bool valid() const { return ok; } bool operator!=(const Tex&) const { return true; } };
struct Lut { int n = 0; };
struct Info { bool clipDepthZeroToOne; }; struct Dev { Info i; const Info& info() const { return i; } };
uint32_t compose(const Case& k, float* rows, int& more) {
    CompositeU u{}; const auto& f = k; Dev dev{{k.deep}}; struct { int effects = 0; } stats_;
    const bool hdrFrame_ = k.hdr, liveToneMapping = k.tone; const auto& active = k.active; const PrismaQuality quality_ = k.quality;
    Tex tiltTex{k.has(1)}, bloomTex{k.has(2)}, shaftTex{k.has(4)}, flareTex{k.has(8)}, streakTex{k.has(16)}, haloTex{k.has(32)};
    const float bloomNorm = k.bloomNorm; const float* shaftColor = k.shaftColor; const int compW = k.compW, compH = k.compH, w = k.w, h = k.h, outW = k.outW;
    const float flip = k.flip ? 1.f : 0.f, seed = k.seed; const Lut table{k.table};
    auto lut = [&](const std::string&) -> const Lut* { return table.n ? &table : nullptr; };
    auto imageTexture = [&](const std::string&) { return Tex{k.has(64)}; };
    auto find = [&](PrismaType t) -> const PrismaEffect* { for (auto* e : active) if (e->type == t) return e; return nullptr; };
    const auto& underwater_ = k.water; const uint64_t viewId_ = 0; std::map<uint64_t, PrismaLensWaterState> lensWaterViews_; if (k.lens) lensWaterViews_[0] = k.wet;
    std::map<uint64_t, std::vector<PrismaShockwave>> shockwaves_; if (!k.waves.empty()) shockwaves_[0] = k.waves;
    const mat4 inverseViewProjFrame = f.viewProj.inverse();
    const auto depthFor = [&](int, int, int) { return Tex{k.depth}; }; const int set = 0; struct { Tex depthTarget; } out;
    u.graphFrame[0] = k.seconds; u.graphFrame[2] = k.jitterX; u.graphFrame[3] = k.jitterY;
    uint32_t mask = 0;
    put(u.px, 1.0f / float(compW), 1.0f / float(compH), flip, seed);
    put(u.grade1, 1, 1, 1, 1);
    put(u.gamma, 1, 1, 1, 0.5f);
    put(u.gain, 1, 1, 1, 0);
    put(u.grade0, 0, 1, 1, 8);
    put(u.filt, hdrFrame_ ? 1.0f : 0.0f, liveToneMapping ? 1.0f : 0.0f, 1, 1);
    for (auto* e : active) {
        switch (e->type) {
        case PrismaType::Pixelate: mask |= kPfPixelate; u.grade1[3] = std::max(1.0f, e->get("size")); break;
        case PrismaType::ChromaticAberration: mask |= kPfCa; u.vig[3] = e->get("intensity"); break;
        case PrismaType::Sharpen: mask |= kPfSharpen; u.bloom[3] = e->get("amount"); break;
        case PrismaType::TiltShift:
            if (tiltTex.valid()) { mask |= kPfTilt; put(u.tilt, e->get("focus"), e->get("width"), e->get("falloff"), 0); }
            break;
        case PrismaType::Bloom:
            if (bloomTex.valid()) {
                mask |= kPfBloom;
                const float* t = e->color("tint");
                const float k = e->get("intensity") / std::max(bloomNorm, 1.0f);
                for (int i = 0; i < 3; ++i) u.bloom[i] = t[i] * k;
            }
            break;
        case PrismaType::SunShafts:
            if (shaftTex.valid()) { mask |= kPfShafts; for (int i = 0; i < 3; ++i) u.shafts[i] = shaftColor[i]; }
            break;
        case PrismaType::ColorGrade: {
            mask |= kPfGrade;
            const float exposure = std::exp2(e->get("exposure"));
            const float ex = hdrFrame_ ? 1.0f : exposure;
            if (hdrFrame_) u.filt[2] = exposure;
            const float t = e->get("temperature"), ti = e->get("tint");
            const float* fl = e->color("filter");
            const float wb[3] = {1.0f + 0.25f * t + 0.1f * ti, 1.0f - 0.2f * ti, 1.0f - 0.25f * t + 0.1f * ti};
            for (int i = 0; i < 3; ++i) u.grade1[i] = ex * wb[i] * fl[i];
            const float* li = e->color("lift");
            const float* ga = e->color("gamma");
            const float* gn = e->color("gain");
            for (int i = 0; i < 3; ++i) { u.lift[i] = li[i]; u.gamma[i] = 1.0f / std::max(ga[i], 0.05f); u.gain[i] = gn[i]; }
            u.grade0[1] = e->get("contrast");
            u.grade0[2] = e->get("saturation");
            break;
        }
        case PrismaType::Lut:
            if (const Lut* l = lut(e->text)) { mask |= kPfLut; u.lut[0] = float(l->n); u.lut[1] = e->get("flipY"); u.shafts[3] = e->get("intensity"); }
            break;
        case PrismaType::Posterize: mask |= kPfPosterize; u.grade0[3] = std::max(2.0f, e->get("levels")); break;
        case PrismaType::Vignette: {
            mask |= kPfVignette;
            u.lift[3] = e->get("intensity");
            u.gamma[3] = e->get("softness");
            const float* c = e->color("color");
            for (int i = 0; i < 3; ++i) u.vig[i] = c[i];
            break;
        }
        case PrismaType::Grain:
            mask |= kPfGrain;
            u.gain[3] = e->get("intensity");
            u.filt[3] = std::max(1.0f, e->get("size"));
            if (e->get("animated") < 0.5f) u.px[3] = 0;
            break;
        case PrismaType::Fade: { mask |= kPfFade; const float* c = e->color("color"); put(u.fade, c[0], c[1], c[2], e->get("amount")); break; }
        case PrismaType::Letterbox: { mask |= kPfLetterbox; const float* c = e->color("color"); put(u.lbox, c[0], c[1], c[2], e->get("amount")); break; }
        case PrismaType::LensFlare:
            if (flareTex.valid()) {
                mask |= kPfFlare;
                const float* t = e->color("tint");
                const float k = e->get("intensity");
                put(u.flare, t[0] * k, t[1] * k, t[2] * k, e->get("dirt"));
                if (imageTexture(e->text).valid()) mask |= kPfDirtTex;
            }
            break;
        case PrismaType::AnamorphicStreaks:
            if (streakTex.valid()) {
                mask |= kPfStreaks;
                const float* t = e->color("tint");
                const float k = e->get("intensity");
                put(u.streaks, t[0] * k, t[1] * k, t[2] * k, 0);
            }
            break;
        case PrismaType::Halation:
            if (haloTex.valid()) {
                mask |= kPfHalation;
                const float* t = e->color("tint");
                const float k = e->get("intensity");
                put(u.halation, t[0] * k, t[1] * k, t[2] * k, 0);
            }
            break;
        case PrismaType::LensDistortion: {
            const bool any = std::fabs(e->get("distortion")) > 1e-4f || e->get("panini") > 1e-4f ||
                             std::fabs(e->get("scale") - 1.0f) > 1e-4f || e->get("chromatic") > 1e-4f;
            if (!any) break;
            mask |= kPfDistort;
            // Half-FOV tangents from the frame's inverse view-projection (orthographic: 1).
            float tanX = 1.0f, tanY = 1.0f;
            if (!f.orthographic) {
                const float nz = dev.info().clipDepthZeroToOne ? 0.0f : -1.0f;
                auto dirAt = [&](float x, float y) {
                    const float4 a = inverseViewProjFrame * float4{x, y, nz, 1};
                    const float4 b = inverseViewProjFrame * float4{x, y, 1, 1};
                    if (std::fabs(a.w) < 1e-8f || std::fabs(b.w) < 1e-8f) return float3{0, 0, 0};
                    return normalize(float3{b.x / b.w - a.x / a.w, b.y / b.w - a.y / a.w, b.z / b.w - a.z / a.w});
                };
                const float3 c = dirAt(0, 0), rx = dirAt(1, 0), uy = dirAt(0, 1);
                const float cx = std::clamp(dot(c, rx), -1.0f, 1.0f), cy = std::clamp(dot(c, uy), -1.0f, 1.0f);
                if (cx > 0.05f && cx < 0.99999f) tanX = std::tan(std::acos(cx));
                if (cy > 0.05f && cy < 0.99999f) tanY = std::tan(std::acos(cy));
            }
            float lensScale = e->get("scale");
            if (e->get("autoScale") > 0.5f) lensScale = std::clamp(std::max(lensScale, prismaLensAutoScale(e->get("distortion"))), 0.5f, 2.0f);
            put(u.distort0, e->get("distortion"), e->get("panini"), lensScale, float(compW) / float(compH));
            put(u.distort1, tanX, tanY, e->get("chromatic"), 0);
            break;
        }
        case PrismaType::HeatHaze: {
            if (e->get("amplitude") > 1e-4f) {
                mask |= kPfHaze;
                put(u.haze, e->get("amplitude") * float(compW) / float(std::max(1, outW)), e->get("scale"),
                    e->get("speed"), e->get("screenTop"));
            }
            const auto waves = shockwaves_.find(viewId_);
            if (waves == shockwaves_.end() || e->get("shockwaveStrength") <= 0) break;
            float* slots[4] = {u.shock0, u.shock1, u.shock2, u.shock3};
            int n = 0;
            const float aspect = float(compW) / float(compH);
            for (const auto& wave : waves->second) {
                if (n >= 4) break;
                const float4 c = f.viewProj * float4{wave.position.x, wave.position.y, wave.position.z, 1};
                if (c.w <= 1e-4f) continue;
                const float sx = c.x / c.w * 0.5f + 0.5f, sy = c.y / c.w * 0.5f + 0.5f;
                // Ring radius on screen: project a point offset sideways from the view ray.
                float3 viewDir = wave.position - f.cameraPos;
                const float len = length(viewDir);
                viewDir = len > 1e-5f ? viewDir * (1.0f / len) : float3{0, 0, -1};
                float3 side = cross(viewDir, float3{0, 1, 0});
                if (length(side) < 1e-3f) side = cross(viewDir, float3{1, 0, 0});
                side = normalize(side);
                const float3 edge = wave.position + side * wave.radius;
                const float4 ce = f.viewProj * float4{edge.x, edge.y, edge.z, 1};
                if (ce.w <= 1e-4f) continue;
                const float ex = ce.x / ce.w * 0.5f + 0.5f - sx, ey = ce.y / ce.w * 0.5f + 0.5f - sy;
                const float radiusUv = std::sqrt(ex * ex * aspect * aspect + ey * ey);
                if (!(radiusUv > 1e-4f) || radiusUv > 4.0f) continue;
                put(slots[n], sx, sy, radiusUv, radiusUv * std::max(wave.thickness, 0.01f) / std::max(wave.radius, 0.01f));
                const float k = std::clamp(wave.strength, 0.0f, 1.0f) * e->get("shockwaveStrength") * 0.03f;
                u.shockS[n] = k;
                ++n;
            }
            if (n > 0) mask |= kPfShock;
            break;
        }
        default: break;
        }
    }
    // Fixed cinematic EV is a scene-linear multiplier in the existing
    // final HDR composite, BEFORE ACES/sRGB/grade/LUT/Shader Graph.
    // No exposure history, sampled texture, extra sampler or pipeline
    // variant is needed. ColorGrade's artistic exposure composes with it.
    u.filt[2] *= k.manualEV;
    // Camera at the surface: split frame along the waterline (lensWater
    // "waterline"). Underwater optics then apply at full strength below the
    // line only, instead of tinting the whole screen by the soft blend.
    const auto* lensEffect=find(PrismaType::LensWater);
    const bool waterline=lensEffect && lensEffect->get("waterline")>.5f &&
        underwater_.blend>0.001f && quality_!=PrismaQuality::Off;
    if(underwater_.blend>0.001f && quality_!=PrismaQuality::Off) {
        mask|=kPfUnderwater;
        put(u.underwater0,underwater_.tintR,underwater_.tintG,
            underwater_.tintB,waterline?1.f:underwater_.blend);
        const auto budget=old::prismaUnderwaterBudget(quality_);
        put(u.underwater1,underwater_.absorption,
            underwater_.depthMetres,
            underwater_.distortion*budget.distortion,
            underwater_.scattering*budget.scattering);
        put(u.underwater2,budget.crossing,budget.scattering,
            float(budget.samples),underwater_.surfaceOffset);
        u.graphFrame[1]=underwater_.crossing*budget.crossing;
        ++stats_.effects;
    }
    if(waterline) {
        mask|=kPfWaterline;
        const float lensScale=float(w)/std::max(1,compW);
        put(u.waterline0,underwater_.surfaceOffset,lensEffect->get("waveHeight"),
            lensEffect->get("waveLength"),lensEffect->get("waveSpeed"));
        put(u.waterline1,lensEffect->get("meniscus")*lensScale,lensEffect->get("lensDistance"),
            lensEffect->get("glint"),dev.info().clipDepthZeroToOne?1.f:0.f);
        const auto inv=f.viewProj.inverse();
        for(int n=0;n<4;++n) {
            float* dst=n==0?u.inverseViewProj0:n==1?u.inverseViewProj1:
                       n==2?u.inverseViewProj2:u.inverseViewProj3;
            for(int j=0;j<4;++j)dst[j]=inv.m[n*4+j];
        }
        put(u.underwaterCamera,f.cameraPos.x,f.cameraPos.y,
            f.cameraPos.z,dev.info().clipDepthZeroToOne?1.f:0.f);
    }
    if(const auto* effect=find(PrismaType::LensWater)) {
        const auto it=lensWaterViews_.find(viewId_);
        // Dry camera: whole lens wet. At the surface (waterline) the emerged
        // part already carries drops; the shader masks the covered part.
        if(it!=lensWaterViews_.end()&&(!it->second.submerged||waterline)&&it->second.wetness>0&&effect->get("amount")>0){
            mask|=kPfLensWater;
            const float lensScale=float(w)/std::max(1,compW);
            put(u.lensWater0,effect->get("amount")*it->second.wetness,effect->get("dropSize")*lensScale,effect->get("density"),effect->get("distortion")*lensScale);
            put(u.lensWater1,effect->get("flowSpeed")*lensScale,it->second.age,effect->get("film"),float(h)*compW/(float(std::max(1,compH))*std::max(1,w)));
            put(u.lensWater2,effect->get("streaks"),effect->get("glint"),effect->get("sheetTime"),effect->get("sheet"));
            ++stats_.effects;
        }
    }
    const auto* graphEffect = find(PrismaType::ShaderGraph);
    // Depth sampling is enabled only after the scene pass has ended.
    // ShaderGraph owns tex5+, so avoid conflicting with its inputs.
    const auto depthTex=depthFor(set,w,h);
    const bool depthSafe=(mask & kPfUnderwater) &&
        quality_>=PrismaQuality::Medium && !graphEffect &&
        depthTex.valid() && depthTex != out.depthTarget;
    if(depthSafe) {
        mask |= kPfUnderwaterDepth;
        const auto inv=f.viewProj.inverse();
        for(int n=0;n<4;++n) {
            float* dst=n==0?u.inverseViewProj0:n==1?u.inverseViewProj1:
                       n==2?u.inverseViewProj2:u.inverseViewProj3;
            for(int j=0;j<4;++j)dst[j]=inv.m[n*4+j];
        }
        put(u.underwaterCamera,f.cameraPos.x,f.cameraPos.y,
            f.cameraPos.z,dev.info().clipDepthZeroToOne?1.f:0.f);
    }
    static_assert(sizeof u == 39 * 16); std::memcpy(rows, &u, sizeof u); more = stats_.effects; return mask; }
void sun(const Case& f, float* out) {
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
    out[0] = nx * 0.5f + 0.5f; out[1] = ny * 0.5f + 0.5f; out[2] = vis; if (!placed) out[0] = out[1] = 0.5f; }
}

namespace nemi::render {
PrismaUnderwaterState advancePrismaUnderwater(PrismaUnderwaterState s, PrismaUnderwater t, float d) { return old::advancePrismaUnderwater(s, t, d); }
float prismaUnderwaterRayFraction(float a, float b) { return old::prismaUnderwaterRayFraction(a, b); }
PrismaUnderwaterBudget prismaUnderwaterBudget(PrismaQuality q) { return old::prismaUnderwaterBudget(q); }
PrismaLensWaterState advancePrismaLensWater(PrismaLensWaterState s, bool u, float a, float b) { return old::advancePrismaLensWater(s, u, a, b); }
static_assert(sizeof(old::Scale) == sizeof(PrismaAdaptiveResolution));
void PrismaAdaptiveResolution::reset(float s) { reinterpret_cast<old::Scale*>(this)->reset(s); }
float PrismaAdaptiveResolution::quantize(float s) { return old::Scale::quantize(s); }
bool PrismaAdaptiveResolution::observe(double a, uint64_t b, float c, float d, float e, bool f, bool g, uint8_t h) { return reinterpret_cast<old::Scale*>(this)->observe(a, b, c, d, e, f, g, h); }
void remember(const mat4&, float3, float3, float);
static old::Case of(const PrismaComposeInput& in) {
    old::Case k{};
    k.active.assign(in.effects.begin(), in.effects.end()), k.waves.assign(in.waves.begin(), in.waves.end()), k.water = in.water, k.wet = in.lens;
    k.viewProj = in.viewProj, k.cameraPos = in.camera, k.shaftColor[0] = in.shafts.x, k.shaftColor[1] = in.shafts.y, k.shaftColor[2] = in.shafts.z;
    k.seconds = in.seconds, k.seed = in.seed, k.jitterX = in.jitterX, k.jitterY = in.jitterY, k.bloomNorm = in.bloomShare, k.manualEV = in.gain;
    k.compW = in.width, k.compH = in.height, k.w = in.sceneWidth, k.h = in.sceneHeight, k.outW = in.outWidth, k.quality = in.quality, k.bits = in.has, k.table = in.tableSide;
    k.flip = in.flipped, k.hdr = in.hdr, k.tone = in.tone, k.orthographic = in.orthographic, k.deep = in.depthZeroToOne, k.depth = in.depthReadable;
    return k;
}
PrismaComposeRows composePrisma(const PrismaComposeInput& in) {
    PrismaComposeRows r;
    r.does = old::compose(of(in), &r.rows[0][0], r.waterEffects);
    return r;
}
PrismaSunPlace prismaSunPlace(const mat4& m, const mat4&, float3 c, float3 sun, float light) {
    remember(m, c, sun, light); old::Case k{}; k.viewProj = m, k.cameraPos = c, k.lighting.sunDir = sun, k.lighting.sunIntensity = light;
    float o[3]; old::sun(k, o); return {o[0], o[1], o[2]};
}
}
