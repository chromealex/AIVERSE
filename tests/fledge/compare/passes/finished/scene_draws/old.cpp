#include "engine/render/FrameNumbers.h"
#include <algorithm>
#include <cmath>
namespace nemi::render {
namespace { struct D{bool z; D* operator->(){return this;} D& info(){return *this;} bool clipDepthZeroToOne;}; struct Li{float3 sunDir;}; struct R3{Li lighting; D dev_;}; }
SunMapFit sunNearMap(const Camera& cam, float aspect, const SunNearAsk& q){
 R3 r{{q.sun},{0,q.zeroToOne}}; bool hasShadowBounds_=q.boxed; float3 shadowBoundsMin_=q.low, shadowBoundsMax_=q.high;
 float shadowLateralPadding_=q.aside, shadowNearPadding_=q.towards, shadowFarPadding_=q.away; int shadowSize_=q.size; float shadowTexelWorld_,shadowExtent_; mat4 lightViewProj_;
    // Fit an orthographic light frustum around the part of the ground the camera sees.
    float3 pts[8];
    int n = 0;
    const float w = 1000.0f, h = w / aspect;
    const float sx[4] = {0, w, 0, w}, sy[4] = {0, 0, h, h};
    for (int i = 0; i < 4; ++i) {
        float3 g;
        if (!cam.screenToGround(sx[i], sy[i], w, h, g) || length(g - cam.target) > cam.distance * 3.0f) {
            float3 o, d;
            cam.screenRay(sx[i], sy[i], w, h, o, d);
            float3 flatD = normalize(float3{d.x, 0, d.z});
            g = cam.target + flatD * (cam.distance * 1.6f);
        }
        pts[n++] = g;
        pts[n++] = g + float3{0, 5.0f, 0}; // tall objects
    }
    if (hasShadowBounds_) {
        n=0;
        for(int z=0;z<2;++z)for(int y=0;y<2;++y)for(int x=0;x<2;++x)
            pts[n++]={x?shadowBoundsMax_.x:shadowBoundsMin_.x,y?shadowBoundsMax_.y:shadowBoundsMin_.y,z?shadowBoundsMax_.z:shadowBoundsMin_.z};
    }
    const float3 center=hasShadowBounds_?(shadowBoundsMin_+shadowBoundsMax_)*.5f:cam.target;
    float3 L = normalize(r.lighting.sunDir);
    float3 up = std::fabs(L.y) > 0.99f ? float3{0, 0, 1} : float3{0, 1, 0};
    mat4 view = mat4::lookAt(center + L * 60.0f, center, up);
    float minX = 1e9f, maxX = -1e9f, minY = 1e9f, maxY = -1e9f, minZ = 1e9f, maxZ = -1e9f;
    for (int i = 0; i < n; ++i) {
        float3 p = view.transformPoint(pts[i]);
        minX = std::min(minX, p.x); maxX = std::max(maxX, p.x);
        minY = std::min(minY, p.y); maxY = std::max(maxY, p.y);
        minZ = std::min(minZ, p.z); maxZ = std::max(maxZ, p.z);
    }
    // texel snapping keeps shadow edges stable while the camera pans
    float size = std::max(maxX - minX, maxY - minY) + shadowLateralPadding_;
    float texel = size / float(std::max(shadowSize_, 16));
    shadowTexelWorld_ = texel;
    shadowExtent_ = size;
    float cx = std::floor((minX + maxX) * 0.5f / texel) * texel, cy = std::floor((minY + maxY) * 0.5f / texel) * texel;
    mat4 proj = mat4::ortho(cx - size * 0.5f, cx + size * 0.5f, cy - size * 0.5f, cy + size * 0.5f,
                            -maxZ - shadowNearPadding_, -minZ + shadowFarPadding_, r.dev_->info().clipDepthZeroToOne);
    lightViewProj_ = proj * view;
 SunMapFit f; f.matrix=lightViewProj_; f.texel=shadowTexelWorld_; f.size=shadowExtent_; f.depthRange=std::max((-minZ + shadowFarPadding_)-(-maxZ - shadowNearPadding_),1.0f); return f; }
SunMapFit sunFarMap(const Camera& cam, float3 sun, float farShadowRadius_, int farShadowSize_, bool z){ R3 r{{sun},{0,z}}; mat4 farLightViewProj_; float farShadowTexelWorld_,farShadowDepthRange_; const float3 eye0=cam.eye();(void)eye0;
    const float R = farShadowRadius_;
    const float3 eye = cam.eye();
    float3 fwd = cam.target - eye;
    fwd.y = 0.0f;
    const float fl = length(fwd);
    fwd = fl > 1e-4f ? fwd * (1.0f / fl) : float3{0, 0, 1};
    const float3 center = eye + fwd * (R * 0.5f);
    const float halfH = std::max(R * 0.35f, 150.0f);
    const float3 L = normalize(r.lighting.sunDir);
    const float3 up = std::fabs(L.y) > 0.99f ? float3{0, 0, 1} : float3{0, 1, 0};
    const mat4 view = mat4::lookAt(center + L * 60.0f, center, up);
    float minX = 1e30f, maxX = -1e30f, minY = 1e30f, maxY = -1e30f, minZ = 1e30f, maxZ = -1e30f;
    for (int i = 0; i < 8; ++i) {
        const float3 c = center + float3{(i & 1) ? R : -R, (i & 2) ? halfH : -halfH, (i & 4) ? R : -R};
        const float3 p = view.transformPoint(c);
        minX = std::min(minX, p.x); maxX = std::max(maxX, p.x);
        minY = std::min(minY, p.y); maxY = std::max(maxY, p.y);
        minZ = std::min(minZ, p.z); maxZ = std::max(maxZ, p.z);
    }
    const float size = std::max(maxX - minX, maxY - minY) + 2.0f;
    const float texel = size / float(farShadowSize_);
    const float cx = std::floor((minX + maxX) * 0.5f / texel) * texel, cy = std::floor((minY + maxY) * 0.5f / texel) * texel;
    const float zn = -maxZ - 600.0f, zf = -minZ + 10.0f;   // casters up to 600 m towards the sun
    const mat4 proj = mat4::ortho(cx - size * 0.5f, cx + size * 0.5f, cy - size * 0.5f, cy + size * 0.5f,
                                  zn, zf, r.dev_->info().clipDepthZeroToOne);
    farLightViewProj_ = proj * view;
    farShadowTexelWorld_ = texel;
    farShadowDepthRange_ = std::max(zf - zn, 1.0f);
 SunMapFit f; f.matrix=farLightViewProj_; f.texel=farShadowTexelWorld_; f.size=size; f.depthRange=farShadowDepthRange_; return f; }
bool sunTurned(float3 sun,float3 b){ return dot(normalize(sun),b)<0.99999f; }
void keepStageTimes(std::span<StageRow> ring,size_t at,const StageRow& start,const StageRow& finish){ auto& target=ring[at]; for(size_t i=0;i<8;++i) target[i]=std::max(0.0,finish[i]-start[i]); }
StageTimesSummary stageTimes(std::span<const StageRow> ring,size_t count){
 constexpr size_t kCpuMdiRollingWindow=120,kCpuMdiSpikeMinSamples=30; constexpr double kCpuMdiSpikeMinP95Ms=.25,kCpuMdiSpikeMinExcessMs=.15,kCpuMdiSpikeP95ToMeanRatio=1.8,kCpuMdiSustainedMinMedianMs=.35,kCpuMdiSustainedMinMeanShare=.15;
 struct H{std::span<const StageRow> samples;} history{ring};
 struct S { size_t samples=0; StageRow meanMs{},p50Ms{},p95Ms{}; std::array<bool,8> spike{},sustained{}; size_t highlightedStages=0,sustainedStages=0; int dominantStage=-1,dominantSustainedStage=-1; double dominantExcessMs=0,dominantSustainedP50Ms=0,dominantSustainedShare=0; bool hasBaseline=false;} result; result.samples=count;
 const auto fin=[&]{ StageTimesSummary s; s.mean=result.meanMs;s.middle=result.p50Ms;s.slow=result.p95Ms; for(int i=0;i<8;++i){s.spikes|=unsigned(result.spike[i])<<i;s.steady|=unsigned(result.sustained[i])<<i;} s.spiking=result.highlightedStages;s.lasting=result.sustainedStages;s.worstSpike=result.dominantStage;s.worstSteady=result.dominantSustainedStage;s.excess=result.dominantExcessMs;s.worstMiddle=result.dominantSustainedP50Ms;s.share=result.dominantSustainedShare;s.known=result.hasBaseline;return s;};
 if(!count) return fin();
    std::array<double, kCpuMdiRollingWindow> sorted{};
    const size_t rank = ((95 * result.samples + 99) / 100) - 1; // nearest-rank P95
    const size_t medianRank = ((50 * result.samples + 99) / 100) - 1; // nearest-rank P50
    for (size_t metric = 0; metric < result.meanMs.size(); ++metric) {
        double sum = 0.0;
        for (size_t i = 0; i < result.samples; ++i) {
            const double value = history.samples[i][metric];
            sum += value;
            sorted[i] = value;
        }
        std::sort(sorted.begin(), sorted.begin() + result.samples);
        result.meanMs[metric] = sum / double(result.samples);
        result.p50Ms[metric] = sorted[medianRank];
        result.p95Ms[metric] = sorted[rank];
    }
    // Variance diagnosis runs on the same explicit summary/UI read as
    // Stage 31's bounded sorting, never in the renderer hot loop. A high
    // P95 only indicates intermittent CPU latency, not a regression.
    result.hasBaseline = result.samples >= kCpuMdiSpikeMinSamples;
    if (result.hasBaseline) {
        for (size_t metric = 0; metric < result.spike.size(); ++metric) {
            const double excess = result.p95Ms[metric] - result.meanMs[metric];
            result.spike[metric] =
                result.p95Ms[metric] >= kCpuMdiSpikeMinP95Ms &&
                excess >= kCpuMdiSpikeMinExcessMs &&
                result.p95Ms[metric] >=
                    result.meanMs[metric] * kCpuMdiSpikeP95ToMeanRatio;
            if (metric > 0 && result.spike[metric]) {
                ++result.highlightedStages;
                if (excess > result.dominantExcessMs) {
                    result.dominantStage = int(metric);
                    result.dominantExcessMs = excess;
                }
            }
            // Independently identify stages that are consistently costly:
            // P50 protects against isolated outliers lifting the mean.
            // Index 0 is a whole-pass total and never attributed as a
            // specific CPU MDI stage. Stage time share is only diagnostic;
            // individual stages can overlap and must not be summed.
            if (metric > 0 && result.meanMs[0] > 0.0) {
                const double share = result.meanMs[metric] / result.meanMs[0];
                result.sustained[metric] =
                    result.p50Ms[metric] >= kCpuMdiSustainedMinMedianMs &&
                    share >= kCpuMdiSustainedMinMeanShare;
                if (result.sustained[metric]) {
                    ++result.sustainedStages;
                    if (result.p50Ms[metric] > result.dominantSustainedP50Ms) {
                        result.dominantSustainedStage = int(metric);
                        result.dominantSustainedP50Ms = result.p50Ms[metric];
                        result.dominantSustainedShare = share;
                    }
                }
            }
        }
    }
 return fin(); }
}
