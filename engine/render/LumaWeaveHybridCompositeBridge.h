#pragma once
#include "LumaWeaveHybridCoordinator.h"
namespace nemi::render::hybrid {
struct CompositeInputs {
 gfx::TextureHandle scene{},material{},specularWeight{},environment{},selectedDirect{},neutral{};
 gfx::TextureHandle depth{},surface{};
 bool indirectDisjoint{},directLobeExact{},environmentLobeExact{};
};
struct CompositeResult { bool encoded{};uint32_t modes{}; };
// Puts what the view has found over the light of the scene. Only kinds whose place in it the inputs know.
CompositeResult compositeView(gfx::Device& dev,const HybridCoordinator& coordinator,
 const HybridViewRuntime& view,const CompositeInputs& in,gfx::TextureHandle output,
 uint32_t w,uint32_t h,uint32_t requested);
}
