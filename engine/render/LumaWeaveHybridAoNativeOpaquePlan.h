#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_hardware.h"
#include "LumaWeaveHybridAoGpuBuild.h"
#include "LumaWeaveHybridAoNativeOpaqueValidity.h"
#include <optional>
#include <vector>

namespace nemi::render::hybrid {
// Native AO must use the same presentation-domain sources as software,
// not the reflection scene (which may select, defer or add instances).
// The first native domain is exact rigid, opaque, whole presentation.
// Plan data is borrowed for this submission only. It is not a GPU proof.
struct HybridAoNativeOpaqueChunk {
 uint64_t id{},revision{};
 uint32_t firstTriangle{},triangleCount{};
 HybridAoGpuIndexedSource source{};
};
struct HybridAoNativeOpaqueInstance {
 uint32_t chunk{};
 gfx::AccelInstance instance{}; // BLAS handle supplied by the future owner
};
struct HybridAoNativeOpaquePlan {
 uint64_t sourceId{},sceneToken{},submissionFence{},stagingBytes{},stagingWork{},staticSceneRevision{},geometryRevision{};
 uint32_t triangles{};
 std::vector<HybridAoNativeOpaqueChunk> chunks;
 std::vector<HybridAoNativeOpaqueInstance> instances;
};
// engine/fledge/ao_hardware.fdg
std::optional<HybridAoNativeOpaquePlan> makeHybridAoNativeOpaquePlan(
 gfx::Device& d,const HybridAoGpuGeometrySnapshot& v,uint64_t token,
 uint64_t stagingBudget,uint64_t workBudget);
// Hardware builders must not consume unvalidated source index values.
// Use the existing exact opaque GPU gather (invalid triangles are zeroed),
// then generate indices local to each staged chunk and a validity word for
// EVERY triangle. Invalid staged triangles are degenerate finite points.
// A future native evidence kernel MUST reject the whole domain if any
// validity word is zero; an acceleration structure alone cannot prove this.
inline gfx::ComputeHandle createHybridAoNativeOpaquePack(gfx::Device& d){
 if(!d.info().rayTracingHardware||!hybridAoComputeBackend(d,3))return {};
 return compute::createPipeline(d,compute::ao_hardware::indexTriangles(),"Hybrid AO native safe index staging");
}
struct HybridAoNativeOpaqueStage {
 HybridLightingBuffer positions{},indices{},validity{};
};
bool encodeHybridAoNativeOpaqueStage(gfx::Device& d,gfx::ComputeHandle gather,
 gfx::ComputeHandle pack,const HybridAoNativeOpaquePlan& p,const HybridAoNativeOpaqueStage& stage);
}
