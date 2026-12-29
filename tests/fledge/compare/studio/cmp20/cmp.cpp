#include "engine/toolkit/voxel/VoxelPersistence.h"
#include "engine/toolkit/voxelticks/VoxelTicksPersistence.h"
#define kVoxelWorldRecord kOldWorldRecord
#define voxelPackBytes oldPackBytes
#define voxelUnpackBytes oldUnpackBytes
#define storeVoxelWorld oldStoreWorld
#define loadVoxelWorld oldLoadWorld
#define VoxelWorldSave OldWorldSave
#define kVoxelTicksRecord kOldTicksRecord
#define storeVoxelTicks oldStoreTicks
#define loadVoxelTicks oldLoadTicks
#include "old/VoxelPersistence.h"
#include "old/VoxelTicksPersistence.h"
#include <chrono>
#include <cstdio>
#include <random>
using namespace nemi; using namespace nemi::lib::systems;
std::mt19937_64 rng(3);int R(int n){return int(rng()%uint64_t(n));}
BlockRegistry reg(int n){BlockRegistry r;r.defs.resize(size_t(n));return r;}
long n=0,good=0,bad=0;
void eq(bool a,bool ok){++n;good+=ok;if(!a&&++bad<5)std::printf("DIFF %ld\n",n);}
void compare(const game::NativeState& s,const BlockRegistry& r,size_t most){
 auto a=loadVoxelWorld(s,"w",r,most);auto b=oldLoadWorld(s,"w",r,most);bool same=!!a==!!b;
 if(a&&b)same=a->resident==b->resident&&a->world.parkedChunks()==b->world.parkedChunks()&&a->world.editSeq==b->world.editSeq&&a->world.bounds().horizontalChunks==b->world.bounds().horizontalChunks&&a->world.bounds().minChunkY==b->world.bounds().minChunkY&&a->world.bounds().maxChunkY==b->world.bounds().maxChunkY;eq(same,!!b);}
int main(int c,char** v){const int N=std::atoi(v[1]);
 for(int i=0;i<N;++i){VoxelBounds b;b.minChunkY=-R(5);b.maxChunkY=R(6);b.horizontalChunks=1+R(R(3)?9:1<<22);VoxelWorld w(b);auto r=reg(2+R(9));std::vector<ChunkPos> at;
  for(int k=R(7);k--;){ChunkPos p{R(11)-5,R(8)-4,R(11)-5};VoxelChunk ch;ch.revision=uint32_t(R(9));for(auto& x:ch.blocks)x=BlockId(R(30)?0:R(int(r.defs.size())));if(R(2))std::fill(ch.blocks.begin(),ch.blocks.end(),BlockId(R(2)));if(w.insert(p,ch))at.push_back(p);}
  for(int k=R(9);k--&&!at.empty();){auto p=at[R(int(at.size()))];w.set({p.x*16+R(16),p.y*16+R(16),p.z*16+R(16)},BlockId(R(int(r.defs.size()))),uint8_t(R(256)),r);if(R(4)==0)w.unload(p);}
  game::NativeState s,t;bool x=storeVoxelWorld(s,"w",w),y=oldStoreWorld(t,"w",w);eq(x==y&&s.arrays==t.arrays,y);compare(s,r,1<<20);if(R(5)==0)compare(s,reg(1+R(4)),R(6));
  auto keep=s.arrays["w"];for(int k=0;k<8;++k){auto& d=s.arrays["w"];d=keep;switch(R(4)){case 0:d.resize(R(int(d.size())+1));break;case 1:d.push_back(R(3));break;default:for(int q=1+R(2);q--;)d[size_t(R(3)?R(std::min<int>(int(d.size()),24)):R(int(d.size())))]=R(3)?R(9)-3:R(2)?int64_t(rng()):int64_t(R(5))+(int64_t(1)<<32);}compare(s,r,1<<20);}
  VoxelTickState q;q.sequence=R(40);q.lastTick=rng()>>R(64);q.started=R(2);for(int k=R(9);k--;){BlockPos p{R(3)?R(9)-4:int(rng()),R(5),R(5)};if(q.due.count(p))continue;uint64_t due=R(99),seq=uint64_t(1+R(40));q.due[p]=due;q.queue.insert({due,seq,p});}
  bool x1=storeVoxelTicks(s,"t",q),y1=oldStoreTicks(t,"t",q);eq(x1==y1&&(!y1||s.arrays["t"]==t.arrays["t"]),y1);if(!y1)continue;keep=s.arrays["t"];for(int k=0;k<8;++k){auto& d=s.arrays["t"];d=keep;if(k)switch(R(5)){case 0:d.resize(R(int(d.size())+1));break;case 1:for(int z=0;z<5;++z)d.push_back(d.size()>=11?d[6+z]:0);if(R(2))d[5]++;break;default:d[size_t(R(int(d.size())))]=R(3)?R(9)-3:int64_t(rng());}
   auto a=loadVoxelTicks(s,"t",k==7?3:1<<20);auto b2=oldLoadTicks(s,"t",k==7?3:1<<20);eq(!!a==!!b2&&(!a||(a->queue==b2->queue&&a->due==b2->due&&a->sequence==b2->sequence&&a->lastTick==b2->lastTick&&a->started==b2->started)),!!b2);}
 }
 std::printf("all %ld good %ld bad %ld\n",n,good,bad);
 VoxelWorld w;auto r=reg(9);for(int i=0;i<256;++i){VoxelChunk ch;for(auto& x:ch.blocks)x=BlockId(R(6)?1:R(9));w.insert({i%16,0,i/16},ch);w.set({i%16*16,0,i/16*16},2,1,r);}game::NativeState s;
 auto time=[](const char* n,auto&& f){auto a=std::chrono::steady_clock::now();for(int i=0;i<10;++i)f();std::printf("%s %.2f ms\n",n,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-a).count()/10);};
 time("store old",[&]{oldStoreWorld(s,"w",w);});time("store new",[&]{storeVoxelWorld(s,"w",w);});time("load old",[&]{oldLoadWorld(s,"w",r);});time("load new",[&]{loadVoxelWorld(s,"w",r);});}
