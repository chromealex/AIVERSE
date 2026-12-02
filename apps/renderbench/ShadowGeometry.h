#pragma once
#include "engine/render/GiModelGeometry.h"
#include "engine/data/Json.h"
#include <string>
#include <span>
#include <stdexcept>
namespace aiverse::bench {
inline void appendShadowGeometry(render::StaticShadowGeometry& out,const render::Model& model,
                                 const render::mat4& transform={}) {
    auto next=render::giModelGeometry(model,transform);
    const auto base=uint32_t(out.albedos.size());
    out.albedos.insert(out.albedos.end(),next.albedos.begin(),next.albedos.end());
    for(auto triangle:next.triangles) {triangle.surface+=base;out.triangles.push_back(triangle);}
}
// Streamed cell content ("streaming" cells, BenchStreaming.h / StreamedStaticGeometry.h): its light-emitting
// surfaces (lamp bulbs, LED strips, lit signs) are not baked occluders - a bulb modelled around its own point
// light would black that light out. True when the recipe lists `id` in a streaming cell (streaming on or off).
inline bool streamedEntry(const Json& config,const std::string& id) {
    if(id.empty())return false;
    for(const auto& c:config["streaming"]["cells"].items())for(const auto& m:c["models"].items())if(m.str()==id)return true;
    return false;
}
inline void dropEmissiveCasters(render::Model& model) {
    for(auto& m:model.materials)
        if(m.emissiveStrength>0&&(m.emissive.x>0||m.emissive.y>0||m.emissive.z>0||m.emissiveTex>=0))m.castShadow=false;
}
// World triangles of every rigid primitive (any material) for collision; skinned / morphed primitives are skipped.
inline void appendCollisionGeometry(render::StaticShadowGeometry& out, const render::Model& model, const render::mat4& transform = {},
                                    std::span<const std::string> materials = {}) {
    if(model.bindWorld.size() != model.nodes.size()) throw std::runtime_error("collision: model hierarchy not finalized");
    for(size_t i = 0; i < model.nodes.size(); ++i) {
        const auto& node = model.nodes[i];
        if(node.mesh < 0) continue;
        for(const auto& p : model.meshes.at(size_t(node.mesh)).primitives) {
            if(!materials.empty() && (p.material < 0 || size_t(p.material) >= model.materials.size() ||
               std::find(materials.begin(), materials.end(), model.materials[size_t(p.material)].name) == materials.end())) continue;
            if(p.morphTargets > 0 || (node.skin >= 0 && !p.jointPalette.empty())) continue;
            const auto at = [&](uint32_t k) { return transform.transformPoint(model.bindWorld[i].transformPoint(model.vertices.at(model.indices.at(size_t(p.firstIndex) + k)).pos)); };
            for(uint32_t k = 0; k + 2 < p.indexCount; k += 3) out.triangles.push_back({at(k), at(k + 1), at(k + 2), 0});
        }
    }
}

// Each review floor keeps its own vertical material envelope. Existing
// collision callers continue to receive the authored base geometry.
inline void appendReviewGroundGeometry(render::StaticShadowGeometry& out,const render::Model& model,
                                       std::span<const std::string> materials,float minimumClearance){
    for(const auto& name:materials){
        bool matched=false;
        float relief=0.f;
        for(const auto& m:model.materials)if(m.name==name){
            matched=true;
            if(m.macro.mode!=render::macro::MaterialMode::Off)
                relief=std::max(relief,m.macro.maxDisplacementMetres);
            const int second=m.macroParticleMix.material;
            if(m.macroParticleMix.fraction>0.f&&second>=0&&size_t(second)<model.materials.size()){
                const auto& partner=model.materials[size_t(second)].macro;
                if(partner.mode!=render::macro::MaterialMode::Off)
                    relief=std::max(relief,partner.maxDisplacementMetres);
            }
        }
        if(!matched)throw std::runtime_error("review ground material missing: "+name);
        const float lift=std::max(0.f,relief-minimumClearance);
        appendCollisionGeometry(out,model,render::mat4::translate({0,lift,0}),{&name,1});
    }
}

}
