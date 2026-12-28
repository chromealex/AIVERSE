#include "engine/render/SunShadowSamplingShaders.h"
#include "engine/render/ModelShaders.h"
#include "engine/render/MacroAppearanceShaders.h"
#include "engine/render/MacroAnalyticShaders.h"
#include "engine/render/MacroReliefShaders.h"
#include "engine/render/MacroCompositeShaders.h"
#include "engine/render/Shaders.h"
#include "engine/view/game/GameTerrainShaders.h"
#include "tests/AlwaysCheck.h"
#include <cstdio>
#include <cmath>

using namespace nemi::render;
namespace {
void run(){
    SunVsmProjection p;
    p.right={1,0,0};p.up={0,1,0};p.towardsSun={0,0,1};
    p.minLightZ=0;p.maxLightZ=1;p.worldEpoch=p.spaceRevision=1;
    SunVsmDepthBinding b;
    b.atlas={1};b.table={2};b.layout=SunVsmAtlasLayout::make(4);
    b.frame=p.frameAt({});b.frameFence=9;b.renderTargetFlipY=true;
    const auto negative=sunVsmAddressTexel(b.frame,0,-1,-129);
    NEMI_TEST_CHECK(negative.valid()&&negative.page.x==-1&&negative.page.y==-2&&negative.x==127&&negative.y==127);
    const auto a=sunVsmAddressTexel(b.frame,0,0,0);
    auto physical=sunVsmPhysicalAddress(b,a,{2,0,0,255});
    NEMI_TEST_CHECK(physical.x==0&&physical.y==255);
    b.renderTargetFlipY=false;physical=sunVsmPhysicalAddress(b,a,{2,0,0,255});
    NEMI_TEST_CHECK(physical.x==0&&physical.y==0);
    NEMI_TEST_CHECK(!sunVsmPhysicalAddress(b,a,{4,0,0,255}).valid()&&
                       !sunVsmPhysicalAddress(b,a,{0,0,1,255}).valid()&&
                       !sunVsmPhysicalAddress(b,a,{0,0,0,0}).valid());
    const auto g=sunVsmReceiverGradient(p,{1,0,.001f});
    NEMI_TEST_CHECK(std::abs(g.x-2.f)<1e-5f&&g.y==0);
    const auto span=sunVsmPageSpan(0);
    auto fetch=[](const SunVsmTexelAddress& a,float& z){
        if(a.page.level!=0||a.page.y!=0||(a.page.x!=0&&a.page.x!=1))return false;
        z=a.page.x==0?.25f:.5f;return true;
    };
    auto sample=[&](float x){return sunVsmSample(b,p,{x,.3f,.6f},{0,0,1},10,.001,0,fetch);};
    NEMI_TEST_CHECK(sample(.2f).visibility==0&&sample(1.2f).visibility==1);
    NEMI_TEST_CHECK(std::abs(sample(float(span)).visibility-.5f)<1e-5f);
    NEMI_TEST_CHECK(!sample(2.5f).valid());
    auto missing=[](const SunVsmTexelAddress& a,float& z){
        if(a.page.level==0&&a.page.x==0&&a.page.y==0){z=.25f;return true;}
        if(a.page.level==1&&a.page.x==0&&a.page.y==0){z=.8f;return true;}
        return false;
    };
    auto coarse=sunVsmSample(b,p,{float(span),.3f,.6f},{0,0,1},10,.001,0,missing);
    NEMI_TEST_CHECK(coarse.valid()&&coarse.level==1&&coarse.visibility==1);
    // Independent per-texel CPU oracle: four page corner including signed
    // coordinates, all positive taps present, and missing diagonal refusal.
    for(int corner:{-1,0,1}){
        unsigned seen=0;int taps=0;
        auto four=[&](const SunVsmTexelAddress& a,float& z){
            const auto x=a.page.x-(corner-1),y=a.page.y-(corner-1);
            if(x<0||x>1||y<0||y>1)return false;
            const unsigned key=unsigned(x+2*y);seen|=1u<<key;++taps;
            z=key==3?.8f:.2f;return true;
        };
        const double q=corner*span;
        auto result=sunVsmFilterLevel(b.frame,0,q,q,.5,{},four);
        NEMI_TEST_CHECK(result.valid()&&std::abs(result.visibility-.25f)<1e-5f&&seen==15&&taps==16);
        auto missingCorner=[&](const SunVsmTexelAddress& a,float& z){
            if(a.page.x==corner&&a.page.y==corner)return false;
            return four(a,z);
        };
        NEMI_TEST_CHECK(!sunVsmFilterLevel(b.frame,0,q,q,.5,{},missingCorner).valid());
    }
    const double t=sunVsmTexel(0);
    int taps=0;
    auto onlyOne=[&](const SunVsmTexelAddress& a,float& z){
        if(a.page.x!=0||a.page.y!=0)return false;
        ++taps;z=.8f;return true;
    };
    // Offset +2 has exactly zero weight at a texel centre, even when it
    // would enter a missing neighbour. Moving half a texel must miss.
    auto edge=sunVsmFilterLevel(b.frame,0,126.5*t,126.5*t,.5,{},onlyOne);
    NEMI_TEST_CHECK(edge.valid()&&edge.visibility==1&&taps==9);
    NEMI_TEST_CHECK(!sunVsmFilterLevel(b.frame,0,127*t,127*t,.5,{},onlyOne).valid());
    SunVsmSamplingUniforms u;
    NEMI_TEST_CHECK(sunVsmPackSampling(b,p,9,1920,1080,true,1.5f,u)&&u.depthRange.w==1);
    NEMI_TEST_CHECK(!sunVsmPackSampling(b,p,10,1920,1080,true,1.5f,u)&&u.depthRange.w==0);
    // Independent domains: each half is shadowed by a DIFFERENT layer.
    // Product of already filtered visibilities would leak 25% of light.
    auto left=[](const SunVsmTexelAddress& a,float& z){
        z=a.page.x==0?.2f:.8f;return true;
    };
    auto right=[](const SunVsmTexelAddress& a,float& z){
        z=a.page.x==1?.2f:.8f;return true;
    };
    const auto leftFilter=sunVsmFilterLevel(b.frame,0,span,.3,.5,{},left);
    const auto rightFilter=sunVsmFilterLevel(b.frame,0,span,.3,.5,{},right);
    NEMI_TEST_CHECK(leftFilter.valid()&&rightFilter.valid()&&
        std::abs(leftFilter.visibility-.5f)<1e-5f&&std::abs(rightFilter.visibility-.5f)<1e-5f);
    auto both=sunVsmUnionFetch(left,right);
    NEMI_TEST_CHECK(sunVsmFilterLevel(b.frame,0,span,.3,.5,{},both).visibility==0);
    auto absent=[](const SunVsmTexelAddress& a,float& z){
        z=1;return a.page.x==0;
    };
    auto incomplete=sunVsmUnionFetch(left,absent);
    NEMI_TEST_CHECK(!sunVsmFilterLevel(b.frame,0,span,.3,.5,{},incomplete).valid());
    auto d=b;d.atlas={3};d.table={4};
    const auto paired=sunVsmPairDepthBindings(b,d);
    NEMI_TEST_CHECK(paired.valid()&&paired.split()&&paired.dynamicAtlas.id==3&&
        sunVsmPackSampling(paired,p,9,1920,1080,true,1.5f,u)&&u.source.w==1);
    auto wrong=d;wrong.frameFence++;
    NEMI_TEST_CHECK(!sunVsmPairDepthBindings(b,wrong).valid());
    wrong=d;wrong.frame.windows[0].minX++;
    NEMI_TEST_CHECK(!sunVsmPairDepthBindings(b,wrong).valid());
    wrong=d;wrong.layout=SunVsmAtlasLayout::make(8);
    NEMI_TEST_CHECK(!sunVsmPairDepthBindings(b,wrong).valid());
    wrong=d;wrong.renderTargetFlipY=!b.renderTargetFlipY;
    NEMI_TEST_CHECK(!sunVsmPairDepthBindings(b,wrong).valid());
    NEMI_TEST_CHECK(!sunVsmPairDepthBindings(b,b).valid());
    auto partial=b;partial.dynamicAtlas={3};
    NEMI_TEST_CHECK(!partial.valid());
    for(bool split:{false,true}){
        using namespace nemi::game::shaders;
        std::string vs=kTerrainVS,fs=kTerrainFS,msl=kTerrainMSL;
        NEMI_TEST_CHECK(sun_vsm_sampling_shader::injectTerrainReceiverVariant(vs,fs,msl,split));
        NEMI_TEST_CHECK(fs.find("min(sunVsmTerrainAt(v_wpos, n), terrainShadow")!=std::string::npos&&
                           fs.find("float fallback=shadowAt(wpos,n)")!=std::string::npos&&
                           msl.find("float fallback=shadowAt(f,wpos,n,fragCoord,sm,ss)")!=std::string::npos);
        NEMI_TEST_CHECK((fs.find("sampler2DArray tex28")!=std::string::npos)==split&&
                           (msl.find("texture(28)")!=std::string::npos)==split);
        const auto oldVs=vs,oldFs=fs,oldMsl=msl;
        NEMI_TEST_CHECK(!sun_vsm_sampling_shader::injectTerrainReceiverVariant(vs,fs,msl,split)&&
                           vs==oldVs&&fs==oldFs&&msl==oldMsl);
    }
    using namespace nemi::render::shaders;
    for(bool model:{false,true})for(bool split:{false,true}){
        std::string vs=model?kModelVS:kLitVS,fs=model?kModelFS:kLitFS,msl=model?kModelMSL:kLitMSL;
        NEMI_TEST_CHECK(sun_vsm_sampling_shader::injectReceiverVariant(vs,fs,msl,model,split));
        NEMI_TEST_CHECK(fs.find("sunVsmCascadeAt(")!=std::string::npos&&
                           fs.find("sampler2DArray tex26")!=std::string::npos&&
                           msl.find("texture(26)")!=std::string::npos);
        NEMI_TEST_CHECK((fs.find("sampler2DArray tex28")!=std::string::npos)==split&&
                           (msl.find("texture(28)")!=std::string::npos)==split);
    }
    // MACRO appearance (1), analytic grains (2), height (3) and composite (4)
    // keep exactly one sun shadow call; the VSM injector must take it over in
    // both languages, at whatever receiver position MACRO chose.
    for(int mode=1;mode<=4;++mode)for(bool split:{false,true}){
        std::string vs=kModelVS,fs=kModelFS,msl=kModelMSL;
        const bool macro=mode==1?nemi::render::macro::injectAppearanceShaders(fs,msl,true):
            mode==2?nemi::render::macro::injectAnalyticShaders(fs,msl,true):
            mode==3?nemi::render::macro::injectHeightReliefShaders(fs,msl,true):
            nemi::render::macro::injectCompositeReliefShaders(fs,msl,true);
        NEMI_TEST_CHECK(macro);
        NEMI_TEST_CHECK(sun_vsm_sampling_shader::injectReceiverVariant(vs,fs,msl,true,split));
        NEMI_TEST_CHECK(fs.find("shadowCascadeAt(v_wpos, shadowNormal")==std::string::npos&&
                           fs.find("shadowCascadeAt(macroHit.position, shadowNormal")==std::string::npos&&
                           fs.find("sunVsmCascadeAt(")!=std::string::npos&&
                           msl.find("m.emissive.w, tex24, false, thin > 0.0f)")==std::string::npos&&
                           msl.find("m.emissive.w, tex24, true, thin > 0.0f)")==std::string::npos);
        NEMI_TEST_CHECK((msl.find(", tex25, tex26, tex27, tex28)")!=std::string::npos)==split);
    }
}
}
int main(){
    try{run();}
    catch(const std::exception& e){std::fprintf(stderr,"Sun VSM sampling: %s\n",e.what());return 1;}
    std::puts("Sun VSM sampling: signed addressing, PCF boundary, slope, coarse and conventional fallback OK");return 0;
}
