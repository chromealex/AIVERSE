#ifdef NDEBUG
#undef NDEBUG
#endif
#include "engine/render/Macro.h"
#include "engine/render/MacroNormalBake.h"
#include "engine/render/MacroResidentNormalBake.h"
#include "engine/render/MacroReliefGpu.h"
#include "engine/render/MacroProjectedDetail.h"
#include "engine/render/MacroParticleMixShaders.h"
#include "engine/render/ModelShaders.h"
#include "engine/render/SubsurfaceShaders.h"
#include "engine/render/MacroCompositeShaders.h"
#include "engine/render/MacroSedimentSampling.h"
#include "engine/render/MacroFocus.h"
#include "engine/render/MacroMaterialAuthoring.h"
#include "engine/render/ModelMerge.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <string>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;
using namespace aiverse::render::macro;

static std::vector<uint8_t> flat(uint32_t w,uint32_t h) {
    std::vector<uint8_t> pixels(size_t(w)*h*4);
    for(size_t i=0;i<pixels.size();i+=4){
        pixels[i]=128;pixels[i+1]=128;pixels[i+2]=255;pixels[i+3]=255;
    }
    return pixels;
}
static uint8_t encode(float x) {return uint8_t(std::lround((std::clamp(x,-1.f,1.f)+1.f)*127.5f));}
static bool near(float a,float b,float e=1e-6f){return std::abs(a-b)<=e;}
static std::string tga(uint8_t r,uint8_t g,uint8_t b) {
    std::string image(18,'\0');
    image[2]=2;image[12]=2;image[14]=2;image[16]=32;image[17]=0x28;
    for(int i=0;i<4;++i){
        image+=char(b);image+=char(g);image+=char(r);image+=char(255);
    }
    return image;
}

static std::unique_ptr<Model> importMaterial(const std::string& material,std::vector<std::string>& warnings) {
    const std::string gltf=R"({"asset":{"version":"2.0"},"buffers":[{"byteLength":60,"uri":"mesh.bin"}],
        "bufferViews":[{"buffer":0,"byteLength":36},{"buffer":0,"byteOffset":36,"byteLength":24}],
        "accessors":[{"bufferView":0,"componentType":5126,"count":3,"type":"VEC3","min":[0,0,0],"max":[1,1,0]},
        {"bufferView":1,"componentType":5126,"count":3,"type":"VEC2"}],
        "images":[{"uri":"normal.tga"},{"uri":"height.tga"}],"textures":[{"source":0},{"source":1}],
        "meshes":[{"primitives":[{"attributes":{"POSITION":0,"TEXCOORD_0":1},"material":0}]}],
        "nodes":[{"mesh":0}],"scenes":[{"nodes":[0]}],"materials":[)"+material+"]}";
    const float data[]={0,0,0,1,0,0,0,1,0,0,0,1,0,0,1};
    return loadGltf("macro.gltf",gltf,[&](const std::string& path,std::string& out){
        if(path=="mesh.bin")out.assign(reinterpret_cast<const char*>(data),sizeof(data));
        else if(path=="normal.tga")out=tga(128,128,255);
        else if(path=="height.tga")out=tga(255,0,0);
        else return false;
        return true;
    },&warnings);
}

static void testMacroFocus(){
    const auto defaults=automaticMacroFocusSettings();
    assert(defaults.enabled&&defaults.focalPlaneSlope<0.f&&defaults.gradualFarDefocus);
    assert(!MacroFocusSettings{}.gradualFarDefocus);
    // Focal distance 50 mm, a protected 2 mm on the far side of the slab.
    assert(macroFarDefocus(.051f,.05f,.004f,.05f)==0.f);
    float previousCoc=0.f;
    for(int mm=3;mm<=150;++mm){
        const float coc=macroFarDefocus(.05f+.001f*float(mm),.05f,.004f,.05f);
        assert(coc>previousCoc&&coc-previousCoc<.025f);
        previousCoc=coc;
    }
    assert(std::abs(macroFarDefocus(.102f,.05f,.004f,.05f)-.5f)<.0001f);
    assert(macroFarDefocus(10.f,.05f,.004f,.05f)>.99f);
    MacroFocusFrame defaultFrame{3,.012f,2.f,false,true};
    const auto closeDefault=planMacroFocus(defaultFrame,defaults,.0001f,65.f);
    assert(closeDefault.valid&&closeDefault.referenceRadiusPixels>1.f);
    assert(macroFocusAtDistance(closeDefault,2.f).radiusPixels==0.f);
    MacroFocusFrame frame{0,1.f,50.f,true,true};
    MacroFocusSettings settings;
    assert(!planMacroFocus(frame,settings,-200.f,1000.f).valid);
    float previousRadius=0.f;
    for(uint8_t tier=1;tier<=3;++tier){
        frame.tier=tier;
        const auto plan=planMacroFocus(frame,settings,-200.f,1000.f);
        assert(plan.valid&&plan.autofocus&&plan.tier==tier&&
            plan.referenceRadiusPixels>previousRadius&&plan.referenceRadiusPixels<=settings.maxBlurPixels);
        previousRadius=plan.referenceRadiusPixels;
        assert(macroFarDefocus(.5f,1.f,.004f)==0.f);
        assert(macroFarDefocus(1.f,1.f,.004f)==0.f);
        assert(macroFarDefocus(1.001f,1.f,.004f)==0.f);
        assert(macroFarDefocus(1.004f,1.f,.004f)>.49f&&macroFarDefocus(1.004f,1.f,.004f)<.51f);
        assert(macroFarDefocus(1.1f,1.f,.004f)==1.f);
    }
    const auto close=planMacroFocus(frame,settings,-200.f,1000.f);
    frame.projectionY=2.f;
    const auto wide=planMacroFocus(frame,settings,-200.f,1000.f);
    assert(wide.referenceRadiusPixels<close.referenceRadiusPixels&&
        wide.referenceSharpRange>close.referenceSharpRange);
    frame.orthographic=false;frame.projectionY=2.f;frame.targetDistanceMetres=.02f;
    const auto perspective=planMacroFocus(frame,settings,.001f,100.f);
    assert(perspective.valid&&macroFocusAtDistance(perspective,.01f).radiusPixels>=
        macroFocusAtDistance(perspective,1.f).radiusPixels);
    settings.focusDistanceMetres=.04f;
    const auto fixed=planMacroFocus(frame,settings,.001f,100.f);
    assert(fixed.valid&&!fixed.autofocus&&fixed.focusDistance==.04f);
    settings.enabled=false;assert(!planMacroFocus(frame,settings,.001f,100.f).valid);
    settings.enabled=true;settings.strength=0;assert(!planMacroFocus(frame,settings,.001f,100.f).valid);
    settings.strength=1;settings.maxBlurPixels=1000;
    assert(planMacroFocus(frame,settings,.001f,100.f).radiusCapPixels==24.f);
    assert(settings.bokehMode==MacroBokehMode::AdaptiveDisk);
    settings.bokehMode=static_cast<MacroBokehMode>(255);
    assert(sanitizeMacroFocusSettings(settings).bokehMode==MacroBokehMode::AdaptiveDisk);
    settings.bokehMode=MacroBokehMode::AdaptiveDisk;
    assert(macroFocusBokehTapLimit(MacroBokehMode::LegacyRings)==24&&
        macroFocusBokehTapLimit(MacroBokehMode::UniformDisk)==24&&macroFocusBokehTapLimit(settings.bokehMode)==48);
    assert(macroFocusBokehExtraWeight(8.f,settings.bokehMode)==0.f&&
        macroFocusBokehExtraWeight(12.f,settings.bokehMode)==.5f&&
        macroFocusBokehExtraWeight(16.f,settings.bokehMode)==1.f&&
        macroFocusBokehExtraWeight(24.f,MacroBokehMode::UniformDisk)==0.f);
    assert(macroFocusBokehMix(.25f)==0.f&&macroFocusBokehMix(.75f)==.5f&&macroFocusBokehMix(1.25f)==1.f);
    assert(settings.bokehBudget==MacroBokehBudget::Automatic);
    const auto hd=planMacroBokeh(settings,1920,1080,true);
    const auto uhd=planMacroBokeh(settings,3840,2160,true);
    assert(hd.tapLimit==48&&hd.compactSmallRadius&&uhd.tapLimit==24&&uhd.compactSmallRadius);
    assert(macroBokehTimingAdaptive(settings,hd)&&macroBokehTimingAdaptive(settings,uhd));
    assert(!macroBokehTimingFresh(0,1,1)&&!macroBokehTimingFresh(1,0,1)&&
        !macroBokehTimingFresh(1,10,9)&&!macroBokehTimingFresh(1,10,19)&&macroBokehTimingFresh(1,10,18));
    MacroBokehGovernor governor{},other{};
    governor.reset(48,16.f,10);other.reset(24,16.f,10);
    assert(!governor.observe(10,25.,true)&&governor.cap==48);
    assert(governor.observe(11,25.,true)&&governor.cap==48);
    assert(!governor.observe(11,25.,true)&&governor.slowSamples==1);
    assert(governor.observe(12,25.,true)&&governor.cap==48);
    assert(governor.observe(13,25.,true)&&governor.cap==24&&governor.cooldown==4);
    assert(other.cap==24&&other.lastSequence==10);
    for(uint64_t seq=14;seq<=17;++seq)assert(governor.observe(seq,25.,true)&&governor.cap==24);
    assert(governor.observe(18,25.,true));
    assert(!governor.observe(19,25.,false)&&governor.slowSamples==0);
    assert(governor.observe(20,25.,true)&&governor.slowSamples==1);
    assert(governor.observe(22,25.,true)&&governor.slowSamples==1); // sequence gap
    assert(governor.observe(23,25.,true)&&governor.cap==24);
    assert(governor.observe(24,25.,true)&&governor.cap==12);
    for(uint64_t seq=25;seq<=28;++seq)assert(governor.observe(seq,8.,true)&&governor.cap==12);
    for(uint64_t seq=29;seq<40;++seq)assert(governor.observe(seq,8.,true)&&governor.cap==12);
    assert(governor.observe(40,8.,true)&&governor.cap==24);
    assert(!governor.observe(41,8.,false)&&governor.cap==24);
    for(uint64_t seq=42;seq<=45;++seq)assert(governor.observe(seq,8.,true)&&governor.cap==24);
    for(uint64_t seq=46;seq<57;++seq)assert(governor.observe(seq,8.,true)&&governor.cap==24);
    assert(governor.observe(57,8.,true)&&governor.cap==48);
    governor.reset(24,16.f,57);
    for(uint64_t seq=58;seq<=85;++seq)assert(governor.observe(seq,8.,true)&&governor.cap==24);
    governor.reset(48,16.f,85);
    assert(governor.observe(86,25.,true)&&governor.observe(87,16.,true)&&governor.slowSamples==0);
    settings.bokehTargetGpuMs=0.f;
    assert(!macroBokehTimingAdaptive(settings,hd));
    settings.bokehTargetGpuMs=100.f;
    assert(sanitizeMacroFocusSettings(settings).bokehTargetGpuMs==50.f);
    settings.bokehTargetGpuMs=std::numeric_limits<float>::quiet_NaN();
    assert(sanitizeMacroFocusSettings(settings).bokehTargetGpuMs==16.67f);
    settings.bokehTargetGpuMs=16.67f;
    assert(planMacroBokeh(settings,7680,4320,true).tapLimit==12);
    assert(planMacroBokeh(settings,1920,1080,false).tapLimit==24);
    assert(planMacroBokeh(settings,3840,2160,false).tapLimit==12);
    assert(planMacroBokeh(settings,0,1080,true).tapLimit==0);
    assert(macroFocusBokehMiddleWeight(3.f,hd)==0.f&&macroFocusBokehMiddleWeight(4.5f,hd)==.5f&&macroFocusBokehMiddleWeight(6.f,hd)==1.f);
    assert(macroFocusBokehPixelTapLimit(.2f,hd,settings.bokehMode)==0);
    assert(macroFocusBokehPixelTapLimit(3.f,hd,settings.bokehMode)==12);
    assert(macroFocusBokehPixelTapLimit(6.f,hd,settings.bokehMode)==24);
    assert(macroFocusBokehPixelTapLimit(9.f,hd,settings.bokehMode)==48);
    assert(macroFocusBokehPixelTapLimit(24.f,uhd,settings.bokehMode)==24);
    settings.bokehBudget=MacroBokehBudget::Economy;
    const auto economy=planMacroBokeh(settings,3840,2160,true);
    assert(economy.tapLimit==12&&macroFocusBokehPixelTapLimit(24.f,economy,settings.bokehMode)==12);
    settings.bokehBudget=MacroBokehBudget::MaximumQuality;
    const auto maximum=planMacroBokeh(settings,3840,2160,false);
    assert(maximum.tapLimit==48&&!maximum.compactSmallRadius&&macroFocusBokehPixelTapLimit(1.f,maximum,settings.bokehMode)==24);
    settings.bokehMode=MacroBokehMode::UniformDisk;
    assert(planMacroBokeh(settings,3840,2160,false).tapLimit==24);
    settings.bokehMode=MacroBokehMode::AdaptiveDisk;
    settings.bokehBudget=static_cast<MacroBokehBudget>(255);
    assert(sanitizeMacroFocusSettings(settings).bokehBudget==MacroBokehBudget::Automatic);
    settings.bokehBudget=MacroBokehBudget::Automatic;
    for(unsigned group=0;group<2;++group){
        float r2=0,sx=0,sy=0;
        for(unsigned j=0;j<12;++j){
            const auto v=macroFocusDiskTap(2*j+group);
            r2+=v[0]*v[0]+v[1]*v[1];sx+=v[0];sy+=v[1];
        }
        assert(std::abs(r2/12.f-.5f)<.03f&&std::abs(sx/12.f)<.1f&&std::abs(sy/12.f)<.1f);
    }
    for(unsigned n:{24u,48u}){
        float sx=0,sy=0,xx=0,yy=0;
        for(unsigned i=0;i<n;++i){
            const auto v=macroFocusDiskTap(i);
            const float rr=v[0]*v[0]+v[1]*v[1];
            assert(rr>0.f&&rr<1.f&&std::abs(rr-(float(i%24u)+.5f)/24.f)<1e-5f);
            sx+=v[0];sy+=v[1];xx+=v[0]*v[0];yy+=v[1]*v[1];
        }
        assert(std::abs(sx/n)<.03f&&std::abs(sy/n)<.03f);
        assert(std::abs((xx+yy)/n-.5f)<1e-5f&&std::abs(xx-yy)/n<.03f);
    }
    assert(macroFocusSpotRadius(settings,96,96)==3.f);
    assert(macroFocusSpotRadius(settings,4,10)==1.f&&macroFocusSpotRadius(settings,2,96)==0.f);
    settings.autofocusSpotPixels=100.f;
    assert(macroFocusSpotRadius(settings,96,96)==8.f);
    settings.autofocusSpotPixels=std::numeric_limits<float>::quiet_NaN();
    assert(macroFocusSpotRadius(settings,96,96)==3.f);
    std::array<float,9> spot{};spot.fill(.8f);
    spot[0]=.2f;assert(macroFocusSpotDepth(spot)==.8f);
    spot[3]=.21f;assert(macroFocusSpotDepth(spot)==.21f);
    assert(macroFocusSpotDepth(spot,false)==.8f);
    spot[4]=.1f;assert(macroFocusSpotDepth(spot)==.1f);
    spot.fill(1.f);spot[0]=.2f;assert(macroFocusSpotDepth(spot)==1.f);
    spot[1]=.25f;assert(macroFocusSpotDepth(spot)==.25f);
    spot[0]=std::numeric_limits<float>::quiet_NaN();spot[2]=-1.f;
    assert(macroFocusSpotDepth(spot)==1.f);
    spot[4]=.6f;assert(macroFocusSpotDepth(spot)==.6f);
    assert(macroFocusHistoryContinuous(0.)&&macroFocusHistoryContinuous(2.)&&!macroFocusHistoryContinuous(2.01));
    assert(macroFocusResponseAlpha(0.,.15f)==0.f&&macroFocusResponseAlpha(.1,0.f)==1.f);
    assert(macroFocusResponseAlpha(3.,.15f)==1.f);
    const float alpha=macroFocusResponseAlpha(.016,.15f);
    assert(alpha>0.f&&alpha<1.f&&macroFocusResponseAlpha(.032,.15f)>alpha);
    const auto first=filterMacroFocusSample(.01f,4.5f,{},alpha,false);
    const auto farther=filterMacroFocusSample(.04f,18.f,first,alpha,true);
    assert(farther.filteredDistance>first.filteredDistance&&farther.filteredDistance<farther.rawDistance);
    assert(farther.radiusCap>4.5f&&farther.radiusCap<18.f);
    assert(macroFocusProtectionDistance(farther)==.04f&&macroFarDefocus(.04f,macroFocusProtectionDistance(farther),.002f)==0.f);
    const auto closer=filterMacroFocusSample(.005f,2.f,farther,alpha,true);
    assert(closer.radiusCap==2.f&&macroFocusProtectionDistance(closer)==closer.filteredDistance);
    assert(filterMacroFocusSample(.04f,18.f,first,alpha,false).filteredDistance==.04f);
    settings.responseSeconds=-1.f;assert(sanitizeMacroFocusSettings(settings).responseSeconds==0.f);
    frame.projectionY=std::numeric_limits<float>::quiet_NaN();
    assert(!planMacroFocus(frame,settings,.001f,100.f).valid);
}
static void testProjectedDetail(){
    MaterialProfile p;p.mode=MaterialMode::Granular;p.maxDetail=3;
    p.tileMetresU=p.tileMetresV=.04f;p.maxDisplacementMetres=.00035f;
    p.grain.cellMetres=.001f;p.grain.minDiameter=.00065f;p.grain.maxDiameter=.00095f;
    p.grain.maxHeight=.00035f;p.appearance.strength=.8f;p.appearance.firstScaleMetres=.008f;
    assert(validMaterialProfile(p));
    const auto ortho=mat4::ortho(-.018f,.018f,-.018f,.018f,.01f,100.f,true);
    const auto scale=[&](int size){return projectedDetailPixelsPerMetre(ortho,mat4::identity(),
        {-.02f,-.02f,-1.f},{.02f,.02f,-1.f},size,size);};
    assert(projectedDetailMask(p,scale(8),32,32)==0);
    auto sediment=p;sediment.appearance.pattern=AppearancePattern::SedimentDark;
    assert(projectedDetailMask(sediment,scale(8),32,32)==screenDetailColour);
    assert(projectedDetailMask(sediment,10.,32,32)==0);
    assert(projectedDetailMask(p,scale(16),32,32)==screenDetailColour);
    assert(projectedDetailMask(p,scale(48),32,32)==(screenDetailColour|screenDetailHeight));
    assert(projectedDetailMask(p,scale(96),32,32)==screenDetailAll);
    assert(projectedDetailMask(p,scale(8),0,0)==screenDetailHeight);
    // Batch union is independent of member order; a distant leader cannot
    // downgrade a close surface and unknown GPU bounds preserve the cap.
    const auto distant=projectedDetailMask(p,scale(8),32,32);
    const auto close=projectedDetailMask(p,scale(96),32,32);
    assert((distant|close)==screenDetailAll&&(close|distant)==screenDetailAll);
    assert(gpuIcbScreenModeAllowed(true,true,0,0));
    assert(!gpuIcbScreenModeAllowed(true,false,0,0));
    assert(!gpuIcbScreenModeAllowed(true,true,screenDetailGrains,0));
    assert(gpuIcbScreenModeAllowed(true,true,screenDetailColour,1));
    assert(gpuIcbScreenModeAllowed(true,true,screenDetailGrains,2));
    assert(gpuIcbScreenModeAllowed(true,true,screenDetailHeight,3));
    assert(gpuIcbScreenModeAllowed(true,true,screenDetailHeight|screenDetailGrains,4));
    assert(!gpuIcbScreenModeAllowed(true,true,screenDetailHeight,4));
    assert(!gpuIcbScreenModeAllowed(false,true,screenDetailAll,4));
    assert(gpuIcbScreenModeAllowed(false,false,screenDetailAll,0));
    assert(std::abs(scale(96)/scale(48)-2.)<1e-6);
    const auto perspective=mat4::perspective(1.f,1.f,.01f,100.f,true);
    const auto near=projectedDetailPixelsPerMetre(perspective,mat4::identity(),{-.01f,-.01f,-1.f},{.01f,.01f,-1.f},96,96);
    const auto far=projectedDetailPixelsPerMetre(perspective,mat4::identity(),{-.01f,-.01f,-10.f},{.01f,.01f,-10.f},96,96);
    assert(std::isfinite(near)&&std::isfinite(far)&&near>9.*far);
    const auto eye=projectedDetailPixelsPerMetre(perspective,mat4::identity(),{-.01f,-.01f,-1.f},{.01f,.01f,1.f},96,96);
    assert(!std::isfinite(eye)&&projectedDetailMask(p,eye,32,32)==screenDetailAll);
    assert(!std::isfinite(projectedDetailPixelsPerMetre(ortho,mat4::identity(),{1,1,1},{0,0,0},96,96)));
    p.maxDetail=2;assert(projectedDetailMask(p,scale(96),32,32)==(screenDetailColour|screenDetailHeight));
    p.maxDetail=1;assert(projectedDetailMask(p,scale(96),32,32)==screenDetailColour);
    p.mode=MaterialMode::Off;assert(projectedDetailMask(p,eye,32,32)==0);
    assert(logicalScreenDetail(0)==0&&logicalScreenDetail(1)==1&&logicalScreenDetail(3)==2&&
           logicalScreenDetail(2)==3&&logicalScreenDetail(4)==3);
}

static void testThinMacroShaderComposition(){
    // Exercise the real paired injection anchors, not isolated snippets.
    using Inject = bool(*)(std::string&,std::string&);
    const Inject modes[]={injectAppearanceShaders,injectAnalyticShaders,
                          injectHeightReliefShaders,injectCompositeReliefShaders};
    for(size_t i=0;i<4;++i){
        std::string g=shaders::kModelFS,m=shaders::kModelMSL;
        assert(subsurface::injectGlsl(g)&&subsurface::injectMsl(m));
        assert(modes[i](g,m));
        assert(injectSedimentSampling(g,m));
        assert(g.find("textureGrad(t,p,x,y)")!=std::string::npos);
        assert(m.find("t.sample(smp,p,gradient2d(x,y))")!=std::string::npos);
        assert(g.find("AiverseSss sss =")!=std::string::npos);
        assert(m.find("AiverseSss sss =")!=std::string::npos);
        if(i>0){
            assert(g.find("sssT = m_sss4.y > 1.5 ? textureGrad")!=std::string::npos);
            assert(m.find("sssT = m.sss4.y > 1.5f ? tex2.sample(s2, macroHit.uv, gradient2d")!=std::string::npos);
            assert(g.find("gl_FragDepth = macroHit.depth")!=std::string::npos);
            assert(m.find("fragment MacroAnalyticOut fs_main(")!=std::string::npos);
        }
    }
}

static void testParticleLayoutSpecialization(){
    for(unsigned side : {1u,2u}){
        std::string v=shaders::kModelVS,g=shaders::kModelFS,m=shaders::kModelMSL;
        assert(injectCompositeReliefShaders(g,m));
        const unsigned native=side==1?10:3;
        assert(injectParticleMix(v,g,m,side,4,4,native,10));
        assert(g.find("uvec4(macro_keys.xyz,"+std::to_string(native)+"u)")!=std::string::npos);
        assert(m.find("uint4(macroAppearance.keys.xyz,"+std::to_string(native)+"u)")!=std::string::npos);
        if(side==2){
            assert(g.find("uvec4(pm_keys.xyz,10u)")!=std::string::npos);
            assert(m.find("uint4(owner.keys.xyz,10u)")!=std::string::npos);
        }
    }
}

static void testParticleMixImport(){
    const auto load=[](const std::string& fields,const std::string& secondary="{}"){
        std::vector<std::string> warnings;
        return importMaterial(R"({"extras":{"aiverseMacroParticleMix":)"+fields+"}},"+secondary,warnings);
    };
    auto pair=load(R"({"version":1,"material":1,"fraction":0.25,"weightSource":"COLOR_0.a","cellMetres":0.002,"seed":4294967295})");
    assert(pair&&pair->materials.size()>=2);
    const auto& mix=pair->materials[0].macroParticleMix;
    assert(mix.material==1&&mix.vertexAlpha&&mix.seed==UINT32_MAX&&mix.fraction==.25f&&near(mix.cellMetres,.002f));
    assert(pair->materials[0].macro.tileMetresU==1.f&&pair->materials[0].macro.tileMetresV==1.f);
    assert(mergeStaticPrimitives(*pair,{}).reason=="MACRO surface identity");
    for(const char* fields:{
        R"({"version":1,"material":0})", R"({"version":1,"material":2})",
        R"({"version":2,"material":1})", R"({"version":1,"material":1,"fraction":1.1})",
        R"({"version":1,"material":1,"cellMetres":0})", R"({"version":1,"material":1,"seed":-1})",
        R"({"version":1,"material":1,"weightSource":"invalid"})"}){
        pair=load(fields);
        assert(pair&&pair->materials[0].macroParticleMix.material==-1);
    }
    for(const char* second:{R"({"alphaMode":"BLEND"})",R"({"extras":{"aiverseMacroParticleMix":{"version":1,"material":0}}})"}){
        pair=load(R"({"version":1,"material":1})",second);
        assert(pair&&pair->materials[0].macroParticleMix.material==-1);
    }
}
int main(){
    testParticleMixImport();
    testParticleLayoutSpecialization();
    {
        std::vector<std::string> warnings;
        auto model=importMaterial(R"({"normalTexture":{"index":0},"extras":{"aiverseMacro":{"version":1,"mode":"granular","tileMetres":[0.04,0.04],"heightTexture":{"index":1}}}})",warnings);
        assert(model&&warnings.empty());
        const auto& m=model->materials[0];
        assert(m.macro.mode==MaterialMode::Granular&&m.macro.heightTex==1&&m.macroDerivedHeightTex<0);
        NormalHeightTile tile;assert(prepareMaterialRelief(*model,m,tile)&&tile.explicitHeight);
        assert(near(tile.heights[0],m.macro.maxDisplacementMetres));
        AnalyticGpuParams u;assert(packCompositeReliefGpu(m.macro,{0,0,1},true,true,u)&&u.shape[3]<0.f);
        assert(packHeightReliefGpu(m.macro,{0,0,1},true,true,u)&&u.grain[0]==0.f);
        assert(!residentNormalReliefRequested(m));
    }
    testProjectedDetail();
    testThinMacroShaderComposition();
    testMacroFocus();
    NormalTileInput in;
    in.width=32;in.height=16;
    in.tileMetresU=.32f;in.tileMetresV=.16f;in.maxDisplacementMetres=.02f;
    auto rgba=flat(in.width,in.height);
    in.normalRgba=rgba;
    NormalHeightTile result;
    assert(buildNormalHeightTile(in,result));
    for(auto h:result.heights)assert(h==0.f);
    assert(!result.explicitHeight);

    // Nontrivial analytic periodic height, unequal texture dimensions,
    // quantized normal input and metric slope integration.
    constexpr float tau=6.28318530718f;
    double sum=0;
    for(uint32_t y=0;y<in.height;++y)for(uint32_t x=0;x<in.width;++x){
        const float u=tau*(float(x)+.5f)/in.width,v=tau*(float(y)+.5f)/in.height;
        const float sx=.005f*tau/in.tileMetresU*std::cos(u);
        const float sy=.003f*tau/in.tileMetresV*std::cos(v);
        const auto n=normalize(float3{-sx,-sy,1});
        const auto i=(size_t(y)*in.width+x)*4;
        rgba[i]=encode(n.x);rgba[i+1]=encode(n.y);rgba[i+2]=encode(n.z);
    }
    assert(buildNormalHeightTile(in,result));
    for(uint32_t y=0;y<in.height;++y)for(uint32_t x=0;x<in.width;++x){
        const float u=tau*(float(x)+.5f)/in.width,v=tau*(float(y)+.5f)/in.height;
        const double expected=.005*std::sin(u)+.003*std::sin(v);
        const double error=result.heights[size_t(y)*in.width+x]-expected;
        sum+=error*error;
    }
    assert(std::sqrt(sum/result.heights.size())<.0003);
    ReliefSample a,b;
    assert(sampleNormalHeight(result,{.125f,.25f},a));
    assert(sampleNormalHeight(result,{-1.875f,2.25f},b));
    assert(near(a.heightMetres,b.heightMetres)&&near(a.tangentNormal.x,b.tangentNormal.x));
    in.maxDisplacementMetres=.001f;
    assert(buildNormalHeightTile(in,result)&&result.appliedHeightScale<1.f);
    for(auto h:result.heights)assert(std::abs(h)<=.001001f);
    in.normalXY=true;
    assert(buildNormalHeightTile(in,result)); // BC5-style decoded XY
    in.normalXY=false;
    in.normalScale=0;
    assert(buildNormalHeightTile(in,result));
    for(auto h:result.heights)assert(h==0);
    in.normalScale=1;

    auto height=flat(in.width,in.height);
    for(size_t i=0;i<height.size();i+=4)height[i]=255;
    in.heightRgba=height;
    assert(buildNormalHeightTile(in,result)&&result.explicitHeight);
    for(auto h:result.heights)assert(near(h,in.maxDisplacementMetres));
    const auto old=result.heights;
    in.heightRgba=std::span<const uint8_t>(height.data(),height.size()-1);
    assert(!buildNormalHeightTile(in,result)&&result.heights==old);
    MaterialProfile granular;granular.mode=MaterialMode::Granular;
    Patch reliefPatch;reliefPatch.surfaceId=11;reliefPatch.sideCells=8;
    assert(configureGranularPatch(granular,reliefPatch));
    Grain base;assert(sampleGrain(reliefPatch,1,2,base));
    MaterialGrainSample sample;
    assert(sampleMaterialGrain(granular,reliefPatch,1,2,result,{.25f,.5f},sample)==GrainSampleStatus::Present);
    assert(sample.grain.hash==base.hash&&near(sample.grain.localCentre.y,base.localCentre.y+in.maxDisplacementMetres));
    granular.density=0;
    assert(sampleMaterialGrain(granular,reliefPatch,1,2,result,{.25f,.5f},sample)==GrainSampleStatus::Absent);
    granular.density=1;
    reliefPatch.maxSurfaceDisplacementMetres=0;
    assert(sampleMaterialGrain(granular,reliefPatch,1,2,result,{.25f,.5f},sample)==GrainSampleStatus::Invalid);

    MaterialProfile p;
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"tileMetres":[0.3,0.2],"mode":"granular","maxDetail":2,"grain":{"seed":"18446744073709551615"}})"),-1,p));
    assert(p.mode==MaterialMode::Granular&&p.grain.seed==std::numeric_limits<uint64_t>::max()&&p.maxDetail==2);
    assert(p.grain.layoutVersion==1);
    MaterialProfile layout;
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"mode":"granular","tileMetres":[1,1],"grain":{"layoutVersion":2}})"),-1,layout));
    assert(layout.grain.layoutVersion==2);
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"mode":"granular","tileMetres":[1,1],"grain":{"layoutVersion":3}})"),-1,layout));
    assert(layout.grain.layoutVersion==3);
    assert(layout.grain.microShadowStrength==0.f);
    MaterialProfile packed;
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"mode":"granular","tileMetres":[1,1],"grain":{"layoutVersion":4}})"),-1,packed));
    assert(packed.grain.layoutVersion==4);
    MaterialProfile dense,fine;
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"mode":"granular","tileMetres":[0.032,0.032],"grain":{"layoutVersion":5,"cellMetres":0.00016,"minDiameter":0.00024,"maxDiameter":0.00032,"maxHeight":0.00022}})"),-1,dense));
    assert(dense.grain.layoutVersion==10&&analyticSurfaceEnabled(dense));
    MaterialProfile currentDense;
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"mode":"granular","tileMetres":[0.032,0.032],"grain":{"layoutVersion":10,"cellMetres":0.00016,"minDiameter":0.00024,"maxDiameter":0.00032,"maxHeight":0.00022}})"),-1,currentDense));
    assert(currentDense.grain==dense.grain);
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"mode":"normalHeight","tileMetres":[0.007,0.016],"maxDisplacementMetres":0.00004,"fineRelief":{"subdivisionsU":4,"subdivisionsV":2,"amplitudeMetres":0.000005,"twoSided":true}})"),1,fine));
    assert(fine.fineRelief.twoSided&&fine.fineRelief.subdivisionsU==4&&fine.fineRelief.subdivisionsV==2);
    AnalyticGpuParams fineGpu;
    assert(packHeightReliefGpu(fine,{0,0,1},true,true,fineGpu)&&fineGpu.grain[1]==4.f&&fineGpu.shape[0]==2.f&&fineGpu.shape[1]==1.f);
    auto invalidFine=fine;invalidFine.fineRelief.amplitudeMetres=fine.maxDisplacementMetres;
    assert(!validMaterialProfile(invalidFine));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"mode":"granular","tileMetres":[1,1],"grain":{"layoutVersion":4,"maxDiameter":0.0006}})"),-1,packed));
    MaterialProfile shaded;
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"mode":"granular","tileMetres":[1,1],"grain":{"layoutVersion":3,"microShadowStrength":0.65}})"),-1,shaded));
    assert(shaded.grain.microShadowStrength==.65f);
    for(const char* bad:{"-0.1","1.1","\"0.5\""}){
        const std::string source=std::string(R"({"version":1,"mode":"granular","tileMetres":[1,1],"grain":{"microShadowStrength":)")+bad+"}}";
        assert(!parseMaterialProfile(Json::parse(source),-1,shaded)&&shaded.grain.microShadowStrength==.65f);
    }
    for(const char* invalid:{"0","11","1.5","\"2\""}){
        const std::string source=std::string(R"({"version":1,"mode":"granular","tileMetres":[1,1],"grain":{"layoutVersion":)")+invalid+"}}";
        assert(!parseMaterialProfile(Json::parse(source),-1,layout)&&layout.grain.layoutVersion==3);
    }
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"mode":"normal","tileMetres":[0,1]})"),-1,p));
    assert(p.mode==MaterialMode::Granular);
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"mode":"normal","tileMetres":[1,1],"maxDetail":2.5})"),-1,p));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"mode":"normalHeight","tileMetres":[1,1]})"),-1,p));

    MaterialProfile appearance;
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"tileMetres":[1,1],"appearance":{"strength":0.6,"chroma":0.3,"firstScaleMetres":0.002,"minScaleMetres":0.0000001,"persistence":0.9,"maxOctaves":20,"grainMix":0.8,"grainTint":0.4}})"),-1,appearance));
    assert(near(appearance.appearance.strength,.6f)&&appearance.appearance.maxOctaves==20);
    assert(near(appearance.appearance.grainMix,.8f)&&near(appearance.appearance.grainTint,.4f));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"tileMetres":[1,1],"appearance":{"grainMix":-0.1}})"),-1,appearance));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"tileMetres":[1,1],"appearance":{"maxOctaves":25}})"),-1,appearance));
    assert(appearance.appearance.maxOctaves==20);
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"tileMetres":[1,1],"appearance":{"strength":1.1}})"),-1,appearance));

    // Presets expand to existing geometry/appearance routes, never PBR optics.
    for(unsigned i=0;i<=uint8_t(MicrostructurePreset::ClearIceSlab);++i){
        auto kind=static_cast<MicrostructurePreset>(i);
        auto preset=microstructurePreset(kind);
        assert(validMaterialProfile(preset));
        MicrostructurePreset parsed{};
        assert(parseMicrostructurePreset(microstructurePresetName(kind),parsed)&&parsed==kind);
        if(preset.mode==MaterialMode::Granular)
            assert(analyticSurfaceEnabled(preset));
    }
    MaterialProfile wood,metal,glass,sand,legacy;
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"preset":"wood","tileMetres":[0.3,0.2]})"),-1,wood));
    assert(wood.mode==MaterialMode::Granular&&wood.maxDetail==3&&wood.grain.layoutVersion==5&&wood.appearance.pattern==AppearancePattern::FibresU);
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"preset":"brushedMetal","tileMetres":[1,1],"appearance":{"pattern":"brushedV","strength":0.2}})"),-1,metal));
    assert(metal.maxDetail==1&&metal.appearance.pattern==AppearancePattern::BrushedV&&metal.appearance.strength==.2f);
    assert(metal.appearance.roughnessVariation==.45f&&metal.appearance.anisotropy==.8f);
    MaterialProfile optical;
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"tileMetres":[1,1],"maxDetail":1,"appearance":{"strength":0,"roughnessVariation":0.5,"anisotropy":0.8,"pattern":"brushedV"}})"),-1,optical));
    assert(optical.appearance.strength==0.f&&appearanceEnabled(optical)&&microfacetEnabled(optical));
    assert(projectedDetailMask(optical,4./optical.appearance.firstScaleMetres,64,64)&screenDetailColour);
    assert(!(projectedDetailMask(optical,1./optical.appearance.firstScaleMetres,64,64)&screenDetailColour));
    assert(validateLibraryMacroProfile(Json::parse(R"({"version":1,"preset":"brushedMetal","tileMetres":[1,1],"appearance":{"strength":0,"roughnessVariation":0.6,"anisotropy":0.7}})"),optical));
    assert(optical.appearance.roughnessVariation==.6f&&optical.appearance.anisotropy==.7f);
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"tileMetres":[1,1],"appearance":{"anisotropy":1.1}})"),-1,optical));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"tileMetres":[1,1],"appearance":{"roughnessVariation":-0.1}})"),-1,optical));
    assert(!validateLibraryMacroProfile(Json::parse(R"({"version":1,"mode":"off","appearance":{"anisotropy":"0.5"}})"),optical));
    assert(optical.appearance.anisotropy==.7f);
    MaterialProfile dielectric;
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"tileMetres":[1,1],"maxDetail":1,"appearance":{"strength":0,"dielectricIor":1.31,"diffuseCoupling":0.65}})"),-1,dielectric));
    assert(appearanceEnabled(dielectric)&&microOpticsEnabled(dielectric)&&!microfacetEnabled(dielectric));
    assert(projectedDetailMask(dielectric,4./dielectric.appearance.firstScaleMetres,64,64)&screenDetailColour);
    assert(!(projectedDetailMask(dielectric,1./dielectric.appearance.firstScaleMetres,64,64)&screenDetailColour));
    assert(validateLibraryMacroProfile(Json::parse(R"({"version":1,"preset":"frostedGlass","tileMetres":[1,1]})"),dielectric));
    assert(dielectric.mode==MaterialMode::Normal&&dielectric.maxDetail==1&&dielectric.appearance.dielectricIor==1.5f);
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"tileMetres":[1,1],"appearance":{"dielectricIor":0.9}})"),-1,dielectric));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"tileMetres":[1,1],"appearance":{"dielectricIor":2.6}})"),-1,dielectric));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"tileMetres":[1,1],"appearance":{"diffuseCoupling":1.1}})"),-1,dielectric));
    assert(!validateLibraryMacroProfile(Json::parse(R"({"version":1,"mode":"off","appearance":{"dielectricIor":"1.31"}})"),dielectric));
    assert(dielectric.appearance.dielectricIor==1.5f);
    MaterialProfile slab;
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"preset":"clearGlassSlab","tileMetres":[1,1],"transmission":{"thicknessMetres":0.012,"absorptionR":20}})"),-1,slab));
    assert(transmissionEnabled(slab)&&!appearanceEnabled(slab)&&slab.maxDetail==1&&slab.transmission.ior==1.5f&&slab.transmission.absorptionR==20.f);
    assert(validateLibraryMacroProfile(Json::parse(R"({"version":1,"preset":"clearIceSlab","tileMetres":[1,1]})"),slab));
    assert(slab.transmission.ior==1.31f&&transmissionEnabled(slab));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"preset":"clearGlassSlab","tileMetres":[1,1],"maxDetail":2})"),-1,slab));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"preset":"clearGlassSlab","tileMetres":[1,1],"transmission":{"ior":0.9}})"),-1,slab));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"preset":"clearGlassSlab","tileMetres":[1,1],"transmission":{"thicknessMetres":1.1}})"),-1,slab));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"preset":"clearGlassSlab","tileMetres":[1,1],"transmission":{"absorptionB":-1}})"),-1,slab));
    assert(!validateLibraryMacroProfile(Json::parse(R"({"version":1,"preset":"clearGlassSlab","tileMetres":[1,1],"transmission":{"unknown":1}})"),slab));
    assert(slab.transmission.ior==1.31f);
    MaterialProfile coated;
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"preset":"wood","tileMetres":[1,1],"coating":{"kind":"snow","coverage":0.65,"thicknessMetres":0.005,"scaleMetres":0.01}})"),-1,coated));
    assert(coated.mode==MaterialMode::Granular&&coated.grain.layoutVersion==5&&
        coatingEnabled(coated)&&coated.coating.kind==CoatingKind::Snow&&coated.coating.coverage==.65f);
    assert(validateLibraryMacroProfile(Json::parse(R"({"version":1,"tileMetres":[1,1],"maxDetail":1,"coating":{"kind":"wet","coverage":0.8,"thicknessMetres":0.0001}})"),coated));
    assert(appearanceEnabled(coated)&&coatingEnabled(coated)&&coated.appearance.strength==0.f);
    assert(projectedDetailMask(coated,1.,64,64)&screenDetailColour);
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"tileMetres":[1,1],"coating":{"kind":"unknown","coverage":1}})"),-1,coated));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"tileMetres":[1,1],"coating":{"kind":"dust","coverage":1.1}})"),-1,coated));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"tileMetres":[1,1],"coating":{"kind":"snow","thicknessMetres":0.06}})"),-1,coated));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"tileMetres":[1,1],"coating":{"kind":"dust","scaleMetres":0.000001}})"),-1,coated));
    assert(!validateLibraryMacroProfile(Json::parse(R"({"version":1,"mode":"off","coating":{"kind":"rust","coverage":"0.5"}})"),coated));
    assert(!validateLibraryMacroProfile(Json::parse(R"({"version":1,"preset":"clearGlassSlab","tileMetres":[1,1],"coating":{"kind":"dust","coverage":1}})"),coated));
    assert(coated.coating.kind==CoatingKind::Wet);
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"preset":"glass"})"),-1,glass)&&glass.mode==MaterialMode::Off);
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"mode":"off"})"),-1,glass)&&glass.mode==MaterialMode::Off);
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"preset":"wood","mode":"off"})"),-1,glass)&&glass.mode==MaterialMode::Off);
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"preset":"sand","tileMetres":[1,1]})"),-1,sand)&&analyticSurfaceEnabled(sand));
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"tileMetres":[1,1]})"),-1,legacy)&&legacy.appearance.pattern==AppearancePattern::Isotropic);
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"preset":"unknown","tileMetres":[1,1]})"),-1,wood));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"preset":"wood","tileMetres":[1,1],"appearance":{"pattern":2}})"),-1,wood));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"preset":"wood","tileMetres":[1,1],"appearance":{"pattern":"unknown"}})"),-1,wood));
    assert(wood.appearance.pattern==AppearancePattern::FibresU);
    assert(validateLibraryMacroProfile(Json::parse(R"({"version":1,"preset":"wood","tileMetres":[1,1],"appearance":{"pattern":"fibresV"}})"),wood));
    assert(wood.appearance.pattern==AppearancePattern::FibresV);
    assert(!validateLibraryMacroProfile(Json::parse(R"({"version":1,"mode":"off","preset":"wood","appearance":{"pattern":"bad"}})"),wood));

    MaterialProfile fibre;
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"preset":"wood","tileMetres":[1,1],"grain":{"layoutVersion":6}})"),-1,fibre));
    assert(fibre.grain.layoutVersion==6&&analyticSurfaceEnabled(fibre));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"preset":"wood","tileMetres":[1,1],"grain":{"minAspect":0.3}})"),-1,fibre));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"preset":"wood","tileMetres":[1,1],"grain":{"maxDiameter":0.002}})"),-1,fibre));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"preset":"wood","tileMetres":[1,1],"grain":{"minAspect":0.01}})"),-1,fibre));
    assert(fibre.grain.layoutVersion==6);
    auto colourless=fibre;colourless.appearance.strength=0;
    const double ppm=3./fibre.grain.maxDiameter;
    assert(!(projectedDetailMask(colourless,ppm,64,64)&screenDetailGrains));
    assert(projectedDetailMask(colourless,4./grainMaximumTransverseMetres(fibre.grain),64,64)&screenDetailGrains);

    MaterialProfile pore,snow,packedSnow,frost,ice;
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"preset":"porousStone","tileMetres":[1,1]})"),-1,pore));
    assert(pore.grain.layoutVersion==7&&poreLayout(pore.grain.layoutVersion)&&analyticSurfaceEnabled(pore));
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"preset":"porousConcrete","tileMetres":[1,1]})"),-1,pore)&&pore.grain.layoutVersion==7);
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"preset":"leather","tileMetres":[1,1]})"),-1,pore)&&pore.grain.layoutVersion==7);
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"preset":"leather","tileMetres":[1,1],"grain":{"maxDiameter":0.001}})"),-1,pore));
    assert(validateLibraryMacroProfile(Json::parse(R"({"version":1,"preset":"porousStone","tileMetres":[1,1]})"),pore));
    const auto rimWidth=grainMaximumTransverseMetres(pore.grain);
    assert(near(rimWidth,pore.grain.maxDiameter*poreRimWidthRatio));
    assert(!(projectedDetailMask(pore,3./pore.grain.maxDiameter,64,64)&screenDetailGrains));
    assert(projectedDetailMask(pore,4./rimWidth,64,64)&screenDetailGrains);
    Patch porePatch;porePatch.surfaceId=12;porePatch.sideCells=8;porePatch.profile=pore.grain;
    assert(validatePatch(porePatch));
    Grain solidProxy;
    assert(!sampleGrain(porePatch,0,0,solidProxy));
    ViewConfig poreView;poreView.frustumCull=false;
    ViewPlan porePlan;
    assert(planView(porePatch,poreView,porePlan)&&porePlan.aggregateGrains==64&&porePlan.explicitGrains==0);
    assert(!configureGranularPatch(pore,porePatch));
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"preset":"snow","tileMetres":[1,1]})"),-1,snow));
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"preset":"packedSnow","tileMetres":[1,1]})"),-1,packedSnow));
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"preset":"frost","tileMetres":[1,1]})"),-1,frost));
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"preset":"ice"})"),-1,ice));
    assert(analyticSurfaceEnabled(snow)&&analyticSurfaceEnabled(frost)&&snow.grain.cellMetres>frost.grain.cellMetres);
    assert(snow.appearance.chroma==0.f&&snow.grain.microShadowStrength<sand.grain.microShadowStrength);
    assert(packedSnow.mode==MaterialMode::Normal&&packedSnow.maxDetail==2&&!analyticSurfaceEnabled(packedSnow));
    assert(ice.mode==MaterialMode::Off&&frost.grain.layoutVersion==8);
    assert(snow.appearance.dielectricIor==1.31f&&frost.appearance.dielectricIor==1.31f&&packedSnow.appearance.diffuseCoupling>0.f);
    MaterialProfile crystals,flakes;
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"preset":"iceCrystals","tileMetres":[0.1,0.1]})"),-1,crystals));
    assert(parseMaterialProfile(Json::parse(R"({"version":1,"preset":"snowflakes","tileMetres":[0.1,0.1]})"),-1,flakes));
    assert(crystals.grain.layoutVersion==8&&flakes.grain.layoutVersion==9&&
        analyticSurfaceEnabled(crystals)&&analyticSurfaceEnabled(flakes));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"preset":"snowflakes","tileMetres":[1,1],"grain":{"minAspect":0.8}})"),-1,flakes));
    assert(!parseMaterialProfile(Json::parse(R"({"version":1,"preset":"snowflakes","tileMetres":[1,1],"grain":{"maxDiameter":0.003}})"),-1,flakes));
    assert(validateLibraryMacroProfile(Json::parse(R"({"version":1,"preset":"snowflakes","tileMetres":[1,1]})"),flakes));
    const auto branchWidth=grainMaximumTransverseMetres(flakes.grain);
    assert(near(branchWidth,flakes.grain.maxDiameter*snowflakeFeatureRatio));
    assert(!(projectedDetailMask(flakes,3./flakes.grain.maxDiameter,64,64)&screenDetailGrains));
    assert(projectedDetailMask(flakes,4./branchWidth,64,64)&screenDetailGrains);
    auto crystalPatch=porePatch;crystalPatch.profile=flakes.grain;
    assert(validatePatch(crystalPatch)&&!sampleGrain(crystalPatch,0,0,solidProxy));
    ViewPlan crystalPlan;
    assert(planView(crystalPatch,poreView,crystalPlan)&&crystalPlan.aggregateGrains==64&&crystalPlan.explicitGrains==0);
    assert(!configureGranularPatch(flakes,crystalPatch));

    // Derived RG16 chart: zero is exactly representable and all physical
    // values round trip within half a quantization step.
    const float bound=.002f;
    assert(encodeDerivedRelief(0,bound)==32768);
    assert(decodeDerivedRelief(128,0,bound)==0);
    assert(encodeDerivedRelief(-bound,bound)==1&&encodeDerivedRelief(bound,bound)==65535);
    for(int i=-1000;i<=1000;++i){
        const float h=bound*float(i)/1000.f;
        const auto code=encodeDerivedRelief(h,bound);
        assert(std::abs(decodeDerivedRelief(uint8_t(code>>8),uint8_t(code),bound)-h)<=bound/32767.f*.501f+1e-10f);
    }

    for(uint32_t code=1;code<=65535;++code){
        const auto h=decodeDerivedRelief(uint8_t(code>>8),uint8_t(code&255),bound);
        assert(encodeDerivedRelief(h,bound)==code);
    }
    Model bakedModel;
    bakedModel.images.resize(1);
    bakedModel.images[0].width=32;bakedModel.images[0].height=16;
    bakedModel.images[0].rgba=rgba;
    Material baked;baked.normalTex=0;baked.macro.mode=MaterialMode::Normal;
    baked.macro.tileMetresU=.32f;baked.macro.tileMetresV=.16f;
    baked.macro.maxDisplacementMetres=.02f;
    NormalHeightTile reference;
    assert(prepareMaterialRelief(bakedModel,baked,reference));
    std::string bakeError;
    assert(prepareNormalReliefImage(bakedModel,baked,&bakeError)&&bakeError.empty());
    assert(baked.macro.heightTex==-1&&baked.macroDerivedHeightTex==1&&bakedModel.images.size()==2);
    const auto& derived=bakedModel.images[1];
    assert(derived.nearest&&derived.repeat&&!derived.preserveAlphaCoverage);
    assert(!derived.textureCache&&!derived.borrowedTexture&&derived.textureKey.empty()&&derived.macroNormalRelief);
    assert(derivedMacroReliefMatches(derived,bakedModel.images[0],baked));
    for(size_t i=0;i<reference.heights.size();++i)
        assert(std::abs(decodeDerivedRelief(derived.rgba[i*4],derived.rgba[i*4+1],baked.macro.maxDisplacementMetres)-
               reference.heights[i])<=baked.macro.maxDisplacementMetres/32767.f*.501f+1e-9f);
    // The resident library path uses the identical normal solver and
    // RG16 encoding, but only the generation actually uploaded, not a
    // later decode of the same filename. No real GPU handle is used here.
    {
        Image source;source.name="content/textures/normal.png";
        source.width=32;source.height=16;source.tex={301};
        source.sharedRgba=std::make_shared<const std::vector<uint8_t>>(rgba);
        source.sourcePixelGeneration=source.sharedRgba;
        Image resident;
        assert(makeResidentNormalReliefImage(source,baked,source.name,resident,&bakeError));
        assert(resident.rgba==derived.rgba&&derivedMacroReliefMatches(resident,source,baked));
        assert(!resident.tex.valid()&&!resident.textureCache&&resident.nearest&&resident.repeat);
        const auto saved=resident.rgba;
        assert(!makeResidentNormalReliefImage(source,baked,"content/textures/other.png",resident,&bakeError));
        source.borrowedTexture=true;
        assert(!makeResidentNormalReliefImage(source,baked,source.name,resident));
        source.textureLease=std::make_shared<int>(0);
        assert(makeResidentNormalReliefImage(source,baked,source.name,resident));
        source.gpuCompressed=true;
        assert(!makeResidentNormalReliefImage(source,baked,source.name,resident));
        source.gpuCompressed=false;
        source.sharedRgba.reset();assert(source.sourcePixelGeneration.expired());
        assert(derivedMacroReliefMatches(resident,source,baked));
        // A newly decoded file without proof that these bytes were
        // uploaded must not resurrect the evicted generation.
        source.sharedRgba=std::make_shared<const std::vector<uint8_t>>(rgba);
        assert(!makeResidentNormalReliefImage(source,baked,source.name,resident,&bakeError));
        assert(resident.rgba==saved&&!bakeError.empty());
        source.sourcePixelGeneration=source.sharedRgba;
        assert(!derivedMacroReliefMatches(resident,source,baked));
        assert(makeResidentNormalReliefImage(source,baked,source.name,resident));
        assert(derivedMacroReliefMatches(resident,source,baked));
    }
    Material copy=baked;copy.macroDerivedHeightTex=-1;
    assert(prepareNormalReliefImage(bakedModel,copy)&&copy.macroDerivedHeightTex==1&&bakedModel.images.size()==2);
    copy.normalScale=.5f;
    assert(prepareNormalReliefImage(bakedModel,copy)&&copy.macroDerivedHeightTex==2&&bakedModel.images.size()==3);
    assert(!derivedMacroReliefMatches(bakedModel.images[1],bakedModel.images[0],copy));
    auto& normalSource=bakedModel.images[0];
    normalSource.tex={201};bakedModel.images[1].tex={202};
    assert(resolvedHeightReliefTexture(bakedModel,baked).id==202);
    const auto savedGeneration=normalSource.sourcePixelGeneration;
    normalSource.sharedRgba.reset(); // normal upload can evict CPU pixels
    assert(normalSource.sourcePixelGeneration.expired());
    assert(resolvedHeightReliefTexture(bakedModel,baked).id==202);
    normalSource.sharedRgba=std::make_shared<const std::vector<uint8_t>>(rgba);
    normalSource.sourcePixelGeneration=normalSource.sharedRgba;
    assert(!sameImagePixelGeneration(savedGeneration,normalSource.sourcePixelGeneration));
    assert(!resolvedHeightReliefTexture(bakedModel,baked).valid());
    normalSource.sourcePixelGeneration=savedGeneration;
    auto stale=baked;stale.macro.maxDisplacementMetres*=.5f;
    assert(!resolvedHeightReliefTexture(bakedModel,stale).valid());
    stale=baked;setImportedMaterialImage(stale,&Material::normalTex,-1);
    assert(stale.macroDerivedHeightTex==-1);
    stale=baked;stale.macro.maxDetail=1;
    assert(!heightReliefMaterialEnabled(stale));
    assert(!prepareNormalReliefImage(bakedModel,stale,&bakeError)&&!bakeError.empty());
    assert(bakedModel.findImage(bakedModel.images[1].name)==-1);
    Material badBinding;badBinding.baseTex=1;badBinding.normalTex=1;badBinding.graphTextures[0]=1;
    assert(!resolveMaterialImage(bakedModel,badBinding,&Material::baseTex));
    assert(!resolveMaterialImage(bakedModel,badBinding,&Material::normalTex));
    assert(!resolvedGraphSourceTexture(bakedModel,badBinding,0).valid());

    Model limited;limited.images.resize(1);limited.images[0].width=limited.images[0].height=2;
    limited.images[0].rgba=flat(2,2);
    Material tiny;tiny.normalTex=0;tiny.macro.mode=MaterialMode::Normal;
    for(uint32_t i=0;i<maxDerivedReliefImages;++i){
        tiny.normalScale=float(i)*.1f;
        assert(prepareNormalReliefImage(limited,tiny));
    }
    tiny.normalScale=4.f;
    assert(!prepareNormalReliefImage(limited,tiny)&&tiny.macroDerivedHeightTex==-1);
    assert(limited.images.size()==size_t(maxDerivedReliefImages)+1);

    std::vector<std::string> warnings;
    auto model=importMaterial(R"({"normalTexture":{"index":0},"extras":{"aiverseMacro":{"version":1,"mode":"normal","tileMetres":[0.2,0.2]}}})",warnings);
    assert(model&&model->materials[0].macro.mode==MaterialMode::Normal);
    assert(prepareMaterialRelief(*model,model->materials[0],result)&&!result.explicitHeight);
    const auto& importedNormal=model->materials[0];
    assert(importedNormal.macro.heightTex==-1&&importedNormal.macroDerivedHeightTex>=0);
    const auto& importedRelief=model->images[size_t(importedNormal.macroDerivedHeightTex)];
    assert(importedRelief.macroNormalRelief&&importedRelief.rgba.size()==16);
    for(size_t i=0;i<importedRelief.rgba.size();i+=4)
        assert(decodeDerivedRelief(importedRelief.rgba[i],importedRelief.rgba[i+1],
            importedNormal.macro.maxDisplacementMetres)==0);
    model=importMaterial(R"({"normalTexture":{"index":0},"extras":{"aiverseMacro":{"version":1,"mode":"normalHeight","tileMetres":[0.2,0.2],"heightTexture":{"index":1}}}})",warnings);
    assert(model&&model->materials[0].macro.mode==MaterialMode::NormalHeight);
    assert(model->materials[0].macroDerivedHeightTex==-1);
    assert(prepareMaterialRelief(*model,model->materials[0],result)&&result.explicitHeight);
    assert(near(result.heights[0],model->materials[0].macro.maxDisplacementMetres));
    assert(mergeStaticPrimitives(*model,{}).reason=="MACRO surface identity");
    model=importMaterial(R"({"normalTexture":{"index":0},"extras":{"aiverseMacro":{"version":1,"mode":"granular","tileMetres":[0.2,0.2]}}})",warnings);
    assert(model&&model->materials[0].macro.mode==MaterialMode::Granular);
    const auto& importedGrains=model->materials[0];
    assert(importedGrains.macro.heightTex==-1&&importedGrains.macroDerivedHeightTex>=0);
    assert(model->images[size_t(importedGrains.macroDerivedHeightTex)].macroNormalRelief);
    assert(analyticSurfaceEnabled(importedGrains.macro)&&heightReliefMaterialEnabled(importedGrains));

    model=importMaterial(R"({"extras":{"aiverseMacro":{"version":1,"mode":"normal","tileMetres":[0.2,0.2]}}})",warnings);
    assert(model&&model->materials[0].macro.mode==MaterialMode::Off&&!warnings.empty());
    assert(!prepareMaterialRelief(*model,model->materials[0],result));
    model=importMaterial(R"({"normalTexture":{"index":0}})",warnings);
    assert(model&&model->materials[0].macro.mode==MaterialMode::Off);

    Patch patch;patch.surfaceId=1;patch.sideCells=8;
    ViewConfig view;view.frustumCull=false;view.orthographic=true;view.pixelScale=30000;
    ViewPlan plan;
    Material material;material.macro.mode=MaterialMode::Normal;material.macro.maxDetail=1;
    view=materialViewConfig(material,view);
    assert(view.maxDetail==DetailLevel::Macro1);
    assert(planView(patch,view,plan)&&plan.regions.size()==1&&plan.regions[0].detailLevel()==DetailLevel::Macro1);
    view.maxDetail=DetailLevel::Macro2;
    assert(planView(patch,view,plan)&&plan.regions[0].detailLevel()==DetailLevel::Macro2);
    view.maxDetail=DetailLevel::Base;
    assert(planView(patch,view,plan)&&plan.explicitGrains==0&&plan.aggregateGrains==64);
    return 0;
}
