#include "old/mechanics/LocomotionModes.h"
#include "engine/mechanics/LocomotionModes.h"
#include <chrono>
#include <random>
#include <cstdio>
#include <cstdlib>
extern "C" void nemi_fdg_on_error(void(*)(void*,const char*),void*);
using namespace nemi; namespace O=oldmech; namespace N=lib::mechanics;
std::mt19937_64 rng;
int64_t P(int64_t a,int64_t b){return a+int64_t(rng()%uint64_t(b-a+1));}
Real M(int64_t a,int64_t b){return Real::fromRatio(P(a,b),1000);}
Vec3 U(){return fxNormalize(Vec3{M(-1000,1000),P(0,2)?Real{}:M(-500,500),M(-1000,1000)});}
template<class S>std::string bytes(const S&s){std::string b;Archive a(&b);auto c=s;io(a,c);return b;}
using Clock=std::chrono::steady_clock;
template<class C>C config(bool wild){
    C c;if(P(0,2)){c.motion.maxJumps=uint32_t(P(1,3));c.motion.gravity=M(0,40000);c.motion.jumpSpeed=M(0,20000);c.maxSlope=M(50,240);c.staminaMax=P(0,2)*20;c.staminaDrain=P(0,3);
        c.grappleSwing=P(0,1);c.autoLedgeGrab=P(0,1);c.dashTicks=uint32_t(P(1,12));c.dashCooldownTicks=uint32_t(P(0,20));c.wallRunTicks=uint32_t(P(1,30));c.grappleTicks=uint32_t(P(2,60));c.airDashes=uint32_t(P(0,3));
        c.vaultTicks=uint32_t(P(2,9));c.mantleTicks=uint32_t(P(2,9));c.oneWayDropTicks=uint32_t(P(0,12));c.wallReattachTicks=uint32_t(P(0,30));c.motion.coyoteTicks=uint32_t(P(0,8));}
    if(wild){Real* r[]={&c.motion.groundSpeed,&c.motion.braking,&c.maxSlope,&c.slideAcceleration,&c.slideSpeed,&c.ledgeMinHeight,&c.ledgeMaxHeight,&c.swimEnterDepth,&c.swimExitDepth,&c.floatDepth,&c.diveDepth,&c.swimAcceleration,&c.buoyancy,
        &c.mantleMinHeight,&c.vaultMaxHeight,&c.mantleMaxHeight,&c.dashSpeed,&c.dashEndSpeed,&c.wallRunSpeed,&c.wallRunMinSpeed,&c.wallRunGravityScale,&c.grappleMaxLength,&c.grappleArrive,&c.glideFallSpeed,&c.glideForwardSpeed,&c.vaultMinSpeed};
        uint32_t* t[]={&c.ledgeClimbTicks,&c.ledgeRegrabTicks,&c.ladderExitTicks,&c.vaultTicks,&c.dashTicks,&c.dashCooldownTicks,&c.airDashes,&c.wallRunTicks,&c.wallRunCooldownTicks,&c.grappleTicks,&c.oneWayDropTicks,&c.wallReattachTicks,&c.motion.maxJumps};
        int64_t* l[]={&c.staminaMax,&c.staminaDrain,&c.staminaRegen};
        switch(P(0,2)){case 0:*r[P(0,25)]=P(0,1)?M(-2000,20000):M(0,2000000);break;case 1:*t[P(0,12)]=uint32_t(P(0,1)?P(0,3):P(3000,40000));break;default:*l[P(0,2)]=P(-3,2000000000);}}
    return c;
}
template<class I>void change(I& in,bool wild){
    auto& e=in.env;
    if(!P(0,5)){in.wish={M(-1000,1000),M(-1000,1000)};if(!P(0,3))in.wish={};}
    if(!P(0,9))in.vertical=P(0,1)?Real{}:M(-1000,1000);
    if(!P(0,20))in.facing=P(0,2)?Vec2{M(-1000,1000),M(-1000,1000)}:Vec2{};
    in.jumpPressed=!P(0,12);in.grabPressed=!P(0,9);in.dropPressed=!P(0,40);in.dashPressed=!P(0,30);in.grapplePressed=!P(0,30);in.grappleReleased=!P(0,60);if(!P(0,10))in.jumpHeld=P(0,1);
    if(!P(0,14)){e.grounded=P(0,2)!=0;e.groundNormal=P(0,1)?Vec3{Real{},Real::fromInt(1),Real{}}:fxNormalize(Vec3{M(-900,900),M(300,1000),M(-900,900)});}
    if(!P(0,14))e.ceiling=!P(0,5);
    if(!P(0,14)){e.ledge=P(0,1);e.ledgeHeight=M(1000,2400);e.ledgeNormal=U();if(e.ledgeNormal==Vec3{})e.ledge=false;}
    if(!P(0,14)){e.ladder=P(0,1);e.ladderTop=!P(0,3);e.ladderBottom=!P(0,3);e.ladderNormal=U();if(e.ladderNormal==Vec3{})e.ladder=false;}
    if(!P(0,24))e.waterDepth=P(0,2)?Real{}:M(0,3000);
    if(!P(0,14)){e.climbable=P(0,1);e.wallNormal=U();if(e.wallNormal==Vec3{})e.climbable=false;}
    if(!P(0,14)){e.obstacle=P(0,1);e.obstacleHeight=M(100,1800);e.obstacleDepth=M(0,1200);e.obstacleNormal=U();if(e.obstacleNormal==Vec3{})e.obstacle=false;}
    if(!P(0,14)){e.wallContact=P(0,1);e.contactNormal=U();e.wallRunnable=P(0,3)!=0;e.wallId=P(0,3);if(e.contactNormal==Vec3{})e.wallContact=false;}
    if(!P(0,14))e.groundOneWay=P(0,1);
    if(!P(0,14)){e.grappleAnchor=P(0,2)!=0;e.grappleOffset={M(-12000,12000),M(-3000,12000),M(-12000,12000)};if(e.grappleOffset==Vec3{})e.grappleAnchor=false;}
    if(wild&&!P(0,20))switch(P(0,5)){case 0:in.wish.x=M(-1500,1500);break;case 1:e.waterDepth=M(-500,20000000);break;case 2:e.contactNormal.y=M(-3000,3000);break;case 3:e.obstacleHeight=M(-1000,200000);break;case 4:e.groundNormal={};break;case 5:e.grappleOffset={};}
}
int main(int c,char**v){
    nemi_fdg_on_error([](void*,const char*m){printf("ERR %s\n",m);exit(1);},nullptr);
    int seed=atoi(v[1]),runs=atoi(v[2]);double to=0,tn=0;long checks=0,bad=0,wrong=0,steps=0;long modes[12]={};uint64_t seen=0;
    auto fail=[&](const char*w,int run,int t){if(bad++<8)printf("differ %s run %d step %d\n",w,run,t);};
    for(int run=0;run<runs;++run){
        bool wild=run%5==4;rng.seed(seed*1000003+run);auto oc=config<O::LocomotionModeConfig>(wild);rng.seed(seed*1000003+run);auto nc=config<N::LocomotionModeConfig>(wild);
        if(++checks,O::locomotionModeError(oc)!=N::locomotionModeError(nc))fail("error",run,-1);
        if(O::valid(oc.motion)!=N::valid(nc.motion))fail("motion",run,-1);
        O::LocomotionState os;N::LocomotionState ns;O::MotionState om;N::MotionState nm;O::LocomotionInput oi;N::LocomotionInput ni;
        bool owner=run%4==1;int64_t po=P(0,60),pn=po;Real dt=Real::fromRatio(1,P(0,1)?60:20);uint32_t tick=run%6==5?0xffffff00u:uint32_t(P(0,9));
        for(int t=0;t<400;++t){
            auto keep=rng;change(oi,wild);rng=keep;change(ni,wild);tick+=wild&&!P(0,20)?uint32_t(P(0,40)):1;
            if(wild&&!P(0,60)){auto twist=[&](auto&s,int64_t w,int64_t x){switch(w){case 0:s.mode=decltype(s.mode)(x%13);break;case 1:s.motion.jumps=uint32_t(x%20);break;case 2:s.dashTick=uint32_t(x);break;case 3:s.stamina=x-20;break;case 4:s.motion.velocity.x=Real::fromInt(x*60-1000);break;case 5:s.ropeLength=Real::fromInt(x-3);break;case 6:s.wallBlockedUntil=uint32_t(x);break;case 7:s.mantle=decltype(s.mantle)(x%6);}};
                auto w=P(0,7),x=P(0,39);twist(os,w,x);twist(ns,w,x);if(O::valid(os)!=N::valid(ns))fail("valid",run,t);}
            auto so=[&](int64_t n){if(po<n)return false;po-=n;return true;};auto sn=[&](int64_t n){if(pn<n)return false;pn-=n;return true;};
            if(!P(0,50)){auto x=P(0,60);po+=x;pn+=x;}
            auto a=Clock::now();auto x=owner?O::stepLocomotionWithStamina(oc,os,oi,tick,dt,so):O::stepLocomotion(oc,os,oi,tick,dt);
            auto b=Clock::now();auto y=owner?N::stepLocomotionWithStamina(nc,ns,ni,tick,dt,sn):N::stepLocomotion(nc,ns,ni,tick,dt);
            auto d=Clock::now();to+=std::chrono::duration<double>(b-a).count();tn+=std::chrono::duration<double>(d-b).count();
            ++steps;++checks;if(x.has_value()!=y.has_value())fail("result",run,t);else if(!x)++wrong;
            else{++modes[int(x->mode)];seen|=x->events;if(x->velocity!=y->velocity||int(x->mode)!=int(y->mode)||x->events!=y->events||x->jumped!=y->jumped||x->sliding!=y->sliding||x->ignoreOneWay!=y->ignoreOneWay)fail("told",run,t);}
            if(bytes(os)!=bytes(ns)||po!=pn){fail("state",run,t);break;}
            O::MotionInput oq{oi.wish,oi.env.grounded,oi.jumpPressed,oi.env.ceiling};N::MotionInput nq{oq.wish,oq.grounded,oq.jumpPressed,oq.ceiling};
            auto p=O::stepMotion(oc.motion,om,oq,tick,dt);auto q=N::stepMotion(nc.motion,nm,nq,tick,dt);
            if(p.has_value()!=q.has_value()||(p&&(p->velocity!=q->velocity||p->jumped!=q->jumped))||om.velocity!=nm.velocity||om.jumps!=nm.jumps||om.jumpTick!=nm.jumpTick||om.buffered!=nm.buffered||om.lastGround!=nm.lastGround||om.lastTick!=nm.lastTick)fail("walk",run,t);
        }
    }
    printf("checks %ld bad %ld refused %ld events %llx modes",checks,bad,wrong,(unsigned long long)seen);for(long m:modes)printf(" %ld",m);printf("  ns old %.0f new %.0f\n",to/steps*1e9,tn/steps*1e9);
}
