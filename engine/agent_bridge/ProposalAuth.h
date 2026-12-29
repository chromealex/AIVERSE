#pragma once
#include "engine/agent_bridge/fledge/AgentLink.h"
#include "engine/livepatch/LivePatchSession.h"
#include "engine/meta/Encoding.h"
#include "engine/pack/Sha256.h"
#include <array>
#include <ctime>
#include <vector>

namespace nemi::agent_bridge {
inline std::string_view kindName(livepatch::Kind k) {return fledge::linkKind(int(k));}
inline std::optional<livepatch::Kind> parseKind(std::string_view name) {
    const int kind=fledge::linkKind(name);
    return kind<0?std::nullopt:std::optional(livepatch::Kind(kind));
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
inline bool validOptions(const std::vector<std::string>& o) {return fledge::linkOptions(o);}
// The texts and numbers of a proposal in the order of engine/fledge/agent_link.fdg.
inline std::vector<std::string> proposalTexts(const AuthenticatedProposal& p,std::string_view token) {
    const auto& e=p.envelope;
    std::vector<std::string> out{p.feedback,e.scope.buildSha,e.scope.projectHash,e.scope.sessionId,e.patchId,e.payloadSha256,
        e.target,p.mac,std::string(token)};
    out.insert(out.end(),p.options.begin(),p.options.end());
    return out;
}
inline std::array<std::uint64_t,6> proposalNumbers(const AuthenticatedProposal& p,std::uint64_t now) {
    const auto& e=p.envelope;
    return {e.scope.runtimeEpoch,e.baseRevision,e.tick,std::uint64_t(e.kind),p.expires,now};
}
inline std::string proposalAuthMessage(const AuthenticatedProposal& p) {
    return fledge::linkSignedText(proposalTexts(p,{}),proposalNumbers(p,0));
}
inline bool verifyProposal(const AuthenticatedProposal& p,std::string_view token,std::uint64_t now) {
    return fledge::linkSigned(proposalTexts(p,token),proposalNumbers(p,now),p.payload);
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
} // namespace nemi::agent_bridge
