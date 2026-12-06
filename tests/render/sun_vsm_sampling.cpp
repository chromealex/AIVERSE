#include "engine/render/SunShadowSamplingShaders.h"
#include "engine/render/ModelShaders.h"
#include "engine/render/Shaders.h"
#include "tests/AlwaysCheck.h"
#include <cstdio>
#include <cmath>

using namespace aiverse::render;
namespace {
void run(){
    SunVsmProjection p;
    p.right={1,0,0};p.up={0,1,0};p.towardsSun={0,0,1};
    p.minLightZ=0;p.maxLightZ=1;p.worldEpoch=p.spaceRevision=1;
    SunVsmDepthBinding b;
    b.atlas={1};b.table={2};b.layout=SunVsmAtlasLayout::make(4);
    b.frame=p.frameAt({});b.frameFence=9;b.renderTargetFlipY=true;
    const auto negative=sunVsmAddressTexel(b.frame,0,-1,-129);
    AIVERSE_TEST_CHECK(negative.valid()&&negative.page.x==-1&&negative.page.y==-2&&negative.x==127&&negative.y==127);
    const auto a=sunVsmAddressTexel(b.frame,0,0,0);
    auto physical=sunVsmPhysicalAddress(b,a,{2,0,0,255});
    AIVERSE_TEST_CHECK(physical.x==0&&physical.y==255);
    b.renderTargetFlipY=false;physical=sunVsmPhysicalAddress(b,a,{2,0,0,255});
    AIVERSE_TEST_CHECK(physical.x==0&&physical.y==0);
    AIVERSE_TEST_CHECK(!sunVsmPhysicalAddress(b,a,{4,0,0,255}).valid()&&
                       !sunVsmPhysicalAddress(b,a,{0,0,1,255}).valid()&&
                       !sunVsmPhysicalAddress(b,a,{0,0,0,0}).valid());
    const auto g=sunVsmReceiverGradient(p,{1,0,.001f});
    AIVERSE_TEST_CHECK(std::abs(g.x-2.f)<1e-5f&&g.y==0);
    const auto span=sunVsmPageSpan(0);
    auto fetch=[](const SunVsmTexelAddress& a,float& z){
        if(a.page.level!=0||a.page.y!=0||(a.page.x!=0&&a.page.x!=1))return false;
        z=a.page.x==0?.25f:.5f;return true;
    };
    auto sample=[&](float x){return sunVsmSample(b,p,{x,.3f,.6f},{0,0,1},10,.001,0,fetch);};
    AIVERSE_TEST_CHECK(sample(.2f).visibility==0&&sample(1.2f).visibility==1);
    AIVERSE_TEST_CHECK(std::abs(sample(float(span)).visibility-.5f)<1e-5f);
    AIVERSE_TEST_CHECK(!sample(2.5f).valid());
    auto missing=[](const SunVsmTexelAddress& a,float& z){
        if(a.page.level==0&&a.page.x==0&&a.page.y==0){z=.25f;return true;}
        if(a.page.level==1&&a.page.x==0&&a.page.y==0){z=.8f;return true;}
        return false;
    };
    auto coarse=sunVsmSample(b,p,{float(span),.3f,.6f},{0,0,1},10,.001,0,missing);
    AIVERSE_TEST_CHECK(coarse.valid()&&coarse.level==1&&coarse.visibility==1);
    SunVsmSamplingUniforms u;
    AIVERSE_TEST_CHECK(sunVsmPackSampling(b,p,9,1920,1080,true,1.5f,u)&&u.depthRange.w==1);
    AIVERSE_TEST_CHECK(!sunVsmPackSampling(b,p,10,1920,1080,true,1.5f,u)&&u.depthRange.w==0);
    using namespace aiverse::render::shaders;
    for(bool model:{false,true}){
        std::string vs=model?kModelVS:kLitVS,fs=model?kModelFS:kLitFS,msl=model?kModelMSL:kLitMSL;
        AIVERSE_TEST_CHECK(sun_vsm_sampling_shader::injectReceiverVariant(vs,fs,msl,model));
        AIVERSE_TEST_CHECK(fs.find("sunVsmCascadeAt(")!=std::string::npos&&
                           fs.find("sampler2DArray tex26")!=std::string::npos&&
                           msl.find("texture(26)")!=std::string::npos);
    }
}
}
int main(){
    try{run();}
    catch(const std::exception& e){std::fprintf(stderr,"Sun VSM sampling: %s\n",e.what());return 1;}
    std::puts("Sun VSM sampling: signed addressing, PCF boundary, slope, coarse and conventional fallback OK");return 0;
}
