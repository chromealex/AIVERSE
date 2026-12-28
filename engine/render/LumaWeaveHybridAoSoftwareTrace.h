#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_trace.h"
#include "LumaWeaveHybridAoOwner.h"
#include "LumaWeaveHybridAoComputeBackend.h"
#include "LumaWeaveHybridSdfBvh.h"
#include "LumaWeaveHybridAoInstanceAbi.h"
#include "LumaWeaveHybridAoAlphaAbi.h"
#include "HybridAoReactiveHistory.h"
#include <algorithm>
#include <cmath>
namespace nemi::render::hybrid {
// Borrow an immutable existing SdfGpuBvhPacket (SdfBvhUpload or equivalent).
// Host certifies the exact current AO occluder set, two-sided opaque material
// semantics, tree topology/conservative bounds, coordinates and arithmetic
// error. Optional cutout and scalar thin-sheet transmission semantics are
// separately certified; no refractive/volumetric or omitted occluders.
// Scene token is the current view token; revision identifies this snapshot
// across frames. All borrowed buffers must survive the submission fence.
struct HybridAoSoftwareScene {
 HybridLightingBuffer nodes{},triangles{};
 uint32_t nodeCount{},triangleCount{},maxVisits{256};
 uint64_t sceneToken{},revision{};
 float origin[3]{};
 float boundsPadding{},distanceError{},barycentricGuard{1e-5f},parallelGuard{1e-6f};
 bool snapshotCertified{},opaqueTwoSided{},completeCoverage{},numericsCertified{};
 uint64_t submissionFence{}; // nonzero for a managed SDF BVH borrow
 uint32_t historySource{1}; // 1 external/shared upload, 2 CPU publication ring, 3 GPU build ring, 4 regional BLAS/TLAS, 5 instanced TLAS, 6 regional cutout, 7 instanced cutout, 8 regional transmission, 9 instanced transmission
 uint32_t rootIndex{}; // absolute root in the node arena; zero for flat BVH
 HybridLightingBuffer instances{};
 uint32_t instanceCount{}; // arena extent, zero for non-instanced scenes
 HybridLightingBuffer alphaTriangles{},alphaTexels{};
 uint32_t alphaTexelCount{};
 bool alphaCutoutCertified{},transmissionCertified{};
 float transmissionTolerance{0.02f};
 HybridAoReactiveGpuNodes reactiveNodes{}; // optional same-fence leaf proof; raw AO independent
 // Optional regional publication provenance, independent of arena serial.
 // Required by native-vs-software validation; legacy callers leave zero.
 uint64_t sourceId{},sourceGeometryRevision{};
 bool instanced()const{return historySource==5||historySource==7||historySource==9;}
 bool cutout()const{return historySource>=6&&historySource<=9;}
 bool transmission()const{return historySource==8||historySource==9;}
 uint64_t visitWork()const{return transmission()?kHybridAoTransmissionVisitWork:cutout()?kHybridAoAlphaVisitWork:instanced()?24:10;}
 bool matchesView(uint64_t token,uint64_t fence)const{
  return valid()&&sceneToken==token&&(!submissionFence||submissionFence==fence);
 }
 bool valid()const{
  if((historySource<1||historySource>9)||!snapshotCertified||!opaqueTwoSided||!completeCoverage||!numericsCertified||
   !sceneToken||!revision||!nodes.handle.valid()||!triangles.handle.valid()||nodes.handle.id==triangles.handle.id||
   !nodeCount||!triangleCount||rootIndex>=nodeCount||nodeCount>nodes.bytes/sizeof(SdfGpuNode)||triangleCount>triangles.bytes/sizeof(SdfGpuTriangle)||
   !maxVisits||maxVisits>65536)return false;
  if(transmission()!=transmissionCertified||(transmission()&&!(transmissionTolerance>=0&&transmissionTolerance<=1)))return false;
  if(instanced()){
   if(!submissionFence||!instanceCount||instanceCount>65536||!instances.handle.valid()||instanceCount>instances.bytes/sizeof(HybridAoGpuInstanceRecord)||
      instances.handle.id==nodes.handle.id||instances.handle.id==triangles.handle.id)return false;
  }else if(instanceCount||instances.handle.valid())return false;
  if(cutout()){
   if(!submissionFence||!alphaCutoutCertified||!alphaTriangles.handle.valid()||!alphaTexels.handle.valid()||
      !alphaTexelCount||alphaTexelCount>kHybridAoAlphaMaxTexels||triangleCount>4000000||
      alphaTriangles.bytes<uint64_t(triangleCount)*64||alphaTexels.bytes<uint64_t(alphaTexelCount)*4)return false;
   const gfx::BufferHandle a[]={nodes.handle,triangles.handle,instances.handle,alphaTriangles.handle,alphaTexels.handle};
   for(unsigned i=0;i<5;++i)if(a[i].valid())for(unsigned j=0;j<i;++j)if(a[i].id==a[j].id)return false;
  }else if(alphaCutoutCertified||alphaTexelCount||alphaTriangles.handle.valid()||alphaTexels.handle.valid())return false;
  for(float v:origin)if(!std::isfinite(v)||std::abs(v)>1e6f)return false;
  return boundsPadding>=0&&boundsPadding<=1e6f&&distanceError>=0&&distanceError<=1e6f&&
   barycentricGuard>=0&&barycentricGuard<=0.01f&&parallelGuard>0&&parallelGuard<=0.01f;
 }
};
struct alignas(16) HybridAoSoftwareTraceParams {
 uint32_t counts[4]; // rays, triangles, nodes, max visits
 float originPadding[4]; // BVH local origin xyz; conservative AABB padding
 float settings[4]; // absolute distance error, max interval width, barycentric guard, parallel guard
 uint32_t traversal[4]; // absolute root node, instance capacity, atlas texels, history source
 float transmissionSettings[4]; // visibility/throughput interval tolerance, reserved
};
static_assert(sizeof(HybridAoSoftwareTraceParams)==80);
inline gfx::ComputeHandle createHybridAoSoftwareTrace(gfx::Device& dev,bool instanced=false,bool alpha=false,bool transmission=false,bool nativePrefix=false){
 if((transmission&&!alpha)||(nativePrefix&&(!instanced||alpha||transmission||!dev.info().rayTracingHardware||
    (dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))))return {};
 if(!hybridAoComputeBackend(dev,4u+(instanced?1u:0u)+(nativePrefix?3u:alpha?2u:0u)))return {};
 using namespace compute::ao_trace;
 if(nativePrefix)return compute::createPipeline(dev,traceHint(),"LumaWeave native-assisted nearest AO");
 if(transmission)return instanced?compute::createPipeline(dev,traceCopiesThrough(),"LumaWeave instanced transmission BVH AO")
  :compute::createPipeline(dev,traceThrough(),"LumaWeave transmission BVH AO");
 if(alpha)return instanced?compute::createPipeline(dev,traceCopiesHoles(),"LumaWeave instanced cutout BVH AO")
  :compute::createPipeline(dev,traceHoles(),"LumaWeave cutout BVH AO");
 return instanced?compute::createPipeline(dev,traceCopies(),"LumaWeave instanced software BVH AO")
  :compute::createPipeline(dev,trace(),"LumaWeave software BVH AO");
}
inline bool dispatchHybridAoSoftwareTrace(gfx::Device& dev,gfx::ComputeHandle p,const HybridAoSoftwareScene& s,
 HybridLightingBuffer rays,HybridLightingBuffer output,uint32_t count,float error,float tolerance,uint64_t work,
 HybridLightingBuffer prefixRays={},HybridLightingBuffer prefixEvidence={},HybridLightingBuffer decisions={}){
 const bool nativePrefix=prefixRays.handle.valid()||prefixEvidence.handle.valid()||decisions.handle.valid()||
   prefixRays.bytes||prefixEvidence.bytes||decisions.bytes;
 if(nativePrefix&&(!prefixRays.handle.valid()||!prefixEvidence.handle.valid()||!decisions.handle.valid()||s.historySource!=5||
    !dev.info().rayTracingHardware||s.cutout()||s.transmission()))return false;
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!s.valid()||!count||
  (s.submissionFence&&(s.submissionFence!=dev.gpuSubmissionFence()||s.submissionFence<=dev.gpuCompletedFence()))||
  count>work/(s.visitWork()*s.maxVisits)||!(error>=s.distanceError&&error<=1e6f&&tolerance>=0&&tolerance<=1e6f))return false;
 HybridLightingBuffer b[]={s.triangles,s.nodes,rays,output,s.instances,
  nativePrefix?prefixRays:s.alphaTriangles,nativePrefix?prefixEvidence:s.alphaTexels,decisions};
 const unsigned bindings=nativePrefix?8u:s.cutout()?7u:s.instanced()?5u:4u;
 uint64_t required[]={uint64_t(s.triangleCount)*48,uint64_t(s.nodeCount)*48,uint64_t(count)*32,uint64_t(count)*32,
  uint64_t(s.instanceCount)*64,nativePrefix?uint64_t(count)*32:uint64_t(s.triangleCount)*64,
  nativePrefix?uint64_t(count)*32:uint64_t(s.alphaTexelCount)*4,uint64_t(count)*4};
 for(unsigned i=0;i<bindings;++i){
  if(i==4&&!s.instanced())continue;
  gfx::BufferInfo info{};
  if(!b[i].handle.valid()||b[i].bytes<required[i]||!dev.bufferInfo(b[i].handle,info)||info.logicalBytes<required[i])return false;
  for(unsigned j=0;j<i;++j)if(b[j].handle.valid()&&b[i].handle.id==b[j].handle.id)return false;
 }
 HybridAoSoftwareTraceParams u{{count,s.triangleCount,s.nodeCount,s.maxVisits},
  {s.origin[0],s.origin[1],s.origin[2],s.boundsPadding},{error,tolerance,s.barycentricGuard,s.parallelGuard},{s.rootIndex,s.instanceCount,s.alphaTexelCount,s.historySource},
  {s.transmissionTolerance,0,0,0}};
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 for(unsigned i=0,slot=0;i<bindings;++i)if(i!=4||s.instanced())dev.setComputeBuffer(int(slot++),b[i].handle);
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(count);
}
}
