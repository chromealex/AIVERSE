#include "engine/render/LumaWeaveHybridAoAlphaAbi.h"
#include <iostream>
#include <limits>
#include <random>

using namespace aiverse::render::hybrid;
namespace {
// CPU reference of the straight-ray scalar sheet model. Deliberately
// independent of shader execution; compare float bounds to sampled doubles.
struct Interval {float lo=1,hi=1;};
struct Layer {float lo{},hi{},t{},error{};};
float falloff(float t){t=std::clamp(t,0.0f,1.0f);return t*t*(3-2*t);}
double falloffExact(double t){t=std::clamp(t,0.0,1.0);return t*t*(3-2*t);}
void multiply(Interval& a,float lo,float hi){
 a.lo=std::clamp(a.lo*lo-1e-5f,0.0f,1.0f);
 a.hi=std::clamp(a.hi*hi+1e-5f,0.0f,1.0f);
}
struct Reference {
 Interval visibility{},throughput{};
 uint32_t layers{};
 bool valid=true;
 bool add(Layer l){
  if(!valid||layers==kHybridAoTransmissionMaxLayers||
    !(l.lo>=0&&l.lo<=l.hi&&l.hi<=1&&l.error>=0&&l.t>=l.error&&l.t+l.error<=1)){
   valid=false;return false;
  }
  ++layers;
  multiply(visibility,1-l.hi*(1-falloff(l.t-l.error)),1-l.lo*(1-falloff(l.t+l.error)));
  multiply(throughput,1-l.hi,1-l.lo);
  return true;
 }
 void opaque(float t,float error){
  multiply(visibility,falloff(t-error),falloff(t+error));throughput={0,0};
 }
 bool known(float tolerance)const{
  return valid&&tolerance>=0&&tolerance<=1&&
   visibility.lo<=visibility.hi&&throughput.lo<=throughput.hi&&
   visibility.hi-visibility.lo<=tolerance&&throughput.hi-throughput.lo<=tolerance;
 }
};
bool contains(Interval a,double v){return a.lo<=v+1e-12&&a.hi>=v-1e-12;}
}
int main(){
 uint64_t checks=0,fails=0;
 const auto check=[&](bool ok,const char* msg){++checks;if(!ok){++fails;if(fails<=20)std::cerr<<"FAIL "<<msg<<'\n';}};
 HybridAoAlphaSource source{};
 source.enabled=source.certified=true;source.width=source.height=1;
 source.flags=kHybridAoAlphaFractional;source.cutoff=0;
 check(source.valid(1,15)&&source.fractional(),"fractional source ABI");
 source.cutoff=.5f;check(!source.valid(1,15),"fractional source must not apply binary cutoff");
 source.cutoff=0;source.flags|=16;check(!source.valid(1,15),"unsupported material flag");
 source.flags=kHybridAoAlphaFractional;source.factor=std::numeric_limits<float>::quiet_NaN();
 check(!source.valid(1,15),"nonfinite fractional factor");
 Reference clear;check(clear.known(0)&&clear.visibility.lo==1&&clear.throughput.hi==1,"empty ray");
 Reference two;check(two.add({.25f,.25f,.2f,0})&&two.add({.5f,.5f,.4f,0}),"two thin sheets");
 check(contains(two.throughput,.375)&&two.known(.001f),"two-layer throughput 37.5 percent");
 check(contains(two.visibility,(1-.25*(1-falloffExact(.2)))*(1-.5*(1-falloffExact(.4)))),"distance weighted AO");
 two.opaque(.5f,0);check(two.throughput.lo==0&&two.throughput.hi==0&&two.known(.001f),"binary blocker eliminates raw transmission");
 Reference ambiguous;ambiguous.add({.1f,.9f,.3f,0});
 check(!ambiguous.known(.02f)&&ambiguous.known(1),"wide intervals remain unknown");
 Reference bounded;for(uint32_t i=0;i<kHybridAoTransmissionMaxLayers;++i)
  check(bounded.add({0,0,.5f,0}),"bounded layer admission");
 check(!bounded.add({0,0,.5f,0})&&!bounded.known(1),"layer overflow unknown");
 Reference malformed;check(!malformed.add({.8f,.2f,.5f,0})&&!malformed.known(1),"invalid interval unknown");
 std::mt19937 rng(0x43f17a9u);
 const auto random=[&](){return float(rng()>>8)/16777216.0f;};
 uint64_t rays=0,samples=0;
 for(unsigned trial=0;trial<8192;++trial){
  const uint32_t count=1+rng()%kHybridAoTransmissionMaxLayers;
  std::vector<Layer> layers;layers.reserve(count);Reference ref;
  for(uint32_t j=0;j<count;++j){
   const float lo=random(),hi=lo+(1-lo)*random()*.2f;
   const float t=.05f+.9f*random(),error=.02f*random();
   Layer l{lo,hi,t,error};layers.push_back(l);check(ref.add(l),"random valid layer");
  }
  const bool hasOpaque=(trial%3)==0;const float nearest=.2f+.6f*random(),error=.01f;
  if(hasOpaque)ref.opaque(nearest,error);
  check(ref.valid&&ref.visibility.lo>=0&&ref.visibility.lo<=ref.visibility.hi&&ref.visibility.hi<=1&&
   ref.throughput.lo>=0&&ref.throughput.lo<=ref.throughput.hi&&ref.throughput.hi<=1,"bounded result");
  std::shuffle(layers.begin(),layers.end(),rng);Reference shuffled;
  for(auto l:layers)shuffled.add(l);
  if(hasOpaque)shuffled.opaque(nearest,error);
  for(unsigned j=0;j<16;++j){
   double vis=1,trans=1;
   for(auto l:layers){
    const double a=double(l.lo)+(double(l.hi)-l.lo)*random();
    const double t=double(l.t)+(2.0*random()-1)*l.error;
    trans*=1-a;vis*=1-a*(1-falloffExact(t));
   }
   if(hasOpaque){trans=0;vis*=falloffExact(double(nearest)+(2.0*random()-1)*error);}
   check(contains(ref.visibility,vis)&&contains(ref.throughput,trans)&&
    contains(shuffled.visibility,vis)&&contains(shuffled.throughput,trans),"sampled scalar truth contained under traversal reorder");
   ++samples;
  }
  ++rays;
 }
 std::cout<<"Transmission CPU reference "<<(checks-fails)<<"/"<<checks<<" passed; rays="<<rays<<" samples="<<samples<<'\n';
 return fails?1:0;
}
