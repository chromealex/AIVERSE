#pragma once
// Material preview uses an ordinary two-triangle metric chart, not
// generated microgeometry. The host owns texture decoding and GPU upload.
#include "engine/render/MacroNormalBake.h"
#include "engine/view/AppearanceAuthoringService.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace aiverse::studio {
inline float studioMacroPreviewHalfExtent(const render::macro::MaterialProfile& profile) {
    return std::clamp(std::max(profile.tileMetresU,profile.tileMetresV),.01f,5.f);
}

// Work in the canonical transformed UV chart. Authored UV transforms
// describe the actual source mesh and are not applied a second time to
// this calibrated sample. X / -Z axes give +Y surface normal.
inline void studioMacroMetricChart(render::Model& model,render::Material& material){
    const auto& p=material.macro;
    if(p.mode==render::macro::MaterialMode::Off||!render::macro::validMaterialProfile(p)||
       model.vertices.empty()||model.indices.empty())
        throw std::runtime_error("Invalid MACRO metric preview source");
    for(auto& v:model.vertices)v.uv={v.pos.x/p.tileMetresU,-v.pos.z/p.tileMetresV};
    material.uvScale={1,1};material.uvOffset={0,0};material.uvRotation=0;
    render::generateTangents(model.vertices,model.indices,0,uint32_t(model.indices.size()));
}

// Only the unpublished preview Model is modified. Use the same project
// library adapter as gameplay, then the existing bounded normal bake.
template<class LoadTexture>
void prepareStudioMacroPreview(render::Model& model,const Json& resolved,
                               LoadTexture&& loadTexture,std::string& note){
    if(model.materials.size()!=1)throw std::runtime_error("MACRO preview requires one surface");
    auto& material=model.materials.front();
    Json local=resolved;local.erase("base");local.erase("use");local.erase("replace");
    view::AppearanceAuthoringService::applyMaterial(material,Json::object(),local,
        std::forward<LoadTexture>(loadTexture),
        [](const std::string& error){throw std::runtime_error(error);});
    if(material.shading!=render::ShadingModel::Pbr||material.alpha!=render::AlphaMode::Opaque||
       material.transparent||material.shaderGraph||material.baseColor.w<.99f)
        throw std::runtime_error("MACRO preview requires ordinary opaque PBR");
    if(material.normalTex<0||!render::resolveMaterialImage(model,material,&render::Material::normalTex))
        throw std::runtime_error("MACRO preview requires a resident normal source");
    studioMacroMetricChart(model,material);
    model.batching.autoLod=false;model.batching.mergeRigid=false;model.batching.allowGeometryPool=false;
    const auto mode=material.macro.mode;
    if(material.macro.maxDetail>=2&&
       (mode==render::macro::MaterialMode::Normal||mode==render::macro::MaterialMode::Granular)){
        std::string error;
        if(!render::macro::prepareNormalReliefImage(model,material,&error))
            note="Derived height unavailable: "+error+" (native fallback)";
    }
    if(mode==render::macro::MaterialMode::NormalHeight){
        render::macro::NormalHeightTile checked;
        std::string error;
        if(!render::macro::prepareMaterialRelief(model,material,checked,&error))
            throw std::runtime_error(error);
    }
}
} // namespace aiverse::studio
