#include "tests/fledge/trace_device.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/render/GiGpuCasterRefitMetal.h"
PROTO
#include <cmath>
using namespace nemi; using namespace nemi::render;
struct Card : TraceDevice { bool streams=true,copies=true,comp=true,shared=true;
  bool supportsStorageUniformCompute(uint32_t) const override { return true; } bool supportsCompute() const override { return comp; }
  bool canUpdateSharedBuffers() const override { return shared; } bool supportsComputeGeometryRead() const override { return streams; }
  bool computeVertexStreamReadable(gfx::BufferHandle b) const override { return b.id!=unread; } bool computeIndexStreamReadable(gfx::BufferHandle b) const override { return b.id!=unread; }
  uint32_t unread=0;
  bool bindComputeGeometryRead(int s,gfx::BufferHandle b,bool now) override { note("geometry",{double(s),double(b.id),double(now)}); return good(); }
  bool supportsStorageBufferCopy() const override { return copies; }
  bool copyStorageBufferChecked(gfx::BufferHandle a,gfx::BufferHandle b,size_t n,size_t x,size_t y) override { note("copy",{double(a.id),double(b.id),double(n),double(x),double(y)}); return good(); } };
struct Dice { int64_t x; int some(int64_t n){ x=(x*1103515245+12345)&0x7FFFFFFF; return int((x>>4)%n); } float number(int s){ return float(some(2*s*1000+1)-s*1000)*0.001f; } };
struct H { int64_t* h; void put(int64_t n){ h[0]=int64_t((uint64_t(h[0])*1000003+(uint64_t(n)&0xFFFFFFFFFFull))&0xFFFFFFFFFFFull);} };
Material look(Dice& d){ Material l; int odd=d.some(90); if(odd==0)l.alpha=AlphaMode::Mask; if(odd==1)l.transparent=true; if(odd==2)l.shaderGraph=std::make_shared<std::remove_const_t<std::remove_pointer_t<decltype(l.shaderGraph.get())>>>();
  if(odd==3){ auto& p=l.macro; p.mode=macro::MaterialMode::Granular;p.density=.5f;p.maxDisplacementMetres=.004f;p.grain.cellMetres=.01f;p.grain.minDiameter=.004f;p.grain.maxDiameter=.009f;p.grain.maxHeight=.004f;p.maxDetail=3; }
  if(odd==4){ auto& p=l.macro; p.mode=macro::MaterialMode::NormalHeight;p.maxDisplacementMetres=.004f;p.maxDetail=3; }
  if(odd>84)l.castShadow=false; return l; }
mat4 place(Dice& d){ float s=1.f+d.number(1)*.5f,x=d.number(9),y=d.number(9); bool bad=d.some(200)==0; mat4 m; const float v[16]={s,.25f,0,bad?1.f:0.f,0,1,.5f,0,.125f,0,s,0,x,y,3,1}; for(int i=0;i<16;++i)m.m[i]=v[i]; return m; }
struct Rm{int v=0,i=0;};
void model(Dice& d,Model& m,const std::vector<int32_t>& ids,int k,Rm& r){ m.vb.id=ids[3*k];m.ib.id=ids[3*k+1]; int looks=1+d.some(3); for(int i=0;i<looks;++i)m.materials.push_back(look(d)); int meshes=1+d.some(2);
  for(int j=0;j<meshes;++j){ MeshDef e; int n=1+d.some(3); for(int i=0;i<n;++i){ int c=3*(1+d.some(20)); int odd=d.some(120); if(odd==0)c=0; if(odd==1)c+=1; Primitive p; p.material=odd==2?looks:d.some(looks); p.firstIndex=r.i;p.indexCount=c;p.firstVertex=r.v;p.vertexCount=odd==3?0:c; r.i+=c;r.v+=c; e.primitives.push_back(p);} m.meshes.push_back(e);}
  int nodes=1+d.some(3); for(int i=0;i<nodes;++i){ int w=d.some(meshes*4),odd=d.some(150); Node n; n.mesh=odd==1?meshes:w<meshes?-1:w%meshes; n.skin=odd==0?0:-1; m.nodes.push_back(n); m.bindWorld.push_back(place(d)); }
  int odd=d.some(80); if(odd==0)m.geometryPoolPage=std::shared_ptr<GeometryPoolPage>(reinterpret_cast<GeometryPoolPage*>(8),[](auto*){}); if(odd==1)m.gpuBaseVertex=3; if(odd==2)m.skins.push_back({}); }
struct Own { std::vector<mat4> places; std::vector<uint8_t> mats,nodes{1}; std::vector<Material> looks; };
ModelDraw draw(Dice& d,const Model& m,int stream,int v,Own& o){ ModelDraw x; x.model=&m; x.world=place(d); const int all[]={0,1,4,64,5,0,0,0,0,0,0,0,0,0,0,0,0,2,16,8}; x.flags=all[d.some(20)]; x.layers=1+d.some(3); int odd=d.some(100);
  if(odd==0)x.tint.w=.5f; if(odd==1)x.dissolve=.5f; if(odd==2)x.useVertexParameters=true; if(odd==3)x.variant=1; if(odd==4)x.nodeMask=&o.nodes; if(odd==5){o.places.assign(5,mat4{});x.nodeWorld=&o.places;}
  if(odd>5&&odd<30){ for(auto& n:m.nodes){(void)n;o.places.push_back(place(d));} x.nodeWorld=&o.places; } if(odd>=30&&odd<40)x.primitiveMaterialFilter=d.some(3); if(odd>=40&&odd<50){o.mats={1,0};x.materialMask=&o.mats;}
  if(odd>=50&&odd<60){ int n=1+d.some(3); for(int i=0;i<n;++i)o.looks.push_back(look(d)); x.materials=&o.looks; }
  if(odd!=61){x.vertexOverride.id=stream;x.vertexOverrideCount=odd==60?v-1:v;} return x; }
void old(Card& c,int seed,const std::vector<int32_t>& ids,int64_t* out){ Dice d{seed}; H h{out}; std::vector<GiGpuVertexCasterRange> spans; Model m[3]; Rm r[3]; for(int k=0;k<3;++k)model(d,m[k],ids,k,r[k]);
  uint64_t scene=7,rev=3; size_t limit=d.some(9)==0?60:4000; int draws=d.some(5); for(int i=0;i<draws;++i){ int k=d.some(3); Own o; auto x=draw(d,m[k],ids[3*k+2],r[k].v,o); bool ok=appendGiGpuVertexOverrideCasters(c,x,1,scene,spans,limit); h.put(ok);h.put(spans.size());out[1]+=ok; }
  for(auto& s:spans){ h.put(s.node*100+s.primitive); uint32_t w; memcpy(&w,&s.world.m[12],4); h.put(w==0x80000000u?w:w); }
  int change=d.some(40); if(change==0)++m[0].geometryRevision; if(change==1)++m[1].materialRevision; if(change==2)++c.fence;
  auto H_=[&](int i){ gfx::BufferHandle b; b.id=uint32_t(ids[i]); return b; };
  std::vector<GiGpuClusterCasterBatch> groups; int many=d.some(3); for(int g=0;g<many;++g){ int n[32]{}; for(int i=0;i<16;++i)n[i]=d.some(1000); n[16]=d.some(50)==0?2049:1+d.some(30); n[18]=1+d.some(200); n[19]=d.some(60); for(int i=20;i<29;++i)n[i]=1+d.some(30); int odd=d.some(60),b=9+5*g; bool still=d.some(40)!=0;
    GiGpuClusterCasterBatch q; q.stamp_={c.frameSerial(),c.gpuSubmissionFence(),scene,odd==0?4:rev}; memcpy(&q.uniforms_,n,128); q.pool_=H_(b);q.metadata_=H_(b+1);q.ranges_=odd==1?H_(11):H_(b+2);q.counters_=H_(b+3);q.offsets_=odd==2?H_(2):odd==3?H_(b):H_(b+4); q.ownerCurrent_=[still,scene](const gfx::Device&,uint64_t s,uint64_t){return still&&s==scene;}; groups.push_back(q); }
  std::vector<GiGpuDeformedCasterBatch> posed; int bodies=d.some(3); static int owner[3]; auto cap=std::make_shared<const uint8_t>(0); for(int g=0;g<bodies;++g){ int odd=d.some(60),b=19+3*g; uint32_t tris=1+d.some(90),vs=odd==0?1048577:1+d.some(500); bool still=d.some(40)!=0;
    GiGpuDeformedCasterBatch q; q.stamp_={c.frameSerial(),c.gpuSubmissionFence(),scene,rev}; q.ownerIdentity_=&owner[odd==3?2:1]; q.captureIdentity_=(odd==4||g==0)?cap:std::make_shared<const uint8_t>(0); q.triangles_=tris;q.vertices_=vs; q.sources_={H_(b),odd==1?H_(25):H_(b+1),odd==2?H_(26):H_(b+2)};
    q.current_=[still](const gfx::Device&,uint64_t,uint64_t){return still;}; auto own=H_(25); q.ownerUses_=[own](gfx::BufferHandle x){return x==own;}; auto src=q.sources_[1];
    q.encode_=[tris,src](gfx::Device& v,gfx::ComputeHandle k,uint64_t,uint64_t,gfx::BufferHandle t,gfx::BufferHandle s,uint32_t f,uint32_t n){ if(!v.beginCompute(k))return false; v.setComputeBuffer(0,t);v.setComputeBuffer(1,src);v.setComputeBuffer(2,s); uint32_t u[2]={f,n}; v.setComputeUniforms(u,8); bool ok=v.dispatchChecked(tris); v.endCompute(); return ok; }; posed.push_back(q); }
  std::vector<GiGpuBvhTri> known; int n=d.some(30); for(int i=0;i<n;++i){ float x=d.number(9); bool bad=d.some(900)==0; GiGpuBvhTri t{}; t.a={x,0,1,0};t.b={x+1,.5f,0,0};t.c={x,1,0,0};t.albedo={bad?-1.f:.5f,.25f,.125f,0}; known.push_back(t); }
  size_t total=0; bool counted=giGpuCasterTriangleCount(known.size(),spans,groups,limit,total,posed); h.put(counted?int64_t(total):-1); h.put(giGpuMixedCasterSourcesCurrent(c,known,spans,groups,posed,scene,rev));
  std::optional<LumaGpuAlphaFixedTail> tail; if(d.some(2)==0&&counted&&total>0){ size_t told=d.some(20)==0&&total<4000?total+1:total; bool fits=d.some(30)!=0; std::vector<GiCpuAlphaTriangle> cov(fits?known.size():known.size()+1); tail=LumaGpuAlphaPacket::buildFixed(cov,{},std::max(told,cov.size())); }
  gfx::ComputeHandle k[4]; k[0].id=61;k[1].id=62;k[2].id=d.some(60)==0?0:63;k[3].id=d.some(60)==0?62:64; int wrong=d.some(50);
  GiGpuCasterCandidateBuffers b{wrong==0?H_(2):wrong==1?H_(9):wrong==2?H_(25):H_(26),wrong==3?H_(26):H_(27),wrong==4?H_(19):H_(28)}; GiGpuCasterCandidateReceipt q;
  if(encodeGiGpuMixedCasterCandidate(c,{k[0],k[1],k[2],k[3]},known,spans,groups,scene,rev,b,q,limit,posed,tail?&*tail:nullptr)){ h.put(q.triangles*1000ll+q.nodes);h.put(q.fence);out[2]++;out[3]+=spans.size();out[4]+=groups.size();out[5]+=posed.size(); } else h.put(5); }
int main(int,char** v){ int64_t sum[6]{}; uint64_t calls=0; for(int s=atoi(v[1]);s<atoi(v[2]);++s){ auto& a=*new Card,& b=*new Card; std::vector<int> ids; Dice z{s*31+7};
    for(auto* c:{&a,&b}){ Dice y=z; c->about.backend=gfx::Backend(s%2?3:0); ids.clear(); for(int i=0;i<29;++i){ gfx::BufferDesc q; q.type=gfx::BufferType::Storage; q.size=i==28?4:i>=26?4000000:y.some(150)==0?100:i<9?200000:60000; ids.push_back(int(c->createBuffer(q).id)); }
      c->unread=y.some(60)==0?uint32_t(ids[y.some(9)]):0; c->streams=y.some(30)!=0;c->copies=y.some(30)!=0;c->comp=y.some(60)!=0;c->shared=y.some(60)!=0;c->fails=s%3==0?15:0; if(y.some(90)==0)c->fence=0; if(y.some(90)==0)c->healthy=false; }
    int64_t x[6]{7},y[6]{7}; old(a,s,ids,x); gfx::DeviceDoor door(b); gi_trial_movers(door.door(),s,{ids.data(),29},{[](void* u,int32_t){++((Card*)u)->fence;},&b},{y,6});
    if(memcmp(x,y,sizeof x)||a.hash!=b.hash){ printf("movers %d DIFFERENT: ",s); for(int i=0;i<6;++i)printf("%lld/%lld ",(long long)x[i],(long long)y[i]); printf("calls %llu %llu\n",(unsigned long long)a.calls,(unsigned long long)b.calls); return 1; }
    for(int i=1;i<6;++i)sum[i]+=x[i]; calls+=a.calls; }
  printf("movers: same, draws %lld encoded %lld with spans %lld groups %lld bodies %lld calls %llu\n",(long long)sum[1],(long long)sum[2],(long long)sum[3],(long long)sum[4],(long long)sum[5],(unsigned long long)calls); }
