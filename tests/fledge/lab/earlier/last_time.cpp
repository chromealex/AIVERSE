#include "engine/mechanics/laststanding/LastStanding.h"
#include <chrono>
#include <cstdio>
using namespace nemi;using namespace nemi::lib::mechanics;
template<class F> void t(const char* n,int times,F f){double best=1e9;for(int r=0;r<9;++r){auto a=std::chrono::steady_clock::now();for(int i=0;i<times;++i)f(i);best=std::min(best,std::chrono::duration<double,std::nano>(std::chrono::steady_clock::now()-a).count()/times);}std::printf("%-10s %.0f\n",n,best);}
volatile int64_t sink;
int main(){
 SafeZoneDef d;d.bounds={{-1000_fx,-1000_fx},{1000_fx,1000_fx}};d.initial={{},1400_fx};for(int i=0;i<8;++i){SafeZonePhase p;p.waitTicks=3000;p.shrinkTicks=3000;p.radius=Real::fromInt(1000-i*100);d.phases.push_back(p);}
 t("zone",3000,[&,z=beginSafeZone(3)](int i)mutable{if(!i)z=beginSafeZone(3);auto e=stepSafeZone(d,z,uint32_t(i));sink=e->size();});
 auto z=beginSafeZone(3);stepSafeZone(d,z,3500);
 t("circle",3000,[&](int i){sink=safeZoneCircle(d,z,uint32_t(3500+i%50)).radius>1_fx;});
 t("outside",3000,[&](int i){sink=outsideSafeZone(d,z,uint32_t(3500+i%50),{5_fx,{},9_fx});});
 BombardmentDef b;b.shellsPerVolley=3;b.shellInterval=5;
 t("fire",3000,[&,s=beginBombardment(b,3)](int i)mutable{if(!i)s=beginBombardment(b,3);sink=stepBombardment(b,s,{{},300_fx},uint32_t(i))->size();});
 SupplyDropDef c;c.intervalTicks=300;c.maxDrops=9;
 t("crates",3000,[&,s=beginSupplyDrops(3)](int i)mutable{if(!i)s=beginSupplyDrops(3);sink=stepSupplyDrops(c,s,{{},300_fx},uint32_t(i))->size();});
 InsertionFlightDef fd;auto f=*planInsertionFlight(fd,d.bounds,3,0);SkydiveDef sd;SkydiveInput in;in.move={1_fx,{}};in.jump=true;
 t("dive",800,[&,s=SkydiverState{}](int i)mutable{if(!i)s={};sink=stepSkydiver(sd,fd,f,s,in,0_fx,uint32_t(i+160))->size();});
 t("flight",3000,[&](int i){sink=insertionPosition(f,uint32_t(i)).x>1_fx;});
 LastStandingStandings base;for(int i=1;i<=100;++i)addLastStandingCompetitor(base,i,1+i/4);startLastStandingStandings(base,0);
 t("copy",300,[&](int i){auto s=base;sink=s.players.size();});
 t("down",300,[&](int i){auto s=base;sink=reportDown({},s,1+i%100,5,1,3)->size();});
 t("hurt",300,[&,s=base](int i)mutable{sink=reportDamage(s,1+i%100,1+(i+50)%100,3,3);});
 t("ranking",300,[&](int i){sink=lastStandingRanking(base).size();});
}
