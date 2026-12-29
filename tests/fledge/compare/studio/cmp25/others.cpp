#include <bits/stdc++.h>
#include "engine/scene/SimulationHost.h"
#include "engine/scene/SceneCollisionBridge.h"
#include "engine/scene/SceneCollisionPersistence.h"
std::vector<std::string>* shimLog=nullptr;
using namespace nemi;using namespace nemi::scene;using S=std::string;static S str(auto v){return std::to_string(v);}static S b01(bool b){return b?"1":"0";}
S others(const std::vector<int>&ops){std::vector<S> log;shimLog=&log;S out;{SimulationHost h;std::vector<WorldHandle> seen{{}};SceneCollisionNamespaces r;world::SpatialWorld target;auto b=std::make_unique<SceneCollisionBridge>(target,r);
 for(size_t i=0;i<ops.size()/4;++i){const int*o=&ops[4*i];auto at=seen[size_t(o[1])%seen.size()];S name="n"+str(o[1]%7),key="key"+str(o[2]%6);
  if(o[0]==0){auto s=std::make_unique<Simulation>();s->ticks=o[2];auto w=h.insert(std::move(s));seen.push_back(w);log.push_back(str(int(w.index))+" "+str(w.generation));}
  else if(o[0]==1)log.push_back(b01(h.erase(at)));else if(o[0]==2)log.push_back(b01(h.setPaused(at,o[2]%2==0)));
  else if(o[0]==3){try{h.stepAll();log.push_back("stepped");}catch(const std::exception&e){log.push_back(e.what());}}
  else if(o[0]==4){auto*s=h.get(at);log.push_back(s?str(s->ticks):"no");}
  else if(o[0]==5)log.push_back(str(h.size())+" "+b01(h.isPaused(at))+b01(h.contains(at)));
  else if(o[0]==6)log.push_back(b01(r.define(o[2]%5==0?"/"+name:name,uint32_t(o[3]*o[3]*7))));
  else if(o[0]==7&&i>25){bool s=r.seal();log.push_back(b01(s)+" "+str(r.fingerprint())+" "+str(r.reservedChunks())+" "+str(r.count()));}
  else if(o[0]==8){auto q=r.find(name).value_or(world::CollisionIdRange{});log.push_back(str(q.firstSlot)+" "+str(q.slotCount));}
  else if(o[0]==9){Json m=Json::object();m.set("chunks",Json::number(int64_t(o[3]*50)));m.set("bad",Json::fromBool(o[3]%4==0));log.push_back(b01(b->define(key,name,m,[](const S&,S&){return true;})));}
  else if(o[0]<13){S e;log.push_back(b->acquire(key,e)?"got":e);}
  else if(o[0]<15)b->release(key);
  else if(o[0]==15){world::Bounds q[2]={{o[1]},{4}};bool p=b->prepareRegions(q,size_t(o[2]),size_t(o[3]));log.push_back(b01(p)+b01(b->covers({o[1]})));}
  else if(o[0]!=7){World w;w.setResource<CollisionNamespaceBinding>(CollisionNamespaceBinding{o[1]%3==0?r.fingerprint():uint64_t(o[1])});if(o[1]==0||r.fingerprint()==0)w=World();bool ok=bindCollisionNamespaces(w,r);World v;bindCollisionNamespaces(v,r);log.push_back(b01(ok)+b01(validateCollisionNamespaces(v,r))+" "+str(r.activeCount())+" "+str(b->leaseCount(key)));}
 }
 for(size_t i=0;i<log.size();++i)out+=(i?"\n":"")+log[i];}
 return out;}
