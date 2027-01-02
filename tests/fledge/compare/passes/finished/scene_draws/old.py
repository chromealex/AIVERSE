# the old functions as free ones behind FrameNumbers.h
import os; OLD = os.environ["OLD"] # the tree before those files were moved
s=open(OLD+'/engine/render/Renderer3DShadows.cpp').read()
def body(a,b): i=s.index(a); return s[i:s.index(b,i)]
near=body("    // Fit an orthographic","}\n\nbool SunShadowMapPass::setCascade")
far=body("    const float R = farShadowRadius_;","    farShadowActive_ = true;")
c=open(OLD+'/engine/render/Renderer3DCpuBatches.cpp').read()
i=c.index("    std::array<double, kCpuMdiRollingWindow> sorted{};"); times=c[i:c.index("    return result;\n}\n\nRenderer3D::CpuMdiPageEntry*",i)]
print('''#include "engine/render/FrameNumbers.h"
#include <algorithm>
#include <cmath>
namespace nemi::render {
namespace { struct D{bool z; D* operator->(){return this;} D& info(){return *this;} bool clipDepthZeroToOne;}; struct Li{float3 sunDir;}; struct R3{Li lighting; D dev_;}; }
SunMapFit sunNearMap(const Camera& cam, float aspect, const SunNearAsk& q){
 R3 r{{q.sun},{0,q.zeroToOne}}; bool hasShadowBounds_=q.boxed; float3 shadowBoundsMin_=q.low, shadowBoundsMax_=q.high;
 float shadowLateralPadding_=q.aside, shadowNearPadding_=q.towards, shadowFarPadding_=q.away; int shadowSize_=q.size; float shadowTexelWorld_,shadowExtent_; mat4 lightViewProj_;
'''+near+''' SunMapFit f; f.matrix=lightViewProj_; f.texel=shadowTexelWorld_; f.size=shadowExtent_; f.depthRange=std::max((-minZ + shadowFarPadding_)-(-maxZ - shadowNearPadding_),1.0f); return f; }
SunMapFit sunFarMap(const Camera& cam, float3 sun, float farShadowRadius_, int farShadowSize_, bool z){ R3 r{{sun},{0,z}}; mat4 farLightViewProj_; float farShadowTexelWorld_,farShadowDepthRange_; const float3 eye0=cam.eye();(void)eye0;
'''+far+''' SunMapFit f; f.matrix=farLightViewProj_; f.texel=farShadowTexelWorld_; f.size=size; f.depthRange=farShadowDepthRange_; return f; }
bool sunTurned(float3 sun,float3 b){ return dot(normalize(sun),b)<0.99999f; }
void keepStageTimes(std::span<StageRow> ring,size_t at,const StageRow& start,const StageRow& finish){ auto& target=ring[at]; for(size_t i=0;i<8;++i) target[i]=std::max(0.0,finish[i]-start[i]); }
StageTimesSummary stageTimes(std::span<const StageRow> ring,size_t count){
 constexpr size_t kCpuMdiRollingWindow=120,kCpuMdiSpikeMinSamples=30; constexpr double kCpuMdiSpikeMinP95Ms=.25,kCpuMdiSpikeMinExcessMs=.15,kCpuMdiSpikeP95ToMeanRatio=1.8,kCpuMdiSustainedMinMedianMs=.35,kCpuMdiSustainedMinMeanShare=.15;
 struct H{std::span<const StageRow> samples;} history{ring};
 struct S { size_t samples=0; StageRow meanMs{},p50Ms{},p95Ms{}; std::array<bool,8> spike{},sustained{}; size_t highlightedStages=0,sustainedStages=0; int dominantStage=-1,dominantSustainedStage=-1; double dominantExcessMs=0,dominantSustainedP50Ms=0,dominantSustainedShare=0; bool hasBaseline=false;} result; result.samples=count;
 const auto fin=[&]{ StageTimesSummary s; s.mean=result.meanMs;s.middle=result.p50Ms;s.slow=result.p95Ms; for(int i=0;i<8;++i){s.spikes|=unsigned(result.spike[i])<<i;s.steady|=unsigned(result.sustained[i])<<i;} s.spiking=result.highlightedStages;s.lasting=result.sustainedStages;s.worstSpike=result.dominantStage;s.worstSteady=result.dominantSustainedStage;s.excess=result.dominantExcessMs;s.worstMiddle=result.dominantSustainedP50Ms;s.share=result.dominantSustainedShare;s.known=result.hasBaseline;return s;};
 if(!count) return fin();
'''+times+''' return fin(); }
}''')
