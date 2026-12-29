#include "nemilib/mechanics/Colony.h"
#include "nemilib/bots/ColonyPlannerData.h"
#ifndef OLD
extern "C" void nemi_fdg_on_error(void(*)(void*,const char*),void*);
#endif
#include "engine/core/Random.h"
#include <chrono>
#include <cstdio>
using namespace nemi; using namespace nemi::lib; using namespace nemi::lib::mechanics; using namespace nemi::lib::bots;
struct H{uint64_t v=1469598103934665603ull;void a(uint64_t x){v=(v^x)*1099511628211ull;v^=v>>29;}void a(const std::string&s){a(s.size());for(unsigned char c:s)a(c);}};
bool TRACE=getenv("TRACE");
void tr(H&h,int l){if(TRACE)printf("%d %llx\n",l,(unsigned long long)h.v);}
#define HH(x) do{h.a(x);tr(h,__LINE__);}while(0)
struct T{double ns=0;long n=0;}; std::map<std::string,T> times;
template<class F>auto timed(const char*k,F f){auto t=std::chrono::steady_clock::now();auto r=f();times[k].ns+=std::chrono::duration<double,std::nano>(std::chrono::steady_clock::now()-t).count();times[k].n++;return r;}
int R(Random&r,int a,int b){return a+int(r.below(uint32_t(b-a+1)));}
systems::Quantities quant(Random&r,int most,int res,int amount){systems::Quantities q;for(int k=R(r,most>1?0:1,most);k>0;--k){int id=R(r,1,res);q[id]=R(r,1,amount);}return q;}
ColonyDefs defs(Random&r,int c){ColonyDefs d;auto&g=d.config;g.ticksPerHour=R(r,1,12);g.moodBase=R(r,-20000,20000);if(R(r,0,1)){g.breakAt=-R(r,20000,90000);g.lowAt=-R(r,1000,19000);g.highAt=R(r,1000,60000);}g.breakTicks=R(r,1,40);g.lowSpeedMilli=R(r,0,1000);g.highSpeedMilli=R(r,1000,3000);g.maxResponseJobs=R(r,1,20);
 int gap=c%4==0?7:1,nn=R(r,1,4);for(int i=1;i<=nn;++i){ColonyNeedDef n;n.id=i*gap;n.decayPerTick=R(r,0,3000);n.initial=R(r,0,100000);n.criticalAt=R(r,0,30000);n.lowAt=n.criticalAt+R(r,0,30000);n.recoveredAt=n.lowAt+R(r,0,100000-int(n.lowAt));int64_t b=0;for(int k=R(r,0,3);k>0;--k){b+=R(r,1,30000);n.mood.push_back({b,R(r,-60000,20000)});}d.needs[n.id]=n;}
 for(int k=R(r,0,4);k>0;--k)d.restores.push_back({ColonyActivity(R(r,1,3)),R(r,1,nn)*gap,R(r,1,9000)});for(int k=R(r,0,3);k>0;--k)d.meals.push_back({R(r,1,6),R(r,1,nn)*gap,R(r,1,70000),R(r,1,10)});if(R(r,0,3))d.restNeed=R(r,1,nn)*gap;
 int w=R(r,1,6);for(int i=1;i<=w;++i)d.workTypes[i*gap]={i*gap,R(r,0,4)};auto W=[&]{return int64_t(R(r,1,w)*gap);};
 for(int k=R(r,0,5);k>0;--k){auto q=quant(r,3,6,3);auto o=quant(r,3,6,3);if(o.empty())o[R(r,1,6)]=1;d.recipes[k*gap]={k*gap,R(r,1,3),W(),R(r,1,30),q,o};}
 for(int k=R(r,0,3);k>0;--k){auto q=quant(r,3,6,6);auto t=W();d.blueprints[k*gap]={k*gap,t,R(r,1,40),R(r,0,3),R(r,0,1)==1,q};}
 for(int k=R(r,0,4);k>0;--k){auto t=W();d.gathers[k*gap]={k*gap,t,R(r,1,6),R(r,1,9),R(r,1,20)};}
 for(int k=R(r,0,4);k>0;--k){auto t=W();int f=R(r,1,3),o=f%3+1;d.hauls[k*gap]={k*gap,f,o,R(r,1,6),R(r,1,40),R(r,1,12),R(r,1,15),t};}
 for(int k=R(r,0,3);k>0;--k){auto t=W();bool a=R(r,0,1),b=R(r,0,1);d.alerts[k*gap]={k*gap,t,R(r,-100,1000),R(r,1,9),R(r,-20000,5000),a,b};}
 return d;}
void breakDefs(Random&r,ColonyDefs&d){switch(R(r,0,15)){case 0:d.config.ticksPerHour=0;break;case 1:d.config.lowAt=d.config.highAt;break;case 2:d.config.breakTicks=0;break;case 3:d.config.lowSpeedMilli=-1;break;case 4:d.needs.begin()->second.id++;break;case 5:d.needs.begin()->second.lowAt=100001;break;case 6:d.restNeed=99;break;case 7:d.restores.push_back({ColonyActivity::Idle,d.needs.begin()->first,3});break;case 8:d.meals.push_back({1,55,3,1});break;case 9:d.workTypes.begin()->second.defaultPriority=5;break;case 10:if(d.recipes.size())d.recipes.begin()->second.outputs.clear();break;case 11:if(d.blueprints.size())d.blueprints.begin()->second.cost[3]=-1;break;case 12:if(d.gathers.size())d.gathers.begin()->second.workType=77;break;case 13:if(d.hauls.size())d.hauls.begin()->second.keep=0;break;case 14:if(d.alerts.size())d.alerts.begin()->second.priority=1000001;break;case 15:d.needs.begin()->second.mood={{5,1},{5,2}};break;}}
template<class M>int64_t key(Random&r,const M&m,int other){if(m.empty()||R(r,0,20)==0)return R(r,0,other);auto it=m.begin();std::advance(it,r.below(uint32_t(m.size())));return it->first;}
ColonyState start(Random&r,const ColonyDefs&d,int folk,int gap){ColonyState s;for(int i=1;i<=3;++i){auto q=quant(r,6,6,60);int cap=R(r,0,2)?0:R(r,20,300);colonyAddStockpile(s,i,cap,q);}
 for(int k=R(r,1,5+folk/4);k>0;--k){int a=R(r,1,200),b=R(r,1,3),c=R(r,1,3);colonyAddWorkstation(s,a,b,c,R(r,0,1));}
 for(int i=1;i<=folk;++i){int a=R(r,-1,24),b=R(r,-1,24),c=R(r,-1,24),e=R(r,-1,24);auto sc=colonySchedule(a,b,c,e);int id=i*gap;colonyAddColonist(d,s,id,sc);auto&x=s.colonists.at(id);for(int k=R(r,0,4);k>0;--k){int64_t w=key(r,d.workTypes,9)+0;if(w>0)x.priorities[w]=R(r,0,4);}for(int k=R(r,0,4);k>0;--k){int64_t w=key(r,d.workTypes,9);if(w>0)x.skills[w]=R(r,0,9)?R(r,200,3000):0;}}
 return s;}
ColonyInput input(Random&r,const ColonyDefs&d,const ColonyState&s,int64_t&seq){ColonyInput in;for(int k=R(r,-3,4);k>0;--k){ColonyCommand c;c.seq=R(r,0,30)?++seq:R(r,0,int(seq));c.kind=ColonyCommandKind(R(r,0,6));c.colonist=key(r,s.colonists,50);c.stockpile=R(r,0,30)?R(r,1,3):R(r,0,5);
  switch(c.kind){case ColonyCommandKind::SetPriority:c.ref=key(r,d.workTypes,9);c.value=R(r,0,4);break;case ColonyCommandKind::SetSchedule:c.target=R(r,0,24);c.value=R(r,0,3);break;case ColonyCommandKind::SetBill:c.target=key(r,s.workstations,9);c.ref=key(r,d.recipes,9);c.value=R(r,0,1)*R(r,0,60);break;case ColonyCommandKind::ClearBill:c.target=key(r,s.workstations,9);break;case ColonyCommandKind::OrderBuild:c.ref=key(r,d.blueprints,9);break;case ColonyCommandKind::OrderGather:c.ref=key(r,d.gathers,9);c.target=R(r,1,5);break;case ColonyCommandKind::CancelJob:c.target=key(r,s.jobs,9);break;}in.commands.push_back(c);}
 if(d.alerts.size()&&R(r,0,25)==0){auto k=d.alerts.begin();std::advance(k,r.below(uint32_t(d.alerts.size())));in.raise.push_back({k->first,R(r,0,9),R(r,1,8)});}if(s.alerts.size()&&R(r,0,20)==0)in.clear.push_back(key(r,s.alerts,9));
 for(int k=R(r,-2,3);k>0;--k){in.moodModifiers[s.colonists.begin()->first]=R(r,-90000,50000);auto q=key(r,s.colonists,0);if(q)in.moodModifiers[q]=R(r,-90000,50000);}
 if(R(r,0,12)==0){auto q=key(r,s.colonists,0);if(q)in.incapacitated[q]=R(r,0,1);}if(R(r,0,3)==0)for(auto&[id,c]:s.colonists)if(c.incapacitated)in.incapacitated[id]=false;
 for(auto&[id,w]:s.workstations)if(R(r,0,4)==0)in.unpowered.push_back(id);for(int n=1;n<5;++n)if(R(r,0,3))in.gatherAvailable[n]=R(r,0,30);return in;}
template<class D>std::string bytes(const D&x){auto c=x;std::string b;Archive a(&b);io(a,c);return b;}
void breakState(Random&r,ColonyState&s){auto&c=s.colonists.begin()->second;auto&p=s.stockpiles.begin()->second;switch(R(r,0,17)){case 0:c.id++;break;case 1:c.mood=100001;break;case 2:c.job=99999;break;case 3:c.priorities[1]=5;break;case 4:c.schedule[R(r,0,23)]=ColonyBlock(4);break;case 5:p.stock[1]=0;break;case 6:p.reserved.tickets[9999]={1,{{1,1}}};break;case 7:p.capacity=-1;break;case 8:if(s.workstations.size())s.workstations.begin()->second.stockpile=9;break;case 9:s.nextJob=0;break;case 10:if(s.jobs.size())s.jobs.begin()->second.work=0;break;case 11:if(s.jobs.size())s.jobs.begin()->second.task.status=TaskStatus::Done;break;case 12:if(s.jobs.size())s.jobs.rbegin()->second.task.worker+=1;break;case 13:s.lastTick=-1;break;case 14:s.alerts[s.nextAlert]={};break;case 15:c.skills[3]=100001;break;case 16:c.busyUntil=-1;break;case 17:c.needs[c.needs.begin()->first]=100001;break;}}
ColonyPlannerConfig planner(Random&r,const ColonyDefs&d){ColonyPlannerConfig c;c.intervalTicks=R(r,1,5);c.maxCommands=R(r,1,6);for(int k=R(r,1,9);k>0;--k){ColonyPlanRule u;u.id=k*3;u.priority=R(r,0,3);u.action=ColonyPlanAction(R(r,0,3));u.stockpile=R(r,1,3);u.maxOpen=R(r,1,3);u.cooldownTicks=R(r,0,1)*R(r,1,30);
  if(u.action==ColonyPlanAction::Build){if(d.blueprints.empty())continue;u.ref=d.blueprints.begin()->first;}if(u.action==ColonyPlanAction::Bill){if(d.recipes.empty())continue;u.ref=d.recipes.rbegin()->first;u.value=R(r,0,30);}if(u.action==ColonyPlanAction::Gather){if(d.gathers.empty())continue;u.ref=d.gathers.begin()->first;}if(u.action==ColonyPlanAction::Priority){u.ref=d.workTypes.begin()->first;u.value=R(r,0,4);}
  for(int q=R(r,0,3);q>0;--q){auto m=ColonyPlanMetric(R(r,0,9));int f=m==ColonyPlanMetric::NeedLow?int(d.needs.begin()->first):R(r,0,6);bool b=R(r,0,1);u.when.push_back({m,f,b,m==ColonyPlanMetric::StockPerColonist?R(r,0,9000):R(r,0,20)});}c.rules.push_back(u);}return c;}
template<class T>void dump(const char*n,const T&s);
void colony(int c){Random r(c,31);H h;int gap=c%4==0?7:1;auto d=defs(r,c);HH(colonyDefsError(d));HH(valid(d));HH(colonyDefsHash(d));auto bad=d;breakDefs(r,bad);HH(colonyDefsError(bad));
 int folk=c%10==0?R(r,30,80):R(r,1,12);auto s=start(r,d,folk,gap);int64_t seq=0;auto pc=planner(r,d);HH(colonyPlannerError(pc,d));ColonyPlannerState ps;int64_t t=R(r,0,3);
 for(int k=0;k<(c%10?120:40);++k){t+=R(r,0,8)?1:R(r,1,9);auto in=input(r,d,s,seq);
  ColonyPlannerFacts f;f.powerDeficit=R(r,0,9);f.cold=R(r,0,4);for(int q=R(r,0,4);q>0;--q)f.gatherNodes.push_back({R(r,1,4)*gap,R(r,1,4),R(r,0,20)});f.custom[2]=R(r,0,9);
  auto plan=timed(folk>12?"plan large":"plan",[&]{return planColony(pc,d,s,f,ps,t);});HH(bool(plan));if(plan){for(auto x:plan->fired)HH(x);for(auto&x:plan->commands){for(int64_t v:{x.seq,int64_t(x.kind),x.colonist,x.target,x.ref,x.value,x.stockpile})HH(v);if(k%2){x.seq=++seq;in.commands.push_back(x);}}}HH(colonyPlannerHash(ps));
  if(k%7==0)for(int m=0;m<10;++m)HH(colonyPlanMetric(d,s,f,{ColonyPlanMetric(m),R(r,0,6)}));
  for(auto&x:in.commands)HH(colonyCommandValid(x));
  auto rep=timed(folk>12?"step large":"step",[&]{return stepColony(d,s,t,in);});HH(bool(rep));if(rep)HH(colonyHash(*rep));HH(colonyHash(s));
  if(k%10==0){HH(timed("valid",[&]{return valid(s);}));auto x=s;breakState(r,x);HH(valid(x));HH(valid(x.colonists.begin()->second));auto y=stepColony(d,x,t+1,{});HH(bool(y));}
  if(R(r,0,60)==0&&s.colonists.size()>1){colonyRemoveColonist(s,key(r,s.colonists,9));HH(colonyHash(s));}
 }
 HH(bool(stepColony(d,s,t,{})));auto in=ColonyInput{};in.moodModifiers[98765]=1;HH(bool(stepColony(d,s,t+1,in)));HH(bool(stepColony(bad,s,t+1,{})));
 printf("colony%d %llx\n",c,(unsigned long long)h.v);}
void power(int c){Random r(c,32);H h;PowerGridState s;s.restoreDelayTicks=R(r,0,6);int n=c%8?R(r,1,14):R(r,50,600);const char*k1=c%8?"power":"power large";std::vector<int64_t> ids;for(int i=0;i<n;++i){PowerNode a;a.id=c%3?i+1:R(r,1,5000);a.medium=R(r,1,2);a.kind=PowerNodeKind(R(r,0,3));a.output=R(r,0,120);a.demand=R(r,0,50);a.priority=R(r,-2,3);a.capacity=R(r,0,200);a.rate=R(r,0,40);a.charge=R(r,0,int(a.capacity)+(R(r,0,30)==0));a.enabled=R(r,0,9)!=0;HH(valid(a));HH(powerAddNode(s,a));ids.push_back(a.id);}
 for(int k=0;k<n*3/2;++k){auto a=ids[r.below(uint32_t(n))];auto b=ids[r.below(uint32_t(n))];if(c%8==0)b=ids[std::min(n-1,int(&*std::find(ids.begin(),ids.end(),a)-&ids[0])+R(r,1,3))];HH(powerLink(s,a,b));}
 HH(valid(s));HH(powerHash(s));for(auto&v:timed("components",[&]{return powerComponents(s);})){HH(v.size());for(auto x:v)HH(x);}
 int64_t t=0;for(int k=0;k<25;++k){t+=R(r,0,5)?1:0;PowerInput in;for(int q=R(r,0,4);q>0;--q){auto a=ids[r.below(uint32_t(n))];in.outputMilli[a]=R(r,0,1500);}if(R(r,0,3)==0){auto a=ids[r.below(uint32_t(n))];in.enabled[a]=R(r,0,1);}if(R(r,0,40)==0)in.enabled[6000]=true;if(R(r,0,40)==0)in.outputMilli[ids[0]]=100001;
  auto p=timed(k1,[&]{return stepPower(s,t,in);});HH(bool(p));if(p)HH(colonyHash(*p));HH(powerHash(s));if(k==12){HH(powerRemoveNode(s,ids[0]));if(s.links.size()){auto l=s.links[0];HH(powerUnlink(s,l.second,l.first));}}}
 auto x=s;if(x.links.size()){x.links.push_back(x.links[0]);HH(valid(x));}x=s;if(x.nodes.size()){x.nodes.begin()->second.id++;HH(valid(x));}x=s;x.links.push_back({9000,9001});HH(valid(x));
 printf("power%d %llx\n",c,(unsigned long long)h.v);}
template<class F>void fault(H&h,F f){try{f();HH(1);}catch(const JsonError&e){HH(std::string(e.what()));if(TRACE)puts(e.what());}}
void tasks(int c){Random r(c,33);H h;std::vector<Task> v;for(int i=R(r,0,9);i>0;--i)v.push_back({i*2,R(r,0,3),0,TaskStatus::Pending});for(int k=0;k<40;++k){int w=R(r,0,4);auto put=[&](std::optional<size_t>x){HH(x?*x+1:0);};switch(R(r,0,3)){case 0:put(timed("claim",[&]{return claim(std::span<Task>(v),w);}));break;case 1:{int m=R(r,1,4);put(timed("claim if",[&]{return claim(std::span<Task>(v),w,[&](const Task&t){return t.id%m!=0;});}));break;}case 2:releaseWorker(v,w);break;case 3:if(v.size())HH(finish(v[r.below(uint32_t(v.size()))],w));}for(auto&t:v){HH(t.worker);HH(uint64_t(t.status));}}printf("tasks%d %llx\n",c,(unsigned long long)h.v);}
std::string slurp(const char*p){std::string s;FILE*f=fopen(p,"rb");char b[4096];size_t n;while((n=fread(b,1,4096,f))>0)s.append(b,n);fclose(f);return s;}
void files(int c){Random r(c,34);H h;static std::string dir="examples/libraries/mechanics/production-survival/";static std::string src[3]={slurp((dir+"colony.json").c_str()),slurp((dir+"power.json").c_str()),slurp((dir+"planner.json").c_str())};static ColonyDefs good=readColonyDefinitions(Json::parse(src[0]));
 int w=c%3;auto t=src[w];if(c>=3)for(int k=R(r,1,2);k>0;--k){size_t at=r.below(uint32_t(t.size()));if(R(r,0,1)){while(at<t.size()&&!isdigit((unsigned char)t[at]))at++;if(at<t.size()){static const char*n[]={"-1","0","5","2000000","\"a\"","1.5","true","[]"};t.replace(at,1,n[R(r,0,7)]);}}else{at=t.find('"',at);if(at!=std::string::npos&&at+2<t.size())t[at+1]=char('a'+R(r,0,25));}}
 if(TRACE)puts(t.c_str());
 std::optional<Json> j;try{j=Json::parse(t);}catch(...){}if(!j){printf("files%d none\n",c);return;}if(t.find(":00")!=t.npos||t.find("00,")==t.npos){}
 if(w==0)fault(h,[&]{auto d=timed("read colony",[&]{return readColonyDefinitions(*j);});HH(colonyDefsHash(d));});if(w==1)fault(h,[&]{auto d=timed("read power",[&]{return readPowerGrid(*j);});HH(powerHash(d));});
 if(w==2)fault(h,[&]{auto d=timed("read plan",[&]{return readColonyPlanner(*j,good);});HH(d.intervalTicks);HH(d.maxCommands);for(auto&u:d.rules){for(int64_t v:{u.id,u.priority,int64_t(u.action),u.ref,u.value,u.stockpile,u.maxOpen,u.cooldownTicks})HH(v);for(auto&x:u.when)for(int64_t v:{int64_t(x.metric),x.ref,int64_t(x.below),x.threshold})HH(v);}});
 printf("files%d %llx\n",c,(unsigned long long)h.v);}
int main(int n,char**a){
#ifndef OLD
 nemi_fdg_on_error([](void*,const char*t){fprintf(stderr,"FLEDGE %s\n",t);},nullptr);
#endif
 if(getenv("STEP")){double s=0;for(int c=0;c<200;++c){Random r(c,31);auto d=defs(r,c);auto s0=start(r,d,R(r,3,12),1);int64_t q=0;for(int k=0;k<40;++k){auto in=input(r,d,s0,q);if(!stepColony(d,s0,k,in))printf("no %d %d\n",c,k);}std::vector<int64_t> z;for(int m=0;m<150;++m){auto x=s0;stepColony(d,x,41,{});}}return 0;}if(getenv("PLAN")){for(int c=0;c<200;++c){Random r(c,31);auto d=defs(r,c);auto s0=start(r,d,R(r,3,12),1);int64_t q=0;for(int k=0;k<40;++k){auto in=input(r,d,s0,q);stepColony(d,s0,k,in);}auto pc=planner(r,d);pc.intervalTicks=4;ColonyPlannerFacts f;f.gatherNodes={{1,2,3}};f.custom[2]=3;for(int m=0;m<3;++m){ColonyPlannerState p;for(int t=0;t<400;++t)planColony(pc,d,s0,f,p,t);}}return 0;}int N=n>1?atoi(a[1]):300,one=n>2?atoi(a[2]):-1;const char*only=n>3?a[3]:"";
 auto go=[&](const char*k,int m,void(*f)(int)){if(*only&&std::string(only)!=k)return;for(int c=0;c<m;++c)if(one<0||c==one)f(c);};
 go("colony",N,colony);go("power",N*2,power);go("tasks",N*2,tasks);go("files",N*6,files);
 for(auto&[k,t]:times)fprintf(stderr,"%s\t%ld\t%.1f\n",k.c_str(),t.n,t.ns/double(t.n));}
