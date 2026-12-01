#ifdef NDEBUG
#undef NDEBUG
#endif
#include "engine/render/MacroAppearance.h"
#include "engine/render/MacroAnalytic.h"
#include <cassert>
#include <cmath>
#include <limits>

using namespace aiverse::render;
using namespace aiverse::render::macro;

static bool same(float3 a,float3 b){return a.x==b.x&&a.y==b.y&&a.z==b.z;}
static bool near(float3 a,float3 b,float e){
    return std::abs(a.x-b.x)<=e&&std::abs(a.y-b.y)<=e&&std::abs(a.z-b.z)<=e;
}

int main(){
    MaterialProfile profile;profile.mode=MaterialMode::Normal;
    profile.grain.seed=1234;
    AppearanceSample s;s.domainKey=99;s.baseLinear={.45f,.65f,.2f};
    s.uMetres=.000321;s.vMetres=-.000123;s.footprintMetres=1e-8;
    AppearanceResult a,b;
    assert(evaluateAppearance(profile,s,a)&&same(a.baseLinear,s.baseLinear)&&a.evaluatedBands==0);
    profile.appearance.strength=.8f;
    profile.appearance.persistence=.9f;
    profile.appearance.firstScaleMetres=.002f;
    profile.appearance.minScaleMetres=1e-8f;
    profile.appearance.maxOctaves=16;

    assert(evaluateAppearance(profile,s,a)&&a.evaluatedBands==16);
    assert(!same(a.baseLinear,s.baseLinear)&&!a.precisionLimited);
    assert(evaluateAppearance(profile,s,b)&&same(a.baseLinear,b.baseLinear));
    s.domainKey=100;
    assert(evaluateAppearance(profile,s,b)&&!same(a.baseLinear,b.baseLinear));
    s.domainKey=99;
    s.footprintMetres=.01;
    assert(evaluateAppearance(profile,s,b)&&same(b.baseLinear,s.baseLinear)&&b.evaluatedBands==0);
    s.footprintMetres=.0001;
    assert(evaluateAppearance(profile,s,b)&&b.evaluatedBands>0&&b.evaluatedBands<a.evaluatedBands);
    s.footprintMetres=1e-8;
    assert(evaluateAppearance(profile,s,b)&&same(a.baseLinear,b.baseLinear));
    // With no screen coordinate in the key, resampling the same chart point
    // produces the same field. Base routing and masks preserve original colour.
    s.detail=DetailLevel::Base;
    assert(evaluateAppearance(profile,s,b)&&same(b.baseLinear,s.baseLinear));
    s.detail=DetailLevel::Macro3;s.mask=0;
    assert(evaluateAppearance(profile,s,b)&&same(b.baseLinear,s.baseLinear));
    s.mask=1;

    // Continuity at a negative lattice boundary.
    const double scale=profile.appearance.firstScaleMetres;
    s.uMetres=-scale-1e-12;
    assert(evaluateAppearance(profile,s,a));
    s.uMetres=-scale+1e-12;
    assert(evaluateAppearance(profile,s,b)&&near(a.baseLinear,b.baseLinear,1e-4f));
    // Absolute lattice precision guard: no fabricated microdetail after
    // the local coordinate domain becomes too large for a double.
    s.uMetres=1e20;
    assert(evaluateAppearance(profile,s,b)&&b.precisionLimited&&same(b.baseLinear,s.baseLinear));
    s.uMetres=.000321;
    s.footprintMetres=-1;
    const auto old=b;
    assert(!evaluateAppearance(profile,s,b)&&same(old.baseLinear,b.baseLinear));
    s.footprintMetres=1e-8;
    profile.appearance.maxOctaves=25;
    assert(!evaluateAppearance(profile,s,b));
    profile.appearance.maxOctaves=16;
    profile.appearance.chroma=0;
    s.baseLinear={.5f,.5f,.5f};
    assert(evaluateAppearance(profile,s,b)&&b.baseLinear.x==b.baseLinear.y&&b.baseLinear.y==b.baseLinear.z);
    s.baseLinear={0,1,.5f};
    for(int i=0;i<1000;++i){
        s.uMetres=double(i)*.0000101;
        assert(evaluateAppearance(profile,s,b));
        assert(b.baseLinear.x==0&&b.baseLinear.y==1&&b.baseLinear.z>=0&&b.baseLinear.z<=1);
    }
    // A broad uniform chart should retain its reference mean statistically.
    // This is a deterministic sanity check, not an exact energy proof.
    s.baseLinear={.5f,.5f,.5f};s.footprintMetres=1e-6;
    double sum=0;
    for(int y=0;y<64;++y)for(int x=0;x<64;++x){
        s.uMetres=x*.017;s.vMetres=y*.019;
        assert(evaluateAppearance(profile,s,b));sum+=b.baseLinear.x;
    }
    assert(std::abs(sum/4096.0-.5)<.025);
    // Directional colour is a metric coordinate transform, not screen noise.
    // One band isolates the correlation along/across the fibre direction.
    auto fibre=profile;fibre.appearance.pattern=AppearancePattern::FibresU;
    fibre.appearance.maxOctaves=1;fibre.appearance.chroma=0.f;
    auto iso=fibre;iso.appearance.pattern=AppearancePattern::Isotropic;
    AppearanceGpuParams packed{},legacyPacked{};
    assert(packAppearanceGpu(fibre,0,packed)&&packAppearanceGpu(iso,0,legacyPacked));
    assert(packed.keys[1]==(1u|(1u<<8))&&legacyPacked.keys[1]==1u&&packed.keys[2]==legacyPacked.keys[2]);
    assert(!equivalentAppearance(fibre,iso));
    auto sample=s;sample.footprintMetres=1e-8;sample.uMetres=.001234;sample.vMetres=-.003456;
    auto refSample=sample;refSample.uMetres/=8.;
    assert(evaluateAppearance(fibre,sample,a)&&evaluateAppearance(iso,refSample,b)&&same(a.baseLinear,b.baseLinear));
    fibre.appearance.pattern=AppearancePattern::FibresV;
    refSample=sample;refSample.vMetres/=8.;
    assert(evaluateAppearance(fibre,sample,a)&&evaluateAppearance(iso,refSample,b)&&same(a.baseLinear,b.baseLinear));
    fibre.appearance.pattern=AppearancePattern::BrushedU;
    refSample=sample;refSample.uMetres/=32.;
    assert(evaluateAppearance(fibre,sample,a)&&evaluateAppearance(iso,refSample,b)&&same(a.baseLinear,b.baseLinear));
    assert(evaluateAppearance(fibre,sample,b)&&same(a.baseLinear,b.baseLinear));
    sample.footprintMetres=.01;
    assert(evaluateAppearance(fibre,sample,b)&&same(b.baseLinear,sample.baseLinear)&&b.evaluatedBands==0);
    fibre.appearance.pattern=static_cast<AppearancePattern>(255);
    assert(!validMaterialProfile(fibre));
    // The local grain domain must be independent of chart UV, projection
    // and screen sample. A grain's pigment is constant while its inner
    // structure becomes visible with a smaller physical footprint.
    MaterialProfile g;g.mode=MaterialMode::Granular;
    g.grain.seed=0x789abcdef1234567ULL;
    g.appearance.strength=1;g.appearance.chroma=.6f;
    g.appearance.grainMix=1;g.appearance.grainTint=1;
    g.appearance.firstScaleMetres=.00025f;g.appearance.minScaleMetres=1e-8f;
    g.appearance.maxOctaves=16;g.appearance.persistence=.9f;
    AppearanceSample chart;chart.baseLinear={.5f,.5f,.5f};
    chart.footprintMetres=.01; // chart field is completely filtered
    AnalyticHit hit;hit.hit=true;hit.visibility=1;
    hit.cellU=-12;hit.cellV=7;hit.localFootprintMetres=1e-9f;
    hit.localMetres={.000011f,.000013f};
    assert(evaluateGrainAppearance(g,chart,hit,a)&&!same(a.baseLinear,chart.baseLinear));
    auto otherHit=hit;otherHit.localMetres={-.00007f,.00008f};
    assert(evaluateGrainAppearance(g,chart,otherHit,b)&&same(a.baseLinear,b.baseLinear));
    otherHit.cellU++;
    assert(evaluateGrainAppearance(g,chart,otherHit,b)&&!same(a.baseLinear,b.baseLinear));
    g.appearance.grainTint=0;
    assert(evaluateGrainAppearance(g,chart,hit,a)&&a.evaluatedBands>0);
    otherHit=hit;otherHit.localMetres.x+=.000043f;
    assert(evaluateGrainAppearance(g,chart,otherHit,b)&&!same(a.baseLinear,b.baseLinear));
    chart.uMetres=1000;chart.vMetres=-2000;
    assert(evaluateGrainAppearance(g,chart,hit,b)&&near(a.baseLinear,b.baseLinear,1e-6f));
    otherHit=hit;otherHit.localFootprintMetres=.01f;
    assert(evaluateGrainAppearance(g,chart,otherHit,b)&&b.evaluatedBands==0&&same(b.baseLinear,chart.baseLinear));
    otherHit=hit;otherHit.visibility=0;
    assert(evaluateGrainAppearance(g,chart,otherHit,b)&&same(b.baseLinear,chart.baseLinear));
    otherHit=hit;otherHit.hit=false;
    assert(evaluateGrainAppearance(g,chart,otherHit,b)&&same(b.baseLinear,chart.baseLinear));
    chart.mask=0;
    assert(evaluateGrainAppearance(g,chart,hit,b)&&same(b.baseLinear,chart.baseLinear));
    chart.mask=1;
    otherHit=hit;otherHit.localFootprintMetres=-1;
    const auto saved=b;
    assert(!evaluateGrainAppearance(g,chart,otherHit,b)&&same(b.baseLinear,saved.baseLinear));
    g.appearance.grainMix=0;
    assert(evaluateGrainAppearance(g,chart,hit,b)&&same(b.baseLinear,chart.baseLinear));
    return 0;
}
