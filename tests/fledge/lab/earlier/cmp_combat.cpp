#include "old/mechanics/Telegraphs.h"
#include "engine/mechanics/Telegraphs.h"
#include <chrono>
#include <random>
#include <cstdio>
#include <cstdlib>
#include <cstring>
extern "C" void nemi_fdg_on_error(void(*)(void*,const char*),void*);
using namespace nemi; namespace O=oldmech; namespace N=lib::mechanics;
std::mt19937_64 rng;
int64_t P(int64_t a,int64_t b){return a+int64_t(rng()%uint64_t(b-a+1));}
Real M(int64_t a,int64_t b){return Real::fromRatio(P(a,b),1000);}
long checks=0,bad=0;double T[8][2];long C[8];
#define SAME(a,b) do{++checks;if(!((a)==(b))){if(bad++<12)printf("differ %s line %d\n",#a,__LINE__);}}while(0)
using Clock=std::chrono::steady_clock;
template<class A,class B>auto both(int k,A a,B b){auto t0=Clock::now();auto x=a();auto t1=Clock::now();auto y=b();auto t2=Clock::now();T[k][0]+=std::chrono::duration<double>(t1-t0).count();T[k][1]+=std::chrono::duration<double>(t2-t1).count();++C[k];return std::pair(std::move(x),std::move(y));}
template<class S>std::string bytes(const S&s){std::string b;Archive a(&b);auto c=s;io(a,c);return b;}
bool wild=false;bool W(int n){return wild&&P(0,n)==0;}
template<class S,class K>S shape(){S s;s.kind=K(P(0,2)+(W(60)?1:0));s.a={M(-1500,1500),M(0,2000),M(-1500,1500)};s.b={M(-1500,1500),M(0,2000),M(-1500,1500)};if(!P(0,20))s.b=s.a;
    if(uint8_t(s.kind)==2)s.half={M(0,900),M(0,900),M(0,900)};else s.radius=M(0,700);if(W(40))s.radius=M(-300,300);s.yaw=P(0,4)?M(-1000,1000):Real{};if(W(60))s.yaw=M(-2000,2000);if(W(60))s.a.x=Real::fromInt(200000);return s;}
template<class S>S pose(int r){S p;p.position={M(-r,r),Real{},M(-r,r)};p.yaw=P(0,3)?M(-1000,1000):Real{};if(W(80))p.yaw=M(-3000,3000);if(W(80))p.position.y=Real::fromInt(P(99999,100001));return p;}
template<class A>A attacks(){A a;int n=int(P(1,6));for(int i=0;i<n;++i){int64_t id=P(1,9);auto&d=a[id];d.id=id;d.windup=uint32_t(P(0,6));d.active=uint32_t(P(1,6));d.recovery=uint32_t(P(0,9));d.cancelFrom=uint32_t(P(0,d.windup+d.active+d.recovery));d.bufferTicks=uint32_t(P(0,12));if(W(20))d.active=0;if(W(20))d.cancelFrom=99;if(W(20))d.id=77;}
    for(auto&[id,d]:a)for(auto&[k,e]:a)if(P(0,1))d.combos.push_back(k);if(W(20))a.begin()->second.combos.push_back(55);return a;}
template<class H,class S,class K,class A>H boxes(const A&a){H h;for(auto&[id,d]:a)if(P(0,4)&&d.active){int64_t k=0;auto&v=h[id];int n=int(P(1,3));for(int i=0;i<n;++i){k+=P(1,4);auto from=uint32_t(P(d.windup,d.windup+d.active-1));v.push_back({k,from,uint32_t(P(from+1,d.windup+d.active)),shape<S,K>()});if(W(30))v.back().to+=9;if(W(30))v.back().id=1;}}return h;}
template<class B,class S,class K>B body(int64_t id,int r){B b;b.id=id;b.team=P(0,3);b.pose=pose<decltype(b.pose)>(r);int64_t k=0;int n=int(P(1,4));for(int i=0;i<n;++i){k+=P(1,3);b.hurtboxes.push_back({k,shape<S,K>()});}if(W(90))b.hurtboxes.clear();if(W(90))b.team=-1;return b;}
#define SEED auto sd=rng();
#define PAIR(o,n,eo,en) auto s_##o=rng();rng.seed(s_##o);auto o=eo;rng.seed(s_##o);auto n=en;
int main(int c,char**v){
    nemi_fdg_on_error([](void*,const char*m){printf("ERR %s\n",m);exit(1);},nullptr);
    int runs=atoi(v[2]);long hits=0,none=0,strikes=0,touch=0;
    for(int run=0;run<runs;++run){
        rng.seed(uint64_t(atoi(v[1]))*1000003+run);wild=run%4==3;
        // shapes
        for(int i=0;i<40;++i){PAIR(a,b,(shape<O::CombatShape,O::ShapeKind>()),(shape<N::CombatShape,N::ShapeKind>()))PAIR(e,f,(shape<O::CombatShape,O::ShapeKind>()),(shape<N::CombatShape,N::ShapeKind>()))PAIR(p,q,pose<O::CombatPose>(900),pose<N::CombatPose>(900))
            SAME(O::valid(a),N::valid(b));auto w=O::toWorld(a,p);auto x=N::toWorld(b,q);SAME(w.a,x.a);SAME(w.b,x.b);SAME(w.yaw,x.yaw);SAME(w.half,x.half);SAME(int(w.kind),int(x.kind));
            auto [r,s]=both(0,[&]{return O::overlaps(w,e);},[&]{return N::overlaps(x,f);});SAME(r,s);touch+=r;}
        // blows
        PAIR(oa,na,attacks<O::AttackSet>(),attacks<N::AttackSet>())PAIR(oh,nh,(boxes<O::HitboxSet,O::CombatShape,O::ShapeKind>(oa)),(boxes<N::HitboxSet,N::CombatShape,N::ShapeKind>(na)))
        SAME(O::valid(oa),N::valid(na));SAME(O::valid(oa,oh),N::valid(na,nh));
        PAIR(ob,nb,(body<O::CombatBody,O::CombatShape,O::ShapeKind>(50,300)),(body<N::CombatBody,N::CombatShape,N::ShapeKind>(50,300)))
        std::vector<O::CombatBody> ot;std::vector<N::CombatBody> nt;int crowd=int(P(1,run%5?12:60));for(int i=0;i<crowd;++i){int64_t id=P(0,30)?i+1:P(1,60);if(P(0,1))id=100-id;PAIR(x,y,(body<O::CombatBody,O::CombatShape,O::ShapeKind>(id,2500)),(body<N::CombatBody,N::CombatShape,N::ShapeKind>(id,2500)))ot.push_back(x);nt.push_back(y);}
        O::MeleeState os;N::MeleeState ns;O::DodgeState od;N::DodgeState nd;O::GuardState og;N::GuardState ng;O::PoiseState op;N::PoiseState np;O::LockOnState ol;N::LockOnState nl;
        O::DodgeConfig odc;N::DodgeConfig ndc;O::GuardConfig ogc;N::GuardConfig ngc;O::PoiseConfig opc;N::PoiseConfig npc;O::LockOnConfig olc;N::LockOnConfig nlc;
        odc.duration=ndc.duration=uint32_t(P(W(3)?0:3,20));odc.invulnFrom=ndc.invulnFrom=uint32_t(P(0,3));odc.invulnTo=ndc.invulnTo=uint32_t(P(3,W(3)?30:3));odc.cooldown=ndc.cooldown=uint32_t(P(0,20));
        ogc.halfArc=ngc.halfArc=M(0,W(3)?600:500);ogc.rearmTicks=ngc.rearmTicks=uint32_t(P(0,30));opc.maximum=npc.maximum=P(W(3)?0:1000,100000);opc.recoveryPerTick=npc.recoveryPerTick=P(0,W(3)?2000000000:3000);opc.recoveryDelay=npc.recoveryDelay=uint32_t(P(0,40));opc.blockScaleMilli=npc.blockScaleMilli=P(0,1000);
        olc.range=nlc.range=M(1000,W(5)?25000:19000);olc.halfAngle=nlc.halfAngle=M(1,W(5)?700:500);olc.distanceWeight=nlc.distanceWeight=P(0,2000);olc.angleWeight=nlc.angleWeight=P(0,2000);
        std::vector<O::LockCandidate> oc;std::vector<N::LockCandidate> nc;for(int i=0,n=int(P(0,30));i<n;++i){Vec3 at{M(-15000,15000),M(-2000,2000),M(-15000,15000)};bool t=P(0,5)!=0;int64_t id=W(60)?3:P(0,1)?i+1:200-i;oc.push_back({id,at,t});nc.push_back({id,at,t});}
        uint32_t tick=run%7==6?0xffffff80u:uint32_t(P(0,5));bool held=false;
        for(int t=0;t<120;++t){
            tick+=P(0,20)?1:uint32_t(P(0,30));int64_t want=P(0,4)?0:P(1,9);bool yes=P(0,3)!=0;int64_t wo=0,wn=0;
            {auto [a,b]=both(1,[&]{return O::stepMelee(oa,os,tick,want,[&](int64_t i){wo=i;return yes;});},[&]{return N::stepMelee(na,ns,tick,want,[&](int64_t i){wn=i;return yes;});});SAME(a,b);SAME(wo,wn);}
            auto melee=[&]{SAME(os.attack,ns.attack);SAME(os.queued,ns.queued);SAME(os.started,ns.started);SAME(os.queuedAt,ns.queuedAt);SAME(os.lastTick,ns.lastTick);SAME(os.initialized,ns.initialized);SAME(os.hitTargets,ns.hitTargets);};melee();
            if(!P(0,2)){auto at=tick+uint32_t(P(0,3));bool ff=!P(0,3);auto [a,b]=both(2,[&]{return O::collectMeleeHits(oa,oh,os,at,ob,ot,ff);},[&]{return N::collectMeleeHits(na,nh,ns,at,nb,nt,ff);});SAME(a.has_value(),b.has_value());
                if(a&&b){SAME(a->size(),b->size());hits+=a->size();for(size_t i=0;i<a->size()&&i<b->size();++i){SAME((*a)[i].target,(*b)[i].target);SAME((*a)[i].hitbox,(*b)[i].hitbox);SAME((*a)[i].hurtbox,(*b)[i].hurtbox);}}else ++none;melee();}
            {bool r=!P(0,5);int o1=0,n1=0;auto [a,b]=both(3,[&]{return O::stepDodge(odc,od,tick,r,[&]{++o1;return yes;});},[&]{return N::stepDodge(ndc,nd,tick,r,[&]{++n1;return yes;});});SAME(a,b);SAME(o1,n1);SAME(bytes(od),bytes(nd));}
            if(!P(0,4))held=!held;{auto [a,b]=both(3,[&]{return O::stepGuard(ogc,og,tick,held);},[&]{return N::stepGuard(ngc,ng,tick,held);});SAME(a,b);SAME(bytes(og),bytes(ng));}
            PAIR(p,q,pose<O::CombatPose>(2000),pose<N::CombatPose>(2000))Vec3 from=P(0,20)?Vec3{M(-2000,2000),Real{},M(-2000,2000)}:p.position;
            auto k=O::resolveCombatContact(odc,od,ogc,og,p,from,tick,!P(0,9));rng.discard(0);SAME(O::insideGuardArc(ogc,p,from),N::insideGuardArc(ngc,q,from));
            {auto [a,b]=both(3,[&]{return O::stepPoise(opc,op,tick);},[&]{return N::stepPoise(npc,np,tick);});SAME(a,b);SAME(bytes(op),bytes(np));}
            if(!P(0,3)){int64_t dm=P(W(20)?-1:0,40000);auto a=O::applyPoiseHit(opc,op,tick,dm,k);auto b=N::applyPoiseHit(npc,np,tick,dm,N::MeleeContact(k));SAME(a.has_value(),b.has_value());if(a&&b){SAME(a->poiseDamage,b->poiseDamage);SAME(a->broke,b->broke);SAME(a->stunUntil,b->stunUntil);}SAME(bytes(op),bytes(np));}
            if(!P(0,30)){SAME(O::applyParryStagger(opc,op,tick),N::applyParryStagger(npc,np,tick));SAME(bytes(op),bytes(np));}
            {O::LockCommand oq;N::LockCommand nq;oq.toggle=nq.toggle=!P(0,12);oq.switchDirection=nq.switchDirection=P(0,2)?0:int(P(-1,W(20)?2:1));auto [a,b]=both(4,[&]{return O::stepLockOn(olc,ol,tick,p,oc,oq);},[&]{return N::stepLockOn(nlc,nl,tick,q,nc,nq);});SAME(a.has_value(),b.has_value());if(a&&b){SAME(a->target,b->target);SAME(a->changed,b->changed);SAME(a->broken,b->broken);}SAME(bytes(ol),bytes(nl));
                if(!oc.empty()){auto i=size_t(P(0,oc.size()-1));SAME(O::lockScore(olc,p,oc[i]),N::lockScore(nlc,q,nc[i]));}}
            for(auto*x:{&oc})for(size_t i=0;i<x->size();++i){oc[i].position.x+=M(-300,300);nc[i].position=oc[i].position;}
        }
        // areas
        auto def=[&](auto d){using D=decltype(d);d.id=3;d.area.shape=decltype(d.area.shape)(P(0,3));d.area.radius=M(W(20)?-100:300,6000);d.area.inner=M(0,d.area.shape==decltype(d.area.shape)::Ring?300:9000);d.area.halfAngle=M(1,W(20)?700:500);d.area.length=M(300,9000);d.area.halfWidth=M(100,2000);
            d.anchor=decltype(d.anchor)(P(0,1));d.offset={M(-1000,1000),M(-1000,1000)};d.windup=uint32_t(P(0,12));d.active=uint32_t(P(1,14));d.recovery=uint32_t(P(0,10));d.interval=uint32_t(P(0,1)*P(1,W(9)?20:d.active));d.damage=P(0,5000);d.damageMin=P(0,W(9)?6000:d.damage);d.falloff=P(0,1);d.oncePerTarget=P(0,1);d.trackAim=P(0,1);
            d.sweep=uint8_t(d.area.shape)==2&&P(0,1);if(W(20))d.sweep=true;d.cancelOnSourceDeath=P(0,1);d.friendlyFire=!P(0,3);if(P(0,1)){d.minRange=M(0,2000);d.maxRange=M(2000,9000);}if(P(0,1))d.statuses={P(W(9)?0:1,5),2};return D(d);};
        PAIR(ox,nx,def(O::TelegraphDef{}),def(N::TelegraphDef{}))SAME(O::valid(ox),N::valid(nx));O::TelegraphSet oset{{3,ox}};N::TelegraphSet nset{{3,nx}};
        O::CasterPose ow{{M(-3000,3000),M(-3000,3000)},M(-1000,1000),true};N::CasterPose nw{ow.position,ow.yaw,true};Vec2 aim{M(-9000,9000),M(-9000,9000)};if(!P(0,9))aim=ow.position;
        auto oi=O::beginTelegraph(oset,3,1,tick,7,P(0,2),ow,aim);auto ni=N::beginTelegraph(nset,3,1,tick,7,oi?oi->team:0,nw,aim);SAME(oi.has_value(),ni.has_value());if(!oi||!ni)continue;
        std::vector<O::TelegraphTarget> og2;std::vector<N::TelegraphTarget> ng2;for(int i=0,n=int(P(0,run%6?20:200));i<n;++i){int64_t id=W(100)?2:P(0,1)?i+1:900-i;O::TelegraphTarget x{id,P(0,2),{M(-9000,9000),M(-9000,9000)},M(W(100)?-10:0,900),P(0,9)!=0};og2.push_back(x);ng2.push_back({x.id,x.team,x.position,x.radius,x.targetable});}
        for(int t=0;t<45;++t){
            auto i=&*oi;auto j=&*ni;
            SAME(i->pose.origin,j->pose.origin);SAME(i->pose.yaw,j->pose.yaw);SAME(i->caster,j->caster);SAME(i->live,j->live);SAME(i->released,j->released);SAME(i->struck,j->struck);SAME(i->stepped,j->stepped);SAME(i->lastTick,j->lastTick);SAME(i->lastStrike,j->lastStrike);SAME(i->hit,j->hit);
            for(size_t k=0;k<og2.size();k+=7){auto r=M(-100,1200);SAME(O::areaHits(ox.area,i->pose,og2[k].position,og2[k].radius,r),N::areaHits(nx.area,j->pose,ng2[k].position,ng2[k].radius,r));SAME(O::areaFalloffMilli(ox.area,i->pose,og2[k].position),N::areaFalloffMilli(nx.area,j->pose,ng2[k].position));}
            std::optional<Vec2> to;if(!P(0,2))to=Vec2{M(-9000,9000),M(-9000,9000)};if(!P(0,60))ow.alive=nw.alive=false;ow.position.x+=M(-100,100);nw.position=ow.position;
            auto [a,b]=both(5,[&]{return O::stepTelegraph(oset,*oi,tick,ow,to,og2);},[&]{return N::stepTelegraph(nset,*ni,tick,nw,to,ng2);});SAME(a.has_value(),b.has_value());
            if(a&&b){SAME(int(a->phase),int(b->phase));SAME(a->events.size(),b->events.size());for(size_t k=0;k<a->events.size()&&k<b->events.size();++k)SAME(int(a->events[k]),int(b->events[k]));SAME(a->hits.size(),b->hits.size());strikes+=a->hits.size();
                for(size_t k=0;k<a->hits.size()&&k<b->hits.size();++k){SAME(a->hits[k].target,b->hits[k].target);SAME(a->hits[k].damage,b->hits[k].damage);SAME(a->hits[k].falloffMilli,b->hits[k].falloffMilli);SAME(a->hits[k].statuses,b->hits[k].statuses);}
                SAME(a->view.progressMilli,b->view.progressMilli);SAME(a->view.activeMilli,b->view.activeMilli);SAME(a->view.live,b->view.live);SAME(int(a->view.phase),int(b->view.phase));SAME(a->view.pose.yaw,b->view.pose.yaw);}
            tick+=P(0,15)?1:uint32_t(P(0,20));
        }
    }
    printf("checks %ld bad %ld touch %ld hits %ld none %ld strikes %ld\n",checks,bad,touch,hits,none,strikes);const char* n[]={"overlap","blow","collect","small","lock","telegraph"};for(int k=0;k<6;++k)printf("%s %.0f/%.0f  ",n[k],T[k][0]/C[k]*1e9,T[k][1]/C[k]*1e9);puts(" ns old/new");
}
