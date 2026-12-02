#pragma once
#include "Model.h"
#include "LumaWeaveHybridAoAlphaRegistry.h"

namespace aiverse::render::hybrid {
// Resolve the exact live Image texture lease, not a decoded cache key or
// a coarse virtual colour fallback. The registry itself is RHI-independent.
class HybridAoAutoAlphaAtlas : public HybridAoAlphaRegistry {
public:
 std::optional<HybridAoAlphaPage> resolve(gfx::Device& d,const Model& model,const Material& material){
  if(!active())return std::nullopt;
  if(material.baseTex==-1)return whitePage();
  const auto* img=resolveMaterialImage(model,material,&Material::baseTex);
  if(!img||runtimeGraphImage(*img)||img->gpuCompressed||img->importedLinearRadiance||
     !img->tex.valid()||!img->rayAlphaCoverage)return std::nullopt;
  const bool vt=img->virtualFallbackMaxDimension>0;
  if(vt&&(!img->virtualFallbackPreserveAlpha||!img->virtualAlphaMask.valid()))return std::nullopt;
  const auto texture=vt?img->virtualAlphaMask:img->tex;
  const auto& src=img->rayAlphaCoverage;
  gfx::TextureInfo info{};
  if(texture!=img->rayAlphaTexture||!src->valid()||src->width!=uint32_t(img->width)||
     src->height!=uint32_t(img->height)||src->nearest!=img->nearest||src->repeat!=img->repeat||
     !d.textureInfo(texture,info)||info.width!=img->width||info.height!=img->height||
     info.format!=(vt?gfx::PixelFormat::R8:gfx::PixelFormat::RGBA8))return std::nullopt;
  return resolveCoverage(src);
 }
};
}
