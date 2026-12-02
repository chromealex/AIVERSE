#include "engine/render/LumaWeaveHybridAoAlphaRegistry.h"
#include <iostream>
#include <limits>
#include <random>

using namespace aiverse::render;
using namespace aiverse::render::hybrid;
int main(){
 uint64_t checks=0,fails=0;
 const auto check=[&](bool ok,const char* msg){++checks;if(!ok){++fails;std::cerr<<"FAIL "<<msg<<'\n';}};
 const auto initial=modelAlphaCoverageBytes.load();
 {
  HybridAoAlphaRegistry registry;
  HybridAoResourceAlphaPolicy policy{};policy.enabled=true;policy.mode=HybridAoResourceAlphaMode::BaseLevel;
  policy.maxTexels=8192;policy.maxPages=512;
  std::mt19937 rng(0x631da2u);
  std::vector<std::shared_ptr<const ModelAlphaCoverage>> leases;
  std::vector<HybridAoAlphaPage> pages;
  std::vector<uint32_t> expected{65535};
  std::shared_ptr<const HybridAoAlphaAtlas> previous;
  for(uint32_t frame=0;frame<512;++frame){
   check(registry.begin(1,policy),"begin bounded registry");
   for(size_t j=0;j<leases.size();++j){
    auto page=registry.resolveCoverage(leases[j]);
    check(page&&page->offset==pages[j].offset&&page->width==pages[j].width&&page->height==pages[j].height,
      "old page offset stable");
   }
   const uint32_t w=1+rng()%4,h=1+rng()%4;
   std::vector<uint8_t> rgba(w*h*4);
   for(size_t j=3;j<rgba.size();j+=4)rgba[j]=uint8_t(rng());
   if(frame%7==0)for(size_t j=3;j<rgba.size();j+=4)rgba[j]=42;
   auto lease=retainModelAlphaCoverage(w,h,rgba,frame%2,frame%3!=0,frame%5!=0);
   check(bool(lease)&&lease->valid(),"retain valid coverage");
   auto page=registry.resolveCoverage(lease);
   check(page&&page->offset==expected.size(),"new page appends at exact prefix");
   if(!page)break;
   check(registry.resolveCoverage(lease)->offset==page->offset,"same draft deduplicates");
   const auto before=expected;
   if(frame%13==0){
    registry.cancel();
    check(registry.begin(1,policy),"begin after cancel");
    auto stable=registry.seal();
    check(stable&&stable->texels==before&&(!previous||stable==previous),"cancel preserves immutable generation");
    previous=std::move(stable);
    continue;
   }
   for(uint8_t alpha:lease->alpha)expected.push_back(uint32_t(alpha)*257u);
   auto next=registry.seal();
   check(next&&next->valid()&&next->appendOnly&&next->texels==expected,"sealed atlas exact bytes");
   check(!previous||(next->revision>previous->revision&&previous->texels==before),"old atlas immutable after append");
   previous=std::move(next);leases.push_back(std::move(lease));pages.push_back(*page);
  }
  check(registry.begin(1,policy)&&registry.seal()==previous,"no new pages preserves shared pointer");
  leases.clear();
  check(modelAlphaCoverageBytes.load()==initial,"weak registry keys do not pin resource alpha");
  registry.reset();
 }
 {
  std::array<uint8_t,16> rgba{0,0,0,40,0,0,0,50,0,0,0,60,0,0,0,70};
  auto coverage=retainModelAlphaCoverage(2,2,rgba,false,true,true,15,190);
  HybridAoAlphaRegistry registry;HybridAoResourceAlphaPolicy policy{};policy.enabled=true;
  policy.maxTexels=2;policy.maxPages=1;
  check(registry.begin(9,policy),"envelope begin");
  auto page=registry.resolveCoverage(coverage);auto atlas=registry.seal();
  check(page&&page->width==1&&page->height==1&&atlas&&atlas->texels[1]==(15u|(190u<<8)),
   "all-mip interval includes authored mip extrema");
  auto other=retainModelAlphaCoverage(2,2,rgba,false,true,true);
  check(registry.begin(9,policy)&&!registry.resolveCoverage(other)&&registry.seal()==atlas,
    "page capacity rejects new lease atomically");
  ++policy.epoch;policy.mode=HybridAoResourceAlphaMode::BaseLevel;
  check(registry.begin(9,policy)&&!registry.resolveCoverage(coverage)&&registry.texelCount()==1,
   "epoch reset enforces base-level texel budget");
  check(!retainModelAlphaCoverage(2,3,rgba,false,true,true),"incorrect byte extent rejected");
  check(!retainModelAlphaCoverage(0,0,rgba,false,true,true),"empty dimensions rejected");
  check(!retainModelAlphaCoverage(4097,1,rgba,false,true,true),"oversized texture rejected");
  policy.uvError=std::numeric_limits<float>::quiet_NaN();
  check(!registry.begin(9,policy),"nonfinite policy rejected");
 }
 check(modelAlphaCoverageBytes.load()==initial,"all retained CPU bytes released");
 // Exercise the real retention budget with large nonconstant source images.
 {
  constexpr uint32_t w=2048,h=2048;
  std::vector<uint8_t> rgba(uint64_t(w)*h*4);
  rgba[3]=255;
  std::vector<std::shared_ptr<const ModelAlphaCoverage>> leases;
  for(unsigned i=0;i<32;++i){
   auto p=retainModelAlphaCoverage(w,h,rgba,false,true,true);
   if(!p)break;
   leases.push_back(std::move(p));
  }
  check(!leases.empty()&&leases.size()<32&&modelAlphaCoverageBytes.load()<=kModelAlphaCoverageBudget,
   "retention budget bounds live leases");
  check(!retainModelAlphaCoverage(w,h,rgba,false,true,true),"budget exhaustion does not overallocate");
  leases.clear();
  check(modelAlphaCoverageBytes.load()==initial,"budget released with resource lifetime");
 }
 std::cout<<"Alpha registry "<<(checks-fails)<<"/"<<checks<<" passed\n";
 return fails?1:0;
}
