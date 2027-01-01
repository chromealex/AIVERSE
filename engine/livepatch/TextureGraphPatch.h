#pragma once
#include "MaterialPatch.h"
#include "ImportedTexturePatch.h"
#include "engine/render/graph/TextureGraph.h"

namespace nemi::livepatch {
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
    // No external paths, uploaded kernels, function definitions or
    // parameter overrides in the first remote graph format.
    const auto d=fledge::patchDocuments(fledge::PatchDocument::Texture,bytes);
    if(!d)return {};
    try {
        const auto g=Json::parse(d->found[0]);
        const auto program=render::texture_graph::compile(g);
        if(program.size>512||program.nodes.size()>32||
           !std::all_of(program.outputs.begin(),program.outputs.end(),[](const auto& o){return importedOutput(o.first);}))return {};
        return TextureCandidate{{d->publication,d->version,material},g};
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
} // namespace nemi::livepatch
