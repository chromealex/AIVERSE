#include <cstring>
#include <cmath>
#include "engine/net/replica/Replica.h"
#include <cstdio>
#include <cstdlib>
#include <memory>
using namespace nemi::net; using namespace nemi::net::replica;
static uint64_t st=1; static uint32_t below(uint32_t n){st^=st<<13;st^=st>>7;st^=st<<17;return uint32_t(st>>20)%n;}
static uint64_t H=1469598103934665603ull; static void add(uint64_t x){H=(H^x)*1099511628211ull;}
static void add(const Bytes&b){add(b.size());for(auto x:b)add(x);} static bool trace=false; static int step=0; static bool damage=getenv("DAMAGE")!=nullptr;
struct Way{std::vector<Bytes> to,from;bool closed=false;int lost=0;};
struct End:Conn{std::shared_ptr<Way> w;bool srv;int id;End(std::shared_ptr<Way> a,bool s,int i):w(a),srv(s),id(i){}
 void send(const Bytes&m)override{add(id);add(m); if(trace)printf("%d %s %d send %zu kind %d h %llx %02x%02x%02x%02x\n",step,srv?"S":"C",id,m.size(),m.empty()?-1:m[0],(unsigned long long)H,m.size()>4?m[1]:0,m.size()>4?m[2]:0,m.size()>4?m[3]:0,m.size()>4?m[5]:0);(srv?w->to:w->from).push_back(m);}
 void sendLatest(const Bytes&m)override{ if(w->lost&&below(uint32_t(w->lost))==0){add(m);return;} send(m);}
 bool recv(Bytes&m)override{auto&q=srv?w->from:w->to;if(q.empty())return false;m=q.front();q.erase(q.begin());if((srv||damage)&&below(300)==0&&!m.empty())m[below(uint32_t(m.size()))]^=uint8_t(1u<<below(8));else if((srv||damage)&&below(400)==0)m.resize(below(uint32_t(m.size()+1)));if(trace){printf("%d %s %d recv %zu:",step,srv?"S":"C",id,m.size());for(size_t i=0;i<m.size()&&i<40;i++)printf(" %02x",m[i]);puts("");}return true;}
 void update(uint64_t)override{} ConnState state()const override{return w->closed?ConnState::Closed:ConnState::Connected;} void close()override{w->closed=true;} std::string describe()const override{return"";}};
int main(int c,char**v){ int seeds=c>1?atoi(v[1]):20; int only=c>2?atoi(v[2]):-1; trace=only>=0;
 for(int seed=0;seed<seeds;seed++){ if(only>=0&&seed!=only)continue; st=uint64_t(seed)*7919+13; H=1469598103934665603ull;
 Schema sc; auto mk=[&](const char*n,bool always,int pf){ClassDef d{n,{},float(1+below(3)),float(always?0:30+below(40)),always,pf};
  d.fields={{"pos",FieldKind::Vec3,-512,512,0.0625,0,false,true},{"turn",FieldKind::Quat,0,0,0,uint8_t(8+below(4)),false,true},{"hp",FieldKind::Int,0,100},{"score",FieldKind::Int,-5,100000,0,0,true},{"name",FieldKind::String},{"doc",FieldKind::String,0,0,0,0,false,false,true},{"home",FieldKind::Vec3,-8,8,0.01,0,true},{"flag",FieldKind::Bool,0,0,0,0,true},{"rq",FieldKind::Quat,0,0,0,0,true}}; return sc.add(d);};
 ClassId k[3]={mk("a",false,0),mk("b",true,-1),mk("c",false,-1)};
 ServerOptions so; so.bytesPerSecond=int(5000+below(60000)); so.maxMessagesPerSecond=5; so.history=int(2+below(60)); so.snapshotRate=int(10+below(50)); so.interest3d=below(2);
 Server s(sc,so); std::unique_ptr<Client> cl[6]; std::shared_ptr<Way> way[6]; std::vector<ObjectId> ids; std::vector<uint8_t> slots(6,0);
 s.onJoin=[&](uint8_t x){add(1000+x);}; s.onLeave=[&](uint8_t x){add(2000+x);}; s.onInput=[&](uint8_t x,uint32_t q,const Bytes&b){add(x);add(q);add(b);if(below(500)==0)s.kick(x);};
 s.onMessage=[&](uint8_t x,uint16_t ch,const Bytes&b){add(x);add(ch);add(b);if(below(5)==0)s.send(x,ch,b); if(below(60)==0)s.kick(x);}; s.onRateLimited=[&](uint8_t x,uint16_t ch,const Bytes&b){add(x+7);add(ch);add(b);};
 auto text=[&](size_t n){std::string t;for(size_t i=0;i<n;i++)t+=char('a'+below(26));return t;};
 uint64_t now=500; for(step=0;step<1500;step++){ now+=5+below(30);
  int i=int(below(6)); if(below(12)==0&&(!cl[i]||way[i]->closed)){way[i]=std::make_shared<Way>();way[i]->lost=int(below(6));cl[i]=std::make_unique<Client>(sc,std::make_unique<End>(way[i],false,i));
    cl[i]->onCreate=[&,i](ObjectId o){add(o);add(cl[i]->classOf(o));add(cl[i]->latest(o,3).i);}; cl[i]->onDestroy=[&](ObjectId o){add(o+99999);}; cl[i]->onReliableChange=[&,i](ObjectId o,int f){if(trace)printf("%d told %d %d for %d\n",step,int(o),f,i);add(o);add(f);const Value&q=cl[i]->latest(o,f);add(q.i);for(char x:q.s)add(uint8_t(x));for(float x:q.f)add(uint32_t(int(x*1000)));}; cl[i]->onMessage=[&](uint16_t ch,const Bytes&b){add(ch);add(b);};
    slots[i]=s.attach(std::make_unique<End>(way[i],true,i+10));add(slots[i]);}
  s.poll(now);
  for(int n=int(below(12));n>0;n--){ ObjectId id=ids.empty()?0:ids[below(uint32_t(ids.size()))]; Value q; uint8_t sl=uint8_t(below(7));
   switch(below(22)){case 0:case 1:case 2: if(ids.size()<200)ids.push_back(s.create(k[below(3)])); break;
   case 3: if(below(3)==0){s.destroy(id);std::erase(ids,id);} break; case 4: s.setOwner(id,sl);break; case 5:{Bytes b(below(40),uint8_t(step));add(s.sendOwner(id,uint16_t(below(3)),b));break;}
   case 6: s.setVisibleTo(id,sl,below(2));break; case 7:s.resetVisibility(id,sl);break; case 8: add(s.setInterest(id,float(below(80)),float(below(12)),int(below(4))-1));break;
   case 9: q.i=int(below(200000))-50;s.set(id,3,q);break; case 10:q.s=text(below(30));s.set(id,4,q);break; case 11:{q.s=s.get(id,5).s; if(q.s.empty()||below(8)==0)q.s=text(below(5000));else q.s[below(uint32_t(q.s.size()))]='!';s.set(id,5,q);break;}
   case 12: for(int a=0;a<3;a++)q.f[size_t(a)]=float(below(2000))*0.01f-10;s.set(id,6,q);break; case 13:q.i=below(3);s.set(id,7,q);break; case 14:for(float&x:q.f)x=float(below(9))-4;s.set(id,8,q);break;
   case 15:{Bytes b(below(20),uint8_t(n));s.send(sl,uint16_t(below(9)),b);break;} case 16: if(below(30)==0)s.kick(sl);break; case 17:add(s.setPeerBudget(sl,int(below(3)*below(50000))));break;
   case 18:{std::vector<std::array<float,3>> p(below(20));for(auto&x:p)x={float(below(200))-100,float(below(50)),below(50)==0?NAN:float(below(200))-100};s.setViewers(sl,p);break;}
   default:{std::array<FieldUpdate,3> u;u[0].field=0;for(int a=0;a<3;a++)u[0].value.f[size_t(a)]=float(below(4000))*0.05f-100;u[1].field=1;for(float&x:u[1].value.f)x=float(below(9))-4;u[2].field=int(below(5))-1;u[2].value.i=below(120);if(u[2].field==4)u[2].value.s=text(4);s.setFields(id,u);}}
   if(id){add(s.ownerLease(id));add(s.ownerOf(id));add(s.incarnation(id));add(s.get(id,2).i);} }
  for(int j=1;j<7;j++)if(below(3)==0)s.setViewer(uint8_t(j),{float(below(200))-100,0,float(below(200))-100});
  s.tick(); s.broadcast(now);
  for(int j=0;j<6;j++)if(cl[j]){ if(below(4)){Bytes b(below(30),uint8_t(step));add(cl[j]->sendInput(b));} if(below(9)==0){Bytes b(below(30),uint8_t(j));cl[j]->send(uint16_t(j),b);} if(below(7))cl[j]->poll(now);
    for(auto o:cl[j]->objects()){add(o);add(cl[j]->ownerOf(o));add(cl[j]->incarnation(o)); if(below(8)==0)for(int f=0;f<9;f++){Value q=cl[j]->sample(o,f),l=cl[j]->latest(o,f);add(q.i);add(l.i);add(l.s.size());if(trace)printf("%d v %d o%d f%d %lld %lld %zu %g %g %g %g  %g %g %g %g\n",step,j,o,f,(long long)q.i,(long long)l.i,l.s.size(),q.f[0],q.f[1],q.f[2],q.f[3],l.f[0],l.f[1],l.f[2],l.f[3]);for(int a=0;a<4;a++){uint32_t z;memcpy(&z,&q.f[size_t(a)],4);add(z);memcpy(&z,&l.f[size_t(a)],4);add(z);}}}
    auto&t=cl[j]->stats();for(uint64_t x:{t.snapshots,t.bytesIn,t.bytesOut,t.dropped,t.underruns,t.underrunMs,t.clockSnaps})add(x);if(trace)printf("%d cl %d snaps %d in %d out %d drop %d un %d %d cs %d rtt %u rt %f st %f H %llx\n",step,j,int(t.snapshots),int(t.bytesIn),int(t.bytesOut),int(t.dropped),int(t.underruns),int(t.underrunMs),int(t.clockSnaps),cl[j]->rttMs(),cl[j]->renderTimeMs(),cl[j]->serverTimeMs(),(unsigned long long)H);add(cl[j]->rttMs());add(uint64_t(cl[j]->renderTimeMs()*1000));add(uint64_t(cl[j]->serverTimeMs()*1000));}
  auto&t=s.stats();for(uint64_t x:{t.snapshots,t.snapshotBytes,t.reliableBytes,t.inputs,t.rejected,t.starved,t.entries,t.creates,t.deltaFields,t.evaluated,t.relevant,t.interestChecks})add(x);
  for(int j=1;j<7;j++){auto p=s.peerStats(uint8_t(j));if(trace&&p)printf("%d peer %d %d %d %d %d rtt %u\n",step,j,int(p->reliableBytes),int(p->snapshotBytes),p->bytesPerSecond,int(p->relevant),s.rttMs(uint8_t(j)));add(p?p->reliableBytes+p->snapshotBytes+uint64_t(p->bytesPerSecond):1);add(s.rttMs(uint8_t(j)));} if(trace)printf("%d end %llx\n",step,(unsigned long long)H);
 }
 auto&t=s.stats(); printf("%d %016llx in %llu rej %llu entries %llu rel %llu\n",seed,(unsigned long long)H,(unsigned long long)t.inputs,(unsigned long long)t.rejected,(unsigned long long)t.entries,(unsigned long long)t.reliableBytes);}}
