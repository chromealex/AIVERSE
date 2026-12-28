#include "ModelVariants.h"
#include "engine/render/MacroReliefRay.h"
#include "engine/render/MacroMicroShadow.h"
#include "engine/render/GpuMaterialState.h"
#include "../AlwaysCheck.h"
#include <cmath>
#include <cstdio>
#include <limits>
#include <string>

using namespace nemi;
using namespace nemi::render;
using namespace nemi::render::macro;

static bool near(float a,float b,float e=1e-5f){return std::abs(a-b)<=e;}
static float2 centre(const MaterialProfile& p,int32_t u,int32_t v){
    const auto seed=appearanceSeed(p.grain.seed,0);
    return {float(u)+.35f+.3f*analyticRandom(seed,u,v,1),
            float(v)+.35f+.3f*analyticRandom(seed,u,v,2)};
}


static void testGrainPrefilter(){
    // A wide but thin grain must disappear before a round grain of the
    // same major diameter. Fully resolved geometry and colour remain.
    NEMI_TEST_CHECK(analyticGrainVisibility(.04f,.05f,1.f)==0.f);
    NEMI_TEST_CHECK(analyticGrainVisibility(.2f,.09f,.2f,2,true)==0.f);
    NEMI_TEST_CHECK(analyticGrainVisibility(.2f,.09f,.24f,2,true)>.45f);
    NEMI_TEST_CHECK(analyticGrainVisibility(.2f,.09f,.28f,2,true)==1.f);
    NEMI_TEST_CHECK(analyticGrainVisibility(.2f,.09f,.28f,2,false)<.1f);
    NEMI_TEST_CHECK(analyticGrainVisibility(.01f,.09f,.28f,2,true)==0.f);
    NEMI_TEST_CHECK(analyticGrainVisibility(.4f,.05f,1.f)==1.f);
    NEMI_TEST_CHECK(near(analyticGrainVisibility(.125f,.05f,1.f),.5f));
    float prev=1.f;
    for(int i=1;i<=200;++i){
        const float w=analyticGrainVisibility(.15f,.001f*i,1.f);
        NEMI_TEST_CHECK(w<=prev+1e-6f&&w>=0.f);prev=w;
    }
    NEMI_TEST_CHECK(prev==0.f);
    NEMI_TEST_CHECK(analyticGrainEdgeWeight(0.f,.2f,.02f)==0.f);
    NEMI_TEST_CHECK(analyticGrainEdgeWeight(1.f,.2f,.02f)==1.f);
    float edgePrev=0.f;
    for(int i=0;i<=100;++i){
        const float w=analyticGrainEdgeWeight(.01f*i,.2f,.02f);
        NEMI_TEST_CHECK(w>=edgePrev&&w<=1.f);edgePrev=w;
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
        NEMI_TEST_CHECK(hit.hit&&hit.cellU==u&&hit.cellV==v);
        s.footprintCells=g.minorRadius*1.1f;
        NEMI_TEST_CHECK(analyticGrainVisibility(g.minorRadius,s.footprintCells,1.f)==0.f);
        NEMI_TEST_CHECK(!intersectAnalyticGrains(p,s).hit);
        s.footprintCells=.001f;
        const auto again=intersectAnalyticGrains(p,s);
        NEMI_TEST_CHECK(again.hit&&again.rayCells==hit.rayCells&&again.visibility==hit.visibility);
        exercised=true;
    }
    NEMI_TEST_CHECK(exercised);
    // A light ray tangent to the normalized ellipsoid has no blocker;
    // a short interval fades smoothly instead of turning full black.
    float entry=0.f,chord=0.f;
    NEMI_TEST_CHECK(microShadowGrainEntry({-1.f,0.f,.2f},{1.f,0.f,.1f},3.f,seed,0,0,1,entry,&chord));
    NEMI_TEST_CHECK(chord>0.f);
    NEMI_TEST_CHECK(analyticGrainEdgeWeight(chord,.2f,.02f)==1.f);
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
        NEMI_TEST_CHECK(fade>=prior-1e-7f&&fade>=0.f&&fade<=1.f);prior=fade;
    }
    NEMI_TEST_CHECK(reliefViewAngleFade(.2f)==0.f&&reliefViewAngleFade(.6f)==1.f);
    NEMI_TEST_CHECK(near(reliefViewAngleFade(.4f),.5f));
    for(uint8_t layout:{uint8_t(1),uint8_t(2),uint8_t(3),uint8_t(4)}){
        p.grain.layoutVersion=layout;
        const auto g=analyticMaterialGrain(p.grain,seed,-3,2);
        AnalyticSample s;s.footprintCells=.001f;
        s.toward={std::sqrt(1.f-.42f*.42f),0,.42f};
        const float top=layout>=3?analyticFacetOffset(seed,-3,2,4):1.f;
        const float height=.1f*g.site.heightScale*top*reliefViewAngleFade(s.toward.z);
        s.lattice={-3.f+g.site.jitter.x-s.toward.x*height/s.toward.z,2.f+g.site.jitter.y};
        const auto hit=intersectAnalyticGrains(p,s);
        NEMI_TEST_CHECK(hit.hit&&hit.cellU==-3&&hit.cellV==2&&near(hit.rayCells*s.toward.z,height,1e-5f));
        NEMI_TEST_CHECK(near(hit.visibility,reliefViewAngleFade(s.toward.z)));
        const auto lit=evaluateStandaloneMicroShadow(p,s,{hit.rayCells,true,hit.cellU,hit.cellV},{.96f,0,.28f});
        NEMI_TEST_CHECK(lit.complete&&lit.candidates<=maxMicroShadowCandidates&&lit.visibility>=0.f&&lit.visibility<=1.f);
        s.toward={std::sqrt(.96f),0,.2f};
        NEMI_TEST_CHECK(!intersectAnalyticGrains(p,s).hit);
        const auto horizon=evaluateStandaloneMicroShadow(p,s,{0,false,0,0},{.96f,0,.28f});
        NEMI_TEST_CHECK(horizon.visibility==1.f&&horizon.candidates==0);
    }
    std::puts("MACRO bounded grazing grain view fade CPU PASS");
}

static void testPackedLayout(){
    MaterialProfile p;p.mode=MaterialMode::Granular;p.grain.seed=0x9a78be31u;
    p.grain.layoutVersion=4;p.grain.minAspect=.4f;
    p.grain.minDiameter=.25f*p.grain.cellMetres;p.grain.maxDiameter=.98f*p.grain.cellMetres;
    p.grain.maxHeight=.4f*p.grain.cellMetres;p.maxDisplacementMetres=.5f*p.grain.cellMetres;
    NEMI_TEST_CHECK(validMaterialProfile(p)&&analyticSurfaceEnabled(p));
    auto legacy=p;legacy.grain.layoutVersion=3;
    const auto seed=appearanceSeed(p.grain.seed,0);
    double packedArea=0.,legacyArea=0.;
    for(int v=-16;v<16;++v)for(int u=-16;u<16;++u){
        const auto g=analyticMaterialGrain(p.grain,seed,u,v);
        const auto r=analyticMaterialGrain(p.grain,seed,u,v);
        const auto old=analyticMaterialGrain(legacy.grain,seed,u,v);
        NEMI_TEST_CHECK(g.radius==r.radius&&g.minorRadius==r.minorRadius&&
               g.site.jitter.x==r.site.jitter.x&&g.site.jitter.y==r.site.jitter.y);
        NEMI_TEST_CHECK(g.radius>=old.radius-1e-6f&&g.radius<=.5f&&g.minorRadius<=g.radius);
        const float ax=g.site.axis.x,ay=g.site.axis.y;
        const float ex=std::sqrt(g.radius*g.radius*ax*ax+g.minorRadius*g.minorRadius*ay*ay);
        const float ey=std::sqrt(g.radius*g.radius*ay*ay+g.minorRadius*g.minorRadius*ax*ax);
        NEMI_TEST_CHECK(g.site.jitter.x-ex>=-1e-6f&&g.site.jitter.x+ex<=1.f+1e-6f);
        NEMI_TEST_CHECK(g.site.jitter.y-ey>=-1e-6f&&g.site.jitter.y+ey<=1.f+1e-6f);
        packedArea+=double(g.radius)*g.minorRadius;legacyArea+=double(old.radius)*old.minorRadius;
        AnalyticSample s;s.lattice={float(u)+g.site.jitter.x,float(v)+g.site.jitter.y};s.footprintCells=.001f;
        const auto hit=intersectAnalyticGrains(p,s);
        NEMI_TEST_CHECK(hit.hit&&hit.cellU==u&&hit.cellV==v&&hit.rayCells>0.f&&hit.rayCells<=.4f);
        auto shaded=p;shaded.grain.microShadowStrength=1.f;
        const auto lit=evaluateStandaloneMicroShadow(shaded,s,{hit.rayCells,true,u,v},{.96f,0.f,.28f});
        NEMI_TEST_CHECK(lit.complete&&lit.candidates<=maxMicroShadowCandidates&&lit.visibility>=0.f&&lit.visibility<=1.f);
    }
    NEMI_TEST_CHECK(packedArea>legacyArea*1.1);
    AnalyticGpuParams params;
    NEMI_TEST_CHECK(packAnalyticGpu(p,{0,0,1},true,true,params)&&params.appearance.keys[3]==4u);
    Model model;Material x,y;x.macro=p;y.macro=legacy;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,x,model,y)&&gpuMaterialStateHash(model,x)!=gpuMaterialStateHash(model,y));
    p.grain.maxDiameter=1.01f*p.grain.cellMetres;
    NEMI_TEST_CHECK(!validMaterialProfile(p)&&!analyticSurfaceEnabled(p));
    std::puts("MACRO cell-contained packed grain layout CPU PASS");
}

static void testCrystalLayouts(){
    CrystalInterval hit;
    const auto variation=crystalVariation(.5f,.5f);
    NEMI_TEST_CHECK(crystalMaxPieces==19);
    NEMI_TEST_CHECK(intersectCrystalShape(8,{0,0,0},{0,0,1},0.f,2.f,variation,true,hit));
    NEMI_TEST_CHECK(hit.lo==0.f&&hit.hi==1.f&&hit.exitNormal.z==1.f);
    NEMI_TEST_CHECK(intersectCrystalShape(8,{-2,0,.5f},{1,0,0},0.f,4.f,variation,true,hit));
    NEMI_TEST_CHECK(near(hit.lo,1.2f)&&near(hit.hi,2.8f)&&hit.exitNormal.x==1.f);
    NEMI_TEST_CHECK(intersectCrystalShape(8,{0,0,2},{0,0,-1},0.f,4.f,variation,true,hit));
    NEMI_TEST_CHECK(near(hit.lo,1.f)&&near(hit.hi,2.f)&&hit.exitNormal.z==-1.f);
    NEMI_TEST_CHECK(!intersectCrystalShape(8,{.9f,0,0},{0,0,1},0.f,2.f,variation,true,hit));
    NEMI_TEST_CHECK(intersectCrystalShape(9,{0,0,0},{0,0,1},0.f,2.f,variation,true,hit)&&hit.hi==1.f);
    NEMI_TEST_CHECK(!intersectCrystalShape(9,{.87f,0,0},{0,0,1},0.f,2.f,crystalVariation(0,0),true,hit));
    NEMI_TEST_CHECK(intersectCrystalShape(9,{.87f,0,0},{0,0,1},0.f,2.f,crystalVariation(1,1),true,hit));
    for(unsigned i=0;i<6;++i){
        const auto axis=crystalAxis(i),branch=crystalAxis(i+1u);
        const auto rotate=[&](float x,float y){return float3{axis.x*x-axis.y*y,axis.y*x+axis.x*y,0};};
        NEMI_TEST_CHECK(intersectCrystalShape(9,rotate(.75f,0),{0,0,1},0.f,2.f,variation,true,hit));
        NEMI_TEST_CHECK(intersectCrystalShape(9,{.4f*axis.x+.22f*branch.x,.4f*axis.y+.22f*branch.y,0},
            {0,0,1},0.f,2.f,variation,true,hit)); // real side branch
        NEMI_TEST_CHECK(!intersectCrystalShape(9,rotate(.64951905f,.375f),{0,0,1},0.f,2.f,variation,true,hit));
    }
    // A broad phase hit alone is not enough; the open gap is transparent
    // to both ray directions. First/last can choose different solid pieces.
    NEMI_TEST_CHECK(!intersectCrystalShape(9,{.64951905f,.375f,-1},{0,0,1},0.f,4.f,variation,false,hit));
    CrystalInterval first,last;
    NEMI_TEST_CHECK(intersectCrystalShape(9,{-2,0,.5f},{1,0,0},0.f,4.f,variation,false,first));
    NEMI_TEST_CHECK(intersectCrystalShape(9,{-2,0,.5f},{1,0,0},0.f,4.f,variation,true,last));
    NEMI_TEST_CHECK(near(first.lo,2.f-variation.armLength)&&near(last.hi,2.f+variation.armLength));
    NEMI_TEST_CHECK(!intersectCrystalShape(9,{0,0,0},{0,0,0},0.f,2.f,variation,true,hit));
    for(uint8_t layout:{uint8_t(8),uint8_t(9)}){
        auto p=microstructurePreset(layout==8?MicrostructurePreset::IceCrystals:MicrostructurePreset::Snowflakes);
        p.grain.seed=0x9a78be31u;p.density=1.f;
        p.grain.minDiameter=p.grain.maxDiameter=.9f*p.grain.cellMetres;
        p.grain.maxHeight=.2f*p.grain.cellMetres;p.maxDisplacementMetres=.5f*p.grain.cellMetres;
        NEMI_TEST_CHECK(analyticSurfaceEnabled(p)&&crystalLayout(layout));
        const auto seed=appearanceSeed(p.grain.seed,0);
        const auto g=analyticMaterialGrain(p.grain,seed,0,0);
        NEMI_TEST_CHECK(g.radius==g.minorRadius);
        AnalyticSample s;s.lattice=g.site.jitter;s.footprintCells=.0001f;
        const auto actual=intersectAnalyticGrains(p,s);
        NEMI_TEST_CHECK(actual.hit&&actual.cellU==0&&actual.cellV==0&&near(actual.rayCells,.2f*g.site.heightScale)&&actual.normal.z>.999f);
        const auto repeat=intersectAnalyticGrains(p,s);
        NEMI_TEST_CHECK(repeat.hit&&repeat.rayCells==actual.rayCells);
        bool complete=false;
        const auto anchored=intersectAnalyticGrainsAnchored(p,s,true,0.f,1.f,
            [](int32_t,int32_t,float,float,float& z){z=.05f;return true;},complete);
        NEMI_TEST_CHECK(complete&&anchored.hit&&near(anchored.rayCells,actual.rayCells+.05f));
        float entry=0.f,chord=0.f;
        NEMI_TEST_CHECK(microShadowGrainEntry({0,0,0},{0,0,1},1.1f,seed,0,0,layout,entry,&chord)&&chord>0.f);
        if(layout==9){
            NEMI_TEST_CHECK(!microShadowGrainEntry({.64951905f,.375f,0},{0,0,1},1.1f,seed,0,0,layout,entry,&chord));
            s.footprintCells=.1f;NEMI_TEST_CHECK(!intersectAnalyticGrains(p,s).hit);
        }
        AnalyticGpuParams params;
        NEMI_TEST_CHECK(packAnalyticGpu(p,{0,0,1},true,true,params)&&params.appearance.keys[3]==layout);
    }
    std::puts("MACRO hexagonal crystal and sixfold branched snowflake CPU PASS");
}

static void testPoreLayout(){
    AnalyticFacetExit exit;
    // A forward world-space view can descend in the tilted pore frame.
    NEMI_TEST_CHECK(intersectPoreUnitSphere({.7f,0,.2f},{1,0,-.05f},exit));
    NEMI_TEST_CHECK(exit.ray>0.f);
    NEMI_TEST_CHECK(!intersectPoreUnitSphere({0,0,0},{0,0,1},exit));
    NEMI_TEST_CHECK(intersectPoreUnitSphere({.7f,0,0},{0,0,1},exit));
    NEMI_TEST_CHECK(near(exit.ray,std::sqrt(.51f))&&exit.gradient.z>0.f);
    NEMI_TEST_CHECK(intersectPoreUnitSphere({.7f,0,0},{-.5f,0,1},exit));
    NEMI_TEST_CHECK(near(exit.ray,.5f)&&near(exit.gradient.x,-poreRadiusRatio)&&exit.gradient.z==0.f);
    NEMI_TEST_CHECK(exit.chord>0.f);
    float lo=0.f,hi=1.f;bool inner=false;
    NEMI_TEST_CHECK(poreSolidInterval({-1,0,0},{2,0,.1f},lo,hi,true,inner)&&!inner&&near(lo,.725f)&&hi==1.f);
    lo=0.f;hi=1.f;
    NEMI_TEST_CHECK(poreSolidInterval({-1,0,0},{2,0,.1f},lo,hi,false,inner)&&inner&&lo==0.f&&near(hi,.275f));
    lo=0.f;hi=1.f;
    NEMI_TEST_CHECK(!poreSolidInterval({0,0,0},{0,0,1},lo,hi,true,inner));
    MaterialProfile p=microstructurePreset(MicrostructurePreset::PorousStone);
    p.grain.seed=0x9a78be31u;p.density=1.f;
    p.grain.minDiameter=p.grain.maxDiameter=.90f*p.grain.cellMetres;
    p.grain.maxHeight=.2f*p.grain.cellMetres;p.maxDisplacementMetres=.5f*p.grain.cellMetres;
    NEMI_TEST_CHECK(analyticSurfaceEnabled(p)&&poreLayout(p.grain.layoutVersion)&&!facetedLayout(p.grain.layoutVersion));
    const auto seed=appearanceSeed(p.grain.seed,0);
    for(int v=-4;v<4;++v)for(int u=-4;u<4;++u){
        const auto g=analyticMaterialGrain(p.grain,seed,u,v);
        const float2 centre{float(u)+g.site.jitter.x,float(v)+g.site.jitter.y};
        AnalyticSample s;s.lattice=centre;s.footprintCells=.0001f;
        NEMI_TEST_CHECK(!intersectAnalyticGrains(p,s).hit); // bore exposes original floor
        s.lattice={centre.x+.7f*g.radius*g.site.axis.x,centre.y+.7f*g.radius*g.site.axis.y};
        const auto rim=intersectAnalyticGrains(p,s);
        NEMI_TEST_CHECK(rim.hit&&rim.cellU==u&&rim.cellV==v&&near(rim.rayCells,.2f*g.site.heightScale*std::sqrt(.51f),3e-5f));
        NEMI_TEST_CHECK(near(dot(rim.normal,rim.normal),1.f)&&rim.normal.z>0.f);
        const auto repeat=intersectAnalyticGrains(p,s);
        NEMI_TEST_CHECK(repeat.hit&&repeat.rayCells==rim.rayCells&&repeat.visibility==rim.visibility);
        bool complete=false;
        const auto anchored=intersectAnalyticGrainsAnchored(p,s,true,0.f,1.f,
            [](int32_t,int32_t,float,float,float& z){z=.05f;return true;},complete);
        NEMI_TEST_CHECK(complete&&anchored.hit&&near(anchored.rayCells,rim.rayCells+.05f,3e-5f));
        s.footprintCells=.25f;
        NEMI_TEST_CHECK(!intersectAnalyticGrains(p,s).hit);
        s.lattice=centre;s.footprintCells=.0001f;
        const auto shadow=evaluateStandaloneMicroShadow(p,s,{0.f,false,0,0},{.96f,0.f,.28f});
        NEMI_TEST_CHECK(shadow.complete&&shadow.candidates<=maxMicroShadowCandidates&&shadow.visibility>=0.f&&shadow.visibility<=1.f);
    }
    float entry=0.f,chord=0.f;
    NEMI_TEST_CHECK(!microShadowGrainEntry({0,0,0},{0,0,1},1.1f,seed,0,0,7,entry,&chord));
    NEMI_TEST_CHECK(microShadowGrainEntry({.7f,0,0},{0,0,1},1.1f,seed,0,0,7,entry,&chord)&&chord>0.f);
    AnalyticGpuParams params;
    NEMI_TEST_CHECK(packAnalyticGpu(p,{0,0,1},true,true,params)&&params.appearance.keys[3]==7u);
    Model model;Material a,b;a.macro=p;b.macro=p;b.macro.grain.layoutVersion=4;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    p.grain.maxDiameter=1.1f*p.grain.cellMetres;
    NEMI_TEST_CHECK(!validMaterialProfile(p));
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
        NEMI_TEST_CHECK(analyticSurfaceEnabled(p)&&fibreLayout(layout)&&!facetedLayout(layout));
        for(int v=-4;v<4;++v)for(int u=-4;u<4;++u){
            const auto g=analyticMaterialGrain(p.grain,seed,u,v);
            NEMI_TEST_CHECK(g.site.axis.x==(layout==5?1.f:0.f)&&g.site.axis.y==(layout==6?1.f:0.f));
            NEMI_TEST_CHECK(g.minorRadius/g.radius>=p.grain.minAspect-1e-6f&&
                   g.minorRadius/g.radius<=fibreAspectUpper(p.grain.minAspect)+1e-6f);
            const float ex=layout==5?g.radius:g.minorRadius,ey=layout==5?g.minorRadius:g.radius;
            NEMI_TEST_CHECK(g.site.jitter.x-ex>=-1e-6f&&g.site.jitter.x+ex<=1.f+1e-6f);
            NEMI_TEST_CHECK(g.site.jitter.y-ey>=-1e-6f&&g.site.jitter.y+ey<=1.f+1e-6f);
            const float2 centre{float(u)+g.site.jitter.x,float(v)+g.site.jitter.y};
            AnalyticSample s;s.lattice=centre;s.footprintCells=.001f;
            const auto hit=intersectAnalyticGrains(p,s);
            NEMI_TEST_CHECK(hit.hit&&hit.cellU==u&&hit.cellV==v&&near(hit.rayCells,.2f*g.site.heightScale,2e-5f));
            NEMI_TEST_CHECK(hit.normal.z>.999f);
            const float2 axis=g.site.axis,perp{-axis.y,axis.x};
            s.lattice={centre.x+axis.x*g.radius*.5f,centre.y+axis.y*g.radius*.5f};
            const auto along=intersectAnalyticGrains(p,s);
            NEMI_TEST_CHECK(along.hit&&along.cellU==u&&along.cellV==v&&near(along.rayCells,hit.rayCells*std::sqrt(.75f),3e-5f));
            s.lattice={centre.x+perp.x*g.minorRadius*.5f,centre.y+perp.y*g.minorRadius*.5f};
            const auto across=intersectAnalyticGrains(p,s);
            NEMI_TEST_CHECK(across.hit&&across.cellU==u&&across.cellV==v&&near(across.rayCells,along.rayCells,3e-5f));
            NEMI_TEST_CHECK(across.normal.x*perp.x+across.normal.y*perp.y>along.normal.x*axis.x+along.normal.y*axis.y);
            s.lattice=centre;s.footprintCells=g.minorRadius*1.1f;
            NEMI_TEST_CHECK(!intersectAnalyticGrains(p,s).hit);
            s.footprintCells=.001f;
            const auto repeat=intersectAnalyticGrains(p,s);
            NEMI_TEST_CHECK(repeat.hit&&repeat.rayCells==hit.rayCells&&repeat.visibility==hit.visibility);
            bool complete=false;
            const auto anchored=intersectAnalyticGrainsAnchored(p,s,true,0.f,1.f,
                [](int32_t,int32_t,float,float,float& z){z=.05f;return true;},complete);
            NEMI_TEST_CHECK(complete&&anchored.hit&&near(anchored.rayCells,hit.rayCells+.05f,2e-5f));
            const auto shadow=evaluateStandaloneMicroShadow(p,s,{hit.rayCells,true,u,v},{.96f,0.f,.28f});
            NEMI_TEST_CHECK(shadow.complete&&shadow.candidates<=maxMicroShadowCandidates&&shadow.visibility>=0.f&&shadow.visibility<=1.f);
        }
        float entry=0;
        NEMI_TEST_CHECK(microShadowGrainEntry({0,0,.97f},{0,0,1},.1f,seed,0,0,layout,entry));
        AnalyticGpuParams params;
        NEMI_TEST_CHECK(packAnalyticGpu(p,{0,0,1},true,true,params)&&params.appearance.keys[3]==layout);
    }
    Model model;Material a,b;a.macro=p;b.macro=p;b.macro.grain.layoutVersion=5;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    p.grain.minAspect=.3f;NEMI_TEST_CHECK(!validMaterialProfile(p)&&!analyticSurfaceEnabled(p));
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
        NEMI_TEST_CHECK(site.jitter.x==again.jitter.x&&site.jitter.y==again.jitter.y&&site.axis.x==again.axis.x&&site.axis.y==again.axis.y&&site.heightScale==again.heightScale);
        NEMI_TEST_CHECK(site.jitter.x>=.0799f&&site.jitter.x<=.9201f&&site.jitter.y>=.0799f&&site.jitter.y<=.9201f);
        NEMI_TEST_CHECK(site.heightScale>=.55f&&site.heightScale<=1.00001f);
        NEMI_TEST_CHECK(near(site.axis.x*site.axis.x+site.axis.y*site.axis.y,1));
        wide|=site.jitter.x<.35f||site.jitter.x>.65f||site.jitter.y<.35f||site.jitter.y>.65f;
        shorter|=site.heightScale<.7f;rotated|=std::abs(site.axis.y)>.8f;
        AnalyticSample s;s.lattice={float(u)+site.jitter.x,float(v)+site.jitter.y};s.footprintCells=.001f;
        // The small diameter and >=0.16 cell centre separation isolate this
        // known ellipsoid from its neighbours. Centre height is exact.
        const auto hit=intersectAnalyticGrains(p,s);
        NEMI_TEST_CHECK(hit.hit&&hit.cellU==u&&hit.cellV==v&&near(hit.rayCells,.4f*site.heightScale,2e-5f));
        NEMI_TEST_CHECK(near(hit.normal.z,1.f));
        // Sample along the rotated major axis, half way to the silhouette.
        s.lattice.x+=.025f*site.axis.x;s.lattice.y+=.025f*site.axis.y;
        const auto edge=intersectAnalyticGrains(p,s);
        NEMI_TEST_CHECK(edge.hit&&edge.cellU==u&&edge.cellV==v);
        NEMI_TEST_CHECK(near(edge.rayCells,.4f*site.heightScale*std::sqrt(.75f),3e-5f));
        NEMI_TEST_CHECK(near(edge.localMetres.x,.025f*p.grain.cellMetres,2e-9f)&&std::abs(edge.localMetres.y)<2e-9f);
        NEMI_TEST_CHECK(near(dot(edge.normal,edge.normal),1));
        NEMI_TEST_CHECK(edge.normal.x*site.axis.x+edge.normal.y*site.axis.y>0);
    }
    NEMI_TEST_CHECK(wide&&shorter&&rotated);
    AnalyticGpuParams params;
    NEMI_TEST_CHECK(packAnalyticGpu(p,{0,0,1},true,true,params)&&params.appearance.keys[3]==2u);
    auto legacy=p;legacy.grain.layoutVersion=1;
    NEMI_TEST_CHECK(packAnalyticGpu(legacy,{0,0,1},true,true,params)&&params.appearance.keys[3]==0u);
    Model model;Material a,b;a.macro=p;b.macro=legacy;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    p.grain.layoutVersion=11;NEMI_TEST_CHECK(!validMaterialProfile(p)&&!analyticSurfaceEnabled(p));
    // Conservative window must include cells beyond the old fixed stencil.
    GrainCandidateWindow window;
    NEMI_TEST_CHECK(compositeGrainWindow({.98f,.3f},{.65f,0.f},window)&&window.maxU==2);
    // Independent centre-rectangle inclusion check across a range of
    // fractions and positive/negative ray travels. Any cell centre within
    // a conservative half-cell radius of the interval must be enumerated.
    for(int i=0;i<32;++i){
        const float2 frac{analyticRandom(seed,i,0,9),analyticRandom(seed,i,0,10)};
        const float2 start{std::min(frac.x,.9999f),std::min(frac.y,.9999f)};
        const float2 delta{1.3f*(analyticRandom(seed,i,0,11)-.5f),1.3f*(analyticRandom(seed,i,0,12)-.5f)};
        NEMI_TEST_CHECK(compositeGrainWindow(start,delta,window));
        for(int v=-3;v<=3;++v)for(int u=-3;u<=3;++u){
            const auto site=analyticGrainSite(seed,u,v,2);
            const float x=float(u)+site.jitter.x,y=float(v)+site.jitter.y;
            if(x>=std::min(start.x,start.x+delta.x)-.5f&&x<=std::max(start.x,start.x+delta.x)+.5f&&
               y>=std::min(start.y,start.y+delta.y)-.5f&&y<=std::max(start.y,start.y+delta.y)+.5f)
                NEMI_TEST_CHECK(u>=window.minU&&u<=window.maxU&&v>=window.minV&&v<=window.maxV);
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
        NEMI_TEST_CHECK(site.jitter.x==prior.jitter.x&&site.jitter.y==prior.jitter.y&&site.axis.x==prior.axis.x&&site.axis.y==prior.axis.y&&site.heightScale==prior.heightScale);
        AnalyticFacetExit top;
        NEMI_TEST_CHECK(intersectFacetedUnitSphere({0,0,0},{0,0,1},seed,u,v,top));
        NEMI_TEST_CHECK(top.facet&&near(top.ray,analyticFacetOffset(seed,u,v,4))&&near(top.gradient.z,1.f));
        AnalyticSample s;s.lattice={float(u)+site.jitter.x,float(v)+site.jitter.y};s.footprintCells=.001f;
        const auto hit=intersectAnalyticGrains(p,s);
        NEMI_TEST_CHECK(hit.hit&&hit.cellU==u&&hit.cellV==v);
        NEMI_TEST_CHECK(near(hit.rayCells,.4f*site.heightScale*top.ray,2e-5f)&&near(hit.normal.z,1.f));
        // Independent containment and active-boundary check for oblique
        // and vertical rays, with both sphere and plane exits represented.
        for(int i=0;i<17;++i){
            const float3 q={-.96f+.12f*i,.12f,0},d=i%2?float3{.25f,-.15f,1.f}:float3{0,0,1};
            AnalyticFacetExit exit;
            if(!intersectFacetedUnitSphere(q,d,seed,u,v,exit)){++misses;continue;}
            const auto l=q+d*exit.ray;
            NEMI_TEST_CHECK(l.z>=0&&dot(l,l)<=1.00002f);
            float maxPlane=-10.f;
            for(uint32_t plane=0;plane<analyticFacetCount;++plane){
                const auto n=analyticFacetNormal(plane);
                const float residual=dot(n,l)-analyticFacetOffset(seed,u,v,plane);
                NEMI_TEST_CHECK(residual<=2e-5f);
                maxPlane=std::max(maxPlane,residual);
            }
            if(exit.facet){
                NEMI_TEST_CHECK(std::abs(maxPlane)<=2e-5f&&near(dot(exit.gradient,exit.gradient),1.f));
                if(exit.gradient.z>.99f)++flat;else ++slanted;
            }else{
                NEMI_TEST_CHECK(near(dot(l,l),1.f,2e-5f));++round;
            }
            // Moving farther along the ray must leave the convex solid.
            const auto beyond=q+d*(exit.ray+.001f);
            bool outside=dot(beyond,beyond)>1.f;
            for(uint32_t plane=0;plane<analyticFacetCount;++plane)
                outside|=dot(analyticFacetNormal(plane),beyond)>analyticFacetOffset(seed,u,v,plane);
            NEMI_TEST_CHECK(outside);
        }
    }
    NEMI_TEST_CHECK(flat&&slanted&&round&&misses);
    AnalyticFacetExit reject;
    NEMI_TEST_CHECK(!intersectFacetedUnitSphere({2,0,0},{0,0,1},seed,0,0,reject));
    NEMI_TEST_CHECK(!intersectFacetedUnitSphere({0,0,0},{0,0,0},seed,0,0,reject));
    AnalyticGpuParams params;
    NEMI_TEST_CHECK(packAnalyticGpu(p,{0,0,1},true,true,params)&&params.appearance.keys[3]==3u);
    Model model;Material a,b;a.macro=p;b.macro=p;b.macro.grain.layoutVersion=2;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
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
    NEMI_TEST_CHECK(microShadowGrainEntry({-2,0,.2f},{1,0,.1f},3.f,seed,0,0,1,entry));
    NEMI_TEST_CHECK(entry>1.f&&entry<1.2f);
    NEMI_TEST_CHECK(!microShadowGrainEntry({-2,0,.2f},{1,0,.1f},.5f,seed,0,0,1,entry));
    NEMI_TEST_CHECK(microShadowGrainEntry({0,0,.97f},{0,0,1},.1f,seed,0,0,2,entry));
    NEMI_TEST_CHECK(!microShadowGrainEntry({0,0,.97f},{0,0,1},.1f,seed,0,0,3,entry));
    NEMI_TEST_CHECK(!microShadowGrainEntry({0,0,-2},{0,0,1},.9f,seed,0,0,1,entry));
    NEMI_TEST_CHECK(!microShadowGrainEntry({0,0,0},{1,0,0},3.f,seed,0,0,1,entry));
    // Known material-space blocker; choose a receiver 0.6 cells to
    // the left of the actual hashed centre and a raking unit light.
    const float3 light{.96f,0,.28f};
    const auto site=analyticGrainSite(seed,-2,3,1);
    AnalyticSample s;s.lattice={-2.f+site.jitter.x-.6f,3.f+site.jitter.y};
    s.footprintCells=.001f;
    MicroShadowReceiver receiver;
    const auto shadow=evaluateStandaloneMicroShadow(p,s,receiver,light);
    NEMI_TEST_CHECK(shadow.complete&&shadow.candidates>0&&shadow.candidates<=maxMicroShadowCandidates);
    NEMI_TEST_CHECK(near(shadow.visibility,.35f));
    const auto repeat=evaluateStandaloneMicroShadow(p,s,receiver,light);
    NEMI_TEST_CHECK(repeat.visibility==shadow.visibility&&repeat.candidates==shadow.candidates);
    auto disabled=p;disabled.grain.microShadowStrength=0;
    const auto off=evaluateStandaloneMicroShadow(disabled,s,receiver,light);
    NEMI_TEST_CHECK(off.visibility==1.f&&off.candidates==0);
    auto half=p;half.grain.microShadowStrength=.325f;
    NEMI_TEST_CHECK(near(evaluateStandaloneMicroShadow(half,s,receiver,light).visibility,.675f));
    NEMI_TEST_CHECK(evaluateStandaloneMicroShadow(p,s,receiver,{0,0,-1}).visibility==1.f);
    NEMI_TEST_CHECK(evaluateStandaloneMicroShadow(p,s,receiver,{1,0,0}).visibility==1.f);
    const auto anchored=evaluateMicroShadow(p,s,receiver,light,true,1.f,
        [](int32_t,int32_t,float,float,float& z){z=0.f;return true;});
    NEMI_TEST_CHECK(anchored.complete&&near(anchored.visibility,shadow.visibility));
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
    NEMI_TEST_CHECK(changedShadow>16);
    std::printf("MACRO tilted micro-shadow changed %u/1600 receivers\n",changedShadow);
    const auto incomplete=evaluateMicroShadow(p,s,receiver,light,true,1.f,
        [](int32_t,int32_t,float,float,float&){return false;});
    NEMI_TEST_CHECK(!incomplete.complete&&incomplete.visibility==1.f);
    s.footprintCells=.5f;
    const auto unresolved=evaluateStandaloneMicroShadow(p,s,receiver,light);
    NEMI_TEST_CHECK(unresolved.visibility==1.f&&unresolved.candidates==0);
    s.footprintCells=.001f;s.lattice={-2.f+site.jitter.x,3.f+site.jitter.y};
    receiver={.4f,true,-2,3};
    NEMI_TEST_CHECK(evaluateStandaloneMicroShadow(p,s,receiver,light).visibility==1.f);
    // ABI and grouping remain exact, even when colour appearance is off.
    AnalyticGpuParams params;
    NEMI_TEST_CHECK(packAnalyticGpu(p,{0,0,1},true,true,params)&&params.pigment[2]==.65f&&sizeof(params)==112);
    NEMI_TEST_CHECK(packAnalyticGpu(disabled,{0,0,1},true,true,params)&&params.pigment[2]==0);
    Model model;Material a,b;a.macro=p;b.macro=disabled;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,a,model,b)&&gpuMaterialStateHash(model,a)!=gpuMaterialStateHash(model,b));
    p.grain.microShadowStrength=1.1f;NEMI_TEST_CHECK(!validMaterialProfile(p));
    std::puts("MACRO bounded micro-shadow CPU PASS");
}

static void testDenseBed(){
    MaterialProfile p;p.mode=MaterialMode::Granular;p.grain.seed=6968129;
    p.grain.layoutVersion=10;p.grain.cellMetres=.00016f;
    p.grain.minDiameter=.00024f;p.grain.maxDiameter=.00032f;
    p.grain.maxHeight=.00022f;p.grain.minAspect=.78f;
    p.maxDisplacementMetres=.00042f;p.grain.microShadowStrength=.86f;
    NEMI_TEST_CHECK(validMaterialProfile(p)&&analyticSurfaceEnabled(p));
    AnalyticGpuParams gpu;
    NEMI_TEST_CHECK(packAnalyticGpu(p,{0,0,1},true,true,gpu)&&gpu.appearance.keys[3]==10);
    unsigned covered=0,grazing=0,shadowed=0;
    for(int y=0;y<64;++y)for(int x=0;x<64;++x){
        AnalyticSample s;s.lattice={(x+.5f)*.25f,(y+.5f)*.25f};
        s.footprintCells=.001f;
        const auto h=intersectAnalyticGrains(p,s);
        if(h.hit){
            ++covered;NEMI_TEST_CHECK(h.rayCells>0&&h.rayCells*p.grain.cellMetres<=p.grain.maxHeight);
            const auto again=intersectAnalyticGrains(p,s);
            NEMI_TEST_CHECK(again.hit&&again.cellU==h.cellU&&again.cellV==h.cellV&&again.rayCells==h.rayCells);
            const auto sh=evaluateStandaloneMicroShadow(p,s,{h.rayCells,true,h.cellU,h.cellV},{.96f,0,.28f});
            NEMI_TEST_CHECK(sh.complete&&sh.candidates<=maxCompositeGrainCandidates&&sh.visibility>=0&&sh.visibility<=1);
            shadowed+=sh.visibility<.999f;
        }
        // A near-horizontal inspection was a total miss in layouts 1..4.
        s.toward={std::sqrt(1.f-.08f*.08f),0,.08f};
        bool complete=true;
        const auto g=intersectAnalyticGrainsAnchored(p,s,false,0,0,
            [](int32_t,int32_t,float,float,float& z){z=0;return true;},complete);
        NEMI_TEST_CHECK(complete);grazing+=g.hit;
    }
    NEMI_TEST_CHECK(covered>4000&&grazing>3000&&shadowed>0);
    NEMI_TEST_CHECK(analyticGrainVisibility(.8f,1.f,1.f,10)>0.f);
    NEMI_TEST_CHECK(analyticGrainVisibility(.8f,1.f,1.f,4)==0.f);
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
        NEMI_TEST_CHECK(intersectContinuousRelief(coarse,tile,ray,a)==ReliefRayStatus::Hit);
        NEMI_TEST_CHECK(intersectContinuousRelief(p,tile,ray,b)==ReliefRayStatus::Hit);
        NEMI_TEST_CHECK(b.rayMetres>0&&b.rayMetres<=p.maxDisplacementMetres&&b.visitedCells<=64);
        changed+=std::abs(a.rayMetres-b.rayMetres)>1e-8;
        sloped+=std::abs(b.geometricNormal.x)+std::abs(b.geometricNormal.y)>1e-3;
        ray.u+=1.;NEMI_TEST_CHECK(intersectContinuousRelief(p,tile,ray,c)==ReliefRayStatus::Hit);
        NEMI_TEST_CHECK(std::abs(b.rayMetres-c.rayMetres)<1e-9);
        ray.footprintMetres=.000055;
        NEMI_TEST_CHECK(intersectContinuousRelief(coarse,tile,ray,a)==ReliefRayStatus::Hit);
        NEMI_TEST_CHECK(intersectContinuousRelief(p,tile,ray,b)==ReliefRayStatus::Hit);
        NEMI_TEST_CHECK(std::abs(a.rayMetres-b.rayMetres)<1e-10);
    }
    NEMI_TEST_CHECK(changed>50&&sloped>50);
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
            NEMI_TEST_CHECK(disk*disk<=1.00001&&top<=1.000005);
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
    NEMI_TEST_CHECK(analyticSurfaceEnabled(p)&&!appearanceEnabled(p)&&fusedMacroEnabled(p));
    AnalyticGpuParams params;
    NEMI_TEST_CHECK(packAnalyticGpu(p,{0,0,1},true,false,params));
    NEMI_TEST_CHECK(params.appearance.detail[0]==0&&params.appearance.keys[2]==3);
    NEMI_TEST_CHECK(params.appearance.keys[0]==appearanceSeed(p.grain.seed,0));
    NEMI_TEST_CHECK(params.grain[3]==p.grain.maxHeight&&params.shape[2]==0&&params.view[3]==1);
    NEMI_TEST_CHECK(!packAnalyticGpu(p,{0,0,2},false,true,params));
    p.appearance.strength=.6f;
    NEMI_TEST_CHECK(packAnalyticGpu(p,{0,0,1},false,true,params));
    NEMI_TEST_CHECK(params.appearance.detail[0]==.6f&&params.shape[2]==1&&params.view[3]==0);
    NEMI_TEST_CHECK(sizeof(params)==112&&params.pigment[0]==p.appearance.grainMix&&
           params.pigment[1]==p.appearance.grainTint);

    AnalyticSample s;s.lattice=centre(p,-12,7);s.footprintCells=.001f;
    const auto a=intersectAnalyticGrains(p,s);
    NEMI_TEST_CHECK(a.hit&&a.cellU==-12&&a.cellV==7&&near(a.rayCells,.4f));
    NEMI_TEST_CHECK(near(a.normal.x,0)&&near(a.normal.y,0)&&near(a.normal.z,1));
    NEMI_TEST_CHECK(std::abs(a.localMetres.x)<1e-8f&&std::abs(a.localMetres.y)<1e-8f);
    NEMI_TEST_CHECK(near(a.localFootprintMetres,s.footprintCells*p.grain.cellMetres,1e-9f));
    const auto again=intersectAnalyticGrains(p,s);
    NEMI_TEST_CHECK(again.rayCells==a.rayCells&&again.cellU==a.cellU&&again.cellV==a.cellV);
    s.footprintCells=.2f;
    const auto faded=intersectAnalyticGrains(p,s);
    NEMI_TEST_CHECK(faded.hit&&faded.rayCells<a.rayCells&&faded.visibility>0&&faded.visibility<1);
    s.footprintCells=.5f;
    NEMI_TEST_CHECK(!intersectAnalyticGrains(p,s).hit);
    s.footprintCells=.001f;s.toward={.6f,0,.8f};
    const auto oblique=intersectAnalyticGrains(p,s);
    NEMI_TEST_CHECK(oblique.hit&&oblique.rayCells>0&&oblique.rayCells*s.toward.z<=.40001f);
    NEMI_TEST_CHECK(near(dot(oblique.normal,oblique.normal),1));
    s.toward={1,0,0};NEMI_TEST_CHECK(!intersectAnalyticGrains(p,s).hit);
    s.toward={0,0,1};s.maxRayCells=.1f;
    NEMI_TEST_CHECK(!intersectAnalyticGrains(p,s).hit);
    s.maxRayCells=1e6f;s.lattice={1048576.f,0};
    NEMI_TEST_CHECK(!intersectAnalyticGrains(p,s).hit);
    s.lattice=centre(p,0,0);
    auto off=p;off.density=0;NEMI_TEST_CHECK(!analyticSurfaceEnabled(off)&&!intersectAnalyticGrains(off,s).hit);
    off=p;off.maxDetail=2;NEMI_TEST_CHECK(!analyticSurfaceEnabled(off));
    off=p;off.grain.maxDiameter=1.5f*p.grain.cellMetres;NEMI_TEST_CHECK(!analyticSurfaceEnabled(off));
    off=p;off.grain.maxHeight=p.grain.cellMetres;off.maxDisplacementMetres=p.grain.cellMetres;
    NEMI_TEST_CHECK(!analyticSurfaceEnabled(off));

    // Source-only geometry settings must be included in the existing exact
    // material grouping, even if procedural appearance is disabled.
    Model model;Material m,n;m.macro=p;m.macro.appearance.strength=0;
    n.macro=m.macro;
    NEMI_TEST_CHECK(equivalentGpuMaterial(model,m,model,n));
    NEMI_TEST_CHECK(gpuMaterialStateHash(model,m)==gpuMaterialStateHash(model,n));
    n.macro.grain.maxHeight*=.5f;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,m,model,n));
    NEMI_TEST_CHECK(gpuMaterialStateHash(model,m)!=gpuMaterialStateHash(model,n));
    NEMI_TEST_CHECK(!equivalentGpuIcbPbrPipelineMaterial(m,m));
    m.macro=p;n.macro=p;n.macro.appearance.grainTint=.9f;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(model,m,model,n));
    NEMI_TEST_CHECK(gpuMaterialStateHash(model,m)!=gpuMaterialStateHash(model,n));

    // Stage 12 uses the existing Model image and an independent depth permutation.
    Material relief;
    relief.macro.mode=MaterialMode::NormalHeight;
    relief.macro.heightTex=1;relief.normalTex=0;
    relief.macro.tileMetresU=.04f;relief.macro.tileMetresV=.08f;
    relief.macro.maxDisplacementMetres=.002f;relief.macro.maxDetail=2;
    NEMI_TEST_CHECK(heightReliefProfileEnabled(relief.macro)&&fusedMacroEnabled(relief.macro));
    NEMI_TEST_CHECK(!appearanceEnabled(relief.macro)&&!analyticSurfaceEnabled(relief.macro));
    NEMI_TEST_CHECK(!packAnalyticGpu(relief.macro,{0,0,1},true,true,params));
    NEMI_TEST_CHECK(packHeightReliefGpu(relief.macro,{0,0,1},true,true,params));
    NEMI_TEST_CHECK(sizeof(params)==112&&params.grain[3]==.002f&&params.grain[0]==0&&params.pigment[0]==0);
    NEMI_TEST_CHECK(params.appearance.metric[0]==.04f&&params.appearance.metric[1]==.08f&&params.appearance.keys[2]==2);
    NEMI_TEST_CHECK(params.shape[2]==1&&params.view[3]==1);
    NEMI_TEST_CHECK(!packHeightReliefGpu(relief.macro,{0,0,2},false,false,params));
    relief.macro.appearance.strength=.4f;
    NEMI_TEST_CHECK(packHeightReliefGpu(relief.macro,{0,0,1},false,false,params));
    NEMI_TEST_CHECK(params.appearance.detail[0]==.4f&&params.view[3]==0&&params.shape[2]==0);
    relief.macro.appearance.strength=0;

    Model reliefModel;reliefModel.images.resize(3);
    auto& normal=reliefModel.images[0];auto& height=reliefModel.images[1];
    normal.width=height.width=32;normal.height=height.height=64;
    normal.tex={101};height.tex={102};
    NEMI_TEST_CHECK(resolvedHeightReliefTexture(reliefModel,relief)==height.tex);
    normal.width=height.width=2048;normal.height=height.height=2048;
    NEMI_TEST_CHECK(resolvedHeightReliefTexture(reliefModel,relief)==height.tex);
    normal.width=height.width=2049;
    NEMI_TEST_CHECK(!resolvedHeightReliefTexture(reliefModel,relief).valid());
    normal.width=height.width=32;normal.height=height.height=64;
    NEMI_TEST_CHECK(heightReliefTextureSlot==13&&heightReliefTextureSlots==14&&heightReliefMaxCells==64);
    height.repeat=false;NEMI_TEST_CHECK(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.repeat=true;
    height.nearest=true;NEMI_TEST_CHECK(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.nearest=false;
    height.gpuNormalXY=true;NEMI_TEST_CHECK(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.gpuNormalXY=false;
    height.gpuCompressed=true;NEMI_TEST_CHECK(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.gpuCompressed=false;
    height.importedLinearRadiance=true;NEMI_TEST_CHECK(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.importedLinearRadiance=false;
    height.virtualFallbackMaxDimension=8;NEMI_TEST_CHECK(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.virtualFallbackMaxDimension=0;
    height.borrowedTexture=true;NEMI_TEST_CHECK(!resolvedHeightReliefTexture(reliefModel,relief).valid());
    height.textureLease=std::make_shared<int>(0);NEMI_TEST_CHECK(resolvedHeightReliefTexture(reliefModel,relief)==height.tex);
    height.borrowedTexture=false;height.textureLease.reset();
    height.height=32;NEMI_TEST_CHECK(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.height=64;
    height.tex={};NEMI_TEST_CHECK(!resolvedHeightReliefTexture(reliefModel,relief).valid());height.tex={102};
    reliefModel.images[2]=height;reliefModel.images[2].tex={103};
    Material otherRelief=relief;otherRelief.macro.heightTex=2;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(reliefModel,relief,reliefModel,otherRelief));
    NEMI_TEST_CHECK(gpuMaterialStateHash(reliefModel,relief)!=gpuMaterialStateHash(reliefModel,otherRelief));
    otherRelief=relief;
    NEMI_TEST_CHECK(equivalentGpuMaterial(reliefModel,relief,reliefModel,otherRelief));
    NEMI_TEST_CHECK(gpuMaterialStateHash(reliefModel,relief)==gpuMaterialStateHash(reliefModel,otherRelief));
    otherRelief.macro.maxDisplacementMetres*=.5f;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(reliefModel,relief,reliefModel,otherRelief));
    NEMI_TEST_CHECK(gpuMaterialStateHash(reliefModel,relief)!=gpuMaterialStateHash(reliefModel,otherRelief));
    NEMI_TEST_CHECK(!equivalentGpuIcbPbrPipelineMaterial(relief,relief));
    otherRelief=relief;otherRelief.macro.maxDetail=1;
    NEMI_TEST_CHECK(!heightReliefProfileEnabled(otherRelief.macro)&&!resolvedHeightReliefTexture(reliefModel,otherRelief).valid());

    // Derived normal-only relief must preserve the authored profile and
    // use exactly the same U6 layout; only the encoding flag differs.
    Material derivedRelief=relief;
    derivedRelief.macro.mode=MaterialMode::Normal;
    derivedRelief.macro.heightTex=-1;
    derivedRelief.macroDerivedHeightTex=2;
    NEMI_TEST_CHECK(heightReliefMaterialEnabled(derivedRelief)&&fusedMacroMaterialEnabled(derivedRelief));
    NEMI_TEST_CHECK(packHeightReliefGpu(derivedRelief.macro,{0,0,1},true,true,params));
    NEMI_TEST_CHECK(params.grain[0]==1&&params.grain[3]==.002f&&sizeof(params)==112);
    auto pixels=std::make_shared<const std::vector<uint8_t>>(32*64*4,128);
    normal.sourcePixelGeneration=pixels;
    auto& derivedImage=reliefModel.images[2];
    derivedImage.nearest=true;
    derivedImage.macroNormalRelief=std::make_shared<const MacroNormalReliefSource>(MacroNormalReliefSource{
        normal.sourcePixelGeneration,derivedRelief.normalScale,derivedRelief.macro.tileMetresU,
        derivedRelief.macro.tileMetresV,derivedRelief.macro.maxDisplacementMetres});
    NEMI_TEST_CHECK(resolvedHeightReliefTexture(reliefModel,derivedRelief).id==103);
    NEMI_TEST_CHECK(!equivalentGpuMaterial(reliefModel,derivedRelief,reliefModel,relief));
    NEMI_TEST_CHECK(gpuMaterialStateHash(reliefModel,derivedRelief)!=gpuMaterialStateHash(reliefModel,relief));
    NEMI_TEST_CHECK(!equivalentGpuIcbPbrPipelineMaterial(derivedRelief,derivedRelief));
    auto legacyNormal=derivedRelief;legacyNormal.macroDerivedHeightTex=-1;
    NEMI_TEST_CHECK(!fusedMacroMaterialEnabled(legacyNormal));
    NEMI_TEST_CHECK(!resolvedHeightReliefTexture(reliefModel,legacyNormal).valid());
    Material composite=derivedRelief;composite.macro.mode=MaterialMode::Granular;
    composite.macro.maxDetail=3;
    NEMI_TEST_CHECK(analyticSurfaceEnabled(composite.macro)&&heightReliefMaterialEnabled(composite));
    NEMI_TEST_CHECK(resolvedHeightReliefTexture(reliefModel,composite).id==103);
    NEMI_TEST_CHECK(packCompositeReliefGpu(composite.macro,{0,0,1},true,true,params));
    NEMI_TEST_CHECK(sizeof(params)==112&&params.grain[0]==composite.macro.grain.cellMetres&&
           params.grain[3]==composite.macro.grain.maxHeight&&params.shape[3]==composite.macro.maxDisplacementMetres);
    NEMI_TEST_CHECK(!packCompositeReliefGpu(derivedRelief.macro,{0,0,1},true,true,params));
    NEMI_TEST_CHECK(!equivalentGpuMaterial(reliefModel,composite,reliefModel,derivedRelief));
    auto noSubstrate=composite;noSubstrate.macroDerivedHeightTex=-1;
    NEMI_TEST_CHECK(!equivalentGpuMaterial(reliefModel,composite,reliefModel,noSubstrate));
    NEMI_TEST_CHECK(gpuMaterialStateHash(reliefModel,composite)!=gpuMaterialStateHash(reliefModel,noSubstrate));
    NEMI_TEST_CHECK(!resolvedHeightReliefTexture(reliefModel,noSubstrate).valid());
    composite.macro.maxDetail=2;
    NEMI_TEST_CHECK(!analyticSurfaceEnabled(composite.macro)&&heightReliefMaterialEnabled(composite));
    NEMI_TEST_CHECK(packHeightReliefGpu(composite.macro,{0,0,1},true,true,params)&&params.grain[0]==1);
    derivedRelief.normalScale=.5f;
    NEMI_TEST_CHECK(!resolvedHeightReliefTexture(reliefModel,derivedRelief).valid());

    // How fast the coordinates change comes from the surface that was drawn, before the ray: neighbour pixels may meet different grains.
    for(int mode:{2,3,4}){
        ModelVariant v;v.normalMap=true;v.macro.mode=mode;
        const auto s=test::chosen(v);
        for(const auto* text:{&s.fragment,&s.metal}){
            const bool metal=text==&s.metal;
            NEMI_TEST_CHECK(test::has(*text,metal?"float4 grain;":"vec4 grain;")&&test::has(*text,metal?"float4 pigment;":"vec4 pigment;"));
            const auto main=text->find(metal?"\nfragment ":"\nvoid main() {"),traced=text->find(mode==2?" traced_grains(":" traced_heights(",main);
            const auto change=text->find(metal?"dfdx(corner.uv)":"dFdx(corner_1.uv)",main);
            NEMI_TEST_CHECK(main!=std::string::npos&&traced!=std::string::npos&&change<traced);
        }
        NEMI_TEST_CHECK(test::traces(s,mode));
        NEMI_TEST_CHECK(test::has(s.fragment,"textureGrad(")&&!test::has(s.fragment,"texture(tex1,")&&test::has(s.metal,"gradient2d("));
        NEMI_TEST_CHECK(test::has(s.fragment,"texelFetch(height_tex")&&test::has(s.fragment,"sampler2D tex13;")==(mode>=3)&&test::has(s.metal,"[[texture(13)]]")==(mode>=3));
        // Where another surface receives light from it: its normal or its material after the ray, and the depth of what the ray met.
        for(const auto what:{ModelVariant::Capture::Surface,ModelVariant::Capture::Material}){
            auto taken=v;taken.capture=what;
            const auto c=test::chosen(taken);
            const auto defines=modelDefines(taken);
            NEMI_TEST_CHECK(test::has(defines,what==ModelVariant::Capture::Surface?"NEMI_CHECKED_SURFACE 1":"NEMI_CHECKED_MATERIAL 1")&&!test::has(defines,"LUMAWEAVE"));
            NEMI_TEST_CHECK(test::has(c.fragment,"gl_FragDepth = ")&&test::has(c.metal,"[[depth(any)]]"));
            NEMI_TEST_CHECK(c.fragment!=s.fragment&&c.metal!=s.metal);
        }
    }

#if defined(NEMI_MODEL_GLSLANG)
    glslang::InitializeProcess();
    for(int q:{1,2})for(int inst:{1,8})for(bool hdr:{false,true})for(int mode:{2,3,4}){
        ModelVariant v;v.normalMap=true;v.quality=q;v.instances=inst;v.macro.mode=mode;
        NEMI_TEST_CHECK(test::compiles(v,hdr,"MACRO rays"));
    }
    for(int q:{1,2})for(int mode:{2,3,4})for(const auto what:{ModelVariant::Capture::Surface,ModelVariant::Capture::Material}){
        ModelVariant v;v.normalMap=true;v.quality=q;v.macro.mode=mode;v.capture=what;
        NEMI_TEST_CHECK(test::compiles(v,true,"MACRO receiver"));
    }
    glslang::FinalizeProcess();
    std::puts("MACRO analytic and displaced receiver GLSL compile fixtures completed");
#else
    std::puts("MACRO analytic CPU/source checks only; no GLSL compiler linked");
#endif
    return 0;
}
