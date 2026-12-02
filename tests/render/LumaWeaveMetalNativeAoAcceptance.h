// Physical GPU acceptance of the actual native opaque owner and the
// conservative assisted path. Synthetic geometry, no image-based guess.
#pragma once
#include "engine/render/LumaWeaveHybridAoNativeAssist.h"
#include "engine/render/LumaWeaveHybridAoNativeDiagnostic.h"
#include "engine/render/LumaWeaveHybridAoRegionalOwner.h"
#include <array>
#include <chrono>
#include <cmath>
#include <cstring>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <thread>
#include <vector>

namespace aiverse::tests {
inline void verifyMetalNativeAo(gfx::Device& d){
 using namespace render::hybrid;
 auto require=[&](bool ok,const char* why){if(!ok)throw std::runtime_error(std::string("Native AO acceptance: ")+why+"; "+d.lastError());};
 require(d.info().backend==gfx::Backend::Metal&&d.info().rayTracingHardware&&d.supportsOffscreenFrames(),"physical Metal hardware");
 std::vector<gfx::ComputeHandle> pipelines;
 auto pipeline=[&](gfx::ComputeHandle p){require(p.valid(),"production pipeline compile");pipelines.push_back(p);return p;};
 const auto pack=pipeline(createHybridAoNativeOpaquePack(d));
 const auto reduce=pipeline(createHybridAoNativeValidityReduce(d));
 const auto query=pipeline(createHybridAoNativeOpaqueQuery(d));
 pipeline(createHybridAoNativeOpaqueCompare(d));
 pipeline(createHybridAoNativeDiagnosticReduce(d));
 pipeline(createHybridAoNativePrefix(d));
 pipeline(createHybridAoNativeAssistReduce(d));
 pipeline(createHybridAoSoftwareTrace(d,true,false,false,true));
 std::cout<<"[hybrid-ao-native-metal-pipeline] "<<pipelines.size()<<"/8 compiled\n";
 const auto gather=pipeline(createHybridAoGpuBuild(d,true));
 const auto softwareTrace=pipeline(createHybridAoSoftwareTrace(d,true,false,false));
 std::vector<gfx::BufferHandle> owned;
 auto buffer=[&](size_t size,const void* bytes=nullptr){
  gfx::BufferDesc b{};b.type=gfx::BufferType::Storage;b.usage=gfx::Usage::Immutable;b.data=bytes;b.size=size;
  b.label="Native AO acceptance";auto h=d.createBuffer(b);require(h.valid(),"buffer allocation");owned.push_back(h);return HybridLightingBuffer{h,size};
 };
 const float vertices[]={-2,-2,1,2,-2,1,0,2,1};
 const uint32_t indices[]={0,1,2},malformed[]={0,1,99};
 const auto vb=buffer(sizeof vertices,vertices),ib=buffer(sizeof indices,indices),badIb=buffer(sizeof malformed,malformed);
 // Two instances of one triangle, at z=1 and z=3. Repeat six classes to
 // force a multi-level histogram; no random camera or unknown test image.
 struct alignas(16) Ray{float originMax[4],directionEpsilon[4];};
 static_assert(sizeof(Ray)==32);
 constexpr uint32_t N=132,perClass=N/6;
 const std::array<Ray,6> cases={{
  {{0,0,0,4},{0,0,1,.001f}},  // nearest hit at 1
  {{0,0,4,4},{0,0,-1,.001f}}, // back face, translated instance, nearest 1
  {{4,0,0,4},{0,0,1,.001f}},  // clear miss
  {{0,2,0,4},{0,0,1,.001f}},  // triangle edge, unknown software
  {{0,0,0,1},{0,0,1,.001f}},  // segment endpoint, unknown software
  {{0,0,0,0},{0,0,0,0}}       // invalid receiver
 }};
 std::array<Ray,N> rays{};for(uint32_t i=0;i<N;++i)rays[i]=cases[i%6];
 const auto rayBuffer=buffer(sizeof rays,rays.data());
 const auto reference=buffer(N*sizeof(HybridAoEvidence)),assisted=buffer(N*sizeof(HybridAoEvidence));
 const auto invalidHits=buffer(N*sizeof(HybridNativeHit));
 struct Frame{
  gfx::Device& d;bool active{};
  explicit Frame(gfx::Device& v):d(v),active(d.beginOffscreenFrame()){}
  ~Frame(){if(active)d.endFrame();}
  void end(){if(active){d.endFrame();active=false;}}
 };
 struct Read{bool ready{};std::vector<uint8_t> data;};
 auto read=[&](HybridLightingBuffer b,size_t bytes){
  auto r=std::make_shared<Read>();require(d.readBufferAsync(b.handle,bytes,[r](std::vector<uint8_t> data){
   r->data=std::move(data);r->ready=true;}),"GPU asynchronous readback");return r;
 };
 auto snapshot=[&](uint64_t token,uint64_t source,HybridLightingBuffer index){
  HybridAoGpuGeometrySnapshot v{};v.sourceId=source;v.submissionFence=d.gpuSubmissionFence();
  v.nativeOpaqueCandidate=true;v.arenaTriangles=8;v.arenaNodes=32;v.arenaInstances=8;
  v.certificate.sceneToken=token;v.staticSceneRevision=v.certificate.geometryRevision=1;
  v.certificate.snapshotCertified=v.certificate.opaqueTwoSided=v.certificate.completeCoverage=v.certificate.numericsCertified=true;
  v.certificate.boundsPadding=.005f;v.certificate.distanceError=.005f;v.certificate.maxVisits=128;
  HybridAoGpuIndexedSource src{};src.vertices=vb;src.indices=index;src.vertexStrideWords=3;
  src.vertexCount=src.indexCount=3;src.storageBindable=true;src.submissionFence=v.submissionFence;
  HybridAoGpuChunk c{};c.id=1;c.geometryRevision=c.topologyRevision=1;c.triangleCount=1;c.sources={src};v.chunks={c};
  HybridAoGpuInstance a{};a.id=1;a.geometryId=1;auto b=a;b.id=2;b.world[14]=2;v.instances={a,b};return v;
 };
 HybridAoRegionalOwner swOwner;HybridAoNativeOpaqueOwner nativeOwner;
 HybridAoNativeDiagnosticOwner diagnostic;HybridAoNativeAssistOwner assist;
 constexpr uint64_t geometryBudget=128ull*1024*1024,work=4000000;
 constexpr float error=.005f,tolerance=.02f;
 Frame f(d);require(f.active,"begin hardware frame");
 auto v=snapshot(1,101,ib);const auto fence=v.submissionFence;require(fence!=0,"current fence");
 auto sw=swOwner.publish(d,v,1,geometryBudget,work);
 auto native=nativeOwner.publish(d,v,1,geometryBudget,work);
 require(bool(sw)&&bool(native)&&nativeOwner.stats().blas==1&&nativeOwner.stats().instances==2,"same snapshot: one BLAS, two instances");
 require(!dispatchHybridAoNativeOpaqueQuery(d,query,*native,101,2,rayBuffer,invalidHits,N,N),"wrong view refusal");
 require(dispatchHybridAoSoftwareTrace(d,softwareTrace,*sw,rayBuffer,reference,N,error,tolerance,work),"independent full software");
 require(diagnostic.submit(d,*native,*sw,1,rayBuffer,reference,N,error,tolerance,geometryBudget,work),"native concordance dispatch");
 bool submitted=false;
 require(assist.run(d,*native,*sw,1,rayBuffer,assisted,N,error,tolerance,geometryBudget,work,&submitted)&&submitted,
         "native assisted dispatch and counters");
 require(!diagnostic.latest(101).valid&&!assist.latest(101,1).valid,"no completion before GPU fence");
 auto refRead=read(reference,reference.bytes),assistRead=read(assisted,assisted.bytes),validRead=read(native->globalValidity,4);
 auto invalid=snapshot(2,102,badIb);
 // Malformed raw indices must NEVER reach AS input. Inspect staging and
 // reduction separately, then query using the invalid publication if the
 // backend accepts degenerate sanitized triangles, otherwise refuse.
 auto invalidPlan=makeHybridAoNativeOpaquePlan(d,invalid,2,geometryBudget,work);
 require(bool(invalidPlan),"malformed contents not falsely CPU-certified");
 const auto l=hybridAoNativeValidityLayout(invalidPlan->triangles);
 HybridAoNativeOpaqueStage stage{buffer(48),buffer(12),buffer(4)};
 HybridAoNativeValidityBuffers scratch{};
 if(l.aWords)scratch.a=buffer(4ull*l.aWords);
 if(l.bWords)scratch.b=buffer(4ull*l.bWords);
 scratch.global=buffer(4);
 require(encodeHybridAoNativeOpaqueStage(d,gather,pack,*invalidPlan,stage)&&
         encodeHybridAoNativeValidityReduce(d,reduce,stage.validity,scratch,1,l.work),"invalid index safe staging");
 auto badRead=read(scratch.global,4),indexRead=read(stage.indices,12),positionRead=read(stage.positions,48);
 auto invalidNative=nativeOwner.publish(d,invalid,2,geometryBudget,work);
 std::shared_ptr<Read> invalidQuery;
 if(invalidNative){
  require(dispatchHybridAoNativeOpaqueQuery(d,query,*invalidNative,102,2,rayBuffer,invalidHits,N,N),"invalid scene guarded query");
  invalidQuery=read(invalidHits,invalidHits.bytes);
 }
 f.end();
 require(d.waitForSubmittedGpuWork()&&d.gpuHealthy()&&d.gpuCompletedFence()>=fence,"first fence complete");
 for(unsigned i=0;i<120;++i){
  diagnostic.collect(d.gpuCompletedFence());assist.collect(d.gpuCompletedFence());
  if(refRead->ready&&assistRead->ready&&validRead->ready&&badRead->ready&&indexRead->ready&&positionRead->ready&&
     (!invalidQuery||invalidQuery->ready)&&diagnostic.latest(101).valid&&assist.latest(101,1).valid)break;
  Frame pump(d);require(pump.active,"readback delivery frame");pump.end();
  std::this_thread::sleep_for(std::chrono::milliseconds(1));
 }
 auto word=[&](const std::shared_ptr<Read>& r,size_t size){
  require(r&&r->ready&&r->data.size()==size,"exact readback extent");uint32_t n{};std::memcpy(&n,r->data.data(),4);return n;
 };
 require(word(validRead,4)==1&&word(badRead,4)==0,"global validity distinguishes malformed index");
 require(word(indexRead,12)==0,"sanitized index start");
 uint32_t safeIndices[3]{};std::memcpy(safeIndices,indexRead->data.data(),sizeof safeIndices);
 require(safeIndices[1]==1&&safeIndices[2]==2,"local generated indices only");
 require(word(positionRead,48)==0,"invalid staged triangle is zeroed");
 for(auto b:positionRead->data)require(b==0,"all invalid staged positions finite zero");
 if(invalidQuery){
  require(invalidQuery->ready&&invalidQuery->data.size()==invalidHits.bytes,"invalid query extent");
  for(auto b:invalidQuery->data)require(b==0,"invalid geometry emits only unknown candidates");
 }
 require(refRead->ready&&assistRead->ready&&refRead->data.size()==reference.bytes&&assistRead->data.size()==assisted.bytes,"evidence readback");
 for(uint32_t i=0;i<N;++i){
  HybridAoEvidence a{},b{};
  std::memcpy(&a,refRead->data.data()+i*sizeof a,sizeof a);
  std::memcpy(&b,assistRead->data.data()+i*sizeof b,sizeof b);
  const auto k=i%6;
  if(k<2)require(a.validity[0]==1&&a.validity[1]==1&&a.validity[2]==1&&std::abs(a.distance[0]-1.f)<=.01f,"known nearest hit");
  else if(k==2)require(a.validity[0]==1&&a.validity[1]==0,"known full miss");
  else require(a.validity[0]==0,"edge, endpoint or invalid input remains unknown");
  require(std::equal(std::begin(a.validity),std::end(a.validity),std::begin(b.validity))&&
          std::abs(a.distance[0]-b.distance[0])<=.01f,"assisted evidence parity on controlled rays");
 }
 const auto c=diagnostic.latest(101);const auto a=assist.latest(101,1);
 require(c.valid&&c.geometryValid&&c.fence==fence&&c.rays==N&&c.agreedHits==2*perClass&&
         c.agreedMisses==perClass&&c.conflicts==0&&c.unknown==3*perClass,"exact concordance histogram");
 require(a.valid&&a.fence==fence&&a.rays==N&&a.invalid==perClass&&a.accepted==2*perClass&&
         a.noPrefixFallback==3*perClass&&a.prefixFallback==0,"actual assist decision histogram");
 require(!diagnostic.latest(102).valid&&!assist.latest(101,2).valid,"diagnostic source/revision isolation");
 // A subsequent submission may reuse immutable geometry, but never borrow
 // the old publication token/fence as a current scene.
 Frame next(d);require(next.active,"next view");
 auto v2=snapshot(3,101,ib);
 require(!dispatchHybridAoNativeOpaqueQuery(d,query,*native,101,1,rayBuffer,invalidHits,N,N),"stale fence refused");
 auto reused=nativeOwner.publish(d,v2,3,geometryBudget,work);
 require(bool(reused)&&reused->tlas==native->tlas&&nativeOwner.stats().reused,"exact static native reuse");
 next.end();
 require(d.waitForSubmittedGpuWork()&&d.gpuHealthy(),"final fence complete");
 const auto completed=d.gpuCompletedFence();
 require(nativeOwner.canShutdown(completed)&&swOwner.canShutdown(completed)&&
         assist.canShutdown(completed)&&diagnostic.canShutdown(completed),"safe retirement after completion");
 assist.shutdownAfterGpuIdle();diagnostic.shutdownAfterGpuIdle();nativeOwner.shutdownAfterGpuIdle();swOwner.shutdownAfterGpuIdle();
 for(auto p:pipelines)d.destroyCompute(p);for(auto h:owned)d.destroyBuffer(h);
 std::cout<<"[hybrid-ao-native-metal] shared geometry, evidence, counters, stale fence, invalid indices PASS\n";
}
}
