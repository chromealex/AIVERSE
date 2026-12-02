#include "engine/render/HybridAoScenePolicy.h"
#include <iostream>
#include <limits>
#include <random>

using namespace aiverse::render::hybrid;
int main(){
 uint64_t checks=0,fails=0;
 const auto check=[&](bool ok,const char* why){
  ++checks;if(!ok){++fails;if(fails<=12)std::cerr<<"FAIL "<<why<<'\n';}
 };
 SceneAoPolicy p{};
 check(p.valid()&&planSceneAo(p,1920,1080,true,true).status==SceneAoAdmission::Disabled,"legacy opt-out");
 p.mode=SceneAoMode::Auto;
 check(planSceneAo(p,1920,1080,true,true).status==SceneAoAdmission::Uncertified,"mode is not coverage proof");
 p.certified=true;
 check(planSceneAo(p,1920,1080,true,false).status==SceneAoAdmission::Uncertified,"host scope refusal");
 check(planSceneAo(p,1920,1080,false,true).status==SceneAoAdmission::Unsupported,"missing backend");
 check(planSceneAo(p,0,1080,true,true).status==SceneAoAdmission::Invalid,"zero viewport");
 check(planSceneAo(p,16385,1,true,true).status==SceneAoAdmission::Invalid,"viewport cap");
 auto defaultPlan=planSceneAo(p,1920,1080,true,true);
 check(defaultPlan.ready()&&defaultPlan.divisor==16&&defaultPlan.width==120&&defaultPlan.height==68,"default budget reduces receiver resolution only");
 auto changed=p;changed.samples=0;check(!changed.valid(),"zero sample count");
 check(!p.nativeValidation&&!p.nativeAssist,"native experiments default off");
 changed=p;changed.nativeValidationGeometryMiB=0;check(!changed.valid(),"native geometry budget minimum");
 changed=p;changed.nativeValidationScratchMiB=513;check(!changed.valid(),"native scratch cap");
 changed=p;changed.nativeValidationBuildMegaWork=0;check(!changed.valid(),"native build budget minimum");
 changed=p;changed.nativeValidationMegaWork=4097;check(!changed.valid(),"native work cap");
 changed=p;changed.nativeAssist=true;changed.nativeValidation=true;
 const auto optIn=planSceneAo(changed,1920,1080,true,true);
 check(optIn.ready()&&optIn.divisor==defaultPlan.divisor&&optIn.traceWork==defaultPlan.traceWork&&
       optIn.geometryBytes==defaultPlan.geometryBytes,"native experiments do not shrink ordinary software coverage or budget");
 changed=p;changed.radius=std::numeric_limits<float>::quiet_NaN();check(!changed.valid(),"nonfinite radius");
 changed=p;changed.bias=changed.radius;check(!changed.valid(),"invalid ray interval");
 changed=p;changed.maxVisits=4097;check(!changed.valid(),"visit cap");
 changed=p;changed.mode=static_cast<SceneAoMode>(99);check(!changed.valid(),"unknown mode");
 changed=p;changed.alpha=static_cast<SceneAoAlpha>(99);check(!changed.valid(),"unknown alpha");
 changed=p;changed.targetMiB=1;
 check(planSceneAo(changed,1920,1080,true,true).status==SceneAoAdmission::TargetBudget,"full resolution HDR budget is not downscaled");
 changed=p;changed.geometryMiB=1;
 check(planSceneAo(changed,1920,1080,true,true).status==SceneAoAdmission::GeometryBudget,"persistent BVH budget");
 changed=p;changed.traceMegaWork=1;changed.samples=16;changed.maxVisits=4096;
 check(planSceneAo(changed,1920,1080,true,true).status==SceneAoAdmission::TargetBudget,"bounded composite work");
 changed=p;changed.traceMegaWork=1;changed.maxVisits=4096;changed.alpha=SceneAoAlpha::Transmission;
 check(planSceneAo(changed,64,64,true,true).status==SceneAoAdmission::TraceBudget,"layered mode cannot downgrade");
 changed=p;changed.targetMiB=2;
 check(planSceneAo(changed,300,300,true,true,false).ready(),"same-pass target fits");
 check(planSceneAo(changed,300,300,true,true,true).status==SceneAoAdmission::TargetBudget,"replay surface separately charged");

 std::mt19937 rng(0x71a1b7u);
 uint64_t admitted=0,refused=0;
 for(unsigned i=0;i<50000;++i){
  auto q=p;
  q.mode=i%2?SceneAoMode::Auto:SceneAoMode::Software;
  q.alpha=static_cast<SceneAoAlpha>(i%3);
  q.divisor=1+rng()%32;q.samples=1+rng()%16;q.maxVisits=1+rng()%4096;
  q.triangles=1+rng()%4000000;q.nodes=1+rng()%4000000;q.instances=1+rng()%65536;
  q.geometryMiB=1+rng()%1024;q.scratchMiB=1+rng()%512;q.targetMiB=1+rng()%512;
  q.traceMegaWork=1+rng()%4096;
  const uint32_t w=1+rng()%16384,h=1+rng()%16384;
  const bool replay=i%7==0;
  auto r=planSceneAo(q,w,h,true,true,replay);
  check(q.valid(),"random policy validity");
  const uint64_t target=uint64_t(w)*h*(replay?24:16);
  const uint64_t geometry=uint64_t(q.triangles)*52+uint64_t(q.nodes)*48+
    uint64_t(q.instances)*64+(q.cutout()?uint64_t(q.triangles)*64+4:0);
  const uint64_t work=uint64_t(q.traceMegaWork)*1000000;
  const uint64_t rayCost=1+(3+(q.transmission()?768ull:q.cutout()?512ull:24ull)*q.maxVisits)*q.samples;
  uint32_t expected=0;
  if(target<=sceneAoMiB(q.targetMiB)&&4ull*w*h<=work&&geometry<=sceneAoMiB(q.geometryMiB)){
   for(uint32_t d=q.divisor;;){
    const uint64_t pixels=((uint64_t(w)+d-1)/d)*((uint64_t(h)+d-1)/d);
    if(pixels*(96+64ull*q.samples)<=sceneAoMiB(q.scratchMiB)&&pixels*rayCost<=work){
     expected=d;break;
    }
    if(d==32)break;
    d=std::min(32u,2*d);
   }
  }
  check(r.ready()==bool(expected),"admission matches independent budget calculation");
  if(r.ready()){
   ++admitted;
   check(r.divisor==expected&&r.width==(w+expected-1)/expected&&r.height==(h+expected-1)/expected,"smallest permitted receiver divisor");
   check(uint64_t(r.width)*r.height*rayCost<=r.traceWork&&
    uint64_t(r.width)*r.height*(96+64ull*q.samples)<=r.scratchBytes&&
    geometry<=r.geometryBytes&&target<=r.targetBytes,"all admitted budgets");
  }else{
   ++refused;check(!r.width&&!r.height&&!r.divisor,"refusal has no receiver extent");
  }
  check(planSceneAo(q,w,h,true,false,replay).status==SceneAoAdmission::Uncertified,"unsupported world never falls back to incomplete capture");
 }
 std::cout<<"Hybrid AO scene policy "<<(checks-fails)<<"/"<<checks<<" passed; admitted="<<admitted<<" refused="<<refused<<'\n';
 return fails?1:0;
}
