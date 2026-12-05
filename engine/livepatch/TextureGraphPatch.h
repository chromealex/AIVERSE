#pragma once
#include "MaterialPatch.h"
#include "ImportedTexturePatch.h"
#include "engine/render/graph/TextureGraph.h"

namespace aiverse::livepatch {
struct TextureCandidate {
    view::LiveAppearanceMaterialTarget identity;
    Json graph;
    std::shared_ptr<const ImportedTextureSet> imported{};
};
inline std::optional<TextureCandidate> parseTextureCandidate(
        std::span<const std::uint8_t> bytes,std::size_t material) {
    if(importedTexturePacket(bytes)) {
        auto imported=parseImportedTexture(bytes,material);
        if(!imported)return {};
        const auto id=imported->identity;
        return TextureCandidate{id,{},std::make_shared<const ImportedTextureSet>(std::move(*imported))};
    }
    if(bytes.empty()||bytes.size()>65536)return {};
    try {
        const auto j=Json::parse(std::string(reinterpret_cast<const char*>(bytes.data()),bytes.size()));
        if(!j.isObject()||j.size()!=3)return {};
        const auto publication=view::parseAppearanceIdentity(j.getStr("publication"));
        const auto version=view::parseAppearanceIdentity(j.getStr("version"));
        const auto& g=j["graph"];
        if(!publication||!version||version>UINT64_MAX-2||!g.isObject())return {};
        // No external paths, uploaded kernels, function definitions or
        // parameter overrides in the first remote graph format.
        for(const auto& [key,value]:g.members()) {
            (void)value;
            if(key!="version"&&key!="size"&&key!="nodes"&&key!="outputs")return {};
        }
        if(!g["size"].isNumber()||g.getInt("size",0)<8||g.getInt("size",0)>512||
           !g["nodes"].isArray()||g["nodes"].size()==0||g["nodes"].size()>32||
           !g["outputs"].isObject()||g["outputs"].size()==0||g["outputs"].size()>6)return {};
        // Reject untrusted operations before invoking the existing compiler,
        // which may resolve embedded images or custom kernel parameters.
        for(const auto& node:g["nodes"].items()) {
            const auto op=node.getStr("op");
            if(op!="constant"&&op!="color"&&op!="noise"&&op!="fbm"&&op!="voronoi"&&
               op!="gradient"&&op!="add"&&op!="subtract"&&op!="multiply"&&op!="min"&&
               op!="max"&&op!="invert"&&op!="threshold"&&op!="remap"&&op!="blend"&&
               op!="colorize"&&op!="blendColor"&&op!="metallicRoughness"&&op!="normal")
                return {};
        }
        const auto program=render::texture_graph::compile(g);
        if(program.size>512||program.nodes.size()>32)return {};
        for(const auto& [name,index]:program.outputs) {
            (void)index;
            if(name!="color"&&name!="normal"&&name!="metallicRoughness"&&
               name!="ao"&&name!="emissive")return {};
        }
        return TextureCandidate{{publication,version,material},g};
    }catch(...){return {};}
}
// Owner callbacks are invoked on the same paused render thread. Release
// cancels unadopted work through its existing owner, or releases rollback
// pins after accept/rollback. It must not destroy in-flight GPU resources.
class TexturePreparation final : public PreparedPatch {
public:
    using Poll=std::function<Preparation()>;
    using Write=std::function<Mutation()>;
    using Release=std::function<void()>;
    TexturePreparation(Poll poll,Write publish,Write rollback,Release release)
        :poll_(std::move(poll)),publish_(std::move(publish)),rollback_(std::move(rollback)),release_(std::move(release)){}
    ~TexturePreparation()override {if(release_)try{release_();}catch(...){}}
    Preparation poll()noexcept override {
        if(applied_)return Preparation::Failed;
        if(ready_)return Preparation::Ready;
        try {
            const auto r=poll_();
            ready_=r==Preparation::Ready;
            return r;
        }catch(...){return Preparation::Failed;}
    }
    Mutation publish()noexcept override {
        if(!ready_||applied_)return Mutation::Unchanged;
        try {auto r=publish_();applied_=r==Mutation::Done;return r;}
        catch(...){return Mutation::Indeterminate;}
    }
    Mutation rollback()noexcept override {
        if(!applied_)return Mutation::Unchanged;
        try {auto r=rollback_();if(r==Mutation::Done)applied_=false;return r;}
        catch(...){return Mutation::Indeterminate;}
    }
private:
    Poll poll_;
    Write publish_,rollback_;
    Release release_;
    bool ready_=false,applied_=false;
};
// The host supplies the existing texture owner. The returned transaction
// owns cancellation, polling, adoption and rollback of its candidate set.
class TextureGraphAdapter final : public Adapter {
public:
    using Begin=std::function<std::unique_ptr<PreparedPatch>(MaterialAddress,const TextureCandidate&)>;
    explicit TextureGraphAdapter(Begin begin):begin_(std::move(begin)){}
    bool supports(Kind kind,std::string_view target)const noexcept override {
        return kind==Kind::Texture&&parseMaterialAddress(target).has_value();
    }
    std::unique_ptr<PreparedPatch> prepare(const Envelope& e,std::span<const std::uint8_t> bytes)override {
        auto address=parseMaterialAddress(e.target);
        if(e.kind!=Kind::Texture||!address||!begin_)return {};
        auto candidate=parseTextureCandidate(bytes,address->material);
        if(!candidate)return {};
        return begin_(*address,*candidate);
    }
private:
    Begin begin_;
};
} // namespace aiverse::livepatch
