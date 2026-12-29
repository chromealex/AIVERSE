#pragma once
#include "engine/cloth/Volume.h"
#include "engine/cloth/ClothGpu.h"
#include "engine/cloth/ClothRender.h"
#include "engine/cloth/TemporalLod.h"
#include "engine/gfx/Gfx.h"
#include <bit>
#include <cstdio>
#include <optional>
#include <string>
#include <memory>
namespace trial {
using namespace nemi; using namespace nemi::cloth; using std::vector;
struct Dice{uint64_t state,sum;};
inline Dice dice(int s){return{88172645463325252ull+uint64_t(s)*7919,1469598103934665603ull};}
inline int pick(Dice&d,int m){uint64_t x=d.state;x^=x<<13;x^=x>>7;x^=x<<17;d.state=x;return int((x>>20)%uint64_t(m));}
inline float part(Dice&d){return float(pick(d,4097))/4096.f;}
inline void add(Dice&d,int64_t v){if(getenv("LOG"))fprintf(stderr,"t %lld\n",(long long)(v&0xffffffff));d.sum=(d.sum^uint64_t(v&0xffffffff))*1099511628211ull;}
inline int64_t bits(float x){return std::bit_cast<uint32_t>(x);}
inline void addf(Dice&d,const float*p,size_t n){add(d,int64_t(n));for(size_t i=0;i<n;i++)add(d,p[i]==p[i]?bits(p[i]):1);}
inline void text(Dice&d,const std::string&s){for(char c:s)add(d,uint8_t(c));}
inline Vec place(Dice&d,float size){float x=part(d),y=part(d),z=part(d);return{(x-.5f)*size,(y-.5f)*size,(z-.5f)*size};}
struct Weather{Environment e;vector<Capsule>c;};
inline std::shared_ptr<Weather> weather(Dice&d){auto w=std::make_shared<Weather>();w->e.wind=place(d,8);w->e.floor=-1.f-part(d)*2.f;
 int n[]={0,1,2,33};int i=pick(d,16)==0?3:pick(d,3);for(int k=0;k<n[i];k++){Vec a=place(d,2),b=place(d,2);int bad=pick(d,9);w->c.push_back({a,b,bad==0?-1.f:.25f+float(k)/64.f});}w->e.capsules=w->c;return w;}
inline void tell(Dice&d,Batch&b,vector<Cloth>&cloths){auto n=b.stats();for(size_t v:{n.activeObjects,n.simulatedObjects,n.copiedObjects,n.deferredObjects,n.sleepingObjects})add(d,int64_t(v));
 for(auto s:b.representatives())add(d,int64_t(s));
 for(auto&c:cloths){add(d,(c.sleeping()?1:0)+(c.cpuStateAvailable()?0:2));if(c.cpuStateAvailable()){addf(d,&c.positions()[0].x,c.positions().size()*3);float s=c.maxStretch();addf(d,&s,1);add(d,c.healthy());}}}
inline void play(Dice&d,gfx::Device*device){
 Settings t;t.cells=2+pick(d,4);t.substeps=1+pick(d,2);t.iterations=1+pick(d,4);float ds[]={0,1.5f,40};t.damping=ds[pick(d,3)];int count=1+pick(d,9);auto grid=std::make_shared<const Grid>(t);
 vector<Cloth>cloths;for(int i=0;i<count;i++){float size=pick(d,2)==0?0.f:160.f;Vec at=place(d,size);cloths.emplace_back(grid,at);}
 int lanes=1+pick(d,4);bool sharing=pick(d,3)!=0;Batch b(lanes,sharing);LodSettings r;r.stagger=pick(d,2)==0;TemporalLod far(r);unsigned lowest=0;
 vector<std::shared_ptr<Weather>>w{weather(d)};
 std::optional<Renderer>view;std::optional<GpuSolver>gpu;
 if(device){view.emplace();int fine=2+pick(d,6);bool ok=view->init(*device,count,t.cells,fine);add(d,ok);if(!ok)view.reset();gpu.emplace();bool g=gpu->init(*device,b,cloths);if(!g){text(d,gpu->error());gpu.reset();}
  else{int x=int(std::ceil(std::sqrt(float(count))));add(d,int64_t(gpu->memoryBytes()));add(d,x*(t.cells+1));add(d,(count+x-1)/x*(t.cells+1));}}
 for(int i=0;i<40;i++){auto&c=cloths[size_t(pick(d,count))];int what=pick(d,24);
  if(what==0)c.movePins(place(d,.5f));else if(what==1)c.windScale=part(d)*2.f;else if(what==2)c.active=!c.active;else if(what==3)c.reset();else if(what==4)c.wake();
  else if(what==5){float q=part(d)/8.f;add(d,c.setSleepSettings({true,4,.125f,q}));}else if(what==6){sharing=!sharing;b.setSharing(sharing);}else if(what==7)w={weather(d)};
  else if(what==8){vector<std::shared_ptr<Weather>>l;for(int k=0;k<count;k++){bool n=pick(d,2)==0||l.empty();l.push_back(n?weather(d):l[0]);}w=l;}
  else if(what==9)far.setEnabled(!far.enabled());else if(what==10){lowest=unsigned(pick(d,4));far.setMinimumLevel(lowest);}else if(what==11)far.requestUpdate(size_t(pick(d,count)));
  else if(what==12)for(auto&x:cloths)x.reset();else if(what==13){if(gpu)add(d,gpu->download());}else if(what==14)for(auto&x:cloths)x.setSleepSettings({true,8,1,.0625f});
  if(device)device->beginFrame(4,4);
  vector<Environment>all;if(int(w.size())>1)for(auto&x:w)all.push_back(x->e);const Environment&one=w[0]->e;
  int way=pick(d,3);
  if(way==0)b.step(cloths,float(pick(d,14))/128.f,one,all);
  else if(way==1){vector<float>s;for(int k=0;k<count;k++)s.push_back(float(pick(d,4))/64.f);b.stepScheduled(cloths,s,one,all);}
  else{vector<LodHint>h;if(pick(d,3)==0)for(int k=0;k<count;k++){int l=pick(d,6)-2;h.push_back(l==-2?LodHint{-1,false}:LodHint{l,true});}
   Vec eye=place(d,60);far.step(cloths,b,eye,one,all,h);for(auto n:far.counts())add(d,int64_t(n));addf(d,far.timeSteps().data(),far.timeSteps().size());}
  tell(d,b,cloths);
  if(gpu){add(d,gpu->healthy());add(d,gpu->dispatches());add(d,int64_t(gpu->uploadBytes()));if(!gpu->healthy()){text(d,gpu->error());gpu.reset();}}
  if(view&&b.representatives().size()==size_t(count)){vector<size_t>s(b.representatives().begin(),b.representatives().end());if(gpu)view->uploadGpu(cloths,s,gpu->positionsTexture());view->upload(cloths,s);add(d,int64_t(view->uploadBytes()));add(d,view->triangles());render::mat4 m;for(int k=0;k<16;k++)m.m[k]=float(k);view->draw(m);}
  if(device)device->endFrame();
 }
 gpu.reset();view.reset();}
inline Layer layer(Dice&d){Layer l;l.youngPa=2000.f+part(d)*20000.f;l.fiberRatio=1.f+part(d);l.viscosity=14;l.recovery=15;l.density=1000;l.fiber=place(d,2);return l;}
inline void press(Dice&d,gfx::Device*device){Lattice l;l.cells=pick(d,7)==0?3:2+2*pick(d,2);l.pinBase=pick(d,2)==0;l.selfContact=pick(d,2)==0;l.lower=layer(d);l.upper=layer(d);vector<Probe>p;int n=pick(d,9);for(int k=0;k<n;k++){float r=pick(d,60)==0?.5f:.02f;p.push_back({{0,.1f-float(k)/256.f,0},r});}
 try{auto r=simulateVolume(l,p,device);addf(d,&r.rest[0].x,r.rest.size()*3);for(auto&t:r.tetrahedra)for(auto i:t)add(d,i);for(auto&f:r.frames){float q[]={f.reactionN,f.volumeRatio,f.minRatio,f.peakSpeed};addf(d,q,4);add(d,f.contacts);add(d,f.selfPairs);}for(auto&f:r.frames)addf(d,&f.positions[0].x,f.positions.size()*3);}
 catch(const std::exception&e){text(d,e.what());}}
}
