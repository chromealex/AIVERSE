#pragma once
// Host-side only: no networking, provider SDK or wall-clock access from
// deterministic ECS. The application supplies its own transport.
#include <aiverselib/BehaviorLlmBridge.h>
#include <aiverselib/BehaviorData.h>
#include <string>
#include <string_view>

namespace aiverse::lib {
inline constexpr std::size_t aiLlmMaxRequestBytes=16384,aiLlmMaxReplyBytes=1024,aiLlmLabelBytes=128;
inline bool validAiLlmLabel(std::string_view s){
    return !s.empty()&&s.size()<=aiLlmLabelBytes&&
        std::none_of(s.begin(),s.end(),[](unsigned char ch){return ch<32||ch==127;});
}
// Describe supplies trusted, owner-approved labels from the same catalog;
// never pass user content or arbitrary world strings as instructions.
template<class Describe>
std::optional<std::string> writeAiLlmHostRequest(const AiLlmRequest& r,Describe describe){
    if(!validAiLlmRequest(r))return {};
    auto out=Json::object();auto facts=Json::array(),options=Json::array();
    out.set("schema",ai_data::number(1));out.set("request",Json::string(std::to_string(r.id)));
    out.set("fingerprint",Json::string(std::to_string(aiLlmFingerprint(r))));
    out.set("purpose",Json::string(r.purpose==AiLlmPurpose::Goal?"goal":
        r.purpose==AiLlmPurpose::Dialogue?"dialogue":"strategy"));
    for(const auto& f:r.facts){
        const auto label=describe(r.catalog,false,f.key);
        if(!label||!validAiLlmLabel(*label))return {};
        auto row=Json::object();row.set("key",ai_data::number(f.key));row.set("label",Json::string(*label));
        row.set("value",ai_data::number(f.value));facts.push(std::move(row));
    }
    for(auto id:r.options){
        const auto label=describe(r.catalog,true,id);
        if(!label||!validAiLlmLabel(*label))return {};
        auto row=Json::object();row.set("id",ai_data::number(id));row.set("label",Json::string(*label));
        options.push(std::move(row));
    }
    out.set("facts",std::move(facts));out.set("options",std::move(options));
    out.set("allowAbstain",Json::fromBool(true));
    auto text=out.dump(-1);
    if(text.size()>aiLlmMaxRequestBytes)return {};
    return text;
}
// The complete response is a strict JSON object. No generated text, tool
// calls, extra fields, arbitrary command payloads or repair-by-execution.
inline std::optional<AiLlmReply> readAiLlmHostReply(const AiLlmRequest& request,std::string_view text){
    if(!validAiLlmRequest(request)||text.empty()||text.size()>aiLlmMaxReplyBytes)return {};
    try{
        const auto j=Json::parse(std::string(text));
        ai_data::keys(j,"llm.reply",{"schema","request","fingerprint","choice"});
        if(ai_data::field(j,"llm.reply","schema",1,1)!=1)return {};
        const AiLlmReply r{ai_data::mask(j["request"],"llm.reply.request",1),
            ai_data::mask(j["fingerprint"],"llm.reply.fingerprint"),
            ai_data::field(j,"llm.reply","choice",0,UINT32_MAX)};
        if(r.request!=request.id||r.fingerprint!=aiLlmFingerprint(request)||
            (r.choice&&!std::binary_search(request.options.begin(),request.options.end(),r.choice)))return {};
        return r;
    }catch(const JsonError&){return {};}
}
} // namespace aiverse::lib
