#pragma once
#include "engine/livepatch/LivePatchSession.h"
#include "engine/meta/Encoding.h"
#include "engine/pack/Sha256.h"
#include <ctime>
#include <vector>

namespace aiverse::agent_bridge {
inline std::string_view kindName(livepatch::Kind k) noexcept {
    using K=livepatch::Kind;
    switch(k) {
    case K::PresentationSettings:return "PresentationSettings";
    case K::Material:return "Material";
    case K::Texture:return "Texture";
    case K::ShaderGraph:return "ShaderGraph";
    case K::Animation:return "Animation";
    case K::Effect:return "Effect";
    case K::Ui:return "Ui";
    case K::Object:return "Object";
    case K::Model:return "Model";
    case K::Sound:return "Sound";
    case K::Logic:return "Logic";
    }
    return {};
}
inline std::optional<livepatch::Kind> parseKind(std::string_view name) noexcept {
    for(auto k:{livepatch::Kind::PresentationSettings,livepatch::Kind::Material,
        livepatch::Kind::Texture,livepatch::Kind::ShaderGraph,livepatch::Kind::Animation,
        livepatch::Kind::Effect,livepatch::Kind::Ui,livepatch::Kind::Object,
        livepatch::Kind::Model,livepatch::Kind::Sound,livepatch::Kind::Logic})if(kindName(k)==name)return k;
    return {};
}
struct AuthenticatedProposal {
    livepatch::Envelope envelope;
    std::string feedback,mac;
    std::uint64_t expires{};
    std::vector<std::uint8_t> payload;
    // Stage 36: owner choices offered with a Logic proposal on a device that never loads code
    // ("preview", "relaunch"; canonical order). Covered by the MAC as a last line when present.
    std::vector<std::string> options{};
};
inline bool validOptions(const std::vector<std::string>& o) noexcept {
    if(o.size()>2)return false;
    if(o.size()==2)return o[0]=="preview"&&o[1]=="relaunch";
    return o.empty()||o[0]=="preview"||o[0]=="relaunch";
}
inline std::string proposalAuthMessage(const AuthenticatedProposal& p) {
    const auto& e=p.envelope;
    return "AIVERSE-BRIDGE-PROPOSAL-1\n"+p.feedback+"\n"+e.scope.buildSha+"\n"+
        e.scope.projectHash+"\n"+e.scope.sessionId+"\n"+std::to_string(e.scope.runtimeEpoch)+"\n"+
        e.patchId+"\n"+e.payloadSha256+"\n"+std::to_string(e.baseRevision)+"\n"+
        std::to_string(e.tick)+"\n"+std::string(kindName(e.kind))+"\n"+e.target+"\n"+std::to_string(p.expires)+
        (p.options.empty()?std::string():"\noptions:"+p.options[0]+(p.options.size()>1?","+p.options[1]:std::string()));
}
inline bool verifyProposal(const AuthenticatedProposal& p,std::string_view token,std::uint64_t now) {
    if(!livepatch::validEnvelope(p.envelope)||!livepatch::hexId(p.feedback,32)||
       !livepatch::hexId(p.mac,64)||!livepatch::hexId(token,64)||!now||
       p.expires<=now||p.expires-now>120||p.payload.empty()||
       p.payload.size()>livepatch::Session::MaxPayload||!validOptions(p.options)||
       (!p.options.empty()&&p.envelope.kind!=livepatch::Kind::Logic))return false;
    const auto expected=meta::enc::unhex(p.mac);
    const auto mac=meta::enc::hmacSha256(token,proposalAuthMessage(p));
    if(!expected||!meta::enc::equalBytes(expected->data(),expected->size(),mac.data(),mac.size()))return false;
    const auto digest=pack::sha256(p.payload.data(),p.payload.size());
    return pack::toHex(digest.data(),digest.size())==p.envelope.payloadSha256;
}
inline bool sameEnvelope(const livepatch::Envelope& a,const livepatch::Envelope& b)noexcept {
    return a.scope==b.scope&&a.patchId==b.patchId&&a.payloadSha256==b.payloadSha256&&
        a.baseRevision==b.baseRevision&&a.tick==b.tick&&a.kind==b.kind&&a.target==b.target;
}
// Reverify at stage time, not just at network download. The MAC establishes
// paired gateway origin, not asymmetric code signing or safety of the payload.
class ProposalVerifier final : public livepatch::Verifier {
public:
    ProposalVerifier(const AuthenticatedProposal& p,std::string_view token):p_(p),token_(token){}
    bool verify(const livepatch::Envelope& e,std::span<const std::uint8_t> payload) noexcept override {
        try {
            const auto now=std::time(nullptr);
            return now>0&&sameEnvelope(e,p_.envelope)&&
                payload.size()==p_.payload.size()&&std::equal(payload.begin(),payload.end(),p_.payload.begin())&&
                verifyProposal(p_,token_,std::uint64_t(now));
        }catch(...){return false;}
    }
private:
    const AuthenticatedProposal& p_;
    std::string_view token_;
};
} // namespace aiverse::agent_bridge
