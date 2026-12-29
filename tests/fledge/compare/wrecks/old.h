#pragma once
#include "engine/destruction/Net.h"
#include "engine/destruction/Preview.h"
#include "engine/destruction/Shards.h"
#include "engine/destruction/GpuDestructionDebris.h"
#include "engine/destruction/GpuDestructionLoad.h"
#include "engine/destruction/GpuDestructionSplit.h"
#include <bit>
#include <cstdio>
namespace trial {
using namespace nemi; using namespace nemi::destruction; using std::string; using std::vector; using std::to_string; namespace fr=nemi::fracture;
struct Dice{uint64_t state,sum;};
inline Dice dice(int s){return{88172645463325252ull+uint64_t(s)*7919,1469598103934665603ull};}
inline int pick(Dice&d,int m){uint64_t x=d.state;x^=x<<13;x^=x>>7;x^=x<<17;d.state=x;return int((x>>20)%uint64_t(m));}
inline void add(Dice&d,int64_t v){if(getenv("LOG"))fprintf(stderr,"t %lld\n",(long long)(v&0xffffffff));d.sum=(d.sum^uint64_t(v&0xffffffff))*1099511628211ull;}
inline void text(Dice&d,const string&s){if(getenv("LOG"))fprintf(stderr,"# %s\n",s.c_str());for(char c:s)add(d,uint8_t(c));}
inline void wide(Dice&d,int64_t v){add(d,v);add(d,v>>32);}
inline void real(Dice&d,Real v){wide(d,int64_t(v.bits()));}
inline void f64(Dice&d,double v){wide(d,std::bit_cast<int64_t>(v));}
inline void who(Dice&d,Entity e){add(d,e.index);add(d,e.gen);}
inline Real R(int a,int b){return Real::fromRatio(a,b);}
inline Asset random(Dice&d){
 int nx=1+pick(d,3),ny=1+pick(d,4),nz=1+pick(d,2),lift=pick(d,9)-2,size=1+pick(d,5);Asset w;w.id="thing"+to_string(pick(d,99));w.material=pick(d,5);
 if(pick(d,2)==0)w.model="models/a\"b.glb";if(pick(d,2)==0)w.interiorMaterial="stone";int strong=1+pick(d,900);
 for(int y=0;y<ny;y++)for(int z=0;z<nz;z++)for(int x=0;x<nx;x++){AssetChunk c;c.health=1+pick(d,200);c.armor=pick(d,4)==0?5:0;c.anchored=y==0&&pick(d,5)>0;c.mass=1+pick(d,60);
  c.box.min={R(x*size,2),R(y*size+lift,2),R(z*size,2)};c.box.max={R(x*size+size,2),R(y*size+size+lift,2),R(z*size+size,2)};c.id="p"+to_string(x)+"."+to_string(y)+"."+to_string(z);c.node=x==1?"node":"";w.chunks.push_back(c);}
 int many=int(w.chunks.size());
 for(int i=0;i<many;i++){if(i%nx){int s=1+pick(d,strong);w.bonds.push_back({i-1,i,s});}if(i>=nx*nz){int s=1+pick(d,strong);w.bonds.push_back({i,i-nx*nz,s});}if(pick(d,4))continue;
  auto c=w.chunks[i];Real mid=(c.box.min.x+c.box.max.x)*R(1,2);int first=int(w.chunks.size());
  for(int k=0;k<2;k++){AssetChunk q;q.box=c.box;if(k)q.box.min.x=mid;else q.box.max.x=mid;q.health=1+pick(d,60);q.parent=i;q.anchored=c.anchored&&k==0;q.id="p"+to_string(i)+"half"+to_string(k);w.chunks.push_back(q);}
  w.bonds.push_back({first,first+1,40});}
 if(pick(d,3)){RuntimeFracture f;f.pieces=2+pick(d,9);f.grid=4+pick(d,9);f.maxLevel=uint16_t(1+pick(d,3));f.minSize=R(pick(d,5),8);f.bondPerFace=1+pick(d,9);w.runtime=f;}
 return w;}
inline const char*kSettings[]={"","{\"loadPaths\":false}","{\"sharedLoad\":true,\"bendingLoad\":true}","{\"debris\":{\"brittle\":true,\"scatter\":1.5,\"tumble\":300,\"topple\":40}}","{\"debris\":{\"splitOnDetach\":true,\"splitOnImpact\":2,\"maxBodies\":40,\"lifetime\":15}}","{\"debris\":{\"scatter\":65}}","{\"what\":1}","[1]","{\"debris\":{\"maxBodies\":0}}"};
inline Vec3 point(Dice&d){int x=pick(d,60)-10,y=pick(d,60)-10,z=pick(d,40)-10;return{R(x,8),R(y,8),R(z,8)};}
inline void files(Dice&d){Asset w=random(d);string t=assetJson(w).dump(-1);text(d,t);if(pick(d,2)==0){const char l[]="0-,x\"{ 9e}:[1";int at=pick(d,int(t.size()));t[at]=l[pick(d,int(sizeof l-1))];}
 Json j;try{j=Json::parse(t);}catch(...){text(d,"not JSON");return;}Asset a;string why;if(!parseAsset(j,a,&why)){text(d,why);return;}
 text(d,assetJson(a).dump(-1));text(d,inspectAsset(a).dump(-1));wide(d,int64_t(assetKey(a.id)));vector<PreviewShot>shots;int n=pick(d,4);
 for(int i=0;i<n;i++){int kind=pick(d,5),one=pick(d,int(a.chunks.size())),amount=pick(d,30)==0?0:1+pick(d,400);Vec3 at=point(d);Real r=R(1+pick(d,20),4);shots.push_back({kind>1?a.chunks[one].id:kind==1&&amount%7==0?"nobody":"",at,r,amount});}
 int ticks=pick(d,40);bool hidden=pick(d,5)==0;int how=pick(d,9);
 try{string s=previewAsset(a,shots,ticks,hidden?DebrisMode::Cosmetic:DebrisMode::Gameplay,how?Json::parse(kSettings[how]):Json()).dump(-1);auto cut=s.find(",\"checksum\"");text(d,s.substr(0,cut)+"}");}catch(const std::invalid_argument&e){text(d,e.what());}}
inline void view(Dice&d,const DestructionView&v){add(d,v.tick);add(d,int64_t(v.chunks.size()));for(auto&p:v.chunks){who(d,p.chunk);add(d,int(p.state));wide(d,p.health);for(Real x:{p.box.min.x,p.box.min.y,p.box.min.z,p.box.max.x,p.box.max.y,p.box.max.z})real(d,x);}
 add(d,int64_t(v.debris.size()));for(auto&b:v.debris){who(d,b.body);for(int x:b.pos)add(d,x);for(int x:b.rotation)add(d,x);add(d,b.resting);}}
inline void send(Dice&d,DestructionView v){string s;Archive a(&s);io(a,v);add(d,int64_t(s.size()));for(char c:s)add(d,uint8_t(c));int how=pick(d,3),at=pick(d,int(s.size())),value=pick(d,256);if(how==1)s[at]=char(value);if(how==2)s.resize(at);
 Archive r(static_cast<const string&>(s));DestructionView b;io(r,b);add(d,r.ok());if(r.ok())view(d,b);}
inline void solid(Dice&d,const ConvexShape&s){for(double v:shard_detail::packed(s))f64(d,v);}
inline void shapes(Dice&d,const World&w,const DestructionView&v){ShardShapes s;s.authored=[](const World&,Entity e)->std::optional<ConvexShape>{if(int(e.index)%7==0)return boxShape(ShardVec{0,0,0},ShardVec{1,2,.5});return std::nullopt;};
 for(auto&p:v.chunks){auto&x=s.shape(w,p.chunk);solid(d,x);f64(d,shapeVolume(x));auto q=chunkPose(w,p.chunk);for(double n:q.apply({.5,-1.25,3}))f64(d,n);for(double n:q.rotate({0,1,0}))f64(d,n);}
 solid(d,s.shape(w,kNullEntity));}
inline void tick(World&w,uint32_t t){applyStage(w,t);loadStage(w,t);fr::advance(w,t);publishStage(w,t);debrisStage(w,t);}
inline void play(Dice&d){World w;int junk=pick(d,4);for(int i=0;i<junk;i++)w.create();Asset a=random(d);int odd=pick(d,12);if(odd==0)a.chunks.back().parent=int(a.chunks.size());if(odd==1)a.bonds.push_back({0,0,5});if(odd==2)a.chunks[0].mass=0;
 Vec3 at=point(d);int how=1+pick(d,4);string why;if(applySettingsJson(w,Json::parse(kSettings[how]),&why))add(d,1);else text(d,why);vector<Entity>chunks;bool hidden=pick(d,6)==0;Entity o=instantiate(w,a,at,hidden?DebrisMode::Cosmetic:DebrisMode::Gameplay,&chunks);
 add(d,o.valid());if(o.valid()){who(d,o);for(auto e:chunks)who(d,e);}auto before=makeView(w,0);view(d,before);
 for(uint32_t now=1;now<26;now++){auto v=makeView(w,now);int n=pick(d,3);for(int i=0;i<n;i++){int which=pick(d,12),one=pick(d,int(v.chunks.size())+1);Entity target=one<int(v.chunks.size())?v.chunks[one].chunk:Entity{3,77};Vec3 p=point(d);int amount=pick(d,300)-5;Real radius=R(pick(d,40),16);
   Command c=which<6?damageCommand(9,now,target,amount):areaDamageCommand(9,now,p,radius,amount);if(which==11)c.args={1,2,3};c.target=target;c.point=p;for(auto x:c.args)wide(d,x);add(d,applyDamageCommand(w,c));
   if(which==3){lib::mechanics::StructureDamage s;s.center=p;s.radius=radius*Real::fromInt(90);s.amount=int64_t(amount)*20000000;add(d,applyStructureDamage(w,s));}wide(d,int64_t(allocateDamageKey(w)));}
  tick(w,now);auto next=makeView(w,now),news=diffView(before,next);view(d,news);if(now%5==0)send(d,news);if(now%12==0)shapes(d,w,next);before=next;}}
inline void town(Dice&d){World w;int wide_=1+pick(d,3),high=1+pick(d,3),many=wide_*high;lib::mechanics::StructureState s;s.nextId=100;int id=0;
 for(int i=0;i<many;i++){lib::mechanics::StructurePiece p;id+=1+pick(d,3);p.id=id;int gap=pick(d,5)==0;int from[]={20*(i%wide_)+gap,20*(i/wide_),0};p.box.min={R(from[0],10),R(from[1],10),R(0,10)};p.box.max={R(from[0]+20,10),R(from[1]+20,10),R(20,10)};
  p.health=pick(d,60)==0?0:1+pick(d,150);p.armor=pick(d,6);p.fractureThreshold=pick(d,50);p.anchored=i<wide_;p.fractureX=1+pick(d,3);p.fractureY=1+pick(d,3);p.fractureZ=1+pick(d,3);s.pieces.emplace(id,p);}
 lib::mechanics::StructureConfig c;c.contactTolerance=R(pick(d,4)*6,100);int64_t strength=pick(d,12)==0?0:pick(d,2)==0?fr::kMaxBondStrength:1+pick(d,900);
 auto t=importStructure(w,s,c,{5,2,DebrisMode::Gameplay},strength);add(d,t.has_value());if(t){who(d,t->destructible);for(auto&[k,e]:t->pieces)who(d,e);add(d,int64_t(t->bonds));add(d,int64_t(t->children));}
 view(d,makeView(w,0));vector<Entity>all;w.eachExistingConst<Destructible>([&](Entity e,const Destructible&){all.push_back(e);});for(auto&p:makeView(w,0).chunks)if(pick(d,4)==0)all.push_back(p.chunk);all.push_back(w.create());
 for(auto e:all){physis::NatureFractureOutboxComponent x;x.eventKey=1+pick(d,1000);x.climateTick=pick(d,50);x.delivery=pick(d,4)==0?physis::NatureFractureDelivery::Acknowledged:physis::NatureFractureDelivery::Pending;w.add<physis::NatureFractureOutboxComponent>(e,x);}
 for(uint32_t now=1;now<9;now++){int most=pick(d,4);auto r=deliverPhysisFractures(w,most);for(size_t v:{r.pending,r.delivered,r.skipped,r.failed})add(d,int64_t(v));
  if(pick(d,3)==0){lib::mechanics::StructureDamage q;q.center=point(d);q.radius=R(1+pick(d,30),8);q.amount=1+pick(d,400);add(d,applyStructureDamage(w,q));}tick(w,now);view(d,makeView(w,now));}}
inline gfx::BufferHandle buffer(Dice&d,gfx::Device&g,int64_t words){bool s=pick(d,90)==0;gfx::BufferDesc b{};b.type=gfx::BufferType::Storage;b.size=size_t(std::max<int64_t>(4,4*words-(s?4:0)));return g.createBuffer(b);}
inline void device(Dice&d,gfx::Device&g){GpuDestructionDebris f;GpuDestructionLoad l;GpuDestructionSplit s;bool falling=f.initialize(g);add(d,falling);add(d,l.initialize(g));add(d,s.initialize(g));
 for(int i=0;i<12;i++){int n=pick(d,40),solid=pick(d,4),top=pick(d,60);DebrisParams p;p.motion={90,-20,51,204};p.limits={9,100,n,solid};p.shape={top,0,0,0};if(pick(d,12)==0)p.motion[2]=300;auto a=buffer(d,g,16*n),b=buffer(d,g,12*n);gfx::BufferHandle c{};if(solid)c=buffer(d,g,8*solid);auto e=buffer(d,g,12*n);int ticks=pick(d,4);if(falling)add(d,f.step(g,a,b,c,e,p,ticks));}
 for(int i=0;i<12;i++){int n=pick(d,50),near=pick(d,90),asked=pick(d,70);auto a=buffer(d,g,8*n),b=buffer(d,g,8*std::max(asked,1)),c=buffer(d,g,n);bool same=pick(d,15)==0;add(d,l.areaDamage(g,{a,b,same?a:c},n,asked));bool low=pick(d,2)==0,shared=pick(d,2)==0;
  auto graph=buffer(d,g,8*n+1+near),level=buffer(d,g,n),parent=buffer(d,g,n),load=buffer(d,g,n),counter=buffer(d,g,1);int deep=pick(d,6);add(d,l.loadPaths(g,{c,graph,level,parent,load,counter},n,near,deep,shared,low));add(d,l.bending(g,graph,level,load,parent,n,near));}
 for(int i=0;i<12;i++){SplitInput in;in.grid=1+pick(d,12);int many=1+pick(d,9);for(int k=0;k<3;k++)in.weight[k]=k<2?1+pick(d,256):pick(d,257);in.sites=splitSites(pick(d,9999),in.grid,many);auto a=buffer(d,g,4*many),b=buffer(d,g,int64_t(in.grid)*in.grid*in.grid),c=buffer(d,g,8*many),e=buffer(d,g,many*many);add(d,s.split(g,{a,b,c,e},in));}
 f.shutdown(g);l.shutdown(g);s.shutdown(g);}
}
