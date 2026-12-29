#include "engine/mechanics/PerksPersistence.h"
#include <chrono>
#include <cstdio>
using namespace nemi; using namespace nemi::lib::mechanics;
#include <cstdlib>
#include <cstring>
template<class F> void t(const char*n,F f){const char*o=getenv("ONLY");if(o&&strcmp(o,n)){for(uint32_t i=0;i<100000;++i)if(o[0]==n[0]&&0)f(i);return;}if(o){for(uint32_t i=1;i<=1500000;++i)f(i);return;}double best=1e9;for(int r=0;r<5;++r){auto a=std::chrono::steady_clock::now();for(uint32_t i=1;i<=20000;++i)f(i+r*20000);best=std::min(best,std::chrono::duration<double,std::nano>(std::chrono::steady_clock::now()-a).count()/20000);}std::printf("%s %.0f\n",n,best);}
int main(){
 PerkDefinitions d;for(int64_t i=1;i<=40;++i){PerkDef p;p.id=i;p.scope=PerkScope(i%2);p.effects={{i%5+1,ModOp(i%3),1100},{i%4+1,ModOp::Multiply,1200}};p.maxSelections=0;d.perks[i]=p;}
 d.units[1]={1,0,true};d.units[2]={2,1};d.xpToNext={10,20,30};PerkConfig c;PerkState s;seedPerks(s,1);BattleDeck k;k.player=1;for(int i=0;i<6;++i)k.slots.push_back({i,i?2:1});addPlayer(d,s,k);
 auto&p=*progressOf(s,1);long x=0;
 t("stat_none",[&](uint32_t i){x+=evaluateStat(d,p,1,i,0,0);});
 for(int i=1;i<=12;++i)grantPerk(d,s,1,i,i%2?0:-1,1);
 t("stat12",[&](uint32_t i){x+=evaluateStat(d,p,1,i,0,0);});
 t("grantXp",[&](uint32_t){grantXp(d,c,s,1,0);});t("levels",[&](uint32_t){x+=availableLevels(d,c,p);});t("open_refused",[&](uint32_t){p.xp=0;openOffer(d,c,s,1);});
 t("open",[&](uint32_t){p.xp=50;p.offer.open=false;openOffer(d,c,s,1);});t("select",[&](uint32_t){p.xp=10;p.level=0;p.offer.open=true;p.mods.resize(12);if(p.offer.items.empty())p.offer.items={{OfferVariant::PlayerPerk,2,-1}};p.offer.items.resize(1);selectOffer(d,c,s,1,p.offer.revision,0,1);});
 t("grant",[&](uint32_t){p.mods.resize(12);grantPerk(d,s,1,2,-1,1);});t("scale",[&](uint32_t i){x+=scaleAmount(i,900);});t("valid",[&](uint32_t){x+=valid(s);});
 SummonConfig sc;std::vector<SummonPointDef> defs;for(int i=1;i<=8;++i)defs.push_back({i,0,{Real::fromInt(i*10),{},{}}});SummonState ss;addSummoner(sc,ss,1,0);for(int i=0;i<10;++i)registerAlly(ss,{100+i,1,2,i,0,0});SummonInput in;in.players={{1,1,{Real::fromInt(500),{},{}}}};
 t("summons8",[&](uint32_t i){x+=stepSummons(sc,defs,ss,i,in)->events.size();});t("view",[&](uint32_t i){x+=int(summonPointView(sc,defs[0],ss,1,i));});
 PickupConfig pc;PickupState ps;PickupInput pi;for(int i=0;i<200;++i)pi.spawns.push_back({0,1,{Real::fromInt(i+10),{},{}}});stepPickups(pc,ps,1,pi);pi.spawns.clear();pi.collectors={{1,{}},{2,{}}};uint32_t tt=1;
 t("pickups200",[&](uint32_t){x+=stepPickups(pc,ps,++tt,pi)->events.size();});printf("%ld\n",x);
}
