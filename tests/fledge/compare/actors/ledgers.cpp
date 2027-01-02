#include "engine/world/PersistentWorldSession.h"
#include <cstdio>
using namespace nemi; using namespace nemi::world;
static uint64_t S; static int rnd(int n){S=S*6364136223846793005ull+1442695040888963407ull;return int((S>>33)%n);}
int main(int c,char**v){
  std::string mode=v[1],dir=v[2];S=strtoull(v[3],0,10);
  std::array<uint8_t,16> w;w.fill(uint8_t(7));PersistentWorldSession s;
  if(mode=="open"){bool rep=v[4][0]=='1';auto r=s.open(dir,w,1<<24,rep);
    printf("%d %llu %llu %zu\n",r==PersistentWorldResult::Ok,(unsigned long long)(r==PersistentWorldResult::Ok?s.sequence():0),(unsigned long long)(r==PersistentWorldResult::Ok?s.ledger().lastRevision():0),r==PersistentWorldResult::Ok?s.ledger().liveCount():0);
    if(r==PersistentWorldResult::Ok)for(auto&e:s.backups(1<<24,true).entries)printf("b %llu %d %d %llu\n",(unsigned long long)e.generation,e.active,e.recovery.status==RegionCheckpointLoadStatus::Ok,(unsigned long long)(e.recovery.status==RegionCheckpointLoadStatus::Ok?e.recovery.wal.lastSequence:0));
    return 0;}
  RegionEntityLedger l;if(int(s.create(dir,w,l)))return 1;
  uint64_t gen=1;int steps=20+rnd(40);uint64_t next=1;
  for(int i=0;i<steps;++i){int n=1+rnd(6);
    s.transactFinalized([&](auto& tx){for(int k=0;k<n;++k){int what=rnd(4);uint64_t id=1+rnd(int(next)+1);int x=rnd(5)-2,y=rnd(3)-1,z=rnd(70000)-35000;
      if(what<2){if(tx.spawn(next,Cell{x,y,z}))++next;}
      else{auto*r=tx.find(id);if(r&&r->live){Cell o=r->owner;if(what==2){if(o!=Cell{x,y,z})tx.transfer(id,o,Cell{x,y,z});}else tx.despawn(id,o);}}}
      return true;});
    if(rnd(12)==0){gen+=1+rnd(3);if(int(s.checkpoint(gen)))return 2;}
    if(rnd(25)==0){RegionRetentionPolicy p;p.keepPrevious=rnd(3);p.maxBytes=rnd(3000);auto r=s.cleanupRetention(p);printf("c %d %d %llu %zu\n",r.ok,r.plan.overBudget,(unsigned long long)r.plan.retainedBytes,r.removed.size());}
  }
  if(c>4){auto w2=w;w2.fill(9);printf("f %d\n",int(s.forkGeneration(1+rnd(int(gen)),v[4],w2,1<<24))==0);}
}
