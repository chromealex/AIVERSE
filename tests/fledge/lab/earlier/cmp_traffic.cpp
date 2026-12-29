#include "old/mechanics/Traffic.h"
#include "engine/mechanics/Traffic.h"
#include <chrono>
#include <random>
#include <cstdio>
#include <cstdlib>
extern "C" void nemi_fdg_on_error(void(*)(void*,const char*),void*);
using namespace nemi; namespace O=oldmech; namespace N=lib::mechanics;
std::mt19937_64 rng;
int64_t P(int64_t a,int64_t b){return a+int64_t(rng()%uint64_t(b-a+1));}
Real M(int64_t a,int64_t b){return Real::fromRatio(P(a,b),1000);}
long checks=0,bad=0;
template<class T>uint64_t bits(const T&v){if constexpr(std::is_same_v<T,Real>)return v.bits();else return uint64_t(v);}
#define SAME(a,b) do{++checks;if(bits(a)!=bits(b)){if(bad++<10)printf("differ %s line %d\n",#a,__LINE__);}}while(0)
void V(Vec2 a,Vec2 b){SAME(a.x,b.x);SAME(a.y,b.y);}
void L(const std::vector<Vec2>&a,const std::vector<Vec2>&b){SAME(a.size(),b.size());for(size_t i=0;i<a.size()&&i<b.size();++i)V(a[i],b[i]);}
double tn,to;template<class A,class B>void timed(A a,B b){auto t0=std::chrono::steady_clock::now();a();auto t1=std::chrono::steady_clock::now();b();auto t2=std::chrono::steady_clock::now();to+=std::chrono::duration<double,std::milli>(t1-t0).count();tn+=std::chrono::duration<double,std::milli>(t2-t1).count();}
void T(const char*n){printf("  %-10s new %.2f ms old %.2f ms\n",n,tn,to);tn=to=0;}
int main(int c,char**v){
    nemi_fdg_on_error([](void*,const char*m){printf("ERR %s\n",m);exit(1);},nullptr);rng.seed(atoi(v[1]));
    std::vector<std::vector<uint8_t>> maps;std::vector<std::pair<int,int>> sizes;
    for(int m=0;m<60;++m){int w=int(P(1,160)),h=int(P(1,160));std::vector<uint8_t> r(size_t(w*h));
        int nx=int(P(0,6)),nz=int(P(0,6));for(int i=0;i<nx;++i){int a=int(P(0,h-1)),t=int(P(1,8));for(int z=a;z<std::min(h,a+t);++z)for(int x=int(P(0,w/2));x<w;++x)r[size_t(z*w+x)]=1;}
        for(int i=0;i<nz;++i){int a=int(P(0,w-1)),t=int(P(1,8));for(int x=a;x<std::min(w,a+t);++x)for(int z=0;z<h;++z)r[size_t(z*w+x)]=1;}
        for(int i=0;i<w*h/50;++i)r[size_t(P(0,w*h-1))]^=1;maps.push_back(r);sizes.push_back({w,h});}
    for(size_t m=0;m<maps.size();++m){auto[w,h]=sizes[m];O::TrafficNetConfig oc;oc.laneWidth=M(100,3000);oc.parkingLanes=int(P(0,2));oc.maxRoadWidth=int(P(2,9));N::TrafficNetConfig nc{oc.laneWidth,oc.parkingLanes,oc.maxRoadWidth,oc.leftHand};
        O::TrafficNet a;N::TrafficNet b;timed([&]{a=O::buildTrafficNet(w,h,maps[m],oc);},[&]{b=N::buildTrafficNet(w,h,maps[m],nc);});
        SAME(a.pieces.size(),b.pieces.size());SAME(a.junctions.size(),b.junctions.size());SAME(a.pieceAt==b.pieceAt,true);SAME(a.junctionAt==b.junctionAt,true);if(bad)break;
        for(size_t i=0;i<a.pieces.size();++i){auto&p=a.pieces[i];auto&q=b.pieces[i];SAME(p.axis,q.axis);SAME(p.along0,q.along0);SAME(p.along1,q.along1);SAME(p.across0,q.across0);SAME(p.across1,q.across1);SAME(p.lanes,q.lanes);SAME(p.junction==q.junction,true);}
        for(size_t i=0;i<a.junctions.size();++i){auto&p=a.junctions[i];auto&q=b.junctions[i];SAME(p.x0,q.x0);SAME(p.z0,q.z0);SAME(p.x1,q.x1);SAME(p.z1,q.z1);SAME(p.piece==q.piece,true);SAME(p.signal,q.signal);}}
    T("net");
    for(int k=0;k<400;++k){O::TrafficPiece p;N::TrafficPiece q;int n=int(P(1,30));Vec2 at{M(-50000,50000),M(-50000,50000)};Real far{};
        for(int i=0;i<n;++i){if(i){Vec2 d{M(-3000,3000),M(-3000,3000)};if(P(0,20)==0)d={};at=at+d;far+=d.length();}p.line.push_back(at);p.at.push_back(far);}
        p.len=far;p.laneW=P(0,1)?M(300,2000):Real{};p.median=M(0,1000);q.line=p.line;q.at=p.at;q.len=p.len;q.laneW=p.laneW;q.median=p.median;O::TrafficNet on;N::TrafficNet nn;on.cfg.leftHand=nn.cfg.leftHand=P(0,1);
        timed([&]{},[&]{});
        for(int i=0;i<30;++i){Real a=M(-2000,40000),x=M(-5000,5000);V(O::trafficDetail::at(p,a,x),N::trafficDetail::at(q,a,x));V(O::trafficDetail::curvePoint(p,a),N::trafficDetail::curvePoint(q,a));int d=P(0,1)?1:-1;V(O::trafficDir(p,a,d),N::trafficDir(q,a,d));Vec2 z=at+Vec2{M(-20000,20000),M(-20000,20000)};Real A,B,C,D;timed([&]{A=O::trafficAlongOf(p,z);B=O::trafficAcrossOf(p,z);},[&]{C=N::trafficAlongOf(q,z);D=N::trafficAcrossOf(q,z);});SAME(A,C);SAME(B,D);
            int l=int(P(0,2));L(O::trafficLaneCurve(on,p,d,l,a),N::trafficLaneCurve(nn,q,d,l,a));Real to2=M(-2000,40000);L(O::trafficLaneBetween(on,p,d,l,a,to2),N::trafficLaneBetween(nn,q,d,l,a,to2));
            Real ahead=M(0,30000);Vec2 e,f;e=O::trafficPursuit(z,p.line,ahead);f=N::trafficPursuit(z,q.line,ahead);V(e,f);}
        V(O::trafficPursuit(at,{},1_fx),N::trafficPursuit(at,{},1_fx));}
    T("curves");
    for(int k=0;k<60000;++k){O::TrafficDriverParams a;a.steerGain=M(0,9000);N::TrafficDriverParams b{a.steerGain,a.throttleGain,a.brakeGain,a.deadband};Real yaw=M(-3000,3000),sp=P(0,3)?M(-2000,30000):M(-300,600),ts=P(0,2)?M(0,30000):Real{};Vec2 p{M(-9000,9000),M(-9000,9000)},t=P(0,20)?Vec2{M(-9000,9000),M(-9000,9000)}:p;
        O::VehicleInput x;N::VehicleInput y;timed([&]{x=O::trafficDriverInput(a,yaw,sp,p,t,ts);},[&]{y=N::trafficDriverInput(b,yaw,sp,p,t,ts);});SAME(x.steer,y.steer);SAME(x.throttle,y.throttle);SAME(x.brake,y.brake);SAME(x.handbrake,y.handbrake);
        if(k%20==0){std::vector<Vec2> o{p},n{p};int s=int(P(1,9));O::trafficCurve(p,t,{yaw,sp},s,o);N::trafficCurve(p,t,{yaw,sp},s,n);L(o,n);}}
    T("driver");
    O::TrafficWalkSearch os;N::TrafficWalkSearch ns;
    for(int k=0;k<600;++k){size_t m=size_t(k/10);auto[w,h]=sizes[m];auto walk=maps[m];if(k%3==0)for(auto&x:walk)x=x?0:1;int s=int(P(-1,w*h)),g=int(P(0,w*h-1)),most=P(0,3)?200000:int(P(1,900));std::vector<int32_t> a,b,c1,d;bool x,y;
        timed([&]{x=O::trafficWalkRoute(w,h,walk,s,g,os,a,most);},[&]{y=N::trafficWalkRoute(w,h,walk,s,g,ns,b,most);});SAME(x,y);SAME(a==b,true);
        std::vector<int32_t> da,pa,db,pb;int far=P(0,1)?INT32_MAX:int(P(0,60));O::trafficWalkField(w,h,walk,s,da,pa,far);N::trafficWalkField(w,h,walk,s,db,pb,far);SAME(da==db,true);SAME(pa==pb,true);SAME(O::trafficWalkPath(pa,da,g)==N::trafficWalkPath(pb,db,g),true);}
    T("walk");printf("%s: %ld checks\n",bad?"DIFFERENT":"same",checks);return bad!=0;
}
