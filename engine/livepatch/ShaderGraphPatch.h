#pragma once
#include "MaterialPatch.h"
#include "engine/render/graph/ShaderGraph.h"
namespace nemi::livepatch {
// First remote shader format: fragment-only material DAG, no new texture
// dependencies, virtual texture lookup, custom source, or geometry mutation.
inline bool compatibleLiveShader(const render::graph::Program& p) noexcept {
    if(p.domain!="material"||!p.textures.empty()||p.usesVirtualTexture||
       p.linearRadianceSlots||p.nodes<1||p.nodes>48||p.samples>4||p.minQuality!=0||
       !p.outputs.contains("color"))return false;
    for(const auto& [name,value]:p.outputs) {
        (void)value;
        if(name!="color"&&name!="roughness"&&name!="metallic"&&name!="occlusion"&&
           name!="emission"&&name!="normal")return false;
    }
    return true;
}
struct ShaderCandidate {
    view::LiveAppearanceMaterialTarget identity;
    std::shared_ptr<const render::graph::Program> program;
};
inline std::optional<ShaderCandidate> parseShaderCandidate(
        std::span<const std::uint8_t> bytes,std::size_t material) {
    const auto d=fledge::patchDocuments(fledge::PatchDocument::Shader,bytes);
    if(!d)return {};
    try {
        auto p=render::graph::compile(Json::parse(d->found[0]),"material");
        if(!compatibleLiveShader(p))return {};
        return ShaderCandidate{{d->publication,d->version,material},
            std::make_shared<const render::graph::Program>(std::move(p))};
    }catch(...){return {};}
}
class ShaderGraphAdapter final : public Adapter {
public:
    using Begin=std::function<std::unique_ptr<PreparedPatch>(MaterialAddress,const ShaderCandidate&)>;
    explicit ShaderGraphAdapter(Begin begin):begin_(std::move(begin)){}
    bool supports(Kind kind,std::string_view target)const noexcept override {
        return kind==Kind::ShaderGraph&&parseMaterialAddress(target).has_value();
    }
    std::unique_ptr<PreparedPatch> prepare(const Envelope& e,std::span<const std::uint8_t> bytes)override {
        auto address=parseMaterialAddress(e.target);
        if(e.kind!=Kind::ShaderGraph||!address||!begin_)return {};
        auto candidate=parseShaderCandidate(bytes,address->material);
        if(!candidate)return {};
        return begin_(*address,*candidate);
    }
private:
    Begin begin_;
};
} // namespace nemi::livepatch
