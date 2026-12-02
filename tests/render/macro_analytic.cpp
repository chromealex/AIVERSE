#ifdef NDEBUG
#undef NDEBUG
#endif
#include "engine/render/MacroCompositeShaders.h"
#include "engine/render/MacroReliefRay.h"
#include "engine/render/MacroMicroShadow.h"
#include "engine/render/MacroModelReceiverShaders.h"
#include "engine/render/GpuMaterialState.h"
#include "engine/render/ModelShaders.h"
#if defined(AIVERSE_MACRO_GLSLANG)
#include "glslang/Public/ShaderLang.h"
#include "glslang/Public/ResourceLimits.h"
#include "engine/gfx/ColorSpace.h"
#include "engine/gfx/vulkan/VkShaderCompiler.h"
#endif
#include <cassert>
#include <cmath>
#include <cstdio>
#include <limits>
#include <string>

using namespace aiverse;
using namespace aiverse::render;
using namespace aiverse::render::macro;

static bool near(float a,float b,float e=1e-5f){return std::abs(a-b)<=e;}
static float2 centre(const MaterialProfile& p,int32_t u,int32_t v){
    const auto seed=appearanceSeed(p.grain.seed,0);
    return {float(u)+.35f+.3f*analyticRandom(seed,u,v,1),
            float(v)+.35f+.3f*analyticRandom(seed,u,v,2)};
}

#if defined(AIVERSE_MACRO_GLSLANG)
static bool compileFragment(const std::string& source,int version,EProfile profile){
    glslang::TShader shader(EShLangFragment);
    const char* text=source.c_str();shader.setStrings(&text,1);
    const bool ok=shader.parse(GetDefaultResources(),version,profile,false,true,EShMsgDefault);
    if(!ok)std::fprintf(stderr,"%s\n",shader.getInfoLog());
    return ok;
}
#endif

static void testGrainPrefilter(){
    // A wide but thin grain must disappear before a round grain of the
    // same major diameter. Fully resolved geometry and colour remain.
    assert(analyticGrainVisibility(.04f,.05f,1.f)==0.f);
    assert(analyticGrainVisibility(.2f,.09f,.2f,2,true)==0.f);
    assert(analyticGrainVisibility(.2f,.09f,.24f,2,true)>.45f);
    assert(analyticGrainVisibility(.2f,.09f,.28f,2,true)==1.f);
    assert(analyticGrainVisibility(.2f,.09f,.28f,2,false)<.1f);
    assert(analyticGrainVisibility(.01f,.09f,.28f,2,true)==0.f);
    assert(analyticGrainVisibility(.4f,.05f,1.f)==1.f);
    assert(near(analyticGrainVisibility(.125f,.05f,1.f),.5f));
    float prev=1.f;
    for(int i=1;i<=200;++i){
        const float w=analyticGrainVisibility(.15f,.001f*i,1.f);
        assert(w<=prev+1e-6f&&w>=0.f);prev=w;
    }
    assert(prev==0.f);
    assert(analyticGrainEdgeWeight(0.f,.2f,.02f)==0.f);
    assert(analyticGrainEdgeWeight(1.f,.2f,.02f)==1.f);
    float edgePrev=0.f;
    for(int i=0;i<=100;++i){
        const float w=analyticGrainEdgeWeight(.01f*i,.2f,.02f);
        assert(w>=edgePrev&&w<=1.f);edgePrev=w;
    }
    MaterialProfile p;p.mode=MaterialMode::Granular;p.grain.seed=0x9a78be31u;
    p.grain.minDiameter=p.grain.maxDiameter=.8f*p.grain.cellMetres;
    p.grain.minAspect=.08f;p.grain.maxHeight=.3f*p.grain.cellMetres;
    p.maxDisplacementMetres=.5f*p.grain.cellMetres;
    p.grain.layoutVersion=4;
    const auto seed=appearanceSeed(p.grain.seed,0);
    // Find a thin grain using its canonical site, and verify that the
    // primary ray and secondary shadow path use identical admission.
    bool exercised=false;
    for(int u=-8;u<8&&!exercised;++u)for(int v=-8;v<8&&!exercised;++v){
        const auto g=analyticMaterialGrain(p.grain,seed,u,v);
        if(g.minorRadius>.12f)continue;
        AnalyticSample s;s.lattice={float(u)+g.site.jitter.x,float(v)+g.site.jitter.y};
        s.footprintCells=.001f;
        const auto hit=intersectAnalyticGrains(p,s);
        assert(hit.hit&&hit.cellU==u&&hit.cellV==v);
        s.footprintCells=g.minorRadius*1.1f;
        assert(analyticGrainVisibility(g.minorRadius,s.footprintCells,1.f)==0.f);
        assert(!intersectAnalyticGrains(p,s).hit);
        s.footprintCells=.001f;
        const auto again=intersectAnalyticGrains(p,s);
        assert(again.hit&&again.rayCells==hit.rayCells&&again.visibility==hit.visibility);
        exercised=true;
    }
    assert(exercised);
    // A light ray tangent to the normalized ellipsoid has no blocker;
    // a short interval fades smoothly instead of turning full black.
    float entry=0.f,chord=0.f;
    assert(microShadowGrainEntry({-1.f,0.f,.2f},{1.f,0.f,.1f},3.f,seed,0,0,1,entry,&chord));
    assert(chord>0.f);
    assert(analyticGrainEdgeWeight(chord,.2f,.02f)==1.f);
    std::puts("MACRO per-grain resolution and chord prefilter CPU PASS");
}

static void testGrazingGrains(){
    MaterialProfile p;p.mode=MaterialMode::Granular;p.grain.seed=0x9a78be31u;
    p.grain.minDiameter=p.grain.maxDiameter=.2f*p.grain.cellMetres;
    p.grain.maxHeight=.1f*p.grain.cellMetres;p.maxDisplacementMetres=.4f*p.grain.cellMetres;
    p.grain.microShadowStrength=.85f;
    const auto seed=appearanceSeed(p.grain.seed,0);
    float prior=0.f;
    for(int i=0;i<=100;++i){
        const float cosine=.2f+.004f*i;
        const float fade=reliefViewAngleFade(cosine);
        assert(fade>=prior-1e-7f&&fade>=0.f&&fade<=1.f);prior=fade;
    }
    assert(reliefViewAngleFade(.2f)==0.f&&reliefViewAngleFade(.6f)==1.f);
    assert(near(reliefViewAngleFade(.4f),.5f));
    for(uint8_t layout:{uint8_t(1),uint8_t(2),uint8_t(3),uint8_t(4)}){
        p.grain.layoutVersion=layout;
        const auto g=analyticMaterialGrain(p.grain,seed,-3,2);
        AnalyticSample s;s.footprintCells=.001f;
        s.toward={std::sqrt(1.f-.42f*.42f),0,.42f};
        const float top=layout>=3?analyticFacetOffset(seed,-3,2,4):1.f;
        const float height=.1f*g.site.heightScale*top*reliefViewAngleFade(s.toward.z);
        s.lattice={-3.f+g.site.jitter.x-s.toward.x*height/s.toward.z,2.f+g.site.jitter.y};
        const auto hit=intersectAnalyticGrains(p,s);
        assert(hit.hit&&hit.cellU==-3&&hit.cellV==2&&near(hit.rayCells*s.toward.z,height,1e-5f));
        assert(near(hit.visibility,reliefViewAngleFade(s.toward.z)));
        const auto lit=evaluateStandaloneMicroShadow(p,s,{hit.rayCells,true,hit.cellU,hit.cellV},{.96f,0,.28f});
        assert(lit.complete&&lit.candidates<=maxMicroShadowCandidates&&lit.visibility>=0.f&&lit.visibility<=1.f);
        s.toward={std::sqrt(.96f),0,.2f};
        assert(!intersectAnalyticGrains(p,s).hit);
        const auto horizon=evaluateStandaloneMicroShadow(p,s,{0,false,0,0},{.96f,0,.28f});
        assert(horizon.visibility==1.f&&horizon.candidates==0);
    }
    std::puts("MACRO bounded grazing grain view fade CPU PASS");
}

static void testPackedLayout(){
    MaterialProfile p;p.mode=MaterialMode::Granular;p.grain.seed=0x9a78be31u;
    p.grain.layoutVersion=4;p.grain.minAspect=.4f;
    p.grain.minDiameter=.25f*p.grain.cellMetres;p.grain.maxDiameter=.98f*p.grain.cellMetres;
    p.grain.maxHeight=.4f*p.grain.cellMetres;p.maxDisplacementMetres=.5f*p.grain.cellMetres;
    assert(validMaterialProfile(p)&&analyticSurfaceEnabled(p));
    auto legacy=p;legacy.grain.layoutVersion=3;
    const auto seed=appearanceSeed(p.grain.seed,0);
    double packedArea=0.,legacyArea=0.;
    for(int v=-16;v<16;++v)for(int u=-16;u<16;++u){
        const auto g=analyticMaterialGrain(p.grain,seed,u,v);
        const auto r=analyticMaterialGrain(p.grain,seed,u,v);
        const auto old=analyticMaterialGrain(legacy.grain,seed,u,v);
        assert(g.radius==r.radius&&g.minorRadius==r.minorRadius&&
               g.site.jitter.x==r.site.jitter.x&&g.site.jitter.y==r.site.jitter.y);
        assert(g.radius>=old.radius-1e-6f&&g.radius<=.5f&&g.minorRadius<=g.radius);
        const float ax=g.site.axis.x,ay=g.site.axis.y;
        const float ex=std::sqrt(g.radius*g.radius*ax*ax+g.minorRadius*g.minorRadius*ay*ay);
        const float ey=std::sqrt(g.radius*g.radius*ay*ay+g.minorRadius*g.minorRadius*ax*ax);
        assert(g.site.jitter.x-ex>=-1e-6f&&g.site.jitter.x+ex<=1.f+1e-6f);
        assert(g.site.jitter.y-ey>=-1e-6f&&g.site.jitter.y+ey<=1.f+1e-6f);
        packedArea+=double(g.radius)*g.minorRadius;legacyArea+=double(old.radius)*old.minorRadius;
        AnalyticSample s;s.lattice={float(u)+g.site.jitter.x,float(v)+g.site.jitter.y};s.footprintCells=.001f;
        const auto hit=intersectAnalyticGrains(p,s);
        assert(hit.hit&&hit.cellU==u&&hit.cellV==v&&hit.rayCells>0.f&&hit.rayCells<=.4f);
        auto shaded=p;shaded.grain.microShadowStrength=1.f;
        const auto lit=evaluateStandaloneMicroShadow(shaded,s,{hit.rayCells,true,u,v},{.96f,0.f,.28f});
        assert(lit.complete&&lit.candidates<=maxMicroShadowCandidates&&lit.visibility>=0.f&&lit.visibility<=1.f);
    }
    assert(packedArea>legacyArea*1.1);
    AnalyticGpuParams params;
    assert(packAnalyticGpu(p,{0,0,1},true,true,params)&&params.appearance.keys[3]==4u);
    Model model;Material x,y;x.macro=p;y.macro=legacy;
    assert(!equivalentGpuMaterial(model,x,model,y)&&gpuMaterialStateHash(model,x)!=gpuMaterialStateHash(model,y));
    p.grain.maxDiameter=1.01f*p.grain.cellMetres;
    assert(!validMaterialProfile(p)&&!analyticSurfaceEnabled(p));
    std::puts("MACRO cell-contained packed grain layout CPU PASS");
}

static void testCrystalLayouts(){
    CrystalInterval hit;
    const auto variation=crystalVariation(.5f,.5f);
    assert(crystalMaxPieces==19);
    assert(intersectCrystalShape(8,{0,0,0},{0,0,1},0.f,2.f,variation,true,hit));
    assert(hit.lo==0.f&&hit.hi==1.f&&hit.exitNormal.z==1.f);
    assert(intersectCrystalShape(8,{-2,0,.5f},{1,0,0},0.f,4.f,variation,true,hit));
    assert(near(hit.lo,1.2f)&&near(hit.hi,2.8f)&&hit.exitNormal.x==1.f);
    assert(intersectCrystalShape(8,{0,0,2},{0,0,-1},0.f,4.f,variation,true,hit));
    assert(near(hit.lo,1.f)&&near(hit.hi,2.f)&&hit.exitNormal.z==-1.f);
    assert(!intersectCrystalShape(8,{.9f,0,0},{0,0,1},0.f,2.f,variation,true,hit));
    assert(intersectCrystalShape(9,{0,0,0},{0,0,1},0.f,2.f,variation,true,hit)&&hit.hi==1.f);
    assert(!intersectCrystalShape(9,{.87f,0,0},{0,0,1},0.f,2.f,crystalVariation(0,0),true,hit));
    assert(intersectCrystalShape(9,{.87f,0,0},{0,0,1},0.f,2.f,crystalVariation(1,1),true,hit));
    for(unsigned i=0;i<6;++i){
        const auto axis=crystalAxis(i),branch=crystalAxis(i+1u);
        const auto rotate=[&](float x,float y){return float3{axis.x*x-axis.y*y,axis.y*x+axis.x*y,0};};
        assert(intersectCrystalShape(9,rotate(.75f,0),{0,0,1},0.f,2.f,variation,true,hit));
        assert(intersectCrystalShape(9,{.4f*axis.x+.22f*branch.x,.4f*axis.y+.22f*branch.y,0},
            {0,0,1},0.f,2.f,variation,true,hit)); // real side branch
        assert(!intersectCrystalShape(9,rotate(.64951905f,.375f),{0,0,1},0.f,2.f,variation,true,hit));
    }
    // A broad phase hit alone is not enough; the open gap is transparent
    // to both ray directions. First/last can choose different solid pieces.
    assert(!intersectCrystalShape(9,{.64951905f,.375f,-1},{0,0,1},0.f,4.f,variation,false,hit));
    CrystalInterval first,last;
    assert(intersectCrystalShape(9,{-2,0,.5f},{1,0,0},0.f,4.f,variation,false,first));
    assert(intersectCrystalShape(9,{-2,0,.5f},{1,0,0},0.f,4.f,variation,true,last));
    assert(near(first.lo,2.f-variation.armLength)&&near(last.hi,2.f+variation.armLength));
    assert(!intersectCrystalShape(9,{0,0,0},{0,0,0},0.f,2.f,variation,true,hit));
    for(uint8_t layout:{uint8_t(8),uint8_t(9)}){
        auto p=microstructurePreset(layout==8?MicrostructurePreset::IceCrystals:MicrostructurePreset::Snowflakes);
        p.grain.seed=0x9a78be31u;p.density=1.f;
        p.grain.minDiameter=p.grain.maxDiameter=.9f*p.grain.cellMetres;
        p.grain.maxHeight=.2f*p.grain.cellMetres;p.maxDisplacementMetres=.5f*p.grain.cellMetres;
        assert(analyticSurfaceEnabled(p)&&crystalLayout(layout));
        const auto seed=appearanceSeed(p.grain.seed,0);
        const auto g=analyticMaterialGrain(p.grain,seed,0,0);
        assert(g.radius==g.minorRadius);
        AnalyticSample s;s.lattice=g.site.jitter;s.footprintCells=.0001f;
        const auto actual=intersectAnalyticGrains(p,s);
        assert(actual.hit&&actual.cellU==0&&actual.cellV==0&&near(actual.rayCells,.2f*g.site.heightScale)&&actual.normal.z>.999f);
        const auto repeat=intersectAnalyticGrains(p,s);
        assert(repeat.hit&&repeat.rayCells==actual.rayCells);
        bool complete=false;
        const auto anchored=intersectAnalyticGrainsAnchored(p,s,true,0.f,1.f,
            [](int32_t,int32_t,float,float,float& z){z=.05f;return true;},complete);
        assert(complete&&anchored.hit&&near(anchored.rayCells,actual.rayCells+.05f));
        float entry=0.f,chord=0.f;
        assert(microShadowGrainEntry({0,0,0},{0,0,1},1.1f,seed,0,0,layout,entry,&chord)&&chord>0.f);
        if(layout==9){
            assert(!microShadowGrainEntry({.64951905f,.375f,0},{0,0,1},1.1f,seed,0,0,layout,entry,&chord));
            s.footprintCells=.1f;assert(!intersectAnalyticGrains(p,s).hit);
        }
        AnalyticGpuParams params;
        assert(packAnalyticGpu(p,{0,0,1},true,true,params)&&params.appearance.keys[3]==layout);
    }
    std::puts("MACRO hexagonal crystal and sixfold branched snowflake CPU PASS");
}

static void testPoreLayout(){
    AnalyticFacetExit exit;
    // A forward world-space view can descend in the tilted pore frame.
    assert(intersectPoreUnitSphere({.7f,0,.2f},{1,0,-.05f},exit));
    assert(exit.ray>0.f);
    assert(!intersectPoreUnitSphere({0,0,0},{0,0,1},exit));
    assert(intersectPoreUnitSphere({.7f,0,0},{0,0,1},exit));
    assert(near(exit.ray,std::sqrt(.51f))&&exit.gradient.z>0.f);
    assert(intersectPoreUnitSphere({.7f,0,0},{-.5f,0,1},exit));
    assert(near(exit.ray,.5f)&&near(exit.gradient.x,-poreRadiusRatio)&&exit.gradient.z==0.f);
    assert(exit.chord>0.f);
    float lo=0.f,hi=1.f;bool inner=false;
    assert(poreSolidInterval({-1,0,0},{2,0,.1f},lo,hi,true,inner)&&!inner&&near(lo,.725f)&&hi==1.f);
    lo=0.f;hi=1.f;
    assert(poreSolidInterval({-1,0,0},{2,0,.1f},lo,hi,false,inner)&&inner&&lo==0.f&&near(hi,.275f));
    lo=0.f;hi=1.f;
    assert(!poreSolidInterval({0,0,0},{0,0,1},lo,hi,true,inner));
    MaterialProfile p=microstructurePreset(MicrostructurePreset::PorousStone);
    p.grain.seed=0x9a78be31u;p.density=1.f;
    p.grain.minDiameter=p.grain.maxDiameter=.90f*p.grain.cellMetres;
    p.grain.maxHeight=.2f*p.grain.cellMetres;p.maxDisplacementMetres=.5f*p.grain.cellMetres;
    assert(analyticSurfaceEnabled(p)&&poreLayout(p.grain.layoutVersion)&&!facetedLayout(p.grain.layoutVersion));
    const auto seed=appearanceSeed(p.grain.seed,0);
    for(int v=-4;v<4;++v)for(int u=-4;u<4;++u){
        const auto g=analyticMaterialGrain(p.grain,seed,u,v);
        const float2 centre{float(u)+g.site.jitter.x,float(v)+g.site.jitter.y};
        AnalyticSample s;s.lattice=centre;s.footprintCells=.0001f;
        assert(!intersectAnalyticGrains(p,s).hit); // bore exposes original floor
        s.lattice={centre.x+.7f*g.radius*g.site.axis.x,centre.y+.7f*g.radius*g.site.axis.y};
        const auto rim=intersectAnalyticGrains(p,s);
        assert(rim.hit&&rim.cellU==u&&rim.cellV==v&&near(rim.rayCells,.2f*g.site.heightScale*std::sqrt(.51f),3e-5f));
        assert(near(dot(rim.normal,rim.normal),1.f)&&rim.normal.z>0.f);
        const auto repeat=intersectAnalyticGrains(p,s);
        assert(repeat.hit&&repeat.rayCells==rim.rayCells&&repeat.visibility==rim.visibility);
        bool complete=false;
        const auto anchored=intersectAnalyticGrainsAnchored(p,s,true,0.f,1.f,
            [](int32_t,int32_t,float,float,float& z){z=.05f;return true;},complete);
        assert(complete&&anchored.hit&&near(anchored.rayCells,rim.rayCells+.05f,3e-5f));
        s.footprintCells=.25f;
        assert(!intersectAnalyticGrains(p,s).hit);
        s.lattice=centre;s.footprintCells=.0001f;
        const auto shadow=evaluateStandaloneMicroShadow(p,s,{0.f,false,0,0},{.96f,0.f,.28f});
        assert(shadow.complete&&shadow.candidates<=maxMicroShadowCandidates&&shadow.visibility>=0.f&&shadow.visibility<=1.f);
    }
    float entry=0.f,chord=0.f;
    assert(!microShadowGrainEntry({0,0,0},{0,0,1},1.1f,seed,0,0,7,entry,&chord));
    assert(microShadowGrainEntry({.7f,0,0},{0,0,1},1.1f,seed,0,0,7,entry,&chord)&&chord>0.f);
    AnalyticGpuParams params;
    assert(packAnalyticGpu(p,{0,0,1},true,true,params)&&params.appearance.keys[3]==7u);
    Model model;Material a,b;a.macro=p;b.macro=p;b.macro.grain.layoutVersion=4;
    assert(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    p.grain.maxDiameter=1.1f*p.grain.cellMetres;
    assert(!validMaterialProfile(p));
    std::puts("MACRO analytical pore interval and rim geometry CPU PASS");
}

static void testFibreLayout(){
    MaterialProfile p=microstructurePreset(MicrostructurePreset::Wood);
    p.grain.seed=0x9a78be31u;p.density=1.f;
    p.grain.minDiameter=p.grain.maxDiameter=.90f*p.grain.cellMetres;
    p.grain.maxHeight=.2f*p.grain.cellMetres;p.maxDisplacementMetres=.5f*p.grain.cellMetres;
    const auto seed=appearanceSeed(p.grain.seed,0);
    for(uint8_t layout:{uint8_t(5),uint8_t(6)}){
        p.grain.layoutVersion=layout;
        assert(analyticSurfaceEnabled(p)&&fibreLayout(layout)&&!facetedLayout(layout));
        for(int v=-4;v<4;++v)for(int u=-4;u<4;++u){
            const auto g=analyticMaterialGrain(p.grain,seed,u,v);
            assert(g.site.axis.x==(layout==5?1.f:0.f)&&g.site.axis.y==(layout==6?1.f:0.f));
            assert(g.minorRadius/g.radius>=p.grain.minAspect-1e-6f&&
                   g.minorRadius/g.radius<=fibreAspectUpper(p.grain.minAspect)+1e-6f);
            const float ex=layout==5?g.radius:g.minorRadius,ey=layout==5?g.minorRadius:g.radius;
            assert(g.site.jitter.x-ex>=-1e-6f&&g.site.jitter.x+ex<=1.f+1e-6f);
            assert(g.site.jitter.y-ey>=-1e-6f&&g.site.jitter.y+ey<=1.f+1e-6f);
            const float2 centre{float(u)+g.site.jitter.x,float(v)+g.site.jitter.y};
            AnalyticSample s;s.lattice=centre;s.footprintCells=.001f;
            const auto hit=intersectAnalyticGrains(p,s);
            assert(hit.hit&&hit.cellU==u&&hit.cellV==v&&near(hit.rayCells,.2f*g.site.heightScale,2e-5f));
            assert(hit.normal.z>.999f);
            const float2 axis=g.site.axis,perp{-axis.y,axis.x};
            s.lattice={centre.x+axis.x*g.radius*.5f,centre.y+axis.y*g.radius*.5f};
            const auto along=intersectAnalyticGrains(p,s);
            assert(along.hit&&along.cellU==u&&along.cellV==v&&near(along.rayCells,hit.rayCells*std::sqrt(.75f),3e-5f));
            s.lattice={centre.x+perp.x*g.minorRadius*.5f,centre.y+perp.y*g.minorRadius*.5f};
            const auto across=intersectAnalyticGrains(p,s);
            assert(across.hit&&across.cellU==u&&across.cellV==v&&near(across.rayCells,along.rayCells,3e-5f));
            assert(across.normal.x*perp.x+across.normal.y*perp.y>along.normal.x*axis.x+along.normal.y*axis.y);
            s.lattice=centre;s.footprintCells=g.minorRadius*1.1f;
            assert(!intersectAnalyticGrains(p,s).hit);
            s.footprintCells=.001f;
            const auto repeat=intersectAnalyticGrains(p,s);
            assert(repeat.hit&&repeat.rayCells==hit.rayCells&&repeat.visibility==hit.visibility);
            bool complete=false;
            const auto anchored=intersectAnalyticGrainsAnchored(p,s,true,0.f,1.f,
                [](int32_t,int32_t,float,float,float& z){z=.05f;return true;},complete);
            assert(complete&&anchored.hit&&near(anchored.rayCells,hit.rayCells+.05f,2e-5f));
            const auto shadow=evaluateStandaloneMicroShadow(p,s,{hit.rayCells,true,u,v},{.96f,0.f,.28f});
            assert(shadow.complete&&shadow.candidates<=maxMicroShadowCandidates&&shadow.visibility>=0.f&&shadow.visibility<=1.f);
        }
        float entry=0;
        assert(microShadowGrainEntry({0,0,.97f},{0,0,1},.1f,seed,0,0,layout,entry));
        AnalyticGpuParams params;
        assert(packAnalyticGpu(p,{0,0,1},true,true,params)&&params.appearance.keys[3]==layout);
    }
    Model model;Material a,b;a.macro=p;b.macro=p;b.macro.grain.layoutVersion=5;
    assert(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    p.grain.minAspect=.3f;assert(!validMaterialProfile(p)&&!analyticSurfaceEnabled(p));
    std::puts("MACRO aligned analytical fibre geometry CPU PASS");
}

static void testVariedLayout(){
    MaterialProfile p;p.mode=MaterialMode::Granular;p.grain.seed=0x9a78be31u;
    p.grain.layoutVersion=2;p.grain.minAspect=.35f;
    p.grain.minDiameter=p.grain.maxDiameter=.10f*p.grain.cellMetres;
    p.grain.maxHeight=.4f*p.grain.cellMetres;p.maxDisplacementMetres=.5f*p.grain.cellMetres;
    const auto seed=appearanceSeed(p.grain.seed,0);
    bool wide=false,shorter=false,rotated=false;
    for(int v=-8;v<8;++v)for(int u=-8;u<8;++u){
        const auto site=analyticGrainSite(seed,u,v,2),again=analyticGrainSite(seed,u,v,2);
        assert(site.jitter.x==again.jitter.x&&site.jitter.y==again.jitter.y&&site.axis.x==again.axis.x&&site.axis.y==again.axis.y&&site.heightScale==again.heightScale);
        assert(site.jitter.x>=.0799f&&site.jitter.x<=.9201f&&site.jitter.y>=.0799f&&site.jitter.y<=.9201f);
        assert(site.heightScale>=.55f&&site.heightScale<=1.00001f);
        assert(near(site.axis.x*site.axis.x+site.axis.y*site.axis.y,1));
        wide|=site.jitter.x<.35f||site.jitter.x>.65f||site.jitter.y<.35f||site.jitter.y>.65f;
        shorter|=site.heightScale<.7f;rotated|=std::abs(site.axis.y)>.8f;
        AnalyticSample s;s.lattice={float(u)+site.jitter.x,float(v)+site.jitter.y};s.footprintCells=.001f;
        // The small diameter and >=0.16 cell centre separation isolate this
        // known ellipsoid from its neighbours. Centre height is exact.
        const auto hit=intersectAnalyticGrains(p,s);
        assert(hit.hit&&hit.cellU==u&&hit.cellV==v&&near(hit.rayCells,.4f*site.heightScale,2e-5f));
        assert(near(hit.normal.z,1.f));
        // Sample along the rotated major axis, half way to the silhouette.
        s.lattice.x+=.025f*site.axis.x;s.lattice.y+=.025f*site.axis.y;
        const auto edge=intersectAnalyticGrains(p,s);
        assert(edge.hit&&edge.cellU==u&&edge.cellV==v);
        assert(near(edge.rayCells,.4f*site.heightScale*std::sqrt(.75f),3e-5f));
        assert(near(edge.localMetres.x,.025f*p.grain.cellMetres,2e-9f)&&std::abs(edge.localMetres.y)<2e-9f);
        assert(near(dot(edge.normal,edge.normal),1));
        assert(edge.normal.x*site.axis.x+edge.normal.y*site.axis.y>0);
    }
    assert(wide&&shorter&&rotated);
    AnalyticGpuParams params;
    assert(packAnalyticGpu(p,{0,0,1},true,true,params)&&params.appearance.keys[3]==2u);
    auto legacy=p;legacy.grain.layoutVersion=1;
    assert(packAnalyticGpu(legacy,{0,0,1},true,true,params)&&params.appearance.keys[3]==0u);
    Model model;Material a,b;a.macro=p;b.macro=legacy;
    assert(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    p.grain.layoutVersion=11;assert(!validMaterialProfile(p)&&!analyticSurfaceEnabled(p));
    // Conservative window must include cells beyond the old fixed stencil.
    GrainCandidateWindow window;
    assert(compositeGrainWindow({.98f,.3f},{.65f,0.f},window)&&window.maxU==2);
    // Independent centre-rectangle inclusion check across a range of
    // fractions and positive/negative ray travels. Any cell centre within
    // a conservative half-cell radius of the interval must be enumerated.
    for(int i=0;i<32;++i){
        const float2 frac{analyticRandom(seed,i,0,9),analyticRandom(seed,i,0,10)};
        const float2 start{std::min(frac.x,.9999f),std::min(frac.y,.9999f)};
        const float2 delta{1.3f*(analyticRandom(seed,i,0,11)-.5f),1.3f*(analyticRandom(seed,i,0,12)-.5f)};
        assert(compositeGrainWindow(start,delta,window));
        for(int v=-3;v<=3;++v)for(int u=-3;u<=3;++u){
            const auto site=analyticGrainSite(seed,u,v,2);
            const float x=float(u)+site.jitter.x,y=float(v)+site.jitter.y;
            if(x>=std::min(start.x,start.x+delta.x)-.5f&&x<=std::max(start.x,start.x+delta.x)+.5f&&
               y>=std::min(start.y,start.y+delta.y)-.5f&&y<=std::max(start.y,start.y+delta.y)+.5f)
                assert(u>=window.minU&&u<=window.maxU&&v>=window.minV&&v<=window.maxV);
        }
    }
    std::puts("MACRO varied grain layout CPU PASS");
}

static void testFacetedLayout(){
    MaterialProfile p;p.mode=MaterialMode::Granular;p.grain.seed=0x9a78be31u;
    p.grain.layoutVersion=3;p.grain.minAspect=.35f;
    p.grain.minDiameter=p.grain.maxDiameter=.10f*p.grain.cellMetres;
    p.grain.maxHeight=.4f*p.grain.cellMetres;p.maxDisplacementMetres=.5f*p.grain.cellMetres;
    const auto seed=appearanceSeed(p.grain.seed,0);
    unsigned flat=0,slanted=0,round=0,misses=0;
    for(int v=-4;v<4;++v)for(int u=-4;u<4;++u){
        const auto site=analyticGrainSite(seed,u,v,3);
        const auto prior=analyticGrainSite(seed,u,v,2);
        assert(site.jitter.x==prior.jitter.x&&site.jitter.y==prior.jitter.y&&site.axis.x==prior.axis.x&&site.axis.y==prior.axis.y&&site.heightScale==prior.heightScale);
        AnalyticFacetExit top;
        assert(intersectFacetedUnitSphere({0,0,0},{0,0,1},seed,u,v,top));
        assert(top.facet&&near(top.ray,analyticFacetOffset(seed,u,v,4))&&near(top.gradient.z,1.f));
        AnalyticSample s;s.lattice={float(u)+site.jitter.x,float(v)+site.jitter.y};s.footprintCells=.001f;
        const auto hit=intersectAnalyticGrains(p,s);
        assert(hit.hit&&hit.cellU==u&&hit.cellV==v);
        assert(near(hit.rayCells,.4f*site.heightScale*top.ray,2e-5f)&&near(hit.normal.z,1.f));
        // Independent containment and active-boundary check for oblique
        // and vertical rays, with both sphere and plane exits represented.
        for(int i=0;i<17;++i){
            const float3 q={-.96f+.12f*i,.12f,0},d=i%2?float3{.25f,-.15f,1.f}:float3{0,0,1};
            AnalyticFacetExit exit;
            if(!intersectFacetedUnitSphere(q,d,seed,u,v,exit)){++misses;continue;}
            const auto l=q+d*exit.ray;
            assert(l.z>=0&&dot(l,l)<=1.00002f);
            float maxPlane=-10.f;
            for(uint32_t plane=0;plane<analyticFacetCount;++plane){
                const auto n=analyticFacetNormal(plane);
                const float residual=dot(n,l)-analyticFacetOffset(seed,u,v,plane);
                assert(residual<=2e-5f);
                maxPlane=std::max(maxPlane,residual);
            }
            if(exit.facet){
                assert(std::abs(maxPlane)<=2e-5f&&near(dot(exit.gradient,exit.gradient),1.f));
                if(exit.gradient.z>.99f)++flat;else ++slanted;
            }else{
                assert(near(dot(l,l),1.f,2e-5f));++round;
            }
            // Moving farther along the ray must leave the convex solid.
            const auto beyond=q+d*(exit.ray+.001f);
            bool outside=dot(beyond,beyond)>1.f;
            for(uint32_t plane=0;plane<analyticFacetCount;++plane)
                outside|=dot(analyticFacetNormal(plane),beyond)>analyticFacetOffset(seed,u,v,plane);
            assert(outside);
        }
    }
    assert(flat&&slanted&&round&&misses);
    AnalyticFacetExit reject;
    assert(!intersectFacetedUnitSphere({2,0,0},{0,0,1},seed,0,0,reject));
    assert(!intersectFacetedUnitSphere({0,0,0},{0,0,0},seed,0,0,reject));
    AnalyticGpuParams params;
    assert(packAnalyticGpu(p,{0,0,1},true,true,params)&&params.appearance.keys[3]==3u);
    Model model;Material a,b;a.macro=p;b.macro=p;b.macro.grain.layoutVersion=2;
    assert(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    std::puts("MACRO faceted grain layout CPU PASS");
}

static void testMicroShadows(){
    MaterialProfile p;p.mode=MaterialMode::Granular;p.grain.seed=0x9a78be31u;
    p.grain.minDiameter=p.grain.maxDiameter=.8f*p.grain.cellMetres;
    p.grain.minAspect=1.f;p.grain.maxHeight=.4f*p.grain.cellMetres;
    p.maxDisplacementMetres=.5f*p.grain.cellMetres;
    p.grain.microShadowStrength=.65f;
    const auto seed=appearanceSeed(p.grain.seed,0);
    // Analytic interval entry, upper-half clipping, segment and facet
    // rejection. A ray inside an uncut sphere above every top plane
    // must not be reported as a blocker for layout 3.
    float entry=0;
    assert(microShadowGrainEntry({-2,0,.2f},{1,0,.1f},3.f,seed,0,0,1,entry));
    assert(entry>1.f&&entry<1.2f);
    assert(!microShadowGrainEntry({-2,0,.2f},{1,0,.1f},.5f,seed,0,0,1,entry));
    assert(microShadowGrainEntry({0,0,.97f},{0,0,1},.1f,seed,0,0,2,entry));
    assert(!microShadowGrainEntry({0,0,.97f},{0,0,1},.1f,seed,0,0,3,entry));
    assert(!microShadowGrainEntry({0,0,-2},{0,0,1},.9f,seed,0,0,1,entry));
    assert(!microShadowGrainEntry({0,0,0},{1,0,0},3.f,seed,0,0,1,entry));
    // Known material-space blocker; choose a receiver 0.6 cells to
    // the left of the actual hashed centre and a raking unit light.
    const float3 light{.96f,0,.28f};
    const auto site=analyticGrainSite(seed,-2,3,1);
    AnalyticSample s;s.lattice={-2.f+site.jitter.x-.6f,3.f+site.jitter.y};
    s.footprintCells=.001f;
    MicroShadowReceiver receiver;
    const auto shadow=evaluateStandaloneMicroShadow(p,s,receiver,light);
    assert(shadow.complete&&shadow.candidates>0&&shadow.candidates<=maxMicroShadowCandidates);
    assert(near(shadow.visibility,.35f));
    const auto repeat=evaluateStandaloneMicroShadow(p,s,receiver,light);
    assert(repeat.visibility==shadow.visibility&&repeat.candidates==shadow.candidates);
    auto disabled=p;disabled.grain.microShadowStrength=0;
    const auto off=evaluateStandaloneMicroShadow(disabled,s,receiver,light);
    assert(off.visibility==1.f&&off.candidates==0);
    auto half=p;half.grain.microShadowStrength=.325f;
    assert(near(evaluateStandaloneMicroShadow(half,s,receiver,light).visibility,.675f));
    assert(evaluateStandaloneMicroShadow(p,s,receiver,{0,0,-1}).visibility==1.f);
    assert(evaluateStandaloneMicroShadow(p,s,receiver,{1,0,0}).visibility==1.f);
    const auto anchored=evaluateMicroShadow(p,s,receiver,light,true,1.f,
        [](int32_t,int32_t,float,float,float& z){z=0.f;return true;});
    assert(anchored.complete&&near(anchored.visibility,shadow.visibility));
    unsigned changedShadow=0;
    for(int y=0;y<40;++y)for(int x=0;x<40;++x){
        auto query=s;
        query.lattice={-2.f+x/40.f,3.f+y/40.f};
        auto tiltedVisibility=[&](float tilt){
            return evaluateMicroShadow(p,query,receiver,light,true,1.f,
                [tilt](int32_t,int32_t,float,float,float& z,float3& normal){
                    z=0.f;normal={tilt,0,.8f};return true;
                }).visibility;
        };
        changedShadow+=std::abs(tiltedVisibility(-.6f)-tiltedVisibility(.6f))>.05f;
    }
    assert(changedShadow>16);
    std::printf("MACRO tilted micro-shadow changed %u/1600 receivers\n",changedShadow);
    const auto incomplete=evaluateMicroShadow(p,s,receiver,light,true,1.f,
        [](int32_t,int32_t,float,float,float&){return false;});
    assert(!incomplete.complete&&incomplete.visibility==1.f);
    s.footprintCells=.5f;
    const auto unresolved=evaluateStandaloneMicroShadow(p,s,receiver,light);
    assert(unresolved.visibility==1.f&&unresolved.candidates==0);
    s.footprintCells=.001f;s.lattice={-2.f+site.jitter.x,3.f+site.jitter.y};
    receiver={.4f,true,-2,3};
    assert(evaluateStandaloneMicroShadow(p,s,receiver,light).visibility==1.f);
    // ABI and grouping remain exact, even when colour appearance is off.
    AnalyticGpuParams params;
    assert(packAnalyticGpu(p,{0,0,1},true,true,params)&&params.pigment[2]==.65f&&sizeof(params)==112);
    assert(packAnalyticGpu(disabled,{0,0,1},true,true,params)&&params.pigment[2]==0);
    Model model;Material a,b;a.macro=p;b.macro=disabled;
    assert(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    p.grain.microShadowStrength=1.1f;assert(!validMaterialProfile(p));
    std::puts("MACRO bounded micro-shadow CPU PASS");
}

static void testDenseBed(){
    MaterialProfile p;p.mode=MaterialMode::Granular;p.grain.seed=6968129;
    p.grain.layoutVersion=10;p.grain.cellMetres=.00016f;
    p.grain.minDiameter=.00024f;p.grain.maxDiameter=.00032f;
    p.grain.maxHeight=.00022f;p.grain.minAspect=.78f;
    p.maxDisplacementMetres=.00042f;p.grain.microShadowStrength=.86f;
    assert(validMaterialProfile(p)&&analyticSurfaceEnabled(p));
    AnalyticGpuParams gpu;
    assert(packAnalyticGpu(p,{0,0,1},true,true,gpu)&&gpu.appearance.keys[3]==10);
    unsigned covered=0,grazing=0,shadowed=0;
    for(int y=0;y<64;++y)for(int x=0;x<64;++x){
        AnalyticSample s;s.lattice={(x+.5f)*.25f,(y+.5f)*.25f};
        s.footprintCells=.001f;
        const auto h=intersectAnalyticGrains(p,s);
        if(h.hit){
            ++covered;assert(h.rayCells>0&&h.rayCells*p.grain.cellMetres<=p.grain.maxHeight);
            const auto again=intersectAnalyticGrains(p,s);
            assert(again.hit&&again.cellU==h.cellU&&again.cellV==h.cellV&&again.rayCells==h.rayCells);
            const auto sh=evaluateStandaloneMicroShadow(p,s,{h.rayCells,true,h.cellU,h.cellV},{.96f,0,.28f});
            assert(sh.complete&&sh.candidates<=maxCompositeGrainCandidates&&sh.visibility>=0&&sh.visibility<=1);
            shadowed+=sh.visibility<.999f;
        }
        // A near-horizontal inspection was a total miss in layouts 1..4.
        s.toward={std::sqrt(1.f-.08f*.08f),0,.08f};
        bool complete=true;
        const auto g=intersectAnalyticGrainsAnchored(p,s,false,0,0,
            [](int32_t,int32_t,float,float,float& z){z=0;return true;},complete);
        assert(complete);grazing+=g.hit;
    }
    assert(covered>4000&&grazing>3000&&shadowed>0);
    assert(analyticGrainVisibility(.8f,1.f,1.f,10)>0.f);
    assert(analyticGrainVisibility(.8f,1.f,1.f,4)==0.f);
    std::printf("MACRO dense bed CPU coverage=%u/4096 grazing=%u shadowed=%u\n",covered,grazing,shadowed);
}
static void testFineHeight(){
    MaterialProfile p;p.mode=MaterialMode::NormalHeight;p.heightTex=0;
    p.tileMetresU=.0008f;p.tileMetresV=.0016f;p.maxDisplacementMetres=.00004f;
    p.fineRelief={4,2,.000005f,true};p.grain.seed=812921;
    NormalHeightTile tile;tile.width=tile.height=8;tile.explicitHeight=true;
    tile.heights.assign(64,.00001f);tile.normals.assign(64,{0,0,1});
    auto coarse=p;coarse.fineRelief={};
    unsigned changed=0,sloped=0;
    for(int i=0;i<64;++i){
        ReliefRay ray;ray.u=(i+.5)/64.;ray.v=.37;ray.footprintMetres=1e-7;
        ray.maxRayMetres=.001;
        ReliefRayHit a,b,c;
        assert(intersectContinuousRelief(coarse,tile,ray,a)==ReliefRayStatus::Hit);
        assert(intersectContinuousRelief(p,tile,ray,b)==ReliefRayStatus::Hit);
        assert(b.rayMetres>0&&b.rayMetres<=p.maxDisplacementMetres&&b.visitedCells<=64);
        changed+=std::abs(a.rayMetres-b.rayMetres)>1e-8;
        sloped+=std::abs(b.geometricNormal.x)+std::abs(b.geometricNormal.y)>1e-3;
        ray.u+=1.;assert(intersectContinuousRelief(p,tile,ray,c)==ReliefRayStatus::Hit);
        assert(std::abs(b.rayMetres-c.rayMetres)<1e-9);
        ray.footprintMetres=.000055;
        assert(intersectContinuousRelief(coarse,tile,ray,a)==ReliefRayStatus::Hit);
        assert(intersectContinuousRelief(p,tile,ray,b)==ReliefRayStatus::Hit);
        assert(std::abs(a.rayMetres-b.rayMetres)<1e-10);
    }
    assert(changed>50&&sloped>50);
    std::puts("MACRO procedural sub-texel relief CPU depth, slope, period and far fade PASS");
}
// Enclose the thinnest fibres, tall inclusions and prism caps in the exact
// chart disk used to reject a candidate before sampling either texture.
static void testTiltedGrainBroadPhase(){
    size_t count=0;double worstDisk=0,worstHeight=0;
    for(uint8_t layout:{2,5,7,8,9,10})
    for(float h:{.025f,.15f,.46f,1.6f})
    for(float minor:{.025f,.23f,.46f})
    for(float angle:{0.f,.3f,.9f,1.4f})
    for(int orientation=0;orientation<8;++orientation){
        const float radius=.46f;
        const float azimuth=orientation*.7853981634f;
        const float3 normal={std::sin(angle)*std::cos(azimuth),std::sin(angle)*std::sin(azimuth),std::cos(angle)};
        const GrainSupportFrame frame(normal,radius,h,layout);
        for(int lat=0;lat<=16;++lat)for(int lon=0;lon<128;++lon){
            const float phi=lon*.0490873852f, theta=lat*.0981747704f;
            const float ring=crystalLayout(layout)?1.f:std::cos(theta);
            const float x=radius*ring*std::cos(phi),y=minor*ring*std::sin(phi);
            const float3 local={.6f*x-.8f*y,.8f*x+.6f*y,h*std::sin(theta)};
            auto p=rotateGrainSupport(local,frame.support,1);
            const double disk=std::hypot(p.x,p.y)*frame.horizontal/radius,top=p.z*frame.vertical/h;
            worstDisk=std::max(worstDisk,disk);worstHeight=std::max(worstHeight,top);++count;
            assert(disk*disk<=1.00001&&top<=1.000005);
        }
    }
    std::printf("MACRO tilted envelopes samples=%zu maxRadiusRatio=%.9f maxHeightRatio=%.9f\n",count,worstDisk,worstHeight);
}

int main(){
    testTiltedGrainBroadPhase();
    testDenseBed();
    testFineHeight();
    testVariedLayout();
    testPackedLayout();
    testFibreLayout();
    testPoreLayout();
    testCrystalLayouts();
    testGrazingGrains();
    testGrainPrefilter();
    testFacetedLayout();
    testMicroShadows();
    MaterialProfile p;p.mode=MaterialMode::Granular;p.grain.seed=0x789abcdef1234567ULL;
    p.grain.minDiameter=p.grain.maxDiameter=.8f*p.grain.cellMetres;
    p.grain.minAspect=1;
    p.grain.maxHeight=.4f*p.grain.cellMetres;
    p.maxDisplacementMetres=.5f*p.grain.cellMetres;
    assert(analyticSurfaceEnabled(p)&&!appearanceEnabled(p)&&fusedMacroEnabled(p));
    AnalyticGpuParams params;
    assert(packAnalyticGpu(p,{0,0,1},true,false,params));
    assert(params.appearance.detail[0]==0&&params.appearance.keys[2]==3);
    assert(params.appearance.keys[0]==appearanceSeed(p.grain.seed,0));
    assert(params.grain[3]==p.grain.maxHeight&&params.shape[2]==0&&params.view[3]==1);
    assert(!packAnalyticGpu(p,{0,0,2},false,true,params));
    p.appearance.strength=.6f;
    assert(packAnalyticGpu(p,{0,0,1},false,true,params));
    assert(params.appearance.detail[0]==.6f&&params.shape[2]==1&&params.view[3]==0);
    assert(sizeof(params)==112&&params.pigment[0]==p.appearance.grainMix&&
           params.pigment[1]==p.appearance.grainTint);

    AnalyticSample s;s.lattice=centre(p,-12,7);s.footprintCells=.001f;
    const auto a=intersectAnalyticGrains(p,s);
    assert(a.hit&&a.cellU==-12&&a.cellV==7&&near(a.rayCells,.4f));
    assert(near(a.normal.x,0)&&near(a.normal.y,0)&&near(a.normal.z,1));
    assert(std::abs(a.localMetres.x)<1e-8f&&std::abs(a.localMetres.y)<1e-8f);
    assert(near(a.localFootprintMetres,s.footprintCells*p.grain.cellMetres,1e-9f));
    const auto again=intersectAnalyticGrains(p,s);
    assert(again.rayCells==a.rayCells&&again.cellU==a.cellU&&again.cellV==a.cellV);
    s.footprintCells=.2f;
    const auto faded=intersectAnalyticGrains(p,s);
    assert(faded.hit&&faded.rayCells<a.rayCells&&faded.visibility>0&&faded.visibility<1);
    s.footprintCells=.5f;
    assert(!intersectAnalyticGrains(p,s).hit);
    s.footprintCells=.001f;s.toward={.6f,0,.8f};
    const auto oblique=intersectAnalyticGrains(p,s);
    assert(oblique.hit&&oblique.rayCells>0&&oblique.rayCells*s.toward.z<=.40001f);
    assert(near(dot(oblique.normal,oblique.normal),1));
    s.toward={1,0,0};assert(!intersectAnalyticGrains(p,s).hit);
    s.toward={0,0,1};s.maxRayCells=.1f;
    assert(!intersectAnalyticGrains(p,s).hit);
    s.maxRayCells=1e6f;s.lattice={1048576.f,0};
    assert(!intersectAnalyticGrains(p,s).hit);
    s.lattice=centre(p,0,0);
    auto off=p;off.density=0;assert(!analyticSurfaceEnabled(off)&&!intersectAnalyticGrains(off,s).hit);
    off=p;off.maxDetail=2;assert(!analyticSurfaceEnabled(off));
    off=p;off.grain.maxDiameter=1.5f*p.grain.cellMetres;assert(!analyticSurfaceEnabled(off));
    off=p;off.grain.maxHeight=p.grain.cellMetres;off.maxDisplacementMetres=p.grain.cellMetres;
    assert(!analyticSurfaceEnabled(off));

    // Source-only geometry settings must be included in the existing exact
    // material grouping, even if procedural appearance is disabled.
    Model model;Material m,n;m.macro=p;m.macro.appearance.strength=0;
    n.macro=m.macro;
    assert(equivalentGpuMaterial(model,m,model,n));
    assert(gpuMaterialStateHash(model,m)==gpuMaterialStateHash(model,n));
    n.macro.grain.maxHeight*=.5f;
    assert(!equivalentGpuMaterial(model,m,model,n));
    assert(gpuMaterialStateHash(model,m)!=gpuMaterialStateHash(model,n));
    assert(!equivalentGpuIcbPbrPipelineMaterial(m,m));
    m.macro=p;n.macro=p;n.macro.appearance.grainTint=.9f;
    assert(!equivalentGpuMaterial(model,m,model,n));
    assert(gpuMaterialStateHash(model,m)!=gpuMaterialStateHash(model,n));

    // Stage 12 uses the existing Model image and an independent depth permutation.
    Material relief;
    relief.macro.mode=MaterialMode::NormalHeight;
    relief.macro.heightTex=1;relief.normalTex=0;
    relief.macro.tileMetresU=.04f;relief.macro.tileMetresV=.08f;
    relief.macro.maxDisplacementMetres=.002f;relief.macro.maxDetail=2;
    assert(heightReliefProfileEnabled(relief.macro)&&fusedMacroEnabled(relief.macro));
    assert(!appearanceEnabled(relief.macro)&&!analyticSurfaceEnabled(relief.macro));
    assert(!packAnalyticGpu(relief.macro,{0,0,1},true,true,params));
    assert(packHeightReliefGpu(relief.macro,{0,0,1},true,true,params));
    assert(sizeof(params)==112&&params.grain[3]==.002f&&params.grain[0]==0&&params.pigment[0]==0);
    assert(params.appearance.metric[0]==.04f&&params.appearance.metric[1]==.08f&&params.appearance.keys[2]==2);
    assert(params.shape[2]==1&&params.view[3]==1);
    assert(!packHeightReliefGpu(relief.macro,{0,0,2},false,false,params));
    relief.macro.appearance.strength=.4f;
    assert(packHeightReliefGpu(relief.macro,{0,0,1},false,false,params));
    assert(params.appearance.detail[0]==.4f&&params.view[3]==0&&params.shape[2]==0);
    relief.macro.appearance.strength=0;

    Model reliefModel;reliefModel.images.resize(3);
    auto& normal=reliefModel.images[0];auto& height=reliefModel.images[1];
    normal.width=height.width=32;normal.height=height.height=64;
    normal.tex={101};height.tex={102};
    assert(resolvedHeightReliefTexture(reliefModel,relief)==height.tex);
    normal.width=height.width=2048;normal.height=height.height=2048;
    assert(resolvedHeightReliefTexture(reliefModel,relief)==height.tex);
    normal.width=height.width=2049;
    assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());
    normal.width=height.width=32;normal.height=height.height=64;
    assert(heightReliefTextureSlot==13&&heightReliefTextureSlots==14&&heightReliefMaxCells==64);
    height.repeat=false;assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.repeat=true;
    height.nearest=true;assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.nearest=false;
    height.gpuNormalXY=true;assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.gpuNormalXY=false;
    height.gpuCompressed=true;assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.gpuCompressed=false;
    height.importedLinearRadiance=true;assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.importedLinearRadiance=false;
    height.virtualFallbackMaxDimension=8;assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.virtualFallbackMaxDimension=0;
    height.borrowedTexture=true;assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());
    height.textureLease=std::make_shared<int>(0);assert(resolvedHeightReliefTexture(reliefModel,relief)==height.tex);
    height.borrowedTexture=false;height.textureLease.reset();
    height.height=32;assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.height=64;
    height.tex={};assert(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.tex={102};
    reliefModel.images[2]=height;reliefModel.images[2].tex={103};
    Material otherRelief=relief;otherRelief.macro.heightTex=2;
    assert(!equivalentGpuMaterial(reliefModel,relief,reliefModel,otherRelief));
    assert(gpuMaterialStateHash(reliefModel,relief)!=gpuMaterialStateHash(reliefModel,otherRelief));
    otherRelief=relief;
    assert(equivalentGpuMaterial(reliefModel,relief,reliefModel,otherRelief));
    assert(gpuMaterialStateHash(reliefModel,relief)==gpuMaterialStateHash(reliefModel,otherRelief));
    otherRelief.macro.maxDisplacementMetres*=.5f;
    assert(!equivalentGpuMaterial(reliefModel,relief,reliefModel,otherRelief));
    assert(gpuMaterialStateHash(reliefModel,relief)!=gpuMaterialStateHash(reliefModel,otherRelief));
    assert(!equivalentGpuIcbPbrPipelineMaterial(relief,relief));
    otherRelief=relief;otherRelief.macro.maxDetail=1;
    assert(!heightReliefProfileEnabled(otherRelief.macro)&&!resolvedHeightReliefTexture(reliefModel,otherRelief).valid());

    // Derived normal-only relief must preserve the authored profile and
    // use exactly the same U6 layout; only the encoding flag differs.
    Material derivedRelief=relief;
    derivedRelief.macro.mode=MaterialMode::Normal;
    derivedRelief.macro.heightTex=-1;
    derivedRelief.macroDerivedHeightTex=2;
    assert(heightReliefMaterialEnabled(derivedRelief)&&fusedMacroMaterialEnabled(derivedRelief));
    assert(packHeightReliefGpu(derivedRelief.macro,{0,0,1},true,true,params));
    assert(params.grain[0]==1&&params.grain[3]==.002f&&sizeof(params)==112);
    auto pixels=std::make_shared<const std::vector<uint8_t>>(32*64*4,128);
    normal.sourcePixelGeneration=pixels;
    auto& derivedImage=reliefModel.images[2];
    derivedImage.nearest=true;
    derivedImage.macroNormalRelief=std::make_shared<const MacroNormalReliefSource>(MacroNormalReliefSource{
        normal.sourcePixelGeneration,derivedRelief.normalScale,derivedRelief.macro.tileMetresU,
        derivedRelief.macro.tileMetresV,derivedRelief.macro.maxDisplacementMetres});
    assert(resolvedHeightReliefTexture(reliefModel,derivedRelief).id==103);
    assert(!equivalentGpuMaterial(reliefModel,derivedRelief,reliefModel,relief));
    assert(gpuMaterialStateHash(reliefModel,derivedRelief)!=gpuMaterialStateHash(reliefModel,relief));
    assert(!equivalentGpuIcbPbrPipelineMaterial(derivedRelief,derivedRelief));
    auto legacyNormal=derivedRelief;legacyNormal.macroDerivedHeightTex=-1;
    assert(!fusedMacroMaterialEnabled(legacyNormal));
    assert(!resolvedHeightReliefTexture(reliefModel,legacyNormal).valid());
    Material composite=derivedRelief;composite.macro.mode=MaterialMode::Granular;
    composite.macro.maxDetail=3;
    assert(analyticSurfaceEnabled(composite.macro)&&heightReliefMaterialEnabled(composite));
    assert(resolvedHeightReliefTexture(reliefModel,composite).id==103);
    assert(packCompositeReliefGpu(composite.macro,{0,0,1},true,true,params));
    assert(sizeof(params)==112&&params.grain[0]==composite.macro.grain.cellMetres&&
           params.grain[3]==composite.macro.grain.maxHeight&&params.shape[3]==composite.macro.maxDisplacementMetres);
    assert(!packCompositeReliefGpu(derivedRelief.macro,{0,0,1},true,true,params));
    assert(!equivalentGpuMaterial(reliefModel,composite,reliefModel,derivedRelief));
    auto noSubstrate=composite;noSubstrate.macroDerivedHeightTex=-1;
    assert(!equivalentGpuMaterial(reliefModel,composite,reliefModel,noSubstrate));
    assert(gpuMaterialStateHash(reliefModel,composite)!=gpuMaterialStateHash(reliefModel,noSubstrate));
    assert(!resolvedHeightReliefTexture(reliefModel,noSubstrate).valid());
    composite.macro.maxDetail=2;
    assert(!analyticSurfaceEnabled(composite.macro)&&heightReliefMaterialEnabled(composite));
    assert(packHeightReliefGpu(composite.macro,{0,0,1},true,true,params)&&params.grain[0]==1);
    derivedRelief.normalScale=.5f;
    assert(!resolvedHeightReliefTexture(reliefModel,derivedRelief).valid());

    const std::string original=shaders::kModelFS,originalMsl=shaders::kModelMSL;
    std::string fs=original,msl=originalMsl;
    assert(injectAnalyticShaders(fs,msl));
    assert(fs.find("gl_FragDepth = gl_FragCoord.z;")!=std::string::npos);
    assert(fs.find("gl_FragDepth = macroHit.depth;")!=std::string::npos);
    assert(fs.find("macroRotateNormal(n,macroSiteShadingNormal(shadowNormal,v_tan,macroHit.supportTangent),macroHit.normal)")!=std::string::npos);
    assert(fs.find("vec2 opticalUv = macroHit.uv;")!=std::string::npos);
    assert(fs.find("dynLight(macroHit.position")!=std::string::npos);
    assert(fs.find("vec4 macro_pigment;")!=std::string::npos);
    assert(fs.find("base.rgb = macroGrainAlbedo(base.rgb,macroHit,")!=std::string::npos);
    assert(msl.find("base.rgb = macroGrainAlbedo(base.rgb,macroHit,")!=std::string::npos);
    assert(fs.find("vec2 macroUvDx=dFdx(v_uv),macroUvDy=dFdy(v_uv);")!=std::string::npos);
    assert(msl.find("float2 macroUvDx=dfdx(in.uv),macroUvDy=dfdy(in.uv);")!=std::string::npos);
    assert(fs.find("dFdx(macroHit.uv)")==std::string::npos&&fs.find("dFdy(macroHit.uv)")==std::string::npos);
    assert(msl.find("dfdx(macroHit.uv)")==std::string::npos&&msl.find("dfdy(macroHit.uv)")==std::string::npos);
    assert(fs.find("textureGrad(tex1, opticalUv, macroColorDx, macroColorDy)")!=std::string::npos);
    assert(msl.find("tex1.sample(s1, opticalUv, gradient2d(macroColorDx,macroColorDy))")!=std::string::npos);
    assert(fs.find("dx = macroMapDx, dy = macroMapDy")!=std::string::npos);
    assert(msl.find("dx = macroMapDx, dy = macroMapDy")!=std::string::npos);
    assert(fs.find("macroGrainAlbedo(base.rgb,macroHit,macroMapDx,macroMapDy,")!=std::string::npos);
    assert(msl.find("macroGrainAlbedo(base.rgb,macroHit,macroMapDx,macroMapDy,")!=std::string::npos);
    for(const auto* source:{&fs,&msl}){
        assert(source->find("macroMicrofacetField(macroHit.uv,macroMapDx,macroMapDy,")!=std::string::npos);
        assert(source->find("macroOpticsField(macroHit.uv,macroMapDx,macroMapDy,")!=std::string::npos);
        assert(source->find("macroCoatingWeight(macroCoatingUv,macroFacetUvDx,macroFacetUvDy,")!=std::string::npos);
        assert(source->find("keys.w&=255u;")!=std::string::npos);
        assert(source->find("macroMicrofacetDirect(D,vis,rough,macroFacet.y")!=std::string::npos);
        assert(source->find("macroFacetPosDx,macroFacetPosDy,macroFacetUvDx,macroFacetUvDy,")!=std::string::npos);
    }
    assert(fs.find("macroFacetPosDx=dFdx(v_wpos)")<fs.find("MacroRayHit macroHit = macroTraceGrains("));
    assert(fs.find("macroCoatingUv=v_uv")<fs.find("MacroRayHit macroHit = macroTraceGrains("));
    assert(msl.find("macroCoatingUv=in.uv")<msl.find("MacroRayHit macroHit = macroTraceGrains("));
    assert(msl.find("macroFacetPosDx=dfdx(in.wpos)")<msl.find("MacroRayHit macroHit = macroTraceGrains("));
    assert(msl.find("float4 grain,shape,view,pigment;")!=std::string::npos);
    assert(msl.find("fragment MacroAnalyticOut fs_main(")!=std::string::npos);
    assert(msl.find("[[depth(any)]]")!=std::string::npos);
    assert(msl.find("macroOut.depth = macroDepth")!=std::string::npos);
    assert(msl.find("float macroDepth = in.pos.z;")!=std::string::npos);
    assert(msl.find("macroHit.uv2")==std::string::npos&&fs.find("macroHit.uv2")==std::string::npos);
    std::string heightFs=original,heightMsl=originalMsl;
    assert(injectHeightReliefShaders(heightFs,heightMsl));
    assert(heightFs.find("MacroRayHit macroHit = macroTraceHeight(")!=std::string::npos);
    assert(heightMsl.find("MacroRayHit macroHit = macroTraceHeight(")!=std::string::npos);
    assert(heightFs.find("MacroRayHit macroHit = macroTraceGrains(")==std::string::npos);
    assert(heightMsl.find("MacroRayHit macroHit = macroTraceGrains(")==std::string::npos);
    assert(heightFs.find("texelFetch(heightTex,p,0)")!=std::string::npos);
    assert(heightFs.find("sampleRG*255.0+0.5")!=std::string::npos);
    assert(heightMsl.find("sampleRG*255.0f+0.5f")!=std::string::npos);
    assert(heightFs.find("bytes.x*256.0+bytes.y-32768.0")!=std::string::npos);
    assert(heightMsl.find("bytes.x*256.0f+bytes.y-32768.0f")!=std::string::npos);
    assert(heightFs.find("macroFineHeight(heightTex,cell,size,sub,bound,relief.x,fineAmp,fineSeed)")!=std::string::npos);
    assert(heightMsl.find("macroFineHeight(heightTex,cell,size,sub,bound,relief.x,fineAmp,fineSeed)")!=std::string::npos);
    assert(heightMsl.find("heightTex.read(uint2(p),0)")!=std::string::npos);
    assert(heightFs.find("if(!complete){result.traceComplete=false;return result;}")!=std::string::npos);
    assert(heightMsl.find("if(!complete){result.traceComplete=false;return result;}")!=std::string::npos);
    assert(heightFs.find("for(int i=0;i<64;++i)")!=std::string::npos);
    assert(heightMsl.find("for(int i=0;i<64;++i)")!=std::string::npos);
    assert(heightFs.find("gl_FragDepth = macroHit.depth;")!=std::string::npos);
    assert(heightMsl.find("macroOut.depth = macroDepth")!=std::string::npos);
    assert(heightFs.find("if(macroHit.hit) n=macroRotateNormal")==std::string::npos);
    assert(heightMsl.find("if(macroHit.hit) n=macroRotateNormal")==std::string::npos);
    assert(heightFs.find("base.rgb = macroRefineAlbedo(base.rgb,macroHit.uv,macroMapDx,macroMapDy,")!=std::string::npos);
    assert(heightMsl.find("base.rgb = macroRefineAlbedo(base.rgb,macroHit.uv,macroMapDx,macroMapDy,")!=std::string::npos);
    auto heightCopy=heightFs,heightMetalCopy=heightMsl;
    assert(!injectHeightReliefShaders(heightCopy,heightMetalCopy)&&heightCopy==heightFs&&heightMetalCopy==heightMsl);
    std::string badHeight=original,badHeightMetal="invalid";
    assert(!injectHeightReliefShaders(badHeight,badHeightMetal)&&badHeight==original&&badHeightMetal=="invalid");

    std::string compositeFs=original,compositeMsl=originalMsl;
    assert(injectCompositeReliefShaders(compositeFs,compositeMsl));
    for(const auto* source:{&compositeFs,&compositeMsl}){
        assert(source->find("#define AIVERSE_MACRO_COMPOSITE 1")!=std::string::npos);
        assert(source->find("MacroRayHit macroHit = macroTraceComposite(")!=std::string::npos);
        assert(source->find("if(!substrate.traceComplete)return substrate;")!=std::string::npos);
        assert(source->find("if(span.x*span.y>64)return result;")!=std::string::npos);
        assert(source->find("float best=result.rayMetres/grain.x;")!=std::string::npos);
        assert(source->find("h=min(h,total-z);")!=std::string::npos);
        assert(source->find("bool varied=keys.w>=2u;")!=std::string::npos);
        assert(source->find("macroFacetedExit(q,d,keys.x,c,localT,gradient,chord)")!=std::string::npos);
        assert(source->find("macroGrainRadii(keys.x,c,keys.w,grain,shape)")!=std::string::npos);
        assert(source->find("if(keys.w>=4u&&keys.w<10u)jitter=macroPackedJitter(keys.x,c,grainRadii,axis);")!=std::string::npos);
        assert(source->find("if(keys.w==5u)axis=")!=std::string::npos);
        assert(source->find("else if(keys.w==6u)axis=")!=std::string::npos);
        assert(source->find("if(keys.w==3u||keys.w==4u||keys.w==10u){")!=std::string::npos);
        assert(source->find("float transverse=grain.z*")!=std::string::npos);
        assert(source->find("macroViewAngleFade(dir.z)")!=std::string::npos);
        assert(source->find("macroBoundedHeightFade")!=std::string::npos);
        assert(source->find("abs(shape.w),pitchInv,grain.x,keys.w==10u&&shape.w<0.0")!=std::string::npos);
        assert(source->find("shape,view,grain.x,(keys.w&255u)==10u&&shape.w<0.0,keys.x,heightTex)")!=std::string::npos);
        assert(source->find("macroGrainVisibility(visibleRadius,fp,dir.z,keys.w,shape.w<0.0)")!=std::string::npos);
        assert(source->find("macroPoreExit(q,d,localT,gradient,chord)")!=std::string::npos);
        assert(source->find("macroCrystalHit(keys.w,q,d,")!=std::string::npos);
        assert(source->find(source==&compositeFs?"macroCrystalHit(grainLayout,q,d,":"macroCrystalHit(layout,q,d,")!=std::string::npos);
        assert(source->find("macroClipCrystalArm")!=std::string::npos);
        assert(source->find("macroPoreSolidInterval(q,d,lo,hi,false,inner)")!=std::string::npos);
        assert(source->find("macroGrainEdgeWeight(chord,visibleRadius,fp)")!=std::string::npos);
        assert(source->find("occlusion=max(occlusion,weight)")!=std::string::npos);
        assert(source->find("macroMicroShadowEntry")!=std::string::npos);
        assert(source->find("if(span.x*span.y>(keys.w==10u?64:32))")!=std::string::npos);
        assert(source->find("if(grainHit&&c.x==ownCell.x&&c.y==ownCell.y)continue;")!=std::string::npos);
        assert(source->find("sh *= macroHit.sunVisibility;")!=std::string::npos);
        assert(source->find("plane<5u")!=std::string::npos);
        assert(source->find("if(lo>hi)return false;")!=std::string::npos);
        assert(source->find("if(swept){")!=std::string::npos);
        assert(source->find("macroRandom(keys.x,c,6u)")!=std::string::npos);
        assert(source->find("dot(local.xy,axis),dot(local.xy,perp)")!=std::string::npos);
        assert(source->find("float t=originRay+localT;")!=std::string::npos);
        assert(source->find("if(macroHit.grainHit) n=macroRotateNormal")!=std::string::npos);
        assert(source->find("if(macroHit.hit) n=macroRotateNormal")==std::string::npos);
        assert(source->find("if(!hit.grainHit||detail.x")!=std::string::npos);
    }
    auto compositeCopy=compositeFs,compositeMetalCopy=compositeMsl;
    assert(!injectCompositeReliefShaders(compositeCopy,compositeMetalCopy)&&
           compositeCopy==compositeFs&&compositeMetalCopy==compositeMsl);
    std::string badCombined=original,badCombinedMetal="invalid";
    assert(!injectCompositeReliefShaders(badCombined,badCombinedMetal)&&badCombined==original&&badCombinedMetal=="invalid");

    for(uint8_t mode:{2u,3u,4u}){
        auto g=original,m=originalMsl;
        assert(injectCheckedMacroModelReceiverShaders(g,m,mode));
        const auto* expected=mode==2?"MacroRayHit macroHit = macroTraceGrains(":
            mode==3?"MacroRayHit macroHit = macroTraceHeight(":"MacroRayHit macroHit = macroTraceComposite(";
        for(const auto* src:{&g,&m}){
            const auto hit=src->find(expected),receiver=src->find("#if defined(LUMAWEAVE_SURFACE)");
            const auto rough=src->find("rough = sqrt(sqrt(clamp(a2,");
            const auto material=src->find("#if defined(LUMAWEAVE_MATERIAL)");
            assert(hit!=std::string::npos&&rough!=std::string::npos&&receiver!=std::string::npos&&
                   material!=std::string::npos&&hit<rough&&rough<receiver&&receiver<material);
        }
        assert(g.find("gl_FragDepth = macroHit.depth;")<g.find("#if defined(LUMAWEAVE_SURFACE)"));
        assert(m.find("macroDepth = macroHit.depth;")<m.find("#if defined(LUMAWEAVE_SURFACE)"));
        const auto surface=m.find("#if defined(LUMAWEAVE_SURFACE)");
        const auto material=m.find("#if defined(LUMAWEAVE_MATERIAL)");
        assert(m.find("macroOut.depth = macroDepth",surface)<material&&
            m.find("macroOut.depth = macroDepth",material)!=std::string::npos);
        auto unchangedG=g,unchangedM=m;
        assert(!injectCheckedMacroModelReceiverShaders(g,m,mode)&&g==unchangedG&&m==unchangedM);
    }
    std::string badReceiver=original,badReceiverMetal="invalid";
    assert(!injectCheckedMacroModelReceiverShaders(badReceiver,badReceiverMetal,3)&&
        badReceiver==original&&badReceiverMetal=="invalid");
    std::string invalidMode=original,invalidModeMetal=originalMsl;
    assert(!injectCheckedMacroModelReceiverShaders(invalidMode,invalidModeMetal,1)&&
        invalidMode==original&&invalidModeMetal==originalMsl);

    auto duplicate=fs,duplicateMsl=msl;
    assert(!injectAnalyticShaders(duplicate,duplicateMsl)&&duplicate==fs&&duplicateMsl==msl);
    std::string bad=original,badMsl="invalid";
    assert(!injectAnalyticShaders(bad,badMsl)&&bad==original&&badMsl=="invalid");

#if defined(AIVERSE_MACRO_GLSLANG)
    glslang::InitializeProcess();
    for(int q:{1,2})for(int inst:{1,8})for(bool hdr:{false,true}){
        const std::string defs="#define AIVERSE_INST "+std::to_string(inst)+
            "\n#define AIVERSE_Q "+std::to_string(q)+"\n#define NORMALMAP 1\n";
        std::string fragment=defs+original,metal=defs+originalMsl;
        assert(injectAnalyticShaders(fragment,metal));
        assert(compileFragment("#version 300 es\nprecision highp float;\nprecision highp int;\n"+
                               gfx::colorShaderPrefix(hdr,false)+fragment,300,EEsProfile));
        assert(compileFragment("#version 330 core\n"+gfx::colorShaderPrefix(hdr,false)+fragment,330,ECoreProfile));
        gfx::vk::SpirvProgram spv;
        const bool ok=gfx::vk::compileProgram(defs+shaders::kModelVS,fragment,hdr,spv);
        if(!ok)std::fprintf(stderr,"%s\n",spv.error.c_str());
        assert(ok);
        fragment=defs+original;metal=defs+originalMsl;
        assert(injectHeightReliefShaders(fragment,metal));
        assert(compileFragment("#version 300 es\nprecision highp float;\nprecision highp int;\n"+
                               gfx::colorShaderPrefix(hdr,false)+fragment,300,EEsProfile));
        assert(compileFragment("#version 330 core\n"+gfx::colorShaderPrefix(hdr,false)+fragment,330,ECoreProfile));
        gfx::vk::SpirvProgram heightSpv;
        const bool heightOk=gfx::vk::compileProgram(defs+shaders::kModelVS,fragment,hdr,heightSpv);
        if(!heightOk)std::fprintf(stderr,"%s\n",heightSpv.error.c_str());
        assert(heightOk);
        fragment=defs+original;metal=defs+originalMsl;
        assert(injectCompositeReliefShaders(fragment,metal));
        assert(compileFragment("#version 300 es\nprecision highp float;\nprecision highp int;\n"+
                               gfx::colorShaderPrefix(hdr,false)+fragment,300,EEsProfile));
        assert(compileFragment("#version 330 core\n"+gfx::colorShaderPrefix(hdr,false)+fragment,330,ECoreProfile));
        gfx::vk::SpirvProgram compositeSpv;
        const bool compositeOk=gfx::vk::compileProgram(defs+shaders::kModelVS,fragment,hdr,compositeSpv);
        if(!compositeOk)std::fprintf(stderr,"%s\n",compositeSpv.error.c_str());
        assert(compositeOk);
    }
    // The real Vulkan shader compiler links each displaced receiver
    // vertex/fragment permutation with the native HDR material ABI.
    for(int q:{1,2})for(uint8_t mode:{2u,3u,4u})for(bool surface:{false,true}){
        const std::string defs="#define AIVERSE_INST 1\n#define NORMALMAP 1\n#define AIVERSE_Q "+
            std::to_string(q)+"\n"+(surface?"#define LUMAWEAVE_SURFACE 1\n":"#define LUMAWEAVE_MATERIAL 1\n");
        auto fragment=defs+original,metal=defs+originalMsl;
        assert(injectCheckedMacroModelReceiverShaders(fragment,metal,mode));
        gfx::vk::SpirvProgram receiver;
        const bool ok=gfx::vk::compileProgram(defs+shaders::kModelVS,fragment,true,receiver);
        if(!ok)std::fprintf(stderr,"%s\n",receiver.error.c_str());
        assert(ok);
    }
    glslang::FinalizeProcess();
    std::puts("MACRO analytic and displaced receiver GLSL compile fixtures completed");
#else
    std::puts("MACRO analytic CPU/source checks only; no GLSL compiler linked");
#endif
    return 0;
}
