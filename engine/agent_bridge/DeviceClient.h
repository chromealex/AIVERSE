#pragma once
// Universal Debug-only client using the existing platform HTTPS transport.
// No game authority or automatic application of downloaded proposals.
#if (!defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)) && defined(NEMI_BRIDGE_ORIGIN)
#include "engine/data/Json.h"
#include "engine/livepatch/LivePatchSession.h"
#include "ProposalAuth.h"
#include "engine/pack/http/HttpRequest.h"
#include "engine/pack/Sha256.h"
#include "engine/meta/Encoding.h"
#include "engine/markup/MarkupSession.h"
#include <chrono>
#include <functional>
#include <optional>
#include <string_view>
#include <mutex>
#include <memory>
#include <stdexcept>

namespace nemi::agent_bridge {
class DeviceClient {
    using Op=fledge::LinkRequest;
    struct Reply {
        std::mutex lock;
        bool done=false;
        pack::HttpReply result;
    };
public:
    // livepatch-web-code (4.2.0): a host that loads WebAssembly side modules (web Debug dynamic flavour) sets a sink.
    // A code:<id> proposal naming {"code":"<sha256>"} is then held until the module bytes of exactly that hash came
    // from the bridge (/v1/module) and the sink staged them (engine/game/NativeHotReload.h stageNativeCode); only then
    // is the proposal shown. Without a sink nothing is fetched (desktop builds read their own build folder).
    using CodeSink=std::function<bool(const std::string& id,const std::string& sha256,const std::string& bytes,std::string* why)>;
    void setCodeSink(CodeSink sink){codeSink_=std::move(sink);}
    bool paired()const noexcept{return !token_.empty();}
    // Auto-pairing (docs/agent-bridge.md "Pairing without typing a code"): the host keeps the device
    // session of a Debug build in its private user data and restores it on the next launch.
    const std::string& session()const noexcept{return session_;}
    const std::string& deviceToken()const noexcept{return token_;}
    std::int64_t expires()const noexcept{return expires_;}
    bool restore(const std::string& session,const std::string& token,std::int64_t expires) {
        if(paired()||busy()||!livepatch::hexId(session,32)||!livepatch::hexId(token,64)||expires<=0)return false;
        session_=session;token_=token;expires_=expires;authRejected_=false;
        status_="Paired (restored). Mark the frame, write what is wrong, then Send to Agent.";
        return true;
    }
    // The bridge refused the device token (session replaced, expired or bridge reset): the host forgets it.
    bool takeAuthRejected()noexcept{return std::exchange(authRejected_,false);}
    // Bridge origin: the one built in (--bridge-origin), editable before pairing when the computer's LAN
    // address changed. HTTPS only, no path; the TLS trust (Debug-only pinned CA) is unchanged.
    const std::string& origin()const noexcept{return origin_;}
    static bool validOrigin(std::string_view o) {return fledge::linkOrigin(o);}
    bool setOrigin(std::string o) {
        while(!o.empty()&&(o.back()=='/'||o.back()==' '))o.pop_back();
        if(paired()||busy()||!validOrigin(o))return false;
        origin_=std::move(o);return true;
    }
    // Short code typed on the device ("ABCD-2345", case/spaces/dashes ignored) or a legacy 32-hex code.
    static std::optional<std::string> pairingCode(std::string_view typed) {
        auto code=fledge::linkCode(typed);
        return code.empty()?std::nullopt:std::optional(std::move(code));
    }
    // One-line help shown on the device when the last request did not reach the bridge or was refused.
    const std::string& hint()const noexcept{return hint_;}
    // Agent's short reply sent with the current proposal (display only; not part of the authenticated envelope).
    const std::string& proposalNote()const noexcept{return proposalNote_;}
    // Seconds since the last feedback was accepted by the bridge (0 when none).
    long long secondsSinceSend()const {
        if(lastFeedback_.empty())return 0;
        return std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now()-sentAt_).count();
    }
    bool busy()const noexcept{return bool(reply_);}
    const std::string& status()const noexcept{return status_;}
    std::size_t queued()const noexcept{return queued_;}
    bool proposalReady()const noexcept{return proposal_.has_value();}
    std::optional<livepatch::Kind> proposalKind()const noexcept {
        return proposal_?std::optional<livepatch::Kind>(proposal_->envelope.kind):std::nullopt;
    }
    std::string proposalId()const {return proposal_?proposal_->envelope.patchId:std::string{};}
    // Stage 36: owner choices offered with this proposal ("preview", "relaunch"); empty = apply as before.
    std::vector<std::string> proposalOptions()const {return proposal_?proposal_->options:std::vector<std::string>{};}
    bool offers(std::string_view option)const {
        if(!proposal_)return false;
        for(const auto& o:proposal_->options)if(o==option)return true;
        return false;
    }
    const livepatch::Envelope* proposalEnvelope()const noexcept{return proposal_?&proposal_->envelope:nullptr;}
    const std::vector<std::uint8_t>* proposalPayload()const noexcept{return proposal_?&proposal_->payload:nullptr;}
    // "Rebuild and check from the same tick": upload the relaunch bundle (engine/livepatch/Relaunch.h) of the
    // current proposal; on success the terminal receipt "relaunch" (option relaunch) is queued.
    bool uploadRelaunch(const std::string& bundle) {
        constexpr std::size_t maxBundle=7u+4u+512u*1024u+15u*1024u*1024u;
        if(!paired()||busy()||receiptPending()||!offers("relaunch")||bundle.empty()||bundle.size()>maxBundle)return false;
        expectedPatch_=proposal_->envelope.patchId;
        return request(Op::Relaunch,"/v1/relaunch",{"patch_id",expectedPatch_,"bundle",
            meta::enc::base64(reinterpret_cast<const std::uint8_t*>(bundle.data()),bundle.size())});
    }
    livepatch::Scope scope(std::uint64_t epoch)const {return {NEMI_BRIDGE_BUILD,NEMI_BRIDGE_PROJECT,session_,epoch};}
    livepatch::Result stageProposal(livepatch::Session& session,const livepatch::Barrier& barrier,livepatch::Adapter& adapter) {
        if(!proposal_||barrier.scope!=scope(barrier.scope.runtimeEpoch)||proposal_->feedback!=lastFeedback_)
            return livepatch::Result::Unauthorized;
        ProposalVerifier verifier(*proposal_,token_);
        return session.stage(barrier,proposal_->envelope,proposal_->payload,verifier,adapter);
    }
    void finishProposal(std::string id,std::string status,std::string option={},std::string receipt={}) {
        proposal_.reset();proposalDescription_.clear();queuedId_.clear();queued_=0;
        // Retry terminal receipt on subsequent update; no simulation mutation
        // depends on network success. Receipt is only device-reported evidence.
        Pending p{id,status,{"patch_id",id,"status",status,"receipt",receipt.empty()?std::string("Local LivePatch transaction resolved"):std::move(receipt)}};
        if(!option.empty()){p.rows.push_back("option");p.rows.push_back(std::move(option));}
        pendingReceipt_=std::move(p);nextReceipt_={};
    }
    bool receiptPending()const noexcept{return pendingReceipt_.has_value();}
    // Stage 36b: a patch the developer authored in MARKUP joins the bridge history (/v1/local-patch, origin local)
    // under the last feedback sent. Queued and retried like receipts; nothing depends on network success.
    bool recordLocalPatch(const livepatch::Envelope& e,const std::vector<std::uint8_t>& payload,std::string status) {
        if(!paired()||lastFeedback_.empty()||payload.empty()||payload.size()>livepatch::Session::MaxPayload||
           pendingLocal_.size()>=16||(status!="accepted"&&status!="rolled_back"&&status!="failed"))return false;
        pendingLocal_.push_back({e.patchId,status,{"feedback_id",lastFeedback_,"patch_id",e.patchId,"kind",std::string(kindName(e.kind)),
            "target",e.target,"payload",meta::enc::base64(payload.data(),payload.size()),"status",status,
            "receipt","Developer edit resolved in MARKUP"}});
        return true;
    }
    // Read-only, explicit history lookup. This is intentionally independent
    // of the current frame: the bridge scopes the patch to the paired session.
    // Never use this reply as local transaction authorization.
    bool fetchPatchState(const std::string& id) {
        if(!paired()||busy()||receiptPending()||!pendingLocal_.empty()||!livepatch::hexId(id,32))return false;
        patchState_.reset();patchStateId_=id;
        return request(Op::PatchState,"/v1/patch-state",{"patch_id",id});
    }
    const Json* patchStateFor(const std::string& id)const noexcept {
        return patchState_&&patchStateId_==id?&*patchState_:nullptr;
    }
    const std::string& proposalDescription()const noexcept{return proposalDescription_;}
    const std::string& lastFeedback()const noexcept{return lastFeedback_;}
    bool pair(std::string typed) {
        auto code=pairingCode(typed);
        if(paired()||busy()||!code)return false;
        return request(Op::Pair,"/v1/pair",{"code",*code,"build",NEMI_BRIDGE_BUILD,"project",NEMI_BRIDGE_PROJECT});
    }
    void disconnect() {
        // Drop the UI's reference only. The worker owns its result; late
        // callbacks cannot pair or mutate this replacement local session.
        reply_.reset();token_.clear();session_.clear();lastFeedback_.clear();
        queued_=0;proposal_.reset();heldProposal_.reset();pendingReceipt_.reset();pendingLocal_.clear();proposalDescription_.clear();proposalNote_.clear();queuedId_.clear();hint_.clear();
        patchState_.reset();patchStateId_.clear();
        status_="Disconnected. Pair again with a new code (run_bridge.py pair).";
    }
    bool send(markup::FrameKey key,std::uint64_t tick,const std::string& task,
              const std::vector<std::uint8_t>& original,const std::vector<std::uint8_t>& marked) {
        constexpr std::size_t maxImage=8u*1024u*1024u;
        if(!paired()||busy()||receiptPending()||!key.valid()||key.epoch>INT64_MAX||key.serial>INT64_MAX||
           tick>INT64_MAX||task.empty()||task.size()>128u*1024u||original.empty()||marked.empty()||
           original.size()>maxImage||marked.size()>maxImage)return false;
        // Deterministic retry ID: digest of exact frame and payload in this
        // paired session. Server checks duplicate contents independently.
        // No real LivePatch owner bound yet; revision zero is the sole
        // supported scope. Do not fetch/apply proposals as native code.
        std::vector<std::string> rows{"#epoch",std::to_string(key.epoch),"#serial",std::to_string(key.serial),"#tick",std::to_string(tick),
            "#revision","0","task",task,"original",meta::enc::base64(original.data(),original.size()),
            "marked",meta::enc::base64(marked.data(),marked.size())};
        const auto text=fledge::linkMessage(rows);
        pack::Sha256 hash;hash.update(session_.data(),session_.size());hash.update(text.data(),text.size());
        const auto bytes=hash.finish();
        expectedFeedback_=pack::toHex(bytes.data(),16);
        rows.push_back("feedback_id");rows.push_back(expectedFeedback_);
        sentKey_=key;sentTick_=tick;proposal_.reset();queuedId_.clear();queued_=0;lastFeedback_.clear();
        return request(Op::Feedback,"/v1/feedback",rows);
    }
    void forgetFrame() {
        sentKey_={};sentTick_=0;queued_=0;queuedId_.clear();proposal_.reset();proposalDescription_.clear();proposalNote_.clear();
    }
    bool fetchProposal(markup::FrameKey key,std::optional<std::uint64_t> tick) {
        if(!paired()||busy()||receiptPending()||queuedId_.empty()||!sameFeedback(key,tick))return false;
        expectedPatch_=queuedId_;
        return request(Op::Proposal,"/v1/patch",{"patch_id",queuedId_});
    }
    void update(markup::FrameKey current,std::optional<std::uint64_t> tick) {
        if(!sameFeedback(current,tick)) {
            proposal_.reset();heldProposal_.reset();proposalDescription_.clear();proposalNote_.clear();queued_=0;queuedId_.clear();
        }
        if(reply_) {
            pack::HttpReply r;
            {
                std::lock_guard guard(reply_->lock);
                if(!reply_->done)return;
                r=std::move(reply_->result);
            }
            reply_.reset();
            if(r.status!=200) {
                explainFailure(r);
                // Session may have expired/revoked; user explicitly disconnects.
            }else try{
                hint_.clear();
                if(op_==Op::Proposal) {
                    if(!sameFeedback(current,tick))throw std::runtime_error("stale frame");
                    if(received(r.body,current,*tick))return;
                } else answered(r.body,current,tick);
            }catch(...) {status_="Invalid bridge reply; no changes applied.";}
        }
        const auto now=std::chrono::steady_clock::now();
        if(paired()&&pendingReceipt_&&!busy()&&now>=nextReceipt_) {
            nextReceipt_=now+std::chrono::seconds(5);
            request(Op::Receipt,"/v1/receipt",pendingReceipt_->rows);
            return;
        }
        if(paired()&&!pendingLocal_.empty()&&!busy()&&now>=nextLocal_) {
            nextLocal_=now+std::chrono::seconds(5);
            request(Op::LocalPatch,"/v1/local-patch",pendingLocal_.front().rows);
            return;
        }
        if(paired()&&sameFeedback(current,tick)&&!lastFeedback_.empty()&&!busy()&&!pendingReceipt_&&!proposal_&&now>=nextPoll_) {
            nextPoll_=now+std::chrono::seconds(5);
            request(Op::Poll,"/v1/patches",{});
        }
    }
private:
    bool sameFeedback(markup::FrameKey current,std::optional<std::uint64_t> tick)const noexcept {
        return current.valid()&&current==sentKey_&&tick&&*tick==sentTick_;
    }
    bool request(Op op,const char* route,const std::vector<std::string>& rows) {
        if(busy())return false;
        pack::HttpCall call;
        call.method="POST";call.url=origin_+route;
        call.headers.emplace_back("Content-Type","application/json");
        if(op!=Op::Pair)call.headers.emplace_back("Authorization","Bearer "+token_);
        call.body=fledge::linkMessage(rows);call.timeoutMs=op==Op::Relaunch||op==Op::Module?120000:15000;
        call.forbidRedirects=true;call.maxReplyBytes=op==Op::Proposal||op==Op::Module?24u*1024u*1024u:2u*1024u*1024u;
        auto slot=std::make_shared<Reply>();
        if(!pack::httpRequest(call,[slot](pack::HttpReply result){
            std::lock_guard guard(slot->lock);
            slot->result=std::move(result);slot->done=true;
        })) {status_="HTTPS unavailable.";return false;}
        reply_=std::move(slot);op_=op;
        if(op!=Op::Poll)status_="Sending request...";
        return true;
    }
    void explainFailure(const pack::HttpReply& r) {
        auto said=fledge::linkFailure(op_,r.status,r.timeout,r.error,origin_);
        status_=std::move(said.status);hint_=std::move(said.hint);
        if(said.forget)authRejected_=true;
    }
    // What the answer to a request has to name (engine/fledge/agent_link.fdg); nothing: no answer is wanted any more.
    std::vector<std::string> asked()const {
        switch(op_) {
        case Op::Pair:return {NEMI_BRIDGE_BUILD,NEMI_BRIDGE_PROJECT};
        case Op::Feedback:return {expectedFeedback_};
        case Op::Poll:return {lastFeedback_};
        case Op::PatchState:return {patchStateId_};
        case Op::Receipt:if(pendingReceipt_)return {pendingReceipt_->patch,pendingReceipt_->status};break;
        case Op::LocalPatch:if(!pendingLocal_.empty())return {pendingLocal_.front().patch};break;
        case Op::Relaunch:if(proposal_&&proposal_->envelope.patchId==expectedPatch_)return {expectedPatch_};break;
        case Op::Module:if(heldProposal_)return {heldProposal_->envelope.patchId,heldSha_};break;
        case Op::Proposal:break;
        }
        return {};
    }
    void answered(const std::string& body,markup::FrameKey current,std::optional<std::uint64_t> tick) {
        const auto wanted=asked();
        auto told=wanted.empty()?std::nullopt:fledge::linkAnswer(op_,body,wanted);
        if(!told)throw std::runtime_error("answer");
        auto& t=*told;
        switch(op_) {
        case Op::Pair:
            session_=t[0];token_=t[1];expires_=std::stoll(t[2]);
            status_="Paired. Mark the frame, write what is wrong, then Send to Agent.";
            break;
        case Op::Feedback:
            lastFeedback_=expectedFeedback_;sentAt_=std::chrono::steady_clock::now();
            status_="Sent to the agent. Waiting for its reply (proposals appear here).";
            break;
        case Op::Receipt:
            status_="Result \""+pendingReceipt_->status+"\" recorded on the bridge; the agent can see it.";
            pendingReceipt_.reset();
            break;
        case Op::LocalPatch:
            pendingLocal_.erase(pendingLocal_.begin());status_="Developer edit recorded in bridge history.";
            break;
        case Op::PatchState:
            patchState_=Json::parse(body);
            status_="Bridge history refreshed (read only).";
            break;
        case Op::Relaunch:
            finishProposal(expectedPatch_,"relaunch","relaunch");
            status_="Relaunch bundle uploaded. The agent rebuilds and redeploys; the new build resumes paused at this tick.";
            break;
        case Op::Poll:
            queued_=0;queuedId_.clear();
            if(sameFeedback(current,tick)){queued_=std::size_t(std::stoull(t[0]));queuedId_=t[1];}
            break;
        case Op::Module:moduleArrived(t[0]);break;
        case Op::Proposal:break;
        }
    }
    void moduleArrived(const std::string& encoded) {
        auto bytes=meta::enc::unbase64(encoded);
        std::string why="empty module";
        const auto target=heldProposal_->envelope.target;
        const bool staged=bytes&&!bytes->empty()&&codeSink_&&
            codeSink_(target.substr(5),heldSha_,std::string(bytes->begin(),bytes->end()),&why);
        proposal_=std::move(*heldProposal_);heldProposal_.reset();
        if(!staged) {
            finishProposal(expectedPatch_,"failed",{},"web module refused: "+why);
            status_="The agent's module was refused ("+why+"); nothing changed.";
        } else status_="Agent proposal received (module "+heldSha_.substr(0,12)+" loaded from the bridge): preview it, then accept or roll back.";
    }
    // A proposal. True: its module is still to come, and is asked for.
    bool received(const std::string& body,markup::FrameKey current,std::uint64_t tick) {
        auto told=fledge::linkProposal(body,{lastFeedback_,NEMI_BRIDGE_BUILD,NEMI_BRIDGE_PROJECT,session_,expectedPatch_},
            std::int64_t(current.epoch),std::int64_t(tick));
        if(!told)throw std::runtime_error("scope");
        auto& t=*told;
        auto bytes=meta::enc::unbase64(t[3]);
        if(!bytes)throw std::runtime_error("payload");
        AuthenticatedProposal p{
            {scope(current.epoch),expectedPatch_,t[1],0,tick,livepatch::Kind(std::stoi(t[0])),t[2]},
            lastFeedback_,t[4],std::stoull(t[5]),std::move(*bytes),std::vector<std::string>(t.begin()+8,t.end())};
        const auto now=std::time(nullptr);
        if(now<=0||!verifyProposal(p,token_,std::uint64_t(now)))throw std::runtime_error("authentication");
        proposalNote_=std::move(t[6]);
        proposalDescription_=std::move(t[7]);
        if(codeSink_&&p.envelope.kind==livepatch::Kind::Logic&&p.envelope.target.starts_with("code:"))
            if(auto sha=fledge::linkModule(p.payload);!sha.empty()) {
                // Fetch exactly this hash; the proposal becomes visible after the sink staged it.
                heldSha_=std::move(sha);heldProposal_=std::move(p);
                request(Op::Module,"/v1/module",{"patch_id",expectedPatch_,"sha256",heldSha_});
                status_="Agent proposal received; loading its module from the bridge...";
                return true;
            }
        proposal_=std::move(p);
        status_="Agent proposal received: preview it, then accept or roll back.";
        return false;
    }
    // A result for the bridge, sent again until it answers.
    struct Pending { std::string patch,status; std::vector<std::string> rows; };
    Op op_=Op::Pair;
    std::int64_t expires_=0;
    bool authRejected_=false;
    std::string origin_=NEMI_BRIDGE_ORIGIN,hint_,proposalNote_;
    std::chrono::steady_clock::time_point sentAt_{};
    std::shared_ptr<Reply> reply_;
    std::string session_,token_,status_="Not paired.",expectedFeedback_,lastFeedback_;
    std::size_t queued_=0;
    markup::FrameKey sentKey_{};
    std::uint64_t sentTick_=0;
    std::string queuedId_,expectedPatch_,proposalDescription_;
    std::optional<AuthenticatedProposal> proposal_,heldProposal_;
    std::string heldSha_;
    CodeSink codeSink_;
    std::optional<Pending> pendingReceipt_;
    std::optional<Json> patchState_;
    std::string patchStateId_;
    std::vector<Pending> pendingLocal_;
    std::chrono::steady_clock::time_point nextLocal_{};
    std::chrono::steady_clock::time_point nextReceipt_{};
    std::chrono::steady_clock::time_point nextPoll_{};
};
} // namespace nemi::agent_bridge
#endif
