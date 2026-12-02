#pragma once
#include "LumaWeaveHybridCoordinator.h"
namespace aiverse::render::hybrid {
struct CompositeInputs {
 gfx::TextureHandle scene{},material{},specularWeight{},environment{},selectedDirect{},neutral{};
 gfx::TextureHandle depth{},surface{};
 bool indirectDisjoint{},directLobeExact{},environmentLobeExact{};
};
struct CompositeResult { bool encoded{};uint32_t modes{}; };
inline CompositeResult compositeView(gfx::Device& dev,const HybridCoordinator& coordinator,
 const HybridViewRuntime& view,const CompositeInputs& in,gfx::TextureHandle output,
 uint32_t w,uint32_t h,uint32_t requested){
 uint32_t modes=requested&7u;
 if(!in.environmentLobeExact||!in.specularWeight.valid()||!in.environment.valid()||!view.result(0).valid())modes&=~1u;
 if(!in.indirectDisjoint||!in.material.valid()||!view.result(1).valid())modes&=~2u;
 if(!in.directLobeExact||!in.selectedDirect.valid()||!view.result(2).valid())modes&=~4u;
 if(!modes||!in.scene.valid()||!in.neutral.valid())return {};
 gfx::TextureHandle inputs[8]={
 in.scene,(modes&2u)?in.material:in.neutral,
 (modes&1u)?view.result(0):in.neutral,
 (modes&2u)?view.result(1):in.neutral,
 (modes&4u)?view.result(2):in.neutral,
 (modes&1u)?in.specularWeight:in.neutral,
 (modes&1u)?in.environment:in.neutral,
 (modes&4u)?in.selectedDirect:in.neutral};
 // Material is read unconditionally by current shader, so require a
 // full-resolution neutral texture when indirect is disabled.
 if(!dispatchComposite(dev,coordinator.compositePipeline(),inputs,output,w,h,modes,in.depth,in.surface,coordinator.extendedComposite()))return {};
 return {true,modes};
}
}
