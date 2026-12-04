#include "examples/native/universal_ai/native/WaypointPolicy.h"
#include <cstdlib>
#include <iostream>

using namespace ai_waypoint_demo;
static void check(bool v){if(!v)std::abort();}
int main(){
    Progress p;
    check(valid(p)&&facts(p)==0&&desiredAction(p)==1);
    check(!observe(p,false,true,true,0,false)&&p.visited==0);
    check(observe(p,true,true,false,0,false)&&p.revision==1);
    attempted(p,0);
    check(!observe(p,true,true,false,19,true)&&p.revision==1);
    check(observe(p,true,true,false,20,true)&&p.revision==2);
    // Command acceptance and an active order never imply arrival.
    attempted(p,20);
    check(!observe(p,true,false,true,21,true)&&facts(p)==0);
    check(observe(p,true,true,true,22,true)&&facts(p)==1&&p.revision==3);
    check(desiredAction(p)==2&&p.retryAt==22);
    const auto saved=p;
    attempted(p,22);
    check(!observe(p,true,true,false,23,true));
    check(observe(p,true,true,true,24,true)&&facts(p)==3&&p.revision==4);
    check(!desiredAction(p));
    check(observe(p,true,true,true,30,true)&&p.revision==4);
    auto replay=saved;attempted(replay,22);
    check(observe(replay,true,true,true,24,true));
    check(replay.visited==p.visited&&replay.revision==p.revision);
    Progress exhausted{0,0,UINT64_MAX};
    check(!observe(exhausted,true,true,true,1,false)&&exhausted.visited==0);
    check(!observe(exhausted,true,true,false,1,true));
    attempted(exhausted,UINT32_MAX-1);check(exhausted.retryAt==UINT32_MAX);
    check(!valid({3,0,1})&&!valid({0,0,0}));
    std::cout<<"Waypoint progress policy passed\n";
}
