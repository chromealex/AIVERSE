#include "examples/spectrafx/functional_fire.h"
#include "engine/fx/SpectraFunctionalVolume.h"
#include "tests/spectrafx_functional_ray_plan_test.h"
#include "tests/spectrafx_functional_ray_bins_test.h"
#include "tests/spectrafx_functional_screen_quality_test.h"
#include "tests/spectrafx_functional_continuous_quality_test.h"
#include "tests/spectrafx_functional_timing_quality_test.h"
#include "tests/spectrafx_functional_filtered_lod_test.h"
#include "tests/spectrafx_functional_spatial_index_test.h"
#include "tests/spectrafx_functional_batch_test.h"
#include "tests/spectrafx_functional_batch_tiles_test.h"
#include "tests/spectrafx_functional_scene_scheduler_test.h"
#include "tests/spectrafx_functional_asset_test.h"
#include "tests/spectrafx_functional_mixed_presentation_test.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
using namespace nemi::spectra::functional;
#if defined(NEMI_FUNCTIONAL_REPRO_TRACE_ASSERT)
static const char* activeContract="main";
#if defined(__GNUC__) && !defined(__clang__)
__attribute__((noinline,noclone))
#endif
[[noreturn]] static void failAt(int line,const char* expression){
    std::fprintf(stderr,"functional volume assertion: group=%s line=%d expression=%s\n",
                 activeContract,line,expression);
    std::fflush(stderr);
    std::abort();
}
// Header contract suites use the existing function-pointer callback.
static void check(bool b){if(!b)failAt(0,"suite callback");}
#define NEMI_FUNCTIONAL_CONTRACT(name) do { activeContract=#name; \
    nemi::spectra::functional::tests::name(check); } while(false)
// In the main body every assertion retains its expression and unique failure
// argument, including checks on the same line. Do not rely on a shared abort PC.
#define check(...) do { if(!(__VA_ARGS__))failAt(__LINE__,#__VA_ARGS__); } while(false)
#else
static void check(bool b){if(!b)std::abort();}
#endif
int main(){
#if defined(NEMI_FUNCTIONAL_REPRO_TRACE_ASSERT)
    NEMI_FUNCTIONAL_CONTRACT(rayPlanContracts);
    NEMI_FUNCTIONAL_CONTRACT(rayBinContracts);
    NEMI_FUNCTIONAL_CONTRACT(screenQualityContracts);
    NEMI_FUNCTIONAL_CONTRACT(continuousQualityContracts);
    NEMI_FUNCTIONAL_CONTRACT(timingQualityContracts);
    NEMI_FUNCTIONAL_CONTRACT(filteredLodContracts);
    NEMI_FUNCTIONAL_CONTRACT(spatialIndexContracts);
    NEMI_FUNCTIONAL_CONTRACT(batchContracts);
    NEMI_FUNCTIONAL_CONTRACT(batchTileContracts);
    NEMI_FUNCTIONAL_CONTRACT(sceneSchedulerContracts);
    NEMI_FUNCTIONAL_CONTRACT(functionalAssetContracts);
    NEMI_FUNCTIONAL_CONTRACT(mixedPresentationContracts);
    activeContract="main";
#else
    nemi::spectra::functional::tests::rayPlanContracts(check);
    nemi::spectra::functional::tests::rayBinContracts(check);
    nemi::spectra::functional::tests::screenQualityContracts(check);
    nemi::spectra::functional::tests::continuousQualityContracts(check);
    nemi::spectra::functional::tests::timingQualityContracts(check);
    nemi::spectra::functional::tests::filteredLodContracts(check);
    nemi::spectra::functional::tests::spatialIndexContracts(check);
    nemi::spectra::functional::tests::batchContracts(check);
    nemi::spectra::functional::tests::batchTileContracts(check);
    nemi::spectra::functional::tests::sceneSchedulerContracts(check);
    nemi::spectra::functional::tests::functionalAssetContracts(check);
    nemi::spectra::functional::tests::mixedPresentationContracts(check);
#endif
    Definition d; Part p; p.center={0,0,0};p.radius={1,1,1};
    p.start=1;p.duration=2;p.period=3;p.density=2;p.temperature=3;p.emission={4,2,1};
    p.strength={0,1,0,.5f};d.parts[d.count++]=p;
    Field f; Sample s;
#if defined(NEMI_FUNCTIONAL_REPRO_ORIGINAL_ASSERT)
    // Keep the reported expression and layout available for native ARM64
    // reproduction, since diagnostic output can mask the failure.
#if defined(NEMI_FUNCTIONAL_REPRO_SPLIT_ASSERT)
    // Keep the original conditions; distinct source lines make the optimized
    // abort location distinguish compile failure from sampling/density.
    check(f.compile(d));
    check(f.sample({},0,0,s)&&s.density==0);
#else
    check(f.compile(d));check(f.sample({},0,0,s)&&s.density==0);
#endif
#else
    // Separate the reported ARM64 GCC Release failure (#340) into stages.
    // No tolerance is appropriate for a temporally inactive part.
    if(!f.compile(d)){std::fputs("functional volume: initial compile failed\n",stderr);std::abort();}
    if(!f.sample({},0,0,s)){std::fputs("functional volume: pre-start sample failed\n",stderr);std::abort();}
    if(s.density!=0){std::fprintf(stderr,"functional volume: pre-start density %.9g (expected zero)\n",double(s.density));std::abort();}
#endif
    check(f.sample({},2,0,s)&&std::abs(s.density-2)<1e-5f);
    check(f.sample({},5,0,s)&&std::abs(s.density-2)<1e-5f);
    check(f.sample({},3.5f,0,s)&&s.density==0);
    check(f.sample({5,0,0},2,0,s)&&s.density==0);
    d.parts[0].radius.x=0;check(!f.compile(d));check(f.sample({},2,0,s)&&s.density==2);
    nemi::spectra::volume::RayResult ray;
    check(f.march({0,0,-2},{0,0,1},0,4,2,0,32,1,ray)&&ray.alpha>0&&ray.alpha<1&&ray.radiance.x>0);
    check(f.march({0,0,-2},{0,0,1},0,1,2,0,32,1,ray)&&ray.alpha==0);
    check(f.compile(examples::fire()));
    Sample a,b;check(f.sample({0,.2f,0},2.1f,3,a));check(f.sample({0,.2f,0},.2f,0,b));
    check(f.sample({0,.2f,0},2.1f,3,b)&&a.density==b.density&&a.emission.x==b.emission.x);
    check(a.emission.x>0&&std::isfinite(a.temperature));
    check(!f.sample({},0,4,s));
    Definition masked;
    Part hot;hot.duration=10;hot.strength={1,1,1,.5f};hot.density=1;
    masked.parts[masked.count++]=hot;
    Mask cut;cut.radius={.5f,.5f,.5f};cut.invert=true;cut.start=1;
    cut.duration=2;cut.period=0;cut.feather=0;
    masked.masks[masked.maskCount++]=cut;masked.globalMaskBits=1;
    check(f.compile(masked));
    check(f.sample({},0,0,s)&&s.density==1);
    check(f.sample({},1.5f,0,s)&&s.density==0);
    check(f.sample({},3,0,s)&&s.density==1);
    masked.globalMaskBits=0;masked.parts[0].maskBits=1;
    check(f.compile(masked)&&f.sample({},2,0,s)&&s.density==0);
    masked.parts[0].maskBits=2;check(!f.compile(masked));
    Definition column;Part sheet;sheet.shape=PartShape::TaperedColumn;
    sheet.duration=4;sheet.strength={1,1,1,.5f};
    sheet.density=1;sheet.temperature=10;sheet.taper=.8f;
    sheet.thermalKelvin=2400;sheet.thermalGain=8;sheet.cooling=.75f;
    column.parts[column.count++]=sheet;
    check(f.compile(column));
    Sample bottom,top;
    check(f.sample({0,-.4f,0},1,0,bottom)&&f.sample({0,.4f,0},1,0,top));
    check(bottom.temperature>top.temperature&&bottom.emission.x>top.emission.x);
    check(f.sample({.5f,-.4f,0},1,0,s)&&s.density>0);
    check(f.sample({.5f,.4f,0},1,0,s)&&s.density==0);
    column.parts[0].taper=1;check(!f.compile(column));
    check(f.sample({0,0,0},1,0,s)&&s.emission.x>0);
    check(f.compile(examples::fire()));
    Lighting light;
    light.pointPosition={0,1,0};light.pointColor={1,1,1};
    light.pointIntensity=2;light.pointRadius=3;light.shadowSteps=8;
    check(light.valid());
    check(f.march({0,.5f,-2},{0,0,1},0,4,2,1,64,2,ray,light));
    check(std::isfinite(ray.radiance.x)&&ray.radiance.x>=0);
    light.shadowSteps=17;
    check(!f.march({0,.5f,-2},{0,0,1},0,4,2,1,64,2,ray,light));
    Definition packed;
    packed.origin={2,3,4};packed.scale=2;packed.drift={.1f,0,0};
    Part timed;timed.start=1;timed.duration=2;timed.period=3;
    timed.radius={.5f,.5f,.5f};timed.center={1,0,0};
    timed.drift={0,1,0};timed.strength={0,1,0,.5f};timed.maskBits=1;
    packed.parts[packed.count++]=timed;
    Mask moving;moving.drift={0,1,0};moving.invert=true;
    packed.masks[packed.maskCount++]=moving;
    GpuProgram program;
    check(compileGpuProgram(packed,0,0,program)&&program.count==0);
    check(compileGpuProgram(packed,2,0,program)&&program.count==1&&program.maskCount==1);
    check(std::abs(program.parts[0].centerShape.x-4.2f)<1e-5f);
    check(program.parts[0].centerShape.y==5&&program.parts[0].radiusStrength.x==1);
    check(program.parts[0].flags.x==1&&program.masks[0].controls.y==1);
    check(program.lo.y==4&&program.hi.y==6);
    check(program.parts[0].flags.y==1&&program.parts[0].flags.z==1&&program.minFeature==1);
    check(compileGpuProgram(packed,3.5f,0,program)&&program.count==0);
    packed.globalMaskBits=1;
    check(compileGpuProgram(packed,2,0,program)&&program.parts[0].flags.x==0);
    packed.parts[0].minDetail=2;
    check(compileGpuProgram(packed,2,1,program)&&program.count==0);
    check(compileGpuProgram(packed,2,2,program)&&program.count==1);
    check(compileGpuProgram(examples::fire(),2,3,program)&&program.count>0);
    Definition wide;Part front;
    front.shape=PartShape::Sheet;front.duration=4;front.strength={1,1,1,.5f};
    front.radius={.3f,.6f,.2f};front.sheet={.73f,.8f,.8f,1.f,4.f};
    wide.parts[wide.count++]=front;
    for(uint32_t tier=0;tier<=3;++tier){
        check(compileGpuProgram(wide,1,tier,program)&&program.count==1);
        const auto bounds=program.parts[0].flags;
        check(bounds.y>0&&bounds.y<3&&bounds.z>0&&bounds.z<3);
        check(std::abs(program.minFeature-.028f)<1e-5f);
    }
    HybridSettings hybrid;
    check(hybrid.valid());
    hybrid.heatCoupling=1.1f;check(!hybrid.valid());hybrid.heatCoupling=1;
    hybrid.flowSeconds=-.1f;check(!hybrid.valid());hybrid.flowSeconds=.07f;
    hybrid.maxFlowOffset=2.1f;check(!hybrid.valid());hybrid.maxFlowOffset=.16f;
    hybrid.gasDensity=0;hybrid.gasEmission=0;check(hybrid.valid());
    Definition optical;Part hotOptical;hotOptical.reactionContrast=.6f;
    optical.parts[optical.count++]=hotOptical;
    check(compileGpuProgram(optical,.25f,3,program)&&program.count==1&&program.parts[0].flags.w==.6f);
    optical.parts[0].reactionContrast=1.01f;check(!f.compile(optical));
    Definition twisted;
    Part curled;curled.shape=PartShape::Sheet;curled.duration=4;curled.strength={1,1,1,.5f};
    curled.radius={.3f,.6f,.2f};curled.sheet={.73f,.8f,.8f,1.f,4.f};
    twisted.parts[twisted.count++]=curled;
    for(float twist:{-2.5f,-1.25f,0.f,1.25f,2.5f}){
        twisted.parts[0].sheet.twist=twist;
        for(uint32_t tier=0;tier<=3;++tier){
            check(compileGpuProgram(twisted,1,tier,program)&&program.count==1);
            check(program.parts[0].motion.y==twist);
        }
    }
    twisted.parts[0].sheet.twist=2.51f;check(!compileGpuProgram(twisted,1,3,program));
    const auto clustered=examples::fire();
    check(clustered.count==20&&clustered.valid()&&f.compile(clustered));
    check(f.sample({0,-.05f,0},2.1f,3,s)&&s.density==0);
    Definition plume;Part columnPlume;columnPlume.shape=PartShape::Plume;
    columnPlume.duration=5;columnPlume.strength={1,1,1,.5f};
    columnPlume.taper=.2f;columnPlume.density=1;columnPlume.temperature=8;
    columnPlume.thermalKelvin=2200;columnPlume.thermalGain=6;
    plume.parts[plume.count++]=columnPlume;
    check(f.compile(plume));Sample unfaded,faded;
    check(f.sample({0,-.8f,0},1,0,unfaded)&&unfaded.emission.x>0);
    plume.parts[0].rootFade=1;
    check(f.compile(plume)&&f.sample({0,-.8f,0},1,0,faded));
    check(unfaded.density==faded.density&&unfaded.temperature==faded.temperature&&unfaded.emission.x>faded.emission.x);
    check(compileGpuProgram(plume,1,3,program)&&program.count==1&&program.parts[0].optical.y==1);
    plume.parts[0].rootFade=1.1f;check(!f.compile(plume));
    plume.parts[0].rootFade=0;
    for(float roll:{-2.5f,-1.f,0.f,1.f,2.5f}){
        plume.parts[0].sheet.twist=roll;plume.parts[0].warp=1;plume.parts[0].bend=1;
        for(unsigned tier=0;tier<=3;++tier){
            check(compileGpuProgram(plume,1,tier,program)&&program.parts[0].sheet0.x==roll);
        }
    }
    Lighting sun;sun.sunDirection={0,1,0};sun.sunColor={1,1,1};sun.sunIntensity=1;
    sun.sunReach=2;sun.shadowSteps=4;
    check(sun.valid());
    sun.scatterFill=1.1f;check(!sun.valid());
    plume.parts[0].plumeEdge=.5f;check(compileGpuProgram(plume,1,3,program)&&program.parts[0].sheet0.z==.5f);
    plume.parts[0].plumeEdge=1.01f;check(!compileGpuProgram(plume,1,3,program));
    Definition linked;Part heated;
    heated.center={0,1,0};heated.radius={1,1,1};heated.duration=4;heated.strength={1,1,1,.5f};
    heated.density=.2f;heated.thermalKelvin=2200;heated.thermalGain=6;
    linked.parts[linked.count++]=heated;
    check(f.compile(linked));Sample before,after;
    check(f.sample({0,1.3f,0},1,0,before));
    linked.transport.coupling=1;linked.transport.transitionHeight=.5f;linked.transport.sootYield=1;
    check(f.compile(linked)&&f.sample({0,1.3f,0},1,0,after));
    check(after.emission.x<before.emission.x&&after.density>before.density);
    linked.transport.amplitude=.5f;
    check(compileGpuProgram(linked,1,3,program)&&program.lo.x==-1.5f&&program.hi.x==1.5f);
    check(program.transportFlow.x==.5f&&program.transportFlow.w==1);
    check(compileGpuProgram(linked,1,0,program)&&program.lo.x==-1);
    linked.transport.coupling=1.1f;check(!f.compile(linked));
    Definition soot=examples::fire();Field legacyOptics,absorbOptics;
    soot.transport.sootAbsorption=0;check(legacyOptics.compile(soot));
    soot.transport.sootAbsorption=1;check(absorbOptics.compile(soot));
    size_t affected=0;
    for(unsigned tier=0;tier<4;++tier)for(int tick=0;tick<3;++tick)
      for(int y=-2;y<=24;++y)for(int x=-8;x<=8;++x)for(int z=-8;z<=8;++z){
        Sample p,q;float3 pos{.1f*x,.1f*y,.1f*z};
        check(legacyOptics.sample(pos,1.8f+.2f*tick,tier,p)&&absorbOptics.sample(pos,1.8f+.2f*tick,tier,q));
        check(p.density==q.density&&p.temperature==q.temperature&&p.emission.x==q.emission.x&&p.emission.y==q.emission.y&&p.emission.z==q.emission.z);
        check(p.scatteringDensity==p.density&&q.scatteringDensity>=0&&q.scatteringDensity<=q.density+1e-5f);
        affected+=q.scatteringDensity<p.scatteringDensity;
      }
    check(affected>0);
    Definition absorber;Part black;black.density=1;black.duration=4;black.strength={1,1,1,.5f};
    absorber.parts[absorber.count++]=black;
    absorber.transport.sootAbsorption=1;
    check(absorbOptics.compile(absorber));
    check(compileGpuProgram(absorber,1,0,program)&&program.transportReaction.w==1);
    Lighting ambientOnly;ambientOnly.ambient={1,1,1};
    nemi::spectra::volume::RayResult absorbed,scattered;
    check(absorbOptics.march({0,0,-2},{0,0,1},0,4,1,0,64,2,absorbed,ambientOnly));
    check(absorbed.alpha>0&&absorbed.radiance.x==0);
    absorber.transport.sootAbsorption=0;check(legacyOptics.compile(absorber));
    check(legacyOptics.march({0,0,-2},{0,0,1},0,4,1,0,64,2,scattered,ambientOnly));
    check(scattered.alpha==absorbed.alpha&&scattered.radiance.x>0);
    absorber.transport.sootAbsorption=1.1f;check(!absorbOptics.compile(absorber));
    Definition forked;
    Part fork;fork.shape=PartShape::BranchSheet;fork.duration=4;fork.strength={1,1,1,.5f};
    fork.sheet={.73f,.25f,.8f,1.f,4.f};fork.sheet.twist=1.5f;fork.warp=.8f;
    forked.parts[forked.count++]=fork;
    for(unsigned tier=0;tier<=3;++tier){
        check(compileGpuProgram(forked,2.1f,tier,program)&&program.count==1);
        check(program.parts[0].centerShape.w==4&&program.parts[0].motion.y==fork.sheet.twist);
    }
    const auto branchFire=examples::fire();size_t forkCount=0;
    for(size_t j=0;j<branchFire.count;++j)if(branchFire.parts[j].shape==PartShape::BranchSheet)++forkCount;
    check(branchFire.valid()&&branchFire.count==20&&forkCount==8);
    Definition iso;Part isoPart;isoPart.shape=PartShape::IsoFront;isoPart.duration=5;
    isoPart.strength={1,1,1,.5f};isoPart.sheet.thickness=.18f;isoPart.sheet.folds=.68f;
    isoPart.sheet.breakup=.78f;isoPart.sheet.rise=3.5f;
    iso.parts[iso.count++]=isoPart;
    const auto isoFire=examples::fireIso();size_t isoCount=0;
    for(size_t j=0;j<isoFire.count;++j)if(isoFire.parts[j].shape==PartShape::IsoFront)++isoCount;
    check(isoFire.valid()&&isoFire.count==13&&isoCount==5&&f.compile(isoFire));
    check(f.sample({0,-.05f,0},2.1f,3,s)&&s.density==0);
    auto networkFire=examples::fireNetwork();
    check(networkFire.valid()&&networkFire.count==isoFire.count);
    iso.parts[0].isoNetwork=.65f;
    check(compileGpuProgram(iso,2.1f,3,program)&&program.parts[0].sheet0.x==.65f);
    iso.parts[0].isoNetwork=1.1f;check(!compileGpuProgram(iso,2.1f,3,program));
}
