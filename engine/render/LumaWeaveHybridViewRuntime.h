#pragma once
#include "LumaWeaveHybridAtlas.h"
#include "LumaWeaveHybridFusedDispatch.h"
#include "LumaWeaveTextureRetirement.h"
namespace nemi::render::hybrid {
struct HybridPipelines {
 gfx::ComputeHandle depth{},pack{},trace{},resolve{},streaming{};
 bool valid() const {return (streaming.valid()||(depth.valid()&&pack.valid()))&&trace.valid()&&resolve.valid();}
};
struct HybridViews; // engine/render/fledge/MixedScreen.cpp
// The pictures of one camera of a HybridCoordinator, for as long as that keeps them. engine/fledge/mixed_screen.fdg
class HybridViewRuntime {
 HybridViews* all_{};
 size_t at_{};
 friend struct HybridViews;
public:
 HybridViewRuntime()=default;
 HybridViewRuntime(const HybridViewRuntime&)=delete;
 HybridViewRuntime& operator=(const HybridViewRuntime&)=delete;
 uint64_t bytes() const;
 gfx::TextureHandle result(uint32_t mode) const; // what the last run found
 bool run(gfx::Device& dev,const HybridPipelines& p,gfx::TextureHandle depth,
          gfx::TextureHandle surface,gfx::TextureHandle scene,FusedUniforms u,uint32_t budget,uint32_t modes=7);
 // Fence must cover final consumer submission, not just trace dispatch.
 bool retire(LumaWeaveTextureRetirement& q,uint64_t fence);
 // Only for unsubmitted allocations or host-proven GPU completion.
 void releaseAfterCompletion(gfx::Device& dev);
};
}
