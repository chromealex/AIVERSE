#include <bits/stdc++.h>
#define private public
#include "engine/scene/SceneStreamingCells.h"
#include "engine/scene/SceneResourcePipeline.h"
#undef private
#include "engine/scene/PrefabStaticAuthoring.h"
#include "engine/scene/PrefabStaticDomainRegistry.h"
#include "engine/scene/PrefabStaticInspector.h"
#include "scene_try.h"
using namespace nemi; using namespace nemi::scene; using S=std::string;
std::mt19937_64 rng(3); int n(int k){return int(rng()%uint64_t(k));}
S others(const std::vector<int>&);
static long steps=0,differ=0;std::map<S,long> kinds;
static fl_str g(const S&s){return {s.data(),int64_t(s.size())};}
static S str(auto v){return std::to_string(v);}
static S b01(bool b){return b?"1":"0";}
static S bits(float f){return str(std::bit_cast<uint32_t>(f));}
static S ms(double x){return str(int(x*1000.0));}
struct Strs{std::vector<fl_str> v;explicit Strs(const std::vector<S>&a){for(auto&s:a)v.push_back(g(s));}operator fl_arr_str(){return {v.data(),int64_t(v.size())};}};
static fl_arr_int ints(const std::vector<int>&v){return {(int*)v.data(),int64_t(v.size())};}
static fl_arr_f32 floats(const std::vector<float>&v){return {(float*)v.data(),int64_t(v.size())};}
static void compare(const S&what,const S&a,const S&b){steps+=std::count(a.begin(),a.end(),'\n')+1;if(a==b)return;if(++differ>4)return;size_t i=0;while(i<a.size()&&i<b.size()&&a[i]==b[i])++i;size_t from=a.rfind('\n',i?i-1:0);from=from==S::npos?0:from;size_t prev=from?a.rfind('\n',from-1):0;if(prev==S::npos)prev=0;std::cout<<"differ "<<what<<" at line "<<std::count(a.begin(),a.begin()+long(i),'\n')<<"\nBEFORE "<<a.substr(prev,from-prev)<<"\nA "<<a.substr(from,i-from+200)<<"\nB "<<b.substr(std::min(from,b.size()),i-from+200)<<"\n";}
struct Gate{std::mutex m;std::condition_variable cv;std::set<S> closed;void wait(const S&k){std::unique_lock l(m);cv.wait(l,[&]{return !closed.contains(k);});}};
static S oldScenes(const std::vector<S>&names,const std::vector<S>&texts,const std::vector<int>&ops,const std::vector<int>&answers,int keys,int flags,const std::vector<int>&sizes,const std::vector<float>&parts,const std::vector<S>&needs){
 std::vector<S> log;auto say=[&](S s){log.push_back(std::move(s));};size_t at=0;auto next=[&]{return answers[at++%answers.size()];};
 auto gate=std::make_shared<Gate>();World world;SceneHierarchy tree;SceneHierarchy*hier=flags&1?&tree:nullptr;
 std::vector<Entity> there;SceneStreamingCells st;std::vector<SceneTicket> tickets;
 {
 SceneResourceBackend stock({50,90,2,8192});
 stock.registerKind(SceneResourceKind::Render,{[gate](const S&k,S&)->ScenePreparedResource{gate->wait(k);int i=std::stoi(k.substr(1));if(i%13==4)throw std::runtime_error("bad "+k);if(i%13==5)return {};return std::make_shared<int>(i);},
  [&](const S&k,const ScenePreparedResource&r,S&e){say("put "+k+" "+str(*std::static_pointer_cast<int>(r)));int v=next()%20;if(v==0)return false;if(v==1){if(at%2)throw std::runtime_error("full");e="full";return false;}return true;},
  [&](const S&k){say("retire "+k);}});
 for(int k=0;k<keys;++k)say(b01(stock.define("k"+str(k),{SceneResourceKind(sizes[size_t(4*k)]),size_t(sizes[size_t(4*k+1)]),size_t(sizes[size_t(4*k+2)]),size_t(sizes[size_t(4*k+3)])})));
 SceneLoadCoordinator::SpawnPrefab spawn;if(flags&2)spawn=[&](World&,Entity e,const SceneObjectAsset&o,S&err){say("spawn "+str(e.index)+"."+str(e.gen)+" "+str(o.id)+" "+str(o.parent)+" "+o.prefab+" "+o.properties.dump(-1));int v=next()%40;if(v==0)return false;if(v==1){if(at%2)throw std::runtime_error("no such");err="no such";return false;}return true;};
 auto files=std::make_shared<std::map<S,S>>();for(size_t i=0;i<names.size();++i)(*files)[names[i]]=texts[i];
 SceneLoadCoordinator l(world,[gate,files](const S&k,S&out,S&e){gate->wait(k);auto i=files->find(k);if(i==files->end()){e="not found";return false;}if(i->second=="!")return false;out=i->second;return true;},stock.coordinatorAdapter(),spawn,hier,3);
 SceneResourcePipeline p(l,stock);
 // everything that may end has ended
 auto settle=[&]{auto open=[&](const S&k){std::lock_guard g2(gate->m);return !gate->closed.contains(k);};
  for(auto&[k,e]:stock.entries_)if(e.future.valid()&&open(k))e.future.wait();
  for(auto&[s,j]:l.jobs_)if(j.future.valid()&&open(j.error.empty()?"":"" ))j.future.wait();};
 (void)settle;
 std::map<uint64_t,S> assetOf;
 auto note=[&]{for(auto&[s,j]:l.jobs_)if(!assetOf.contains(s)){auto*r=l.scenes_.record(j.ticket.scene);assetOf[s]=r?r->asset:"";}};
 auto quiet=[&]{note();std::set<S> c;{std::lock_guard g2(gate->m);c=gate->closed;}
  for(auto&[k,e]:stock.entries_)if(e.future.valid()&&!c.contains(k))e.future.wait();
  for(auto&[s,j]:l.jobs_)if(j.future.valid()&&!c.contains(assetOf[s]))j.future.wait();};
 for(size_t i=0;i<parts.size()/20;++i){const float*f=&parts[20*i];StreamingCellDesc d;d.id="c"+str(i);d.boundsMin={f[0],f[1],f[2]};d.boundsMax={f[3],f[4],f[5]};d.prefetchDistance=f[6];d.unloadDistance=f[7];d.minResidentSeconds=f[8];d.retrySeconds=f[9];d.releaseDelaySeconds=f[10];d.portal={f[18]!=0,{f[11],f[12],f[13]},{f[14],f[15],f[16]},f[17],1.5f,f[19]==0};std::stringstream ss(needs[i]);S x;while(ss>>x)d.resources.push_back(x);S e;say(st.add(d,&e)?"added":e);}
 World kept=world;
 for(size_t i=0;i<ops.size()/8;++i){const int*o=&ops[8*i];SceneTicket t=tickets.empty()?SceneTicket{}:tickets[tickets.size()-1-size_t(o[1])%std::min<size_t>(5,tickets.size())];
  if(o[0]<3){auto a=names[size_t(o[1])%names.size()];auto m=o[2]?LoadMode::Replace:LoadMode::Additive;auto q=o[7]?p.request(a,m,o[3]):l.request(a,m,o[3]);note();say("ticket "+str(q.scene.value)+" "+str(q.epoch)+" "+str(q.serial));tickets.push_back(q);kinds[q.valid()?"asked":"refused"]++;}
  else if(o[0]<10){quiet();p.poll(size_t(o[1]%4),size_t(o[4]%5),size_t(o[5]));}
  else if(o[0]<13){bool r=p.commit(t);kinds[r?"entered":"not entered"]++;say(b01(r));}
  else if(o[0]==13)say(b01(p.cancel(t)));
  else if(o[0]==14){bool r=p.unload({uint64_t(o[2])});kinds[r?"unloaded":"not unloaded"]++;say(b01(r));}
  else if(o[0]==15)say(b01(o[2]?l.commit(t):l.cancel(t)));
  else if(o[0]==16)kept=world;
  else if(o[0]==17){world=kept;if(hier)hier->rebuild(world);there.clear();p.invalidateAfterRestore();for(auto q:p.queueRestoredResidency()){say("again "+str(q.scene.value)+" "+str(q.epoch)+" "+str(q.serial));tickets.push_back(q);kinds["again"]++;}note();}
  else if(o[0]<20){S key=o[2]?"k"+str(o[1]%keys):names[size_t(o[1])%names.size()];quiet();std::lock_guard g2(gate->m);if(!gate->closed.erase(key))gate->closed.insert(key);gate->cv.notify_all();}
  else if(o[0]==20){Entity e=world.create();there.push_back(e);say(str(e.index)+" "+b01(l.scenes_.adopt({uint64_t(o[1])},e)));}
  else if(o[0]==21&&!there.empty()){Entity e=there[size_t(o[1])%there.size()];S r=b01(l.scenes_.transfer(e,{uint64_t(o[2])}));say(r+str(l.scenes_.ownerOf(e).value));}
  else if(o[0]==22&&!there.empty())world.destroy(there[size_t(o[1])%there.size()]);
  else if(o[0]<27){std::vector<StreamingObserver> ps;for(int k=0;k<o[1]%3;++k){float f[7];for(int q=0;q<7;++q)f[q]=float((o[2]*(k+3)*(q+5)+o[3]*(q+1))%97-(q<3?20:48))/float(q<3?1:q<6?9:40);ps.push_back({{f[0],f[1],f[2]},{f[3],f[4],f[5]},f[6]});}st.update(stock,ps,double(i)*0.7);}
  else if(o[0]==27)stock.setMaxConcurrent(size_t(1+o[1]%4));
  else if(o[0]==28&&o[1]%4==0)st.releaseAll(stock,double(i)*0.7);
  else if(o[0]==29){for(auto q:p.queueRestoredResidency())tickets.push_back(q);note();}
  // state
  static const SceneState empty;const SceneState*s=l.scenes_.stateView();if(!s)s=&empty;S out="next "+str(s->nextId)+" "+str(s->pendingReplace);
  for(auto&[id,r]:s->scenes)out+=" "+str(id)+":"+r.asset+":"+b01(r.phase==ScenePhase::Active)+b01(r.persistent);out+=" |";
  world.eachExistingConst<SceneOwner>([&](Entity e,const SceneOwner&w){out+=" "+str(e.index)+"."+str(e.gen)+"="+str(w.scene.value);});out+=" |";
  std::map<uint32_t,int> above;world.eachExistingConst<Parent>([&](Entity e,const Parent&q){if(q.value.valid())above[e.index]=int(q.value.index);});for(auto[a,b]:above)out+=" "+str(a)+"<"+str(b);out+=" |";
  for(size_t k=tickets.size()>6?tickets.size()-6:0;k<tickets.size();++k){auto q=tickets[k];out+=" "+str(int(l.status(q)))+b01(p.ready(q))+b01(l.prepared(q))+"["+p.error(q)+"]";}
  out+=" | "+str(l.jobCount())+" "+str(l.residentSceneCount())+" "+str(l.sharedResourceCount())+" "+str(p.pendingCount())+" |";
  for(int k=0;k<keys;++k){S key="k"+str(k);out+=" "+str(int(stock.phase(key)))+"."+str(stock.pinCount(key))+"."+str(stock.leaseCount(key))+"."+str(l.resourceRefCount(key));}
  auto now=stock.status();out+=" "+str(now.stagingReserved)+" "+str(now.residentReserved)+" |";
  for(auto&c:st.cells())out+=" "+str(int(c.state))+b01(c.wanted)+b01(c.behindPortal)+" "+bits(c.distance)+" "+bits(c.boxDistance)+" "+str(c.loads)+" "+str(c.releases)+" "+str(c.failures)+" "+str(c.releasesAvoided)+" "+ms(c.lastLoadSeconds)+" "+ms(c.maxLoadSeconds)+" "+ms(c.releaseSince);
  for(auto&e:st.takeEvents()){static const int kind[]={1,2,0,3};kinds["event "+S(streamingEventName(e.kind))]++;out+=" ev"+str(kind[int(e.kind)])+e.cell+"@"+ms(e.time)+"+"+ms(e.loadSeconds)+"["+e.error+"]"+bits(e.distance);}
  say(out+" "+b01(st.settled(stock)));
 }
 {std::lock_guard g2(gate->m);gate->closed.clear();gate->cv.notify_all();}
 }
 S o;for(size_t i=0;i<log.size();++i)o+=(i?"\n":"")+log[i];return o;}
static void scenesRound(){
 int keys=6+n(7);std::vector<S> names,texts;
 for(int i=0;i<6;++i){names.push_back("s"+str(i));S t="{\"version\":1,\"id\":\""+(n(15)?names.back():"other")+"\",\"dependencies\":[";std::set<int> ds;for(int k=n(4);k--;)ds.insert(n(12)?n(std::min(keys,4)):n(14));S c;for(int d:ds){t+=c+"\"k"+str(d)+"\"";c=",";}
  t+="],\"objects\":[";c="";int many=n(6);std::vector<int> ids;for(int k=0;k<many;++k)ids.push_back(1+k*3+n(3));std::shuffle(ids.begin(),ids.end(),rng);bool nest=n(3)==0;for(int k=0;k<many;++k){t+=c+"{\"id\":"+str(ids[size_t(k)])+",\"prefab\":\"p"+str(n(4))+"\"";if(nest&&k&&n(2))t+=",\"parent\":"+str(ids[size_t(n(k))]);if(n(3)==0)t+=",\"properties\":{\"x\":"+str(n(9))+"}";t+="}";c=",";}
  t+="]}";if(n(30)==0)t="!";else if(n(25)==0)t.resize(size_t(n(int(t.size()))));if(n(25))texts.push_back(t);else{texts.push_back(t);names.back()="s"+str(i)+"x";texts.back()="{}";}}
 std::vector<int> ops,answers,sizes;for(int k=160;k--;){ops.push_back(n(3)?n(30):n(3)?3:10);ops.push_back(n(1000));ops.push_back(ops[ops.size()-2]==14||ops[ops.size()-2]==21?1+n(12):n(3)==0?n(50):0);ops.push_back(n(3)==0||(ops[ops.size()-3]>=3&&ops[ops.size()-3]<10)||ops[ops.size()-3]>22?n(80):0);for(int q=0;q<3;++q)ops.push_back(n(100));ops.push_back(n(6));}
 for(size_t i=0;i<ops.size();i+=8){if(ops[i]==20)ops[i+1]=1+n(12);if(ops[i]>=23&&ops[i]<27)ops[i+2]=n(50);if(ops[i]>=18&&ops[i]<20)ops[i+2]=n(2);}
 for(int k=200;k--;)answers.push_back(n(1000));
 for(int k=0;k<keys;++k){sizes.push_back(n(15)?0:1);sizes.push_back(n(25)?n(30):60);sizes.push_back(n(22));sizes.push_back(n(50));}
 std::vector<float> parts;std::vector<S> needs;for(int k=n(5);k--;){float x=float(n(70)),y=float(n(9)),z=float(n(70));float near=float(2+n(20));for(float f:{x,y,z,x+float(n(12)),y+4,z+float(n(12)),near,near+float(n(12)),float(n(4)),float(n(6)),float(n(3)),x,y,z,float(n(3)-1),float(n(3)-1),float(n(3)-1),float(n(4))/2,float(n(2)),float(n(2))})parts.push_back(f);S q;for(int j=n(12)?1+n(3):0;j--;)q+=(q.empty()?"":" ")+S("k")+str(n(keys));needs.push_back(q);}
 int flags=n(8)?3:n(4);
 S a=oldScenes(names,texts,ops,answers,keys,flags,sizes,parts,needs);
 fl_str o=try_scenes(Strs(names),Strs(texts),ints(ops),ints(answers),keys,flags,ints(sizes),floats(parts),Strs(needs));S b(o.ptr,size_t(o.len));if(auto*e=scene_try_error())b+=S("!!")+e;
 compare("scenes",a,b);}
struct Gun{int32_t power=0;S name;};
inline void io(Archive&a,Gun&g){a(g.power,g.name);}
struct Gun2{int32_t power=0;S name;};
inline void io(Archive&a,Gun2&g){a(g.power,g.name);}
template<class T>static std::shared_ptr<const storage::PrefabStaticCatalog<T>> cat(const S&t,std::vector<S>&out,const std::vector<S>&prefabs){S e;auto c=PrefabStaticAuthoring<T>::parseText(t,"gun",[](const Json&j,T&v,S&e2){if(!j["power"].isNumber()){e2="no power";return false;}v.power=std::stoi(j["power"].numberLiteral());v.name=j.getStr("name");return true;},e);
 if(!c){out.push_back(e);storage::PrefabStaticCatalogBuilder<T> b;b.add("a",T{1,"x"});return b.seal();}S s=str(c->table().fingerprint())+" "+str(c->fingerprint())+" "+str(c->uniqueConfigCount());for(auto&p:prefabs)s+=" "+str(c->find(p).slot);out.push_back(s);kinds["catalogs"]++;return c;}
static void configsRound(){
 std::vector<S> texts,prefabs{"a","b","c/d","sky","none"};for(int k=n(8);k--;)prefabs.push_back(prefabs[size_t(n(5))]);std::shuffle(prefabs.begin(),prefabs.end(),rng);
 for(int i=0;i<2;++i){S t="{\"version\":"+S(n(20)?"1":"1.0")+",\"domain\":\""+(n(20)?"gun":"sword")+"\",\"prefabs\":[",c;std::vector<S> ids{"a","b","c/d","sky"};std::shuffle(ids.begin(),ids.end(),rng);ids.resize(size_t(n(5)));if(n(20)==0)ids.push_back("../x");if(n(20)==0&&!ids.empty())ids.push_back(ids[0]);for(auto&id:ids){t+=c+"{\"id\":\""+id+"\",\"config\":{"+(n(30)?"\"power\":"+str(n(4)*5+n(2)):S("\"power\":\"x\""))+(n(2)?",\"name\":\"n"+str(n(2))+"\"":"")+"}}";c=",";}t+="]}";if(n(30)==0)t.pop_back();texts.push_back(t);}
 std::vector<int> flags,answers;for(int k=0;k<4;++k)flags.push_back(n(2));for(int k=0;k<40;++k)answers.push_back(n(500));
 std::vector<S> out;auto c1=cat<Gun>(texts[0],out,prefabs);auto c2=cat<Gun2>(texts[1],out,prefabs);World w;PrefabStaticDomainRegistry d;auto mis=[&](int f){return f?MissingPrefabConfig::Skip:MissingPrefabConfig::Reject;};
 out.push_back(b01(d.addDomain<Gun>("z/gun","g.one",c1,mis(flags[0]))));out.push_back(b01(d.addDomain<Gun2>("z/gun","g.two",c2,mis(flags[1]))));out.push_back(b01(d.addDomain<Gun2>("a","g one",c2,mis(flags[1]))));out.push_back(b01(d.addDomain<Gun2>("a/b","g.two",c2,mis(flags[1]))));out.push_back(b01(d.seal()));
 size_t at=0;PrefabStaticDomainRegistry::Spawn after=[&](World&,Entity,const SceneObjectAsset&,S&e){++at;int v=answers[at%answers.size()]%9;if(v==0)return false;if(v==1){e="not now";return false;}return true;};
 auto all=d.callback(after);auto single=StaticPrefabSceneBinding<Gun>(c1,after,mis(flags[2])).callback();PrefabSceneSpawnChain ch;ch.add(single);ch.add(after);auto stages=ch.callback();std::vector<Entity> there;
 PrefabStaticInspector<Gun> look(c1,"gun",flags[3]?"The gun":"",[](const Gun&g2){if(g2.power%5==0)return Json::string(g2.name);Json o=Json::object();o.set("power",Json::number(int64_t(g2.power)));return o;});
 for(size_t i=0;i<prefabs.size();++i){if(i==2)out.push_back(b01(d.bindWorld(w)));there.push_back(w.create());SceneObjectAsset t;t.id=1;t.prefab=prefabs[i];Entity who=there[size_t(answers[i])%there.size()];if(answers[i]%11==0)w.destroy(there[0]);S e;bool r=(i%3==0?all:i%3==1?single:stages)(w,who,t,e);kinds[r?"spawned":"not spawned"]++;out.push_back(r?"ok":e);Json x=Json::object(),y=Json::object();bool ok=look.append(w,who,x,y);out.push_back(b01(ok)+x.dump(-1)+y.dump(-1));auto*q=c2->read(w,who);out.push_back(q?str(q->power)+" "+q->name:"none");}
 out.push_back(b01(d.validateWorld(w)));S a;for(size_t i=0;i<out.size();++i)a+=(i?"\n":"")+out[i];
 fl_str o=try_configs(Strs(texts),Strs(prefabs),ints(flags),ints(answers));S b(o.ptr,size_t(o.len));if(auto*e=scene_try_error())b+=S("!!")+e;compare("configs",a,b);}
static void othersRound(){std::vector<int> ops;for(int i=0;i<90;++i){ops.push_back(i<20&&n(2)?6:n(17));ops.push_back(n(100));ops.push_back(n(100));ops.push_back(n(8));}S a=others(ops);fl_str o=try_others(ints(ops));S b(o.ptr,size_t(o.len));if(auto*e=scene_try_error())b+=S("!!")+e;compare("others",a,b);}
int main(int c,char**v){int many=c>1?atoi(v[1]):50;if(c>2)rng.seed(uint64_t(atoi(v[2])));for(int i=0;i<many;++i){scenesRound();configsRound();othersRound();}for(auto&[k,x]:kinds)std::cout<<k<<": "<<x<<"\n";std::cout<<many<<" rounds, lines "<<steps<<" differ "<<differ<<"\n";return differ!=0;}
