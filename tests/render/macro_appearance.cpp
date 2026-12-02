#ifdef NDEBUG
#undef NDEBUG
#endif
#include "engine/render/MacroAppearance.h"
#include "engine/render/MacroAnalytic.h"
#include "engine/render/MacroMicrofacet.h"
#include "engine/render/MacroMicroOptics.h"
#include "engine/render/MacroCoating.h"
#include <cassert>
#include <cmath>
#include <limits>

using namespace aiverse::render;
using namespace aiverse::render::macro;

static bool same(float3 a,float3 b){return a.x==b.x&&a.y==b.y&&a.z==b.z;}
static bool near(float3 a,float3 b,float e){
    return std::abs(a.x-b.x)<=e&&std::abs(a.y-b.y)<=e&&std::abs(a.z-b.z)<=e;
}

static void testMicrofacets(){
    MaterialProfile p;p.mode=MaterialMode::Normal;p.maxDetail=1;p.grain.seed=1234;
    p.appearance.pattern=AppearancePattern::BrushedU;
    p.appearance.maxOctaves=1;p.appearance.firstScaleMetres=.002f;
    p.appearance.roughnessVariation=.5f;p.appearance.anisotropy=.8f;
    assert(appearanceEnabled(p)&&microfacetEnabled(p)&&p.appearance.strength==0.f);
    AppearanceGpuParams packed{};
    assert(packAppearanceGpu(p,99,packed)&&sizeof(packed)==48);
    assert((packed.keys[1]&255u)==1u&&((packed.keys[1]>>8u)&255u)==3u&&
        ((packed.keys[1]>>16u)&255u)==128u&&((packed.keys[1]>>24u)&255u)==204u&&packed.keys[2]==1u);
    const float2 pos{.001234f,-.003456f};
    const auto nearField=evaluateMicrofacetField(packed,pos,1e-8f);
    assert(std::abs(nearField.anisotropy-.8f)<1e-6f&&std::abs(nearField.roughnessDelta)<=128.f/255.f);
    const auto repeat=evaluateMicrofacetField(packed,pos,1e-8f);
    assert(nearField.roughnessDelta==repeat.roughnessDelta&&nearField.anisotropy==repeat.anisotropy);
    const auto partial=evaluateMicrofacetField(packed,pos,.3125f*p.appearance.firstScaleMetres);
    assert(std::abs(partial.anisotropy-.4f)<1e-6f&&std::abs(partial.roughnessDelta-.5f*nearField.roughnessDelta)<1e-6f);
    const auto far=evaluateMicrofacetField(packed,pos,p.appearance.firstScaleMetres);
    assert(far.roughnessDelta==0.f&&far.anisotropy==0.f);
    const auto invalid=evaluateMicrofacetField(packed,{std::numeric_limits<float>::quiet_NaN(),0},0.f);
    assert(invalid.roughnessDelta==0.f&&invalid.anisotropy==0.f);
    auto iso=p;iso.appearance.pattern=AppearancePattern::Isotropic;
    AppearanceGpuParams isoPack{};assert(packAppearanceGpu(iso,99,isoPack));
    const auto isoField=evaluateMicrofacetField(isoPack,{pos.x/32.f,pos.y},1e-8f);
    assert(std::abs(isoField.roughnessDelta-nearField.roughnessDelta)<1e-6f);
    auto alongV=p;alongV.appearance.pattern=AppearancePattern::BrushedV;
    AppearanceGpuParams vPack{};assert(packAppearanceGpu(alongV,99,vPack));
    const auto vField=evaluateMicrofacetField(vPack,{pos.y,pos.x},1e-8f);
    const auto vRef=evaluateMicrofacetField(isoPack,{pos.y,pos.x/32.f},1e-8f);
    assert(std::abs(vField.roughnessDelta-vRef.roughnessDelta)<1e-6f&&microfacetAlongV(alongV.appearance.pattern)&&!microfacetAlongV(p.appearance.pattern));
    double sum=0.;
    for(unsigned y=0;y<64;++y)for(unsigned x=0;x<64;++x){
        const auto f=evaluateMicrofacetField(packed,{float(x)*.01371f,float(y)*.01913f},1e-7f);
        sum+=f.roughnessDelta;
        for(float rough:{.045f,.2f,.45f,.8f,1.f}){
            const auto refined=refineMicrofacetRoughness(rough,f.roughnessDelta);
            assert(std::isfinite(refined)&&refined>=microfacetMinRoughness&&refined<=1.f);
        }
    }
    assert(std::abs(sum/4096.)<.08);
    assert(refineMicrofacetRoughness(.045f,1.f)==.045f&&refineMicrofacetRoughness(1.f,-1.f)==1.f);
    assert(refineMicrofacetRoughness(.4f,0.f)==.4f);
    // Compare identical half-angle rotated about the shading normal.
    const float3 V{0,0,1},L=normalize(float3{.65f,0,.76f}),H=normalize(L+V);
    constexpr float rough=.4f;
    const float a=rough*rough,a2=a*a,d=H.z*H.z*(a2-1.f)+1.f;
    const float D=a2/(microfacetPi*d*d),k=(rough+1.f)*(rough+1.f)*.125f;
    const float vis=.25f/((L.z*(1.f-k)+k)*(V.z*(1.f-k)+k));
    const float isotropic=D*vis;
    assert(microfacetDirectLobe(D,vis,rough,0.f,H,L,V)==isotropic);
    const float u=microfacetDirectLobe(D,vis,rough,.8f,H,L,V);
    const float v=microfacetDirectLobe(D,vis,rough,.8f,{0,H.x,H.z},{0,L.x,L.z},V);
    assert(std::isfinite(u)&&std::isfinite(v)&&u>0.f&&v>u*2.f);
    assert(std::abs(microfacetDirectLobe(D,vis,rough,1e-6f,H,L,V)-isotropic)<1e-5f);
    assert(microfacetDirectLobe(D,vis,rough,.8f,H,{0,0,-1},V)==isotropic);
    const auto alpha=microfacetAlpha(rough,.8f);
    assert(alpha.along<alpha.across&&std::abs(alpha.along*alpha.across-a2)<1e-6f);
    auto disabled=p;disabled.appearance.roughnessVariation=disabled.appearance.anisotropy=0.f;
    assert(!appearanceEnabled(disabled)&&!microfacetEnabled(disabled));
    AppearanceSample sample;sample.baseLinear={.4f,.5f,.6f};
    AppearanceResult colour;
    assert(evaluateAppearance(p,sample,colour)&&same(colour.baseLinear,sample.baseLinear));
}

static void testMicroOptics(){
    const auto normal=dielectricInterface(1.f,1.5f,1.f);
    assert(normal.valid&&!normal.totalInternalReflection&&std::abs(normal.reflectance-.04f)<1e-6f&&normal.transmittedCosine==1.f);
    const auto ice=dielectricInterface(1.f,1.31f,1.f);
    assert(ice.valid&&ice.reflectance<normal.reflectance&&ice.reflectance>.017f);
    assert(dielectricInterface(1.5f,1.f,.5f).totalInternalReflection);
    assert(dielectricInterface(1.5f,1.f,.5f).reflectance==1.f);
    assert(dielectricInterface(1.f,1.f,0.f).reflectance==0.f);
    assert(!dielectricInterface(.9f,1.5f,.5f).valid);
    assert(!dielectricInterface(1.f,1.5f,std::numeric_limits<float>::quiet_NaN()).valid);
    assert(std::abs(dielectricAbsorption(2.f,.5f)-std::exp(-1.f))<1e-6f);
    assert(dielectricAbsorption(0.f,100.f)==1.f&&dielectricAbsorption(-1.f,1.f)==1.f);
    for(float ior:{1.f,1.31f,1.5f,2.f,2.5f})for(unsigned i=0;i<=100;++i){
        const float cosine=float(i)/100.f;
        const auto f=dielectricInterface(1.f,ior,cosine);
        assert(f.valid&&!f.totalInternalReflection&&f.reflectance>=0.f&&f.reflectance<=1.f);
        if(cosine>0.f){
            const auto back=dielectricInterface(ior,1.f,f.transmittedCosine);
            assert(back.valid&&std::abs(f.reflectance-back.reflectance)<.001f);
        }
    }
    MaterialProfile p;p.mode=MaterialMode::Normal;p.maxDetail=1;
    p.appearance.dielectricIor=1.31f;p.appearance.diffuseCoupling=.65f;
    assert(appearanceEnabled(p)&&microOpticsEnabled(p)&&!microfacetEnabled(p)&&p.appearance.strength==0.f);
    AppearanceGpuParams packed{};
    assert(packAppearanceGpu(p,0,packed)&&sizeof(packed)==48);
    assert((packed.keys[2]&255u)==1u&&((packed.keys[2]>>8u)&255u)==microOpticsIorByte(1.31f)&&
        ((packed.keys[2]>>16u)&255u)==microfacetStrengthByte(.65f)&&(packed.keys[2]>>24u)==0u);
    assert(microOpticsIorByte(0.f)==0u&&microOpticsIorByte(1.f)==1u&&microOpticsIorByte(2.5f)==255u);
    const auto field=evaluateMicroOpticsField(packed,{.0001f,.0002f},1e-8f);
    assert(field.iorWeight==1.f&&std::abs(field.ior-1.31f)<.0031f&&std::abs(field.diffuseWeight-.65f)<.002f);
    assert(std::abs(microOpticsF0(field)-dielectricF0(field.ior))<1e-7f);
    for(unsigned i=0;i<=100;++i){
        const float c=float(i)/100.f,f0=microOpticsF0(field);
        const float schlick=f0+(1.f-f0)*std::pow(1.f-c,5.f);
        assert(std::abs(microOpticsFresnel(schlick,field,c,0.f)-dielectricInterface(1.f,field.ior,c).reflectance)<1e-6f);
        assert(microOpticsFresnel(.8f,field,c,1.f)==.8f);
        const float diffuse=microOpticsDiffuse(field,c,1.f-c);
        assert(diffuse>=0.f&&diffuse<=1.f);
    }
    const auto half=evaluateMicroOpticsField(packed,{0,0},.3125f*p.appearance.firstScaleMetres);
    assert(std::abs(half.iorWeight-.5f)<1e-6f);
    const auto far=evaluateMicroOpticsField(packed,{0,0},p.appearance.firstScaleMetres);
    assert(far.iorWeight==0.f&&far.diffuseWeight==0.f&&microOpticsF0(far)==.04f&&microOpticsDiffuse(far,.2f,.4f)==1.f);
    assert(microOpticsFresnel(.6f,far,.1f,0.f)==.6f);
    const auto invalid=evaluateMicroOpticsField(packed,{std::numeric_limits<float>::infinity(),0},0.f);
    assert(invalid.iorWeight==0.f&&invalid.diffuseWeight==0.f);
    auto off=p;off.appearance.dielectricIor=off.appearance.diffuseCoupling=0.f;
    assert(!appearanceEnabled(off)&&!packAppearanceGpu(off,0,packed));
    AppearanceSample sample;sample.baseLinear={.4f,.5f,.6f};
    AppearanceResult colour;
    assert(evaluateAppearance(p,sample,colour)&&same(colour.baseLinear,sample.baseLinear));
}

static void testSlabOptics(){
    auto profile=microstructurePreset(MicrostructurePreset::ClearGlassSlab);
    auto& t=profile.transmission;
    t.thicknessMetres=.02f;t.absorptionR=20.f;t.absorptionG=5.f;
    const auto normal=evaluateSlabOptics(t,{0,0,-1},{0,0,1});
    assert(normal.valid&&std::abs(normal.pathMetres-.02f)<1e-7f&&length(normal.offset)<1e-7f);
    assert(std::abs(normal.reflectance-.04f)<1e-6f);
    assert(std::abs(normal.transmittance.x-.96f*.96f*std::exp(-.4f))<1e-6f);
    assert(normal.transmittance.x<normal.transmittance.y&&normal.transmittance.y<normal.transmittance.z);
    const auto angled=evaluateSlabOptics(t,normalize(float3{.7f,0,-.7f}),{0,0,1});
    assert(angled.valid&&angled.pathMetres>normal.pathMetres&&std::abs(angled.offset.z)<1e-6f&&angled.offset.x<0.f);
    assert(angled.transmittance.x<normal.transmittance.x);
    assert(!evaluateSlabOptics(t,{1,0,0},{0,0,1}).valid);
    assert(!evaluateSlabOptics(t,{0,0,1},{0,0,1}).valid);
    assert(!evaluateSlabOptics(t,{0,0,-2},{0,0,1}).valid);
    for(float ior:{1.f,1.31f,1.5f,2.5f}){
        t.ior=ior;
        for(unsigned j=1;j<=100;++j){
            const float ci=.05f+.95f*float(j)/100.f;
            const auto o=evaluateSlabOptics(t,{std::sqrt(1.f-ci*ci),0,-ci},{0,0,1});
            assert(o.valid&&std::abs(o.offset.z)<2e-6f);
            for(float c:{o.transmittance.x,o.transmittance.y,o.transmittance.z})
                assert(std::isfinite(c)&&c>=0.f&&c+o.reflectance<=1.00001f);
        }
    }
    t.ior=1.f;t.absorptionR=t.absorptionG=t.absorptionB=0.f;
    const auto identity=evaluateSlabOptics(t,normalize(float3{.4f,0,-1}),{0,0,1});
    assert(identity.valid&&length(identity.offset)<1e-7f&&same(identity.transmittance,{1,1,1})&&identity.reflectance==0.f);
    TransmissionGpuParams packet;
    assert(packTransmissionGpu(profile,true,packet)&&sizeof(packet)==32&&packet.layer[3]==1.f);
    profile.transmission.strength=0.f;
    assert(!packTransmissionGpu(profile,false,packet));
    profile.transmission.strength=1.f;profile.maxDetail=2;
    assert(!validMaterialProfile(profile)&&!transmissionEnabled(profile));
}

static void testCoatings(){
    const CoatingSurface base{{.24f,.32f,.18f},.6f,.8f};
    MaterialProfile p;p.mode=MaterialMode::Normal;p.maxDetail=1;p.grain.seed=99;
    assert(!coatingEnabled(p)&&!appearanceEnabled(p));
    AppearanceGpuParams packed{};
    for(unsigned k=1;k<=4;++k){
        p.coating={static_cast<CoatingKind>(k),.5f,.002f,.01f};
        assert(validMaterialProfile(p)&&coatingEnabled(p)&&appearanceEnabled(p));
        CoatingKind parsed=CoatingKind::None;
        assert(parseCoatingKind(coatingKindName(p.coating.kind),parsed)&&parsed==p.coating.kind);
        assert(packAppearanceGpu(p,0,packed)&&sizeof(packed)==48);
        assert((packed.keys[2]&255u)==1u&&(packed.keys[2]>>24u)==k&&(packed.keys[3]&255u)==0u);
        assert(((packed.keys[3]>>8u)&255u)==128u&&((packed.keys[3]>>16u)&255u)==coatingThicknessByte(.002f));
        const auto far=evaluateCoatingField(packed,{0,0},10.f);
        assert(far.kind==p.coating.kind&&std::abs(far.coverage-128.f/255.f)<1e-6f&&far.weight>0.f&&far.weight<=far.coverage);
        const auto invalid=evaluateCoatingField(packed,{std::numeric_limits<float>::infinity(),0},0.f);
        assert(invalid.coverage==far.coverage&&invalid.weight==far.weight);
        bool different=false;
        for(unsigned y=0;y<16;++y)for(unsigned x=0;x<16;++x){
            const float2 pos{float(x)*.01371f,float(y)*.01913f};
            const auto field=evaluateCoatingField(packed,pos,1e-7f);
            const auto again=evaluateCoatingField(packed,pos,1e-7f);
            assert(field.coverage==again.coverage&&field.weight==again.weight&&field.coverage>=0.f&&field.coverage<=1.f&&field.weight<=field.coverage);
            different|=std::abs(field.coverage-far.coverage)>.05f;
        }
        assert(different);
        const auto surface=applyCoating(base,far);
        assert(surface.roughness>=.045f&&surface.roughness<=1.f&&surface.metallic>=0.f&&surface.metallic<=1.f);
        if(k==1u)assert(surface.roughness<base.roughness&&surface.metallic==base.metallic&&surface.baseLinear.x<base.baseLinear.x);
        else assert(surface.metallic<base.metallic);
        auto thinner=p;thinner.coating.thicknessMetres=.00002f;
        AppearanceGpuParams thin{};
        assert(packAppearanceGpu(thinner,0,thin));
        assert(evaluateCoatingField(thin,{0,0},10.f).weight<far.weight);
        auto hidden=p;hidden.coating.coverage=0.f;
        assert(!coatingEnabled(hidden)&&!packAppearanceGpu(hidden,0,thin));
        hidden=p;hidden.coating.thicknessMetres=0.f;
        assert(!coatingEnabled(hidden));
        auto full=p;full.coating.coverage=1.f;full.coating.thicknessMetres=coatingMaxThickness;
        assert(packAppearanceGpu(full,0,thin));
        const auto all=evaluateCoatingField(thin,{0,0},0.f);
        assert(all.coverage==1.f&&all.weight>.99f);
    }
    const auto identity=applyCoating(base,{});
    assert(same(identity.baseLinear,base.baseLinear)&&identity.roughness==base.roughness&&identity.metallic==base.metallic);
    assert(coatingScaleByte(coatingMinScale)==0u&&coatingScaleByte(1.f)==255u);
    assert(coatingThicknessByte(0.f)==0u&&coatingThicknessByte(coatingMaxThickness)==255u);
    // Geometry and coating payloads coexist in the same fixed-size packet.
    auto wood=microstructurePreset(MicrostructurePreset::Wood);
    wood.coating={CoatingKind::Snow,.75f,.003f,.01f};
    AnalyticGpuParams geom{};
    assert(packAnalyticGpu(wood,{0,0,1},true,true,geom)&&sizeof(geom)==112);
    assert((geom.appearance.keys[3]&255u)==5u&&geom.appearance.keys[2]>>24u==4u);
    assert(((geom.appearance.keys[3]>>8u)&255u)==microfacetStrengthByte(.75f));
}

static void testSedimentPigments(){
    MaterialProfile p;p.mode=MaterialMode::Normal;p.appearance.strength=1.f;
    p.appearance.chroma=0.f;p.appearance.firstScaleMetres=.10f;p.appearance.minScaleMetres=.0001f;
    p.appearance.maxOctaves=10;p.appearance.persistence=.73f;
    AppearanceSample sample;sample.baseLinear={.35f,.35f,.35f};sample.footprintMetres=.0004;
    double greatestLight=0.,greatestDark=0.;
    for(int y=0;y<40;++y)for(int x=0;x<40;++x){
        sample.uMetres=.00067*x-.011;sample.vMetres=.00074*y+.018;
        AppearanceResult light,dark;
        p.appearance.pattern=AppearancePattern::SedimentLight;assert(evaluateAppearance(p,sample,light));
        p.appearance.pattern=AppearancePattern::SedimentDark;assert(evaluateAppearance(p,sample,dark));
        greatestLight=std::max(greatestLight,double(light.baseLinear.x-dark.baseLinear.x));
        greatestDark=std::max(greatestDark,double(dark.baseLinear.x-light.baseLinear.x));
    }
    assert(greatestLight>.08&&greatestDark>.015);
    sample.footprintMetres=.000001;AppearanceResult fine;
    assert(evaluateAppearance(p,sample,fine)&&fine.evaluatedBands==1);
    auto oneBand=p;oneBand.appearance.maxOctaves=1;
    assert(evaluateAppearance(oneBand,sample,fine)&&fine.evaluatedBands==0&&same(fine.baseLinear,sample.baseLinear));
    for(double limit:{.00055,.0025}){
        AppearanceResult below,above;
        sample.footprintMetres=p.appearance.firstScaleMetres*limit*(1.-1.e-5);
        assert(evaluateAppearance(p,sample,below));
        sample.footprintMetres=p.appearance.firstScaleMetres*limit*(1.+1.e-5);
        assert(evaluateAppearance(p,sample,above));
        assert(std::abs(below.baseLinear.x-above.baseLinear.x)<1.e-4);
    }
    sample.footprintMetres=.08;AppearanceResult far;
    assert(evaluateAppearance(p,sample,far)&&same(far.baseLinear,sample.baseLinear));
    AppearancePattern parsed;
    assert(parseAppearancePattern("sedimentLight",parsed)&&parsed==AppearancePattern::SedimentLight);
    assert(parseAppearancePattern("sedimentDark",parsed)&&parsed==AppearancePattern::SedimentDark);
}

int main(){
    testSedimentPigments();
    testCoatings();
    testMicrofacets();
    testMicroOptics();
    testSlabOptics();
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
