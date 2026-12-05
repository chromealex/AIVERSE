#include "apps/studio-native/StudioSceneCaptureGeneration.h"

using aiverse::studio::StudioSceneCaptureGeneration;
constexpr bool regression(){
    StudioSceneCaptureGeneration gate;
    const auto a=gate.acquire(1,0);
    if(!a||!gate.accept(1,a,1)||gate.accept(1,a,1)||gate.accept(2,a,2))return false;
    const auto b=gate.acquire(1,a);
    if(b<=a||gate.accept(1,a,99)||gate.accept(1,b,0)||!gate.accept(1,b,2)||gate.accept(1,b,1))return false;
    if(gate.acquire(1,a)||gate.acquire(1,0)||gate.generation()!=b)return false;
    gate.retire();
    if(gate.accept(1,b,3)||gate.acquire(1,b))return false;
    const auto c=gate.acquire(1,0);
    if(c<=b||!gate.accept(1,c,1))return false;
    const auto d=gate.acquire(2,0);
    if(d<=c||gate.accept(1,c,2)||gate.acquire(1,c)||!gate.accept(2,d,1))return false;
    gate.retire();
    const auto e=gate.acquire(1,0);
    return e>d&&!gate.accept(2,d,2)&&gate.accept(1,e,1);
}
constexpr bool recoveryDiagnostics(){
    using G=StudioSceneCaptureGeneration;
    G gate;
    const auto a=gate.acquire(1,0);
    if(!a||!gate.accept(1,a,1)||gate.accept(1,a,1)||gate.accept(2,a,2))return false;
    if(gate.accept(1,a+1,2)||gate.accept(1,a,0)||gate.mayRecover(2)||!gate.mayRecover(1))return false;
    gate.noteOverflow();gate.retire();gate.retire();
    if(gate.accept(1,a,3)||!gate.mayRecover(1))return false;
    const auto b=gate.acquire(1,0);gate.noteRecovery();
    if(b<=a||gate.accept(1,a,4)||!gate.accept(1,b,1))return false;
    gate.reject(G::Reject::Unavailable);
    const auto& c=gate.counters();
    return c.acquired==2&&c.retired==1&&c.accepted==2&&c.rejected==7&&
        c.ownerConflicts==1&&c.stale==3&&c.reordered==1&&c.malformed==1&&
        c.unavailable==1&&c.overflows==1&&c.recovered==1;
}
constexpr bool watchdogRegression(){
    using G=StudioSceneCaptureGeneration;
    G gate;
    const auto a=gate.acquire(1,0,1000);
    if(!a||gate.expire(4999))return false;
    // Stationary capture receives valid heartbeat before its deadline.
    if(!gate.accept(1,a,1,4999))return false;
    gate.noteHeartbeat();
    if(gate.expire(8998))return false;
    // Wrong owner, wrong generation and replay must not extend the lease.
    if(gate.accept(2,a,2,8998)||gate.accept(1,a+1,2,8998)||gate.accept(1,a,1,8998))return false;
    if(!gate.expire(8999)||gate.owner()||gate.expire(9000))return false;
    if(gate.accept(1,a,2,9000))return false;
    const auto b=gate.acquire(1,0,9000);
    if(b<=a||gate.expire(12999)||!gate.accept(1,b,1,12999))return false;
    const auto c=gate.acquire(2,0,13000);
    if(c<=b||gate.accept(1,b,2,16999)||gate.expire(16999)||!gate.expire(17000))return false;
    const auto& counters=gate.counters();
    return counters.watchdogExpirations==2&&counters.heartbeats==1&&counters.retired==2;
}
static_assert(regression(),"Scene capture generation regression");
static_assert(recoveryDiagnostics(),"Scene capture recovery and diagnostics regression");
static_assert(watchdogRegression(),"Scene capture watchdog regression");
int main(){return regression()&&recoveryDiagnostics()&&watchdogRegression()?0:1;}
