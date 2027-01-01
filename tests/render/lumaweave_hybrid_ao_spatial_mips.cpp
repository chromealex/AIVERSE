#include "engine/render/LumaWeaveHybridAoAlphaRegistry.h"
#include <iostream>
#include <random>

using namespace nemi::render;
using namespace nemi::render::hybrid;
namespace {
// Independent floating-point sampler for the exact mip payloads.
double sample(const ModelAlphaMipView& m,double u,double v,bool repeat,bool linear){
 const auto address=[&](int i,int n){return repeat?((i%n)+n)%n:std::max(0,std::min(i,n-1));};
 const auto tap=[&](int x,int y){return double(m.at(uint32_t(address(x,int(m.width))),uint32_t(address(y,int(m.height)))));};
 const double x=u*m.width-(linear?.5:0),y=v*m.height-(linear?.5:0);
 const int ix=int(std::floor(x)),iy=int(std::floor(y));
 if(!linear)return tap(ix,iy);
 const double fx=x-ix,fy=y-iy;
 return std::lerp(std::lerp(tap(ix,iy),tap(ix+1,iy),fx),
                  std::lerp(tap(ix,iy+1),tap(ix+1,iy+1),fx),fy);
}
uint32_t modelAlphaAddress(int i,int n,bool repeat){return uint32_t(repeat?((i%n)+n)%n:std::clamp(i,0,n-1));}
struct Hull{int lo=255,hi=0;bool valid{};};
Hull guardHull(const ModelAlphaSpatialCoverage& grid,double u,double v,double du,double dv,bool repeat){
 const int x0=int(std::floor((u-du)*grid.width)),x1=int(std::floor((u+du)*grid.width));
 const int y0=int(std::floor((v-dv)*grid.height)),y1=int(std::floor((v+dv)*grid.height));
 if(x1-x0>1||y1-y0>1)return {};
 Hull h;h.valid=true;
 for(int y=y0;y<=y1;++y)for(int x=x0;x<=x1;++x){
  const auto i=modelAlphaAddress(y,int(grid.height),repeat)*grid.width+
               modelAlphaAddress(x,int(grid.width),repeat);
  const auto word=grid.cells[i];h.lo=std::min(h.lo,int(uint8_t(word)));
  h.hi=std::max(h.hi,int(uint8_t(word>>8)));
 }
 return h;
}
}
int main(){
 uint64_t checks=0,fails=0,samples=0;
 const auto check=[&](bool ok,const char* msg){++checks;if(!ok){++fails;if(fails<=12)std::cerr<<"FAIL "<<msg<<'\n';}};
 const auto initial=modelAlphaCoverageBytes.load();
 std::mt19937 rng(0x87a5c1u);
 const auto unit=[&](){return double(rng())/4294967296.0;};
 for(uint32_t trial=0;trial<512;++trial){
  const uint32_t w=1+rng()%129,h=2+rng()%67;
  std::vector<uint8_t> base(size_t(w)*h);
  for(auto& a:base)a=uint8_t(rng());
  std::vector<ModelAlphaR8Mip> mips;
  check(buildModelAlphaR8Mips(w,h,base,mips)&&!mips.empty(),"NPOT R8 mip chain");
  check(mips.back().width==1&&mips.back().height==1,"full exact mip chain");
  std::vector<ModelAlphaMipView> views{{w,h,base,1,0}};
  for(const auto& mip:mips)views.push_back({mip.width,mip.height,mip.pixels,1,0});
  // Arbitrary authored mip alpha as well as deterministic generated mips.
  if(trial%3==0)for(auto& mip:mips)for(auto& a:mip.pixels)a=uint8_t(rng());
  for(bool repeat:{false,true}){
   ModelAlphaSpatialCoverage grid;
   check(buildModelAlphaSpatialCoverage(views.front(),std::span<const ModelAlphaMipView>(views).subspan(1),repeat,grid)&&grid.valid(),"build exact mip envelope");
   for(unsigned j=0;j<128;++j){
    const double u=unit()*4-2,v=unit()*4-2;
    const double du=unit()*.49/grid.width,dv=unit()*.49/grid.height;
    const auto hull=guardHull(grid,u,v,du,dv,repeat);
    check(hull.valid,"bounded guard covers at most four cells");
    for(unsigned k=0;k<4;++k){
     const double x=u+(2*unit()-1)*du,y=v+(2*unit()-1)*dv;
     const size_t a=rng()%views.size(),b=std::min(a+1,views.size()-1);
     const double alpha=std::lerp(sample(views[a],x,y,repeat,k%2),sample(views[b],x,y,repeat,k%2),unit());
     check(alpha>=hull.lo-1e-8&&alpha<=hull.hi+1e-8,"nearest/bilinear/trilinear sample contained");
     ++samples;
    }
   }
  }
 }
 {
  constexpr uint32_t w=64,h=32;
  std::vector<uint8_t> base(size_t(w)*h,255),rgba(size_t(w)*h*4);
  for(uint32_t y=0;y<h;++y)for(uint32_t x=0;x<w/4;++x)base[size_t(y)*w+x]=0;
  for(size_t i=0;i<base.size();++i)rgba[4*i+3]=base[i];
  std::vector<ModelAlphaR8Mip> mips;
  check(buildModelAlphaR8Mips(w,h,base,mips),"striped mask chain");
  std::vector<ModelAlphaMipView> views;
  for(const auto& mip:mips)views.push_back({mip.width,mip.height,mip.pixels,1,0});
  auto lease=retainModelAlphaCoverage(w,h,rgba,false,false,true,255,0,views);
  check(lease&&lease->spatial.valid(),"retain exact mip spatial provenance");
  const auto center=guardHull(lease->spatial,.75,.5,1e-6,1e-6,false);
  check(center.valid&&center.lo>=128&&lease->mipLo==0&&lease->mipHi==255,"spatial hull certifies opaque region global hull cannot");
  HybridAoAlphaRegistry registry;HybridAoResourceAlphaPolicy policy{};
  policy.enabled=true;policy.mode=HybridAoResourceAlphaMode::SpatialMipEnvelope;
  policy.maxTexels=8192;
  check(registry.begin(1,policy),"spatial registry begin");
  auto page=registry.resolveCoverage(lease);auto first=registry.seal();
  check(page&&first&&page->flags==(kHybridAoAlphaNearest|kHybridAoAlphaSpatialCells)&&
        page->width==w&&page->height==h&&registry.spatialPageCount()==1,"spatial atlas page and flags");
  auto other=retainModelAlphaCoverage(w,h,rgba,false,false,true);
  check(registry.begin(1,policy),"streaming atlas view");
  auto same=registry.resolveCoverage(lease),fallback=registry.resolveCoverage(other);
  auto second=registry.seal();
  check(same&&page&&same->offset==page->offset&&fallback&&fallback->width==1&&fallback->height==1&&
        second&&first&&std::equal(first->texels.begin(),first->texels.end(),second->texels.begin()),
        "stable append prefix and driver mip global fallback");
  policy.maxTexels=2;++policy.epoch;
  check(registry.begin(1,policy),"small atlas budget");
  auto small=registry.resolveCoverage(lease);
  check(small&&small->width==1&&registry.spatialPageCount()==0&&registry.texelCount()==2,"spatial budget falls back to global");
  registry.cancel();registry.reset();
  auto invalid=views;invalid[0].width++;
  check(!retainModelAlphaCoverage(w,h,rgba,false,false,true,255,0,invalid),"invalid mip chain refused");
  auto wider=retainModelAlphaCoverage(w,h,rgba,false,false,true,0,255,views);
  check(wider&&wider->spatial.valid(),"known exact global extrema retain spatial provenance");
  std::vector<uint8_t> solid(8*8*4,128),authored(4*4*4,200);
  const std::array<ModelAlphaMipView,1> explicitMip{{{4,4,authored}}};
  auto constant=retainModelAlphaCoverage(8,8,solid,false,false,true,255,0,explicitMip);
  check(constant&&constant->alpha.size()==1&&constant->alpha[0]==128&&constant->mipHi==200,"constant base alpha preserved despite authored mip change");
  auto unknown=retainModelAlphaCoverage(8,8,solid,false,false,true,0,255,explicitMip);
  check(unknown&&!unknown->spatial.valid()&&unknown->mipLo==0&&unknown->mipHi==255,"unknown additional mip extrema disable spatial proof");
  HybridAoAlphaSource a{};a.enabled=a.certified=true;a.width=a.height=64;
  a.flags=kHybridAoAlphaSpatialCells;check(!a.valid(4096,15),"spatial page needs nearest cell addressing");
  a.flags|=kHybridAoAlphaNearest;check(a.valid(4096,15),"spatial metadata accepted");
  a.flags|=kHybridAoAlphaFractional;a.cutoff=0;check(a.valid(4096,15),"spatial fractional metadata accepted");
  a.width=65;check(!a.valid(8192,15),"spatial dimensions bounded");
 }
 check(modelAlphaCoverageBytes.load()==initial,"retained CPU coverage bytes released");
 std::cout<<"Spatial mip coverage "<<(checks-fails)<<"/"<<checks<<" passed; sampled="<<samples<<'\n';
 return fails?1:0;
}
