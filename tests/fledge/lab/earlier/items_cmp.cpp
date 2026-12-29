#include "nemilib/mechanics/ItemAffixes.h"
#include "nemilib/systems/Oath.h"
#include "nemilib/bots/SquadRoles.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <string>
using namespace nemi;using namespace nemi::lib;using namespace nemi::lib::mechanics;using namespace nemi::lib::bots;using namespace nemi::lib::systems;
struct Rng{uint64_t x;uint32_t next(){x=x*6364136223846793005ull+1442695040888963407ull;return uint32_t(x>>33);}int64_t below(int64_t n){return n>0?int64_t((uint64_t(next())<<31|next())%uint64_t(n)):0;}bool one(int n){return below(n)==0;}
 Real real(int64_t low,int64_t high){return Real::fromRatio(low+below(high-low+1),1000);}
 Vec3 place(int64_t w){const Real a=real(-w,w),b=real(-w,w),c=real(-w,w);return {a,b,c};}};
struct Dig{uint64_t h=1469598103934665603ull;std::string* log=nullptr;
 void n(int64_t v){h=(h^uint64_t(v))*1099511628211ull;h^=h>>29;if(log)*log+=std::to_string(v)+" ";}
 template<class T> void put(const T&x){if constexpr(std::is_same_v<T,Vec3>){n(q16(x.x));n(q16(x.y));n(q16(x.z));}else if constexpr(std::is_same_v<T,Real>)n(q16(x));else if constexpr(std::is_same_v<T,Vec2>){n(q16(x.x));n(q16(x.y));}else n(int64_t(x));}
 template<class...T> void operator()(const T&...x){(put(x),...);}
 template<class A,class B> void m(const std::map<A,B>&v){n(int64_t(v.size()));for(auto&[a,b]:v)(*this)(a,b);}
};
static bool print=true;static long line=0,want=-1;static std::string logtext;static double ms=0;static long calls=0;
Dig D(){Dig d;if(line==want){logtext.clear();d.log=&logtext;}return d;}
void out(const char*k,const Dig&d){if(print)printf("%s %ld %016llx %s\n",k,line,(unsigned long long)d.h,d.log?d.log->c_str():"");line++;}
template<class F> auto timed(F f){auto a=std::chrono::steady_clock::now();decltype(f()) r{};try{r=f();}catch(const std::exception&){}ms+=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-a).count();calls++;return r;}
static std::map<std::string,std::pair<double,long>> sums;struct Sums{~Sums(){if(!print)for(auto&[n,x]:sums)fprintf(stderr,"%-10s %9.1f\n",n.c_str(),x.first*1e6/double(x.second));}};static Sums sumsOut;
void lap(const char*n){auto&x=sums[n];x.first+=ms;x.second+=calls;ms=0;calls=0;}
void put(Dig&e,const ItemInstance&it){e(it.id,it.base,it.itemLevel,it.version,it.seed,it.affixes.size(),it.sockets.size());for(auto&x:it.affixes)e(x.affix,x.value);for(auto x:it.sockets)e(x);}
void item(Rng&r,int size){
 AffixData d;d.version=uint32_t(1+r.below(3));const int n=3+int(r.below(size*4));int64_t id=0;
 for(int i=0;i<n;i++){AffixDef a;a.id=id+=r.one(5)?1+r.below(4):1;a.group=r.one(3)?0:r.below(4+n/3);a.stat=1+r.below(9);a.prefix=r.one(2);a.tier=int32_t(1+r.below(9));a.weight=uint32_t(1+r.below(300));a.minItemLevel=uint32_t(1+r.below(12));a.slotMask=r.one(3)?~0u:uint32_t(r.below(16));a.minValue=r.below(100)-40;a.maxValue=a.minValue+r.below(50);d.affixes[a.id]=a;}
 for(int64_t b=1;b<=3;b++){ItemBaseDef x;x.id=b;x.slotMask=uint32_t(1+r.below(15));x.maxPrefixes=int32_t(r.below(5));x.maxSuffixes=int32_t(r.below(5));for(int k=int(r.below(5));k>0;k--)x.socketColors.push_back(uint8_t(r.below(3)));for(int k=int(r.below(4));k>0;k--){const int64_t s=1+r.below(9);x.implicitStats.push_back({s,r.below(30)-9});}d.bases[b]=x;}
 for(int64_t g=1;g<=5;g++)d.gems[g]={g,1+r.below(9),r.below(40),uint8_t(1+r.below(2))};
 if(r.one(3)){auto q=d;auto&a=q.affixes.begin()->second;switch(r.below(13)){case 0:a.id=99;break;case 1:a.group=-1;break;case 2:a.stat=0;break;case 3:a.tier=101;break;case 4:a.weight=0;break;case 5:a.weight=1000001;break;case 6:a.maxValue=a.minValue-1;break;case 7:a.minItemLevel=0;break;case 8:q.bases[1].id=2;break;case 9:q.bases[1].maxPrefixes=9;break;case 10:q.gems[2].color=0;break;case 11:q.version=0;break;case 12:q.gems[2].stat=0;}auto e=D();e(valid(q),rollItem(q,1,1,5,1,1,7).has_value());out("data",e);}
 auto e0=D();e0(valid(d));out("data",e0);lap("data");
 for(int k=0;k<12;k++){
  const auto base=1+r.below(r.one(9)?4:3);const auto level=uint32_t(r.below(16));const auto pre=int32_t(r.below(5)-(r.one(20)?2:0)),suf=int32_t(r.below(5));const auto seed=uint64_t(r.next())<<32|r.next();const auto who=r.one(30)?0:1+r.below(9);
  auto made=timed([&]{return rollItem(d,who,base,level,pre,suf,seed);});lap("roll");auto e=D();e(made.has_value());if(made)put(e,*made);out("roll",e);if(!made)continue;auto it=*made;
  for(int j=0;j<8;j++){
   auto e=D();const auto s=uint64_t(r.next())<<32|r.next();const auto old=it;const int64_t some=it.affixes.empty()||r.one(9)?1+r.below(id+2):it.affixes[size_t(r.below(int64_t(it.affixes.size())))].affix;const auto op=r.below(9);
   const bool pf=r.one(2);const auto slot=size_t(r.below(6));const auto gem=1+r.below(r.one(5)?7:5);
   switch(op){case 0:e(timed([&]{return addAffix(d,it,pf,s);}));lap("add");break;case 1:e(timed([&]{return rerollValues(d,it,s);}));lap("values");break;case 2:e(timed([&]{return removeAffix(d,it,some);}));lap("remove");break;
    case 3:e(timed([&]{return rerollAffix(d,it,some,s);}));lap("reroll");break;case 4:case 5:e(timed([&]{return socketGem(d,it,slot,gem);}));lap("socket");break;case 6:{auto u=unsocketGem(it,slot);e(u.has_value(),u.value_or(0));}break;
    case 7:{auto m=timed([&]{return itemStats(d,it);});lap("stats");e.m(m);}break;
    case 8:{if(it.affixes.size()&&r.one(2))switch(r.below(6)){case 0:it.affixes[0].value+=1000;break;case 1:it.affixes[0].affix=id+7;break;case 2:it.affixes.push_back(it.affixes[0]);break;case 3:it.version++;break;case 4:it.sockets.push_back(1);break;case 5:if(it.sockets.size())it.sockets[0]=1+r.below(7);}e(timed([&]{return valid(d,it);}));lap("valid");e(valid(it));auto m=itemStats(d,it);e.m(m);}break;}
   put(e,it);out("item",e);if(op==8)it=old;
  }
  if(r.one(2)){ItemMigration m;m.fromVersion=r.one(9)?9:it.version;auto x=it;if(r.one(3))for(int q=int(r.below(3));q>0;q--)x.affixes.push_back({1+r.below(id+1),r.below(90)});if(r.one(3)&&x.sockets.size())x.sockets[0]=r.below(8);if(r.one(6))x.base=9;if(r.one(9))x.sockets.push_back(0);
   for(int q=int(r.below(4));q>0;q--){const int64_t from=x.affixes.size()&&r.one(2)?x.affixes[0].affix:1+r.below(id+2);const int64_t to=1+r.below(id+2);m.renamed[from]=to;}for(int q=int(r.below(3));q>0;q--)m.removed.insert(1+r.below(id+2));for(int q=int(r.below(4));q>0;q--){const int64_t a=1+r.below(id+2),b=r.below(9)-3,c=r.below(5);m.rescale[a]={b,c};}
   auto next=d;if(r.one(2)){next.version++;for(int q=0;q<n/4;q++)next.affixes.erase(1+r.below(id+1));if(r.one(2))next.bases[base].maxPrefixes=1;next.gems.erase(1+r.below(5));}
   auto o=timed([&]{return migrateItem(next,x,m);});lap("migrate");auto e=D();e(o.has_value());if(o)put(e,*o);out("move",e);}
 }
}
void auras(Rng&r,int size){
 ReactionData d;const int n=1+int(r.below(6));for(int64_t i=1;i<=n;i++)d.elements[i*2]={i*2,uint32_t(r.below(40)),!r.one(4)};for(int i=int(r.below(n*2+1));i>0;i--){const auto a=2*(1+r.below(n)),b=2*(1+r.below(n));const auto m=r.below(3000);d.reactions.push_back({1+r.below(99),a,b,m,!r.one(4)});}
 if(r.one(3)){auto q=d;switch(r.below(6)){case 0:q.elements[2].id=3;break;case 1:q.elements[2].auraTicks=1000001;break;case 2:q.reactions.push_back({0,2,2});break;case 3:q.reactions.push_back({1,3,2});break;case 4:q.reactions.push_back({1,2,3});break;case 5:q.reactions.push_back({1,2,2,-1});}auto e=D();AuraState s;e(valid(q),applyElements(q,s,1,{}).has_value());out("laws",e);}
 AuraState s;uint32_t tick=uint32_t(r.below(3));if(r.one(20))s.auras[3][7]=20;
 for(int k=0;k<30;k++){tick+=uint32_t(r.one(20)?0:1+r.below(4));std::vector<ElementHit> h;for(int i=int(r.below(size*2));i>0;i--){const auto t=1+r.below(size*2),x=2*(1+r.below(n));h.push_back({t,x});}if(r.one(40))h.push_back({r.below(2),2*r.below(2)+1});
  auto o=timed([&]{return applyElements(d,s,tick,h);});lap("auras");auto e=D();e(o.has_value(),s.lastTick,s.initialized,s.auras.size(),valid(s));for(auto&[t,m]:s.auras){e(t);e.m(m);}if(o)for(auto&x:*o)e(x.target,x.reaction,x.element,x.aura,x.multiplierMilli);out("auras",e);}
}
void oath(Rng&r,int){
 OathState s;uint32_t tick=r.one(30)?0xFFFFFF00u:uint32_t(r.below(3));auto tags=[&]{uint64_t t=0;for(int i=int(r.below(3));i>0;i--)t|=1ull<<(r.one(2)?r.below(5):60+r.below(4));return t;};
 for(int k=0;k<60;k++){
  OathRule u;u.id=uint32_t(r.below(9));u.exclusiveGroup=uint32_t(r.below(5));u.durationTicks=uint32_t(r.one(9)?0xFFFFFFF0u:r.below(40));if(r.one(3))u.entry.all=tags();if(r.one(3))u.entry.any=tags();if(r.one(3))u.entry.none=tags();u.forbiddenEquip=tags();u.forbiddenUse=tags();u.rewardTags=tags();u.breachEffect=uint32_t(r.below(100));
  const auto has=tags()|tags(),wears=r.one(2)?0:tags();auto t=tick+uint32_t(r.below(3));auto e=D();const bool ok=timed([&]{return acceptOath(s,u,t,has,wears);});lap("accept");e(ok);
  tick+=uint32_t(r.below(4));std::vector<OathEvent> v;for(int i=int(r.below(5));i>0;i--){OathEvent x;x.action=OathAction(r.one(50)?2:r.below(2));x.outcome=OathOutcome(r.one(50)?3:r.below(3));x.itemTags=tags();v.push_back(x);}if(r.one(99))v.resize(65);
  if(r.one(2)){const auto cancel=uint32_t(r.below(9));auto o=timed([&]{return settleOaths(s,tick,v,cancel);});lap("settle");e(o.has_value());if(o){e(o->count);for(auto&x:o->ended)e(x.id,x.reason,x.consequence);}}
  auto put=[&](const OathState&s){e(s.count,s.lastTick,s.settled,timed([&]{return validOaths(s);}));lap("check");e(timed([&]{return oathRewardTags(s);}));lap("gives");for(auto&x:s.active)e(x.id,x.exclusiveGroup,x.acceptedAt,x.expiresAt,x.forbiddenEquip,x.forbiddenUse,x.rewardTags,x.breachEffect);};put(s);
  if(r.one(4)){auto q=s;switch(r.below(7)){case 0:q.count=5;break;case 1:q.settled=!q.settled;break;case 2:q.active[1]=q.active[0];break;case 3:q.active[0].rewardTags=0;break;case 4:q.active[0].expiresAt=0;break;case 5:q.lastTick+=20;break;case 6:q.active[0].id=0;}put(q);}
  out("oath",e);}
}
void squad(Rng&r,int size){
 auto spot=[&](int64_t w){return r.place(w);};
 SquadConfig c;if(r.one(2)){for(auto&x:c.offense)x=r.one(4)?0:r.below(1000);for(auto&x:c.defense)x=r.one(4)?0:r.below(1000);c.intervalTicks=uint32_t(1+r.below(40));c.spacing=r.real(1,9000);c.supportDistance=r.real(0,9000);c.flankDistance=r.real(0,20000);c.defendRadius=r.one(3)?Real{}:r.real(0,9000);}c.attackShape=FormationShape(r.below(4));
 {auto q=c;switch(r.below(11)){case 0:q.offense[1]=-1;break;case 1:q.defense={0,0,0,0};break;case 2:q.intervalTicks=0;break;case 3:q.intervalTicks=36001;break;case 4:q.spacing={};break;case 5:q.spacing=Real::fromInt(1001);break;case 6:q.flankDistance=-1_fx;break;case 7:q.attackShape=FormationShape(4);break;case 8:q.defense[2]=1000001;break;}
  auto e=D();e(valid(q));const auto many=uint32_t(r.below(r.one(9)?300:size*3));auto n=roleCounts(q.offense,many);e(n.has_value());if(n)for(auto x:*n)e(x);out("laws",e);auto e2=D();const auto shape=FormationShape(r.below(4));const auto wide=r.real(-9000,9000);auto o=timed([&]{return formationOffsets(shape,uint32_t(many%40),wide);});lap("shape");for(auto x:o)e2(x);out("shape",e2);}
 std::vector<SquadMember> m;int64_t id=0;for(int i=0;i<size*2;i++){SquadMember x;x.id=id+=r.one(5)?3:1;x.position=spot(20000);x.roles=r.one(3)?uint8_t(1+r.below(15)):kAllRoles;x.alive=!r.one(9);m.push_back(x);}if(r.one(2))for(size_t i=m.size();i>1;i--)std::swap(m[i-1],m[size_t(r.below(int64_t(i)))]);
 SquadState s;uint32_t tick=uint32_t(r.below(3));auto at=spot(30000);auto stance=SquadStance(r.below(2));
 for(int k=0;k<60;k++){tick+=uint32_t(r.one(20)?0:1+r.below(3));if(r.one(15))at=spot(30000);if(r.one(25))stance=SquadStance(r.below(2));if(r.one(8)){auto&x=m[size_t(r.below(int64_t(m.size())))];x.alive=!x.alive;}for(auto&x:m)if(r.one(3))x.position+=spot(500);if(r.one(40))for(auto&x:m)x.position=at;
  auto mm=m;auto q=s;auto st=stance;if(r.one(30))switch(r.below(7)){case 0:mm.push_back(mm[0]);break;case 1:mm[0].id=0;break;case 2:mm[0].roles=16;break;case 3:mm[0].roles=0;break;case 4:mm[0].position.x=Real::fromInt(100001);break;case 5:st=SquadStance(2);break;case 6:if(q.roles.size())q.roles[0].id=999;}
  auto o=timed([&]{return stepSquad(c,q,tick,at,st,mm);});lap("squad");auto e=D();e(o.has_value(),q.composition,q.lastAssign,q.lastTick,q.heading,q.initialized,valid(q));for(auto x:q.roles)e(x.id,x.role);
  if(o){e(o->reassigned);for(auto x:o->counts)e(x);for(auto&x:o->orders)e(x.id,x.role,x.slot,x.goal);}out("squad",e);if(o)s=q;}
 ObjectiveWeights w;if(r.one(2)){for(auto*x:{&w.value,&w.neutral,&w.enemyOwned,&w.progress,&w.contested,&w.threatened,&w.ownedIdle,&w.escort,&w.stickiness})*x=r.below(1200)-300;w.distancePerMetre=r.below(60);}
 for(int k=0;k<20;k++){std::vector<ObjectiveInfo> v;int64_t id=0;for(int i=int(r.below(size*2+1));i>0;i--){ObjectiveInfo x;x.id=id+=1+r.below(2);x.kind=ObjectiveKind(r.below(5));x.position=spot(50000);x.owner=r.below(4);x.valueMilli=r.below(3)*500;x.progressMilli=r.below(1001);x.allies=uint32_t(r.below(3));x.enemies=uint32_t(r.below(3));x.active=!r.one(6);v.push_back(x);}if(r.one(2))for(size_t i=v.size();i>1;i--)std::swap(v[i-1],v[size_t(r.below(int64_t(i)))]);
  auto ww=w;int64_t team=1+r.below(3),now=r.below(9);if(v.size()&&r.one(4))switch(r.below(11)){case 0:v.push_back(v[0]);break;case 1:v[0].id=0;break;case 2:v[0].kind=ObjectiveKind(5);break;case 3:v[0].owner=-1;break;case 4:v[0].valueMilli=1000001;break;case 5:v[0].progressMilli=1001;break;case 6:v[0].enemies=100001;break;case 7:ww.distancePerMetre=-1;break;case 8:ww.escort=1000001;break;case 9:team=0;break;case 10:now=-1;}
  const auto from=spot(50000);auto o=timed([&]{return chooseObjective(ww,team,from,v,now);});lap("choose");auto e=D();e(valid(ww),o.has_value());if(o)e(o->id,o->score,o->stance);for(auto&x:v)if(valid(x)&&int(x.kind)<5)e(objectiveScore(ww,team,from,x,now),objectiveStance(x,team));for(auto&x:v)e(valid(x));out("choose",e);}
}
int main(int c,char**v){int runs=atoi(v[1]);Rng r{uint64_t(c>2?atoll(v[2]):1)*77777};if(auto*l=getenv("L"))want=atol(l);auto all=[&](int z){item(r,z);auras(r,z);oath(r,z);squad(r,z);};if(getenv("T")){print=false;int z=atoi(getenv("T"));for(int i=0;i<runs;i++)all(z);return 0;}
 for(int i=0;i<runs;i++)all(1+int(r.below(r.one(6)?14:5)));}
