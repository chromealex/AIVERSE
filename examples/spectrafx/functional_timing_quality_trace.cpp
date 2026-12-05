// Synthetic completed GPU timing trace; not a benchmark or device measurement.
#include "engine/fx/SpectraFunctionalTimingQuality.h"
#include <cstdio>
using namespace aiverse::spectra::functional;
int main(){
    TimingQualityPolicy p;p.enabled=true;p.targetMs=2;
    TimingQualityGovernor g;
    std::puts("frame,completed_fence,synthetic_scope_ms,rung,primary_steps,shadow_steps,detail");
    for(uint64_t frame=1;frame<=48;++frame){
        const uint64_t completed=frame>2?frame-2:0;
        const double ms=!completed?0:completed<=8?4:completed<=16?2:1;
        if(completed&&!g.observe(p,completed,completed,frame,ms,true))return 1;
        const auto limits=g.limits(64,2,3);
        std::printf("%llu,%llu,%.2f,%u,%u,%u,%.1f\n",(unsigned long long)frame,(unsigned long long)completed,ms,g.stats().rung,limits.steps,limits.shadows,limits.detail);
    }
}
