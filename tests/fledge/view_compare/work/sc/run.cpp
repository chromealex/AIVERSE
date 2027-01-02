#ifdef OLD
#include "old/SpectraFxCueInbox.h"
#include "old/SpectraFxAccelerationFields.h"
#include "old/SpectraTerrainCollision.h"
#define RUN run_old
namespace nemi::fx {
size_t rankCues(std::span<const uint64_t> keys,std::span<const uint8_t> act,std::span<const double> sc,size_t most,std::span<uint32_t> out){
    size_t n=keys.size();std::vector<char> gone(n,0);size_t sent=0;
    auto ends=[&](size_t i){if(!keys[i])return act[i]>=2;for(size_t j=0;j<n;++j)if(keys[j]==keys[i]&&act[j]>=2)return true;return false;};
    while(sent<most){int best=-1;double bv=0;
        for(size_t i=0;i<n;++i){if(gone[i])continue;bool ready=true;if(keys[i])for(size_t j=0;j<i;++j)if(!gone[j]&&keys[j]==keys[i])ready=false;if(!ready)continue;
            double s=std::isfinite(sc[i])?std::clamp(sc[i],0.0,1e6):0;s+=act[i]>=2?4e6:ends(i)?2e6:0;if(best<0||s>bv){best=int(i);bv=s;}}
        if(best<0)break;gone[best]=1;out[sent++]=best;}
    return sent;}
}
#else
#include "engine/fx/SpectraFxCueInbox.h"
#include "engine/fx/SpectraFxAccelerationFields.h"
#include "engine/fx/SpectraTerrainCollision.h"
#define RUN run_new
#endif
#include <random>
#include <cstring>
#include <cstdio>
#include <string>
#include <bit>
#include <chrono>
using namespace nemi; using namespace nemi::fx; using render::float3;
namespace {
std::mt19937 g; std::string* L;
int D(int n){return int(g()%unsigned(n));}
float F(float a,float b){return a+(b-a)*float(g()%100001)/100000.f;}
float odd(float a,float b){switch(D(40)){case 0:return NAN;case 1:return INFINITY;case 2:return -INFINITY;case 3:return 1e30f;case 4:return 0;case 5:return -0.f;default:return F(a,b);}}
void P(float x){char b[16];if(x!=x){*L+="nan ";return;}snprintf(b,16,"%08x ",std::bit_cast<uint32_t>(x));*L+=b;}
void I(long long x){*L+=std::to_string(x)+" ";}
float3 V(float r){float x=odd(-r,r);float y=odd(-r,r);float z=odd(-r,r);return {x,y,z};}
void cue(const SpectraFxCue& c){I(c.id);I(int(c.action));I(c.key);P(c.position.x);P(c.position.y);P(c.position.z);P(c.direction.x);P(c.direction.y);P(c.direction.z);P(c.scale);P(c.tint.x);P(c.tint.w);}
SpectraFxCue make(){SpectraFxCue c;c.id=g();c.action=SpectraFxCue::Action(D(4));c.key=D(3)?D(6):(uint64_t(g())<<32|g());c.position=V(9);c.direction=V(2);c.scale=odd(-.1f,20000);if(D(4))c.scale=1;float r=odd(0,1);c.tint={r,F(0,1),1,odd(0,1)};return c;}
void inbox(){
    SpectraFxCueInbox b(D(20)?1+D(9):0);uint64_t e=b.epoch();I(b.capacity());
    auto st=[&]{const auto& s=b.stats();for(uint64_t x:{s.submitted,s.accepted,s.coalescedMoves,s.dropped,s.hidden,s.invalid,s.stale,s.evicted,s.drained,s.dispatchFailed,s.resets,s.coalescedStops,s.reservedLifecycle,s.priorityDrained})I(x);I(b.pending());I(b.epoch());*L+="\n";};
    for(int k=0,n=D(60);k<n;++k){
        int w=D(14);
        if(w<10)I(b.submit(make(),D(12)!=0,D(15)?e:D(3)));
        else if(w==10)b.drain([&](const SpectraFxCue& c){cue(c);return D(3)!=0;},D(12));
        else if(w<13){uint32_t s=g();
#ifdef OLD
            b.drainPrioritized
#else
            b.drainPrioritized
#endif
            ([&](const SpectraFxCue& c){uint32_t h=c.id*2654435761u^s;return h%9==0?double(NAN):h%9==1?-3.0:h%7==0?1e9:double(h%5);},[&](const SpectraFxCue& c){cue(c);return D(3)!=0;},D(12));}
        else if(D(3)==0){b.reset();if(D(2))e=b.epoch();}else if(D(3)==0)b.resetStats();
        st();
    }
}
void sweeps(){
    SceneCollisionRegistry r;const float R=F(.2f,3);const uint32_t mood=g();
    auto dist=[=](float3 p,float& d){if(mood%5==0&&p.x>1)return false;if(mood%7==0&&p.y>1.5f){d=NAN;return true;}d=render::length(p)-R;if(mood%3==0)d=std::min(d,p.y+2);return true;};
    auto land=[=](float3 p,TerrainCollisionSample& s){if(mood%5==1&&p.x>2)return false;if(mood%11==0&&p.z>1)s.clearance=NAN;else s.clearance=p.y+.4f*float(int(p.x*3)%3);if(mood%2){float l=render::length(p);s.clearance=l-R;s.up=p;}else s.up=mood%13==0?float3{0,0,0}:float3{0,2,0};return true;};
    for(int k=0,n=D(14);k<n;++k){uint64_t id=D(12);int w=D(5);bool ok;
        if(w==0){ok=r.unbind(id);}
        else if(w==1){float e=D(3)?.001f:odd(0,.2f);auto s=makeSceneSdfSweep(dist,e);I(bool(s));ok=r.bind(id,s);}
        else if(w==2){float e=D(3)?.25f:odd(0,120);auto s=makeTerrainSweep(land,e);I(bool(s));ok=r.bind(id,s);}
        else {uint32_t m=g();ok=r.bind(id,[=](const SceneCollisionQuery& q,SceneCollisionHit& h){if(m%4==0)return false;h.fraction=float(m%9)/8;h.normal={float(m%5),float(m%3)-1,0};if(m%17==0)h.normal.x=NAN;if(m%6==0){h.fraction=0;h.penetration=.3f;}if(m%19==0)h.penetration=2;return true;});}
        I(ok);}
    SceneCollisionStats st;
    for(int k=0;k<6;++k){SceneCollisionQuery q;q.from=D(8)?float3{F(-4,4),F(-4,4),F(-4,4)}:V(5);q.to=D(8)?float3{F(-4,4),F(-4,4),F(-4,4)}:D(2)?q.from:V(5);q.radius=D(9)?F(0,.6f):odd(-1,20000);
        SceneCollisionHit h;bool ok=r.sweep(q,h,st);I(ok);I(st.invalid);if(ok){P(h.fraction);P(h.penetration);P(h.normal.x);P(h.normal.y);P(h.normal.z);I(h.provider);}}
    *L+="\n";
}
void fields(){
    SpectraFxAccelerationFields f;
    for(int k=0,n=D(30);k<n;++k){uint64_t id=D(20);if(D(6)==0){I(f.unbind(id));continue;}float w=odd(-1,17);float3 v=V(D(2)?90:120);uint32_t m=g();
        if(D(15)==0)I(f.bind(id,w,{}));else I(f.bind(id,w,[=](float3 p,float3& o){o=v+p;return m%5!=0;}));I(f.size());}
    for(int k=0;k<4;++k){float3 o{7,7,7};SpectraFxAccelerationFields::Stats s;float3 at=V(3);I(f.evaluate(at,o,&s));P(o.x);P(o.y);P(o.z);I(s.consulted);I(s.accepted);I(s.outside);I(s.invalid);}
    if(D(5)==0){f.clear();I(f.empty());}
    *L+="\n";
}
}
void RUN(uint32_t seed,std::string& log){g.seed(seed);L=&log;switch(seed%3){case 0:inbox();break;case 1:sweeps();break;default:fields();}}
#define CAT2(a,b) a##b
#define CAT(a,b) CAT2(a,b)
void CAT(RUN,_time)(double* t){
    using C=std::chrono::steady_clock;auto ns=[](auto a,auto b,double n){return std::chrono::duration<double,std::nano>(b-a).count()/n;};
    const int N=200000;SpectraFxCueInbox b(1024);SpectraFxCue c;c.id=3;auto e=b.epoch();long s=0;
    auto a=C::now();for(int i=0;i<N/50;++i){for(int k=0;k<50;++k){c.key=0;b.submit(c,true,e);}b.drain([&](const SpectraFxCue& x){s+=x.id;return true;});}auto z=C::now();t[0]=ns(a,z,N);
    SceneCollisionRegistry r;r.bind(1,makeSceneSdfSweep([](float3 p,float& d){d=render::length(p)-1;return true;}));SceneCollisionStats st;SceneCollisionHit h;
    a=C::now();for(int i=0;i<N;++i){h={};s+=r.sweep({{-3,float(i%10)*.2f,0},{3,0,0},.1f},h,st);}z=C::now();t[1]=ns(a,z,N);
    SpectraFxAccelerationFields f;for(int i=1;i<5;++i)f.bind(i,1,[](float3 p,float3& o){o=p;return true;});float3 o;
    a=C::now();for(int i=0;i<N;++i)s+=f.evaluate({1,2,float(i&7)},o);z=C::now();t[2]=ns(a,z,N);
    volatile long keep=s;(void)keep;
}
