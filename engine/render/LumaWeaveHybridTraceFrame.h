#pragma once
#include "LumaWeaveHybridBackendPolicy.h"
#include "LumaWeaveHybridEvidenceFusion.h"
#include "LumaWeaveHybridMaterialQuery.h"
#include <functional>
namespace nemi::render::hybrid {
struct HybridTraceFrameBuffers {
 HybridLightingBuffer rays,nativeHits,evidence,fused;
};
struct HybridTraceFrameBudget {
 uint64_t screen{},native{},software{},packing{},fusion{};
};
enum class HybridTraceFrameResult {Unavailable,Encoded,Failed};
using HybridTraceStep=std::function<bool(const HybridTraceFrameBuffers&,uint32_t,uint64_t)>;
using HybridTracePack=std::function<bool(const HybridTraceFrameBuffers&,uint32_t,bool screen,bool native,bool software,uint64_t)>;
using HybridOrder=std::function<bool()>; // between two kernels: may the next one be encoded?
HybridTraceFrameResult encodeHybridTraceFrame(gfx::Device& dev,const HybridBackendRequest& request,
 const HybridBackendResources& resources,const RtFrameResources& scene,
 gfx::ComputeHandle native,gfx::ComputeHandle fusion,const HybridTraceFrameBuffers& b,
 uint32_t count,const HybridTraceFrameBudget& limits,uint64_t total,
 const HybridTraceStep& screen,const HybridTraceStep& software,const HybridTracePack& pack,const HybridOrder& order);   // engine/fledge/mixed_rays.fdg
// Callbacks own auxiliary buffers and certify matching rays/snapshot/materials.
// Pack writes all four evidence records per ray, zeroing inactive sources.
// On failure discard partial output; caller may run downstream fallback.
// Budget is logical work, not GPU time or a hardware traversal bound.
}
