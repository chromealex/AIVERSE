// GI probe attention: weighted claim keeps the old order without a weight, puts the cursor first, has a positive floor, tolerates NaN.
#include "engine/render/GiUpdateScheduler.h"
#include "engine/render/GiAttention.h"
#include <cstdio>
#include <cmath>
using namespace aiverse::render;
int fails=0;
#define CHECK(c) do{ if(!(c)){std::printf("FAIL %s:%d %s\n",__FILE__,__LINE__,#c);++fails;} }while(0)
int main(){
    // same order without weight
    GiUpdateScheduler a,b; a.configure({0,0,0},1,8,1,1); b.configure({0,0,0},1,8,1,1);
    auto ta=a.claim(3,{0,0,0}); auto tb=b.claim(3,{0,0,0},std::function<float(float3)>{});
    CHECK(ta.size()==tb.size()); for(size_t i=0;i<ta.size()&&i<tb.size();++i) CHECK(ta[i].index==tb[i].index);
    // cursor far from camera focus gets priority
    GiUpdateScheduler c; c.configure({0,0,0},1,8,1,1);
    GiAttentionParams p; p.cameraFocus={0,0,0}; p.cameraRadius=2; p.hasCursor=true; p.cursor={{7,0,0},1.5f,4.0f};
    auto w=makeGiAttentionWeight(p,{});
    auto tc=c.claim(1,{0,0,0},w);
    CHECK(tc.size()==1); if(!tc.empty()) { std::printf("first=%u pos.x=%g\n",tc[0].index,tc[0].position.x); CHECK(std::fabs(tc[0].position.x-7)<0.6f); }
    // floor positive everywhere
    CHECK(w({1000,0,0})>=0.049f);
    // NaN weight treated as 0, no throw
    GiUpdateScheduler d; d.configure({0,0,0},1,4,1,1);
    auto td=d.claim(4,{0,0,0},[](float3){return NAN;}); CHECK(td.size()==4);
    std::printf(fails?"FAILED %d\n":"OK\n",fails); return fails;
}
