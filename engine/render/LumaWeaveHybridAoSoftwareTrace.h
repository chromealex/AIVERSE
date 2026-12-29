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
bool dispatchHybridAoSoftwareTrace(gfx::Device& dev,gfx::ComputeHandle p,const HybridAoSoftwareScene& s,
 HybridLightingBuffer rays,HybridLightingBuffer output,uint32_t count,float error,float tolerance,uint64_t work,
 HybridLightingBuffer prefixRays={},HybridLightingBuffer prefixEvidence={},HybridLightingBuffer decisions={});
}
