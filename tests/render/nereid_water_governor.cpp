#include "engine/render/NereidWaterGovernor.h"
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>
using namespace aiverse::render;
void check(bool v,const char* why){if(!v)throw std::runtime_error(why);}
int main(){
    NereidWaterGovernor g;
    uint64_t seq=0;
    auto sample=[&](double cpu,double gpu,bool visible=true){
        return g.observe({++seq,g.revision(),cpu,gpu,visible});
    };
    check(!g.enabled()&&g.budget().tier==NereidWaterTier::Full,"default off");
    for(int i=0;i<60;++i)sample(45,50);
    check(g.budget().tier==NereidWaterTier::Full,"disabled unchanged");
    g.setTargetFps(60);
    for(int i=0;i<11;++i)check(!sample(25,35),"initial dwell");
    check(sample(25,35)&&g.budget().tier==NereidWaterTier::Moderate,"degrade one step");
    auto stale=g.revision()-1;
    check(!g.observe({++seq,stale,90,90,true}),"old tier sample refused");
    for(int i=0;i<12;++i)sample(30,40);
    check(g.budget().tier==NereidWaterTier::Reduced,"degrade second step");
    for(int i=0;i<12;++i)sample(30,40);
    check(g.budget().tier==NereidWaterTier::Minimum,"bounded minimum");
    for(int i=0;i<100;++i)sample(50,60);
    check(g.budget().tier==NereidWaterTier::Minimum,"no lower tier");
    for(int i=0;i<30;++i)sample(6,7);
    check(g.budget().tier==NereidWaterTier::Minimum,"slow recovery");
    for(int i=0;i<100;++i)sample(6,7);
    check(g.budget().tier!=NereidWaterTier::Minimum,"recover");
    for(int i=0;i<200;++i)sample(6,7);
    check(g.budget().tier==NereidWaterTier::Full,"recover full");
    for(int i=0;i<60;++i)sample(80,80,false);
    check(g.budget().tier==NereidWaterTier::Full,"no visible water");
    for(int i=0;i<60;++i)sample(-1,std::numeric_limits<double>::quiet_NaN());
    check(g.budget().tier==NereidWaterTier::Full,"invalid samples");
    for(int i=0;i<60;++i)sample(10,10);
    check(g.budget().tier==NereidWaterTier::Full,"overlap not summed");
    for(int i=0;i<36;++i)sample(25,-1);
    check(g.budget().tier==NereidWaterTier::Minimum,"CPU-only fallback");
    auto b=g.budget();
    check(b.reflectionDivisor==4&&b.distantRippleBudget==4,"minimum budget");
    check(nereidDistantRippleBudget(b,0,0,-1,1,-1,1)==16,"near tile protected");
    check(nereidDistantRippleBudget(b,0,0,100,110,100,110)==4,"distant tile budget");
    check(nereidDistantRippleBudget(b,0,0,2,1,1,2)==16,"unknown tile protected");
    g.setTargetFps(0);check(!g.enabled()&&g.budget().tier==NereidWaterTier::Full,"reset off");
    g.setTargetFps(60);
    for(int i=0;i<11;++i)sample(80,80);
    sample(80,80,false);
    check(g.filteredMs()==0,"visibility gap clears prior evidence");
    for(int i=0;i<12;++i)sample(8,8);
    check(g.budget().tier==NereidWaterTier::Full,"no stale degradation after gap");
    NereidWaterSampleQueue q;
    std::vector<uint64_t> delivered;
    std::vector<int> cameras;
    std::vector<double> gpu;
    auto receive=[&](int camera,NereidWaterFrameSample s){
        delivered.push_back(s.serial);cameras.push_back(camera);gpu.push_back(s.gpuMs);
    };
    q.submit(2,{1,1,7,-1,true},true,receive);
    q.submit(2,{2,1,8,-1,true},false,receive);
    q.submit(3,{3,1,9,-1,true},true,receive);
    check(q.resolve(3,30),"out-of-order GPU arrival");
    q.drain(receive);
    check(delivered.empty(),"later evidence cannot overtake");
    check(q.resolve(1,20),"first GPU arrival");
    q.drain(receive);
    check(delivered==std::vector<uint64_t>{1,2,3}&&cameras==std::vector<int>{2,2,3}
        &&gpu==std::vector<double>{20,-1,30},"ordered mixed evidence and camera identity");
    check(!q.resolve(1,99)&&!q.submit(2,{3,1,8,-1,true},false,receive),"duplicate rejected");
    for(uint64_t i=4;i<=68;++i)q.submit(2,{i,1,8,-1,true},true,receive);
    check(q.pending()==NereidWaterSampleQueue::capacity&&delivered.back()==4&&gpu.back()==-1,"bounded CPU fallback");
    check(!q.resolve(4,99),"late completion after fallback ignored");
    for(uint64_t i=5;i<=68;++i)check(q.resolve(i,-1),"remaining pending resolve");
    q.drain(receive);
    check(q.pending()==0&&delivered.size()==68&&delivered.back()==68,"no lost sample");
    std::cout<<"PASS NEREID water governor: frame budget, hysteresis, stale samples, near guard\n";
}
