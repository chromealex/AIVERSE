#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_tree.h"
#include "LumaWeaveHybridAoSoftwarePublication.h"
#include "LumaWeaveHybridAoAlphaAbi.h"
#include "HybridAoReceiverRegion.h"
#include "HybridAoReactiveHistory.h"
#include <array>
#include <span>
#include <cstring>

namespace nemi::render::hybrid {
// GPU source contract: float32 XYZ, uint32 indices, affine column-major world.
// Vulkan/GLES inputs MUST be storage-bindable; Metal can also use vertex/index
// buffers. All producer writes must be encoded before gather, and resources
// must remain valid through the current submission. Never use a camera cut
// or an indirect command count as a certificate of full world coverage.
struct HybridAoGpuIndexedSource {
 HybridLightingBuffer vertices{},indices{};
 uint32_t vertexOffsetWords{},vertexStrideWords{15},vertexCount{};
 uint32_t firstIndex{},indexCount{};
 uint32_t firstValidVertex{}; // reject indices outside the evaluated pose span
 float world[16]{1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
 uint64_t submissionFence{};
 bool storageBindable{}; // required on Vulkan/GLES, attested by producer
 HybridAoAlphaSource alpha{}; // only regional cutout publication may consume it
 bool valid(gfx::Device& d,uint64_t fence)const{
  if(!vertices.handle.valid()||!indices.handle.valid()||vertices.handle.id==indices.handle.id||
   submissionFence!=fence||!fence||!vertexCount||firstValidVertex>=vertexCount||vertexStrideWords<3||
   !indexCount||indexCount%3||((d.info().backend==gfx::Backend::Vulkan||d.info().backend==gfx::Backend::GLES3)&&!storageBindable))return false;
  if(!alpha.valid(kHybridAoAlphaMaxTexels,vertexStrideWords))return false;
  uint32_t tail=3;
  if(alpha.enabled){
   tail=std::max(tail,alpha.uvWord+2);
   if(alpha.vertexAlphaWord!=UINT32_MAX)tail=std::max(tail,alpha.vertexAlphaWord+1);
  }
  const uint64_t v=uint64_t(vertexOffsetWords)+uint64_t(vertexCount-1)*vertexStrideWords+tail;
  const uint64_t i=uint64_t(firstIndex)+indexCount;
  if(v>UINT32_MAX||i>UINT32_MAX||v*4>vertices.bytes||i*4>indices.bytes)return false;
  for(float x:world)if(!std::isfinite(x))return false;
  if(world[3]!=0||world[7]!=0||world[11]!=0||world[15]!=1)return false;
  gfx::BufferInfo vb{},ib{};
  return d.bufferInfo(vertices.handle,vb)&&d.bufferInfo(indices.handle,ib)&&
   v*4<=vb.logicalBytes&&i*4<=ib.logicalBytes&&
   (d.info().backend!=gfx::Backend::GLES3||(vb.computeStorageBindable&&ib.computeStorageBindable));
 }
};
enum class HybridAoGpuOrdering : uint8_t { SourceOrder, Morton };
// A regional producer enumerates the complete admitted AO region, not only
// visible draws or dirty chunks. Empty sources request an exact cached BLAS.
struct HybridAoGpuChunk {
 uint64_t id{},geometryRevision{},spatialKey{};
 uint32_t triangleCount{};
 std::vector<HybridAoGpuIndexedSource> sources;
 // A nonzero stable topology revision certifies source order, index mapping
 // and triangle identity across geometry revisions, enabling Morton refit.
 uint64_t topologyRevision{};
};
// Instanced regional mode: chunks describe UNIQUE object-local geometry.
// Each instance references a chunk ID in the current snapshot.
struct HybridAoGpuInstance {
 uint64_t id{},geometryId{},spatialKey{};
 std::array<float,16> world{1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
 bool operator==(const HybridAoGpuInstance&)const=default;
};
// Advisory quality feedback. No extra GPU work/readback unless enabled.
// Hard topology and maxRefits rules remain in force without feedback.
struct HybridAoGpuQualityPolicy {
 bool enabled{};
 uint32_t maxProbes{32},minRefits{2};
 float costGrowth{1.35f},overlapGrowth{0.20f};
 bool valid()const{
  return !enabled||(maxProbes>0&&maxProbes<=32&&minRefits>0&&minRefits<=65536&&
    std::isfinite(costGrowth)&&costGrowth>=1.05f&&costGrowth<=2.0f&&
    std::isfinite(overlapGrowth)&&overlapGrowth>=0.05f&&overlapGrowth<=1.0f);
 }
};
struct HybridAoGpuGeometrySnapshot {
 std::vector<HybridAoGpuIndexedSource> sources;
 uint64_t sourceId{},submissionFence{};
 float origin[3]{};
 HybridAoSoftwareCertificate certificate{}; // uploadVersion must be zero
 // SourceOrder preserves the original low-memory path. Morton mode retains
 // the source-ordinal permutation for refits. A nonzero topologyRevision
 // certifies stable source ordering, index mapping and triangle identity.
 HybridAoGpuOrdering ordering{HybridAoGpuOrdering::SourceOrder};
 uint64_t topologyRevision{};
 uint32_t maxRefits{8}; // 0 = rebuild every geometry revision
 // Regional mode is mutually exclusive with flat sources. Stable capacities
 // bound the persistent arenas (including all in-flight versions and TLAS).
 std::vector<HybridAoGpuChunk> chunks;
 uint32_t arenaTriangles{},arenaNodes{};
 std::vector<HybridAoGpuInstance> instances;
 uint32_t arenaInstances{}; // fixed record capacity including in-flight generations
 HybridAoGpuQualityPolicy quality{}; // regional Morton only; advisory, bounded
 std::shared_ptr<const HybridAoAlphaAtlas> alphaAtlas; // immutable region-wide layout/content
 // Nonzero only for the automatic renderer's exact rigid opaque source
 // proof. Not a certificate for raw geometry or independent native RT.
 uint64_t staticSceneRevision{};
 HybridAoReceiverRegion receiverRegion{};
 HybridAoReactiveHistory reactiveHistory{};
 std::array<uint64_t,kHybridAoReactivePoseSources> reactivePoseInstances{};
 // Optional exact rigid presentation candidate, not an encoded native TLAS.
 bool nativeOpaqueCandidate{};
};
// A complete balanced binary heap, 1..8 triangles per leaf. No spatial
// sorting in this baseline; feed spatially ordered source ranges for quality.
// All offsets and levels derived on CPU; vertices and bounds never read back.
struct HybridAoGpuTreeLayout {
 uint32_t triangles{},leaves{},nodes{};
 uint64_t bytes{},work{};
 bool valid()const{return triangles&&leaves&&nodes;}
};
inline HybridAoGpuTreeLayout hybridAoGpuTreeLayout(uint32_t triangles){
 if(!triangles||triangles>UINT32_MAX/2)return {};
 uint32_t leaves=1;const uint32_t minimum=(triangles+7)/8;
 while(leaves<minimum)leaves*=2;
 const uint32_t nodes=2*leaves-1;
 // Gather + leaf scan + internal union. Logical operations, not GPU cycles.
 return {triangles,leaves,nodes,uint64_t(triangles)*48+uint64_t(nodes)*48,
  uint64_t(triangles)*2+nodes};
}
struct alignas(16) HybridAoGpuGatherParams {
 uint32_t ranges[4]; // vertex offset/stride/count, index offset
 uint32_t counts[4]; // triangle count, output offset, total triangles, first valid vertex
 float rows[3][4];   // affine transform rows
 float origin[4];
};
static_assert(sizeof(HybridAoGpuGatherParams)==96);
// Zero for triangles without cutouts.
struct alignas(16) HybridAoGpuAlphaGatherParams {
 HybridAoGpuGatherParams geometry{};
 uint32_t alphaRange[4]{},alphaFlags[4]{};
 float uvRow0[4]{},uvRow1[4]{},alphaControl[4]{};
};
static_assert(sizeof(HybridAoGpuAlphaGatherParams)==176);
struct alignas(16) HybridAoGpuBuildParams {
 uint32_t counts[4]; // triangles, leaves, first local node, dispatch count
 uint32_t offsets[4]; // triangle base, node base, reserved, reserved
};
static_assert(sizeof(HybridAoGpuBuildParams)==32);

inline gfx::ComputeHandle createHybridAoGpuBuild(gfx::Device& d,bool gather){
 return gather?compute::createPipeline(d,compute::ao_tree::gather(),"Hybrid AO GPU triangle gather")
  :compute::createPipeline(d,compute::ao_tree::boxes(),"Hybrid AO GPU BVH level");
}
// Both gather shaders declare slots 0 and 1 readonly. Vulkan requires
// explicit admission for dedicated draw geometry. Never retry a rejected
// read through the ordinary writable storage path.
inline bool bindHybridAoGpuGatherInputs(gfx::Device& d,const HybridAoGpuIndexedSource& src){
 if(d.info().backend==gfx::Backend::Vulkan)
  return d.bindComputeGeometryRead(0,src.vertices.handle)&&d.bindComputeGeometryRead(1,src.indices.handle);
 d.setComputeBuffer(0,src.vertices.handle);d.setComputeBuffer(1,src.indices.handle);
 return true;
}
inline bool encodeHybridAoGpuGather(gfx::Device& d,gfx::ComputeHandle p,
 const HybridAoGpuIndexedSource& src,const float (&origin)[3],
 HybridLightingBuffer triangles,uint32_t offset,uint32_t total){
 if(src.alpha.enabled||!p.valid()||!src.valid(d,d.gpuSubmissionFence())||!triangles.handle.valid()||
   triangles.handle.id==src.vertices.handle.id||triangles.handle.id==src.indices.handle.id||
   uint64_t(total)*48>triangles.bytes||offset>total||src.indexCount/3>total-offset)return false;
 HybridAoGpuAlphaGatherParams all{};auto& u=all.geometry;u={{src.vertexOffsetWords,src.vertexStrideWords,src.vertexCount,src.firstIndex},
  {src.indexCount/3,offset,total,src.firstValidVertex},{},{origin[0],origin[1],origin[2],0}};
 for(unsigned row=0;row<3;++row)for(unsigned col=0;col<4;++col)u.rows[row][col]=src.world[col*4+row];
 if(!d.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 if(!bindHybridAoGpuGatherInputs(d,src))return false;
 d.setComputeBuffer(2,triangles.handle);d.setComputeUniforms(&all,sizeof all);
 return d.dispatchChecked(src.indexCount/3);
}
inline bool encodeHybridAoGpuLevels(gfx::Device& d,gfx::ComputeHandle p,
 HybridLightingBuffer triangles,HybridLightingBuffer nodes,const HybridAoGpuTreeLayout& tree,
 uint32_t triangleBase=0,uint32_t nodeBase=0){
 if(!p.valid()||!tree.valid()||!triangles.handle.valid()||!nodes.handle.valid()||
  triangles.handle.id==nodes.handle.id||uint64_t(triangleBase)+tree.triangles>UINT32_MAX||
  uint64_t(nodeBase)+tree.nodes>UINT32_MAX||triangles.bytes<(uint64_t(triangleBase)+tree.triangles)*48||
  nodes.bytes<(uint64_t(nodeBase)+tree.nodes)*48)return false;
 gfx::BufferInfo tb{},nb{};
 if(!d.bufferInfo(triangles.handle,tb)||!d.bufferInfo(nodes.handle,nb)||
  tb.logicalBytes<(uint64_t(triangleBase)+tree.triangles)*48||
  nb.logicalBytes<(uint64_t(nodeBase)+tree.nodes)*48)return false;
 // Separate compute encoders/dispatch barriers per level, bottom to root.
 for(uint32_t n=tree.leaves;n;n/=2){
  HybridAoGpuBuildParams u{{tree.triangles,tree.leaves,n-1,n},{triangleBase,nodeBase,0,0}};
  if(!d.beginCompute(p))return false;
  struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
  d.setComputeBuffer(0,triangles.handle);d.setComputeBuffer(1,nodes.handle);
  d.setComputeUniforms(&u,sizeof u);if(!d.dispatchChecked(n))return false;
 }
 return true;
}
}
