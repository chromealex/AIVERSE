#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_tree.h"
#include "LumaWeaveHybridAoSoftwarePublication.h"
#include "LumaWeaveHybridAoAlphaAbi.h"
#include "HybridAoReceiverRegion.h"
#include "HybridAoReactiveHistory.h"
#include <array>
#include <span>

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
 // engine/fledge/ao_build.fdg
 bool valid(gfx::Device& d,uint64_t fence)const;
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
 bool valid()const;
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
HybridAoGpuTreeLayout hybridAoGpuTreeLayout(uint32_t triangles);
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
// Gathers the triangles of a source to `triangles` from place `offset` on. Both gather kernels only read slots 0 and 1: on Vulkan the
// device has to allow that for geometry, and a refused read is not tried again another way.
bool encodeHybridAoGpuGather(gfx::Device& d,gfx::ComputeHandle p,const HybridAoGpuIndexedSource& src,const float (&origin)[3],
 HybridLightingBuffer triangles,uint32_t offset,uint32_t total);
}
