#include "MacroSurfaceRayVirtualBvh.h"
#include "../AlwaysCheck.h"
#include <iostream>
#include <random>
#include <vector>
using namespace aiverse::render::macro;
int main(){
 std::mt19937 rng(9471);std::uniform_real_distribution<double> r(-.1,.1),q(0.,1.);
 uint64_t layouts=0,queries=0,expanded=0,pruned=0;
 for(uint32_t count=1;count<=128;++count){
  for(int rep=0;rep<4;++rep){
   std::vector<SurfaceRayVirtualBounds> boxes;
   for(uint32_t i=0;i<count;++i){
    SurfaceRayVirtualFaceInput f;f.origin={r(rng),r(rng),r(rng)};f.u={1,0,0};f.v={0,1,0};f.n={0,0,1};
    const double w=.001+q(rng)*.01,h=.001+q(rng)*.01;
    f.metres={{{0,0},{w,0},{0,h}}};SurfaceRayVirtualBounds b;AIVERSE_TEST_CHECK(surfaceRayVirtualExpandedBounds(f,b));boxes.push_back(b);
    const double area=w*h;const double k0=surfaceRayVirtualEdgePad*std::hypot(w,h)/area,k1=surfaceRayVirtualEdgePad*h/area,k2=surfaceRayVirtualEdgePad*w/area;
    for(int s=0;s<16;++s){double a=q(rng),c=q(rng);if(a+c>1){a=1-a;c=1-c;}const double x=((1+k0+k1+k2)*a-k1)*w,y=((1+k0+k1+k2)*c-k2)*h;
      VirtualVec3 p{f.origin[0]+x,f.origin[1]+y,f.origin[2]};for(int k=0;k<3;++k)AIVERSE_TEST_CHECK(p[k]>=b.lo[k]&&p[k]<=b.hi[k]);AIVERSE_TEST_CHECK(surfaceRayVirtualLineCouldHit(b,{p[0],p[1],p[2]+.01},{0,0,-1},1e-10));++expanded;
    }
   }
   SurfaceRayVirtualBvh bvh;AIVERSE_TEST_CHECK(buildSurfaceRayVirtualBvh(boxes,bvh));AIVERSE_TEST_CHECK(bvh.count==2*count-1&&bvh.nodes[0].skip==bvh.count);++layouts;
   std::vector<int> seen(count);for(uint32_t n=0;n<bvh.count;++n){const auto& b=bvh.nodes[n];AIVERSE_TEST_CHECK(b.skip>n&&b.skip<=bvh.count);if(b.face){AIVERSE_TEST_CHECK(b.face<=count&&b.skip==n+1);++seen[b.face-1];}else AIVERSE_TEST_CHECK(b.skip>n+2);}for(auto n:seen)AIVERSE_TEST_CHECK(n==1);
   for(int t=0;t<64;++t){VirtualVec3 middle{r(rng),r(rng),r(rng)},dir{r(rng),r(rng),r(rng)};std::vector<bool> expected(count),actual(count);for(uint32_t i=0;i<count;++i)expected[i]=surfaceRayVirtualLineCouldHit(boxes[i],middle,dir,1e-10);for(uint32_t i=0;i<bvh.count;){const auto& n=bvh.nodes[i];if(!surfaceRayVirtualLineCouldHit(n.bounds,middle,dir,1e-10)){pruned+=n.skip-i;i=n.skip;}else if(n.face){actual[n.face-1]=true;i=n.skip;}else ++i;}AIVERSE_TEST_CHECK(actual==expected);++queries;}
  }
 }
 SurfaceRayVirtualBvh invalid;AIVERSE_TEST_CHECK(!buildSurfaceRayVirtualBvh({},invalid));std::vector<SurfaceRayVirtualBounds> oversize(129);AIVERSE_TEST_CHECK(!buildSurfaceRayVirtualBvh(oversize,invalid));SurfaceRayVirtualFaceInput bad;SurfaceRayVirtualBounds ignored;AIVERSE_TEST_CHECK(!surfaceRayVirtualExpandedBounds(bad,ignored));
 std::cout<<"PASS layouts="<<layouts<<" traversalQueries="<<queries<<" expandedPoints="<<expanded<<" prunedNodes="<<pruned<<'\n';
}
