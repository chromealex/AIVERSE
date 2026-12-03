#include "MacroSurfaceRayClusterHistory.h"
#include <array>
#include "../AlwaysCheck.h"
#include <cstdint>
#include <iostream>
using namespace aiverse::render::macro;
struct Patch { uint32_t first=0; };
struct Proof {
    uint32_t index=0,firstIndex=0;
    bool strataPairedOnly=false;
    std::shared_ptr<const Patch> trianglePatch;
};
int main(){
    const auto p=std::make_shared<const Patch>(Patch{7});
    const auto copy=std::make_shared<const Patch>(*p);
    const std::shared_ptr<const Patch> foreign(p.get(),[](const Patch*){});
    const std::array<std::shared_ptr<const Patch>,4> owners{{p,copy,foreign,{}}};
    uint64_t cases=0;
    for(bool pa:{false,true})for(bool pb:{false,true})
    for(uint32_t ai=1;ai<=8;++ai)for(uint32_t bi=1;bi<=8;++bi)
    for(uint32_t af=0;af<8;++af)for(uint32_t bf=0;bf<8;++bf)
    for(uint32_t x=0;x<owners.size();++x)for(uint32_t y=0;y<owners.size();++y){
        const Proof a{ai,af,pa,owners[x]},b{bi,bf,pb,owners[y]};
        const bool expected=pa==pb&&(pa?(x==y&&x!=3):(ai==bi&&af==bf));
        AIVERSE_TEST_CHECK(sameSurfaceRayGeometryRange(a,b)==expected);
        ++cases;
    }
    auto held=p;
    AIVERSE_TEST_CHECK(sameSurfaceRayImmutableOwner(p,held));
    AIVERSE_TEST_CHECK(!sameSurfaceRayImmutableOwner(p,foreign));
    std::cout<<"PASS cases="<<cases<<" exact owner and physical-range policy\n";
}
