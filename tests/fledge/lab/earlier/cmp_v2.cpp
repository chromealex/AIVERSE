#include "old/mechanics/VehicleControllers.h"
#include "engine/mechanics/VehicleControllers.h"
#include <chrono>
#include <random>
#include <cstdio>
#include <cstdlib>
#include <bit>
extern "C" void nemi_fdg_on_error(void(*)(void*,const char*),void*);
using namespace nemi; namespace O=oldmech; namespace N=lib::mechanics;
std::mt19937_64 rng;
int64_t P(int64_t a,int64_t b){return a+int64_t(rng()%uint64_t(b-a+1));}
Real R(int64_t a,int64_t b){return Real::fromRatio(P(a*1000,b*1000),1000);}
Real M(int64_t a,int64_t b){return Real::fromRatio(P(a,b),1000);}
long checks=0,bad=0;
template<class T>uint64_t bits(const T&v){if constexpr(std::is_same_v<T,Real>)return v.bits();else return uint64_t(v);}
#define SAME(a,b) do{++checks;if(bits(a)!=bits(b)){if(bad++<10)printf("differ %s %a %a\n",#a,double(std::bit_cast<double>(bits(a))),std::bit_cast<double>(bits(b)));}}while(0)
template<class A,class B>void copy(A&a,const B&b){static_assert(sizeof(A)==sizeof(B));memcpy((void*)&a,(const void*)&b,sizeof(A));}
template<class D>D def(int kind,bool wild){
    D d;d.kind=decltype(d.kind)(kind);auto&w=d.wheeled;
    w.mass=R(300,5000);w.cgHeight=M(0,1200);w.automatic=P(0,3);w.shiftTicks=uint32_t(P(0,20));w.friction=M(300,1800);w.brakeForce=R(0,30000);
    w.driftEnter=M(10,60);w.driftExit=M(1,10);w.driftMinSpeed=R(1,10);w.maxSteer=M(20,200);w.steerFalloffSpeed=R(0,60);w.drag=M(100,900);
    if(P(0,1)){w.suspension.stiffness=R(8000,120000);w.suspension.damping=R(0,9000);w.suspension.antiRoll=P(0,1)?R(0,20000):Real{};w.suspension.travel=M(50,400);}
    if(P(0,2)==0){w.wheels.clear();int n=int(P(1,8));for(int i=0;i<n;++i)w.wheels.push_back({{M(-1500,1500),M(-300,300),M(-3000,3000)},M(200,900),i==0||P(0,1),bool(P(0,1)),bool(P(0,1)),bool(P(0,1))});}
    if(wild)switch(P(0,8)){case 0:w.gears.clear();break;case 1:w.torque.clear();break;case 2:w.mass=Real{};break;case 3:w.gears[1]=R(4,5);break;case 4:w.wheels.clear();break;case 5:w.shiftTicks=900;break;case 6:w.idleRpm=R(8000,9000);break;case 7:w.torque.resize(70);break;case 8:w.suspension.travel=Real{};break;}
    d.tracked.mass=R(1000,60000);d.tracked.maxSpeed=R(1,30);d.tracked.drag=M(0,3000);d.tracked.lateralGrip=R(0,30);d.hover.height=M(300,5000);d.hover.lateralDamping=M(0,9000);d.flight.thrust=R(10000,200000);d.flight.stallSpeed=R(10,50);d.flight.recoverSpeed=d.flight.stallSpeed+R(0,10);
    if(wild)switch(P(0,4)){case 0:d.tracked.trackWidth=Real{};break;case 1:d.hover.yawResponse=R(200,300);break;case 2:d.flight.maxPitch=M(241,400);break;case 3:d.flight.recoverSpeed=Real{};break;}
    return d;
}
int main(int c,char**v){
    nemi_fdg_on_error([](void*,const char*m){printf("ERR %s\n",m);exit(1);},nullptr);
    int seed=atoi(v[1]),runs=c>2?atoi(v[2]):400;double to=0,tn=0;
    for(int run=0;run<runs;++run){
        int step=-1,kind=run%4;bool wild=run%9==8;
        rng.seed(seed*100000+run);auto od=def<O::VehicleControllerDef>(kind,wild);rng.seed(seed*100000+run);auto nd=def<N::VehicleControllerDef>(kind,wild);
        SAME(O::valid(od),N::valid(nd));SAME(O::vehicleStaticSag(od.wheeled),N::vehicleStaticSag(nd.wheeled));
        Vec3 at{R(-50,50),R(0,3),R(-50,50)};Real yaw=R(-3,3);
        auto os=O::makeVehicleState(od,at,yaw);auto ns=N::makeVehicleState(nd,at,yaw);
        Real dt=Real::fromRatio(1,P(0,2)==0?20:P(0,1)?60:128);bool per=P(0,1);uint32_t tick=run%7==6?0xfffffe00u:uint32_t(P(0,9));O::VehicleInput oi{};O::VehicleContacts ok{};O::VehiclePerformance op{};
        for(step=0;step<600;++step){
            if(step%int(P(1,25))==0){oi.throttle=P(0,2)?M(0,1000):Real{};oi.brake=P(0,2)?Real{}:M(0,1000);oi.steer=M(-1000,1000);oi.pitch=M(-300,1000);oi.roll=P(0,1)?Real{}:M(-1000,1000);oi.yaw=M(-1000,1000);oi.handbrake=P(0,5)==0;}
            oi.shiftUp=P(0,20)==0;oi.shiftDown=P(0,20)==0;
            if(P(0,40)==0){ok.grounded=P(0,3);ok.groundHeight=M(-500,500);if(P(0,1))ok.groundNormal={M(-200,200),M(900,1000),M(-200,200)};else ok.groundNormal={Real{},1_fx,Real{}};ok.grip=M(200,1500);ok.rolling=M(0,3000);op.engine=M(0,1000);op.grip=M(300,1000);op.lift=M(300,1000);op.brakes=M(0,1000);
                ok.wheels.clear();if(per&&kind==0)for(size_t i=0;i<od.wheeled.wheels.size();++i)ok.wheels.push_back({P(0,5)!=0&&ok.grounded,M(100,2000),M(0,4000),M(-200,200),P(0,9)});}
            if(kind>1&&P(0,60)==0)ok.grounded=!ok.grounded;
            auto in2=oi;if(P(0,300)==0)in2.steer=R(2,3);auto k2=ok;if(P(0,300)==0)k2.grip=R(5,6);if(P(0,300)==0)k2.wheels.resize(P(1,17));
            tick+=P(0,300)==0?0:1;
            N::VehicleInput ni;copy(ni,in2);N::VehicleContacts nk;nk.grounded=k2.grounded;nk.groundHeight=k2.groundHeight;nk.groundNormal=k2.groundNormal;nk.grip=k2.grip;nk.rolling=k2.rolling;nk.surface=k2.surface;for(auto&w:k2.wheels)nk.wheels.push_back({w.grounded,w.grip,w.rolling,w.height,w.surface});
            N::VehiclePerformance np;copy(np,op);
            if(P(0,400)==0){os.position.x=ns.position.x=R(100001,100002);}
            auto t0=std::chrono::steady_clock::now();auto a=O::stepVehicle(od,os,tick,dt,in2,k2,op);auto t1=std::chrono::steady_clock::now();auto b=N::stepVehicle(nd,ns,tick,dt,ni,nk,np);auto t2=std::chrono::steady_clock::now();
            to+=std::chrono::duration<double,std::milli>(t1-t0).count();tn+=std::chrono::duration<double,std::milli>(t2-t1).count();
            SAME(a.has_value(),b.has_value());
            #define F(x) SAME(os.x,ns.x)
            F(position.x);F(position.y);F(position.z);F(velocity.x);F(velocity.y);F(velocity.z);F(yaw);F(yawRate);F(pitch);F(roll);F(steer);F(rpm);F(airspeed);F(sink);F(longAccel);F(trackLeft);F(trackRight);F(gear);F(shiftUntil);F(slipMask);F(lastTick);F(grounded);F(drifting);F(stalled);F(initialized);
            if(!a||!b){if(os.position.x>Real::fromInt(100000))os.position.x=ns.position.x=Real{};if(bad)break;continue;}
            #define G(x) SAME(a->x,b->x)
            G(events.size());for(size_t i=0;i<a->events.size()&&i<b->events.size();++i){G(events[i].kind);G(events[i].value);}
            G(forwardSpeed);G(slipAngle);G(slipMask);G(from.x);G(to.y);
            #define H(x) G(telemetry.x)
            H(wheelCount);H(speed);H(longAccel);H(latAccel);H(brakeForce);H(suspended);H(braking);H(skidding);H(drifting);H(body.heave);H(body.pitchRate);H(body.rollRate);
            for(int i=0;i<16;++i){
            #define W(x) H(wheels[i].x)
            W(load);W(compression);W(longForce);W(latForce);W(slip);W(surface);W(grounded);W(braking);W(locked);W(slipping);}
            if(bad)break;
        }
        if(bad)break;
    }
    printf("%s: %ld checks, new %.1f ms, old %.1f ms\n",bad?"DIFFERENT":"same",checks,tn,to);return bad!=0;
}
