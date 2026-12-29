#pragma once
#include "LivePatchSession.h"
#include "engine/render/PrismaLiveTuning.h"
#include "engine/render/graph/ShaderGraph.h"
#include "engine/fledge/PatchPayloads.h"
#include <functional>
namespace nemi::livepatch {
inline std::optional<uint64_t> parsePrismaAddress(std::string_view s){return fledge::patchPublication(s,"prisma:");}
inline std::optional<uint64_t> parsePrismaOutputAddress(std::string_view s){return fledge::patchPublication(s,"prisma-output:");}
inline std::optional<uint64_t> parsePrismaHdrAddress(std::string_view s){return fledge::patchPublication(s,"prisma-hdr:");}
inline std::optional<uint64_t> parsePrismaGraphAddress(std::string_view s){return fledge::patchPublication(s,"prisma-graph:");}
inline std::optional<uint64_t> parsePrismaStackAddress(std::string_view s){return fledge::patchPublication(s,"prisma-stack:");}
// Exactly {publication,version,shaderGraph} or {publication,version,compositor}.
// Compiled here by the existing postfx Shader Graph and compositor compilers.
struct PrismaGraphCandidate {
    uint64_t publication=0,version=0;
    std::optional<Json> shaderGraph;
    std::shared_ptr<const render::PrismaCompositor> compositor;
};
inline std::optional<PrismaGraphCandidate> parsePrismaGraphCandidate(std::span<const uint8_t> bytes){
    const auto d=fledge::patchDocuments(fledge::PatchDocument::PostGraph,bytes);
    if(!d)return {};
    try{
        const auto compiles=[](const Json& g){
            const auto program=render::graph::compile(g,"postfx");
            return program.textures.size()<=4&&program.outputs.count("color")==1;
        };
        PrismaGraphCandidate out{d->publication,d->version,{},{}};
        const auto doc=Json::parse(d->found[1]);
        if(d->found[0]=="shaderGraph"){
            if(!compiles(doc))return {};
            out.shaderGraph=doc;
        }else{
            for(const auto& pass:doc["passes"].items())
                if(pass.getStr("op")=="shaderGraph"&&!compiles(pass["graph"]))return {};
            out.compositor=render::PrismaCompositor::compile(doc);
            if(!out.compositor)return {};
        }
        return out;
    }catch(...){return {};}
}
// {publication,version,effects:{"<effect id>": true | false | null | {values}}}
// true = enable (add with defaults when absent), false = disable,
// null = remove, object = add or replace with these values (strict parse).
struct PrismaStackCandidate {uint64_t publication=0,version=0;render::PrismaStackOverride edit;};
inline std::optional<PrismaStackCandidate> parsePrismaStackCandidate(std::span<const uint8_t> bytes){
    const auto d=fledge::patchDocuments(fledge::PatchDocument::PostStack,bytes);
    if(!d||d->found.size()>2*std::size_t(render::PrismaType::Count))return {};
    try{
        using Mode=render::PrismaStackOp::Mode;
        PrismaStackCandidate out{d->publication,d->version,{}};
        for(std::size_t i=0;i<d->found.size();i+=2){
            const auto* def=render::prismaType(d->found[i]);
            if(!def)return {};
            const auto& v=d->found[i+1];
            render::PrismaStackOp op;
            op.mode=v=="null"?Mode::Remove:v=="true"?Mode::Enable:v=="false"?Mode::Disable:Mode::Set;
            if(op.mode==Mode::Set){
                if(!render::prismaStackAddable(def->type))return {};
                op.effect=render::parsePrismaEffect(Json::parse(v),true);
                if(op.effect.type!=def->type)return {};
            }
            out.edit[def->type]=std::move(op);
        }
        return out;
    }catch(...){return {};}
}
struct PrismaHdrCandidate {uint64_t publication=0,version=0;render::HdrMode mode=render::HdrMode::Auto;};
inline std::optional<PrismaHdrCandidate> parsePrismaHdrCandidate(std::span<const uint8_t> bytes){
    const auto d=fledge::patchDocuments(fledge::PatchDocument::PostHdr,bytes);
    const auto mode=d?render::parsePrismaLiveHdr(d->found[0]):std::nullopt;
    if(!mode)return {};
    return PrismaHdrCandidate{d->publication,d->version,*mode};
}
struct PrismaOutputCandidate {uint64_t publication=0,version=0;Json values;};
inline std::optional<PrismaOutputCandidate> parsePrismaOutputCandidate(std::span<const uint8_t> bytes){
    const auto d=fledge::patchDocuments(fledge::PatchDocument::PostOutput,bytes);
    if(!d)return {};
    PrismaOutputCandidate out{d->publication,d->version,Json::parse(d->found[0])};
    return render::validPrismaOutputValues(out.values)?std::optional(std::move(out)):std::nullopt;
}
struct PrismaCandidate {
    uint64_t publication=0,version=0;
    render::PrismaType type=render::PrismaType::ColorGrade;
    Json values;
};
inline std::optional<PrismaCandidate> parsePrismaCandidate(std::span<const uint8_t> bytes){
    const auto d=fledge::patchDocuments(fledge::PatchDocument::Post,bytes);
    const auto* type=d?render::prismaType(d->found[0]):nullptr;
    if(!type)return {};
    PrismaCandidate out{d->publication,d->version,type->type,Json::parse(d->found[1])};
    return render::validPrismaLiveValues(type->type,out.values)?std::optional(std::move(out)):std::nullopt;
}
class PrismaAdapter final:public Adapter{
public:
    using Begin=std::function<std::unique_ptr<PreparedPatch>(const PrismaCandidate&)>;
    using BeginOutput=std::function<std::unique_ptr<PreparedPatch>(const PrismaOutputCandidate&)>;
    using BeginHdr=std::function<std::unique_ptr<PreparedPatch>(const PrismaHdrCandidate&)>;
    using BeginGraph=std::function<std::unique_ptr<PreparedPatch>(const PrismaGraphCandidate&)>;
    using BeginStack=std::function<std::unique_ptr<PreparedPatch>(const PrismaStackCandidate&)>;
    explicit PrismaAdapter(Begin begin,BeginOutput output={},BeginHdr hdr={},BeginGraph graph={},BeginStack stack={}):
        begin_(std::move(begin)),output_(std::move(output)),hdr_(std::move(hdr)),graph_(std::move(graph)),stack_(std::move(stack)){}
    bool supports(Kind kind,std::string_view target)const noexcept override{
        return kind==Kind::PresentationSettings&&((begin_&&parsePrismaAddress(target).has_value())||(output_&&parsePrismaOutputAddress(target).has_value())||(hdr_&&parsePrismaHdrAddress(target).has_value())||(graph_&&parsePrismaGraphAddress(target).has_value())||(stack_&&parsePrismaStackAddress(target).has_value()));
    }
    std::unique_ptr<PreparedPatch> prepare(const Envelope& e,std::span<const uint8_t> bytes)override{
        if(e.kind!=Kind::PresentationSettings)return {};
        if(const auto id=parsePrismaStackAddress(e.target);id){
            const auto candidate=parsePrismaStackCandidate(bytes);
            if(!stack_||!candidate||candidate->publication!=*id)return {};
            return stack_(*candidate);
        }
        if(const auto id=parsePrismaGraphAddress(e.target);id){
            const auto candidate=parsePrismaGraphCandidate(bytes);
            if(!graph_||!candidate||candidate->publication!=*id)return {};
            return graph_(*candidate);
        }
        if(const auto id=parsePrismaHdrAddress(e.target);id){
            const auto candidate=parsePrismaHdrCandidate(bytes);
            if(!hdr_||!candidate||candidate->publication!=*id)return {};
            return hdr_(*candidate);
        }
        if(const auto id=parsePrismaOutputAddress(e.target);id){
            const auto candidate=parsePrismaOutputCandidate(bytes);
            if(!output_||!candidate||candidate->publication!=*id)return {};
            return output_(*candidate);
        }
        const auto id=parsePrismaAddress(e.target);
        if(e.kind!=Kind::PresentationSettings||!id||!begin_)return {};
        const auto candidate=parsePrismaCandidate(bytes);
        if(!candidate||candidate->publication!=*id)return {};
        return begin_(*candidate);
    }
private:Begin begin_;BeginOutput output_;BeginHdr hdr_;BeginGraph graph_;BeginStack stack_;
};
} // namespace nemi::livepatch
