#pragma once
#include "LumaWeaveHybridAoGpuBuild.h"
#include "RtDeform.h"
#include "Model.h"
#include "Math3D.h"

namespace nemi::render::hybrid {
// The page resolver certifies the actual texture/filter/coverage policy.
// Match the ordinary model shader's UV transform and base/vertex alpha.
// Nonlinear/procedural coverage remains unsupported and must fail closed.
// engine/fledge/ao_sources.fdg
std::optional<HybridAoAlphaSource> makeHybridAoModelAlphaSource(
 const Material& m,const HybridAoAlphaPage& page,uint32_t texels,
 bool fractional=false,float drawOpacity=1.0f);
// Reuse the engine's triangle geometry descriptor without allocating BLAS.
// Caller supplies coverage/material certification; opaque alone does not
// prove two-sided material semantics or complete world coverage.
std::optional<HybridAoGpuIndexedSource> makeHybridAoGpuIndexedSource(
 gfx::Device& d,const gfx::AccelTriangleGeometry& geometry,const float (&world)[16],
 bool storageBindable,uint32_t firstValidVertex=0,const HybridAoAlphaSource& alpha={});

bool hybridAoStorageBindable(gfx::Device& d,gfx::BufferHandle h);

// STRATA/rigid adapter: use the stable full source model (e.g.
// ModelDraw::rayTracingModel), NEVER a camera-selected index cut or ICB list.
// Effective opaque two-sided material and transform must be certified by the
// caller. The source primitive must have an authoritative nondeforming span.
std::optional<HybridAoGpuIndexedSource> makeHybridAoGpuStableModelSource(
 gfx::Device& d,const Model& source,uint32_t meshIndex,uint32_t primitiveIndex,
 const mat4& world,bool storageBindable);

// Dispatch the existing RtDeform job before BVH gathering. No hardware RT
// scene is required (Metal or Vulkan/GLES storage-source variant). The index
// buffer must also be storage-bindable on Vulkan/GLES. world must match the
// pose space chosen by the job producer (e.g. model space for skinning).
// Distinct jobs whose output ranges overlap with different poses require
// distinct pose keys. Keep the owner and all source buffers/textures alive
// through the submission. Caller certifies that the job is the current pose.
std::optional<HybridAoGpuIndexedSource> encodeHybridAoDeformSource(
 gfx::Device& d,RtDeform& deform,uint64_t expectedFrame,uint32_t jobIndex,
 gfx::BufferHandle indices,uint64_t indexOffset,uint32_t indexCount,const mat4& world,
 bool indicesStorageBindable,const HybridAoAlphaSource& alpha={});
}
