#pragma once
// Android debug transport only until the other HTTPS backends implement
// the same constrained request guarantees. No game authority or auto apply.
#if defined(__ANDROID__) && !defined(NDEBUG) && defined(AIVERSE_BRIDGE_ORIGIN)
#include "engine/data/Json.h"
#include "engine/livepatch/LivePatchSession.h"
#include "engine/pack/http/HttpRequest.h"
#include "engine/pack/Sha256.h"
#include "engine/meta/Encoding.h"
#include "engine/markup/MarkupSession.h"
#include <chrono>
#include <mutex>
#include <memory>
#include <stdexcept>

namespace aiverse::agent_bridge {
class DeviceClient {
    enum class Op { Pair, Feedback, Poll };
    struct Reply {
        std::mutex lock;
        bool done=false;
        pack::HttpReply result;
    };
public:
    bool paired()const noexcept{return !token_.empty();}
    bool busy()const noexcept{return bool(reply_);}
    const std::string& status()const noexcept{return status_;}
    std::size_t queued()const noexcept{return queued_;}
    const std::string& lastFeedback()const noexcept{return lastFeedback_;}
    bool pair(std::string code) {
        if(paired()||busy()||!livepatch::hexId(code,32))return false;
        Json j=Json::object();j.set("code",Json::string(std::move(code)));
        j.set("build",Json::string(AIVERSE_BRIDGE_BUILD));
        j.set("project",Json::string(AIVERSE_BRIDGE_PROJECT));
        return request(Op::Pair,"/v1/pair",j);
    }
    void disconnect() {
        // Drop the UI's reference only. The worker owns its result; late
        // callbacks cannot pair or mutate this replacement local session.
        reply_.reset();token_.clear();session_.clear();lastFeedback_.clear();
        queued_=0;status_="Disconnected. New pairing requires a new development session.";
    }
    bool send(markup::FrameKey key,std::uint64_t tick,const std::string& task,
              const std::vector<std::uint8_t>& original,const std::vector<std::uint8_t>& marked) {
        constexpr std::size_t maxImage=8u*1024u*1024u;
        if(!paired()||busy()||!key.valid()||key.epoch>INT64_MAX||key.serial>INT64_MAX||
           tick>INT64_MAX||task.empty()||task.size()>128u*1024u||original.empty()||marked.empty()||
           original.size()>maxImage||marked.size()>maxImage)return false;
        // Deterministic retry ID: digest of exact frame and payload in this
        // paired session. Server checks duplicate contents independently.
        Json j=Json::object();
        j.set("epoch",Json::number(int64_t(key.epoch)));j.set("serial",Json::number(int64_t(key.serial)));
        j.set("tick",Json::number(int64_t(tick)));
        // No real LivePatch owner bound yet; revision zero is the sole
        // supported scope. Do not fetch/apply proposals as native code.
        j.set("revision",Json::number(int64_t(0)));j.set("task",Json::string(task));
        j.set("original",Json::string(meta::enc::base64(original.data(),original.size())));
        j.set("marked",Json::string(meta::enc::base64(marked.data(),marked.size())));
        const auto text=j.dump(-1);
        pack::Sha256 hash;hash.update(session_.data(),session_.size());hash.update(text.data(),text.size());
        const auto bytes=hash.finish();
        expectedFeedback_=pack::toHex(bytes.data(),16);
        j.set("feedback_id",Json::string(expectedFeedback_));
        return request(Op::Feedback,"/v1/feedback",j);
    }
    void update(bool pollAllowed) {
        if(reply_) {
            pack::HttpReply r;
            {
                std::lock_guard guard(reply_->lock);
                if(!reply_->done)return;
                r=std::move(reply_->result);
            }
            reply_.reset();
            if(r.status!=200) {
                status_="Bridge request refused or unavailable.";
                // Session may have expired/revoked; user explicitly disconnects.
            }else try{
                const Json result=Json::parse(r.body);
                if(op_==Op::Pair) {
                    const auto id=result.getStr("session"),token=result.getStr("device_token");
                    if(!livepatch::hexId(id,32)||!livepatch::hexId(token,64)||
                       result.getStr("build")!=AIVERSE_BRIDGE_BUILD||
                       result.getStr("project")!=AIVERSE_BRIDGE_PROJECT||
                       result.getInt("expires",0)<=0)throw std::runtime_error("scope");
                    session_=id;token_=token;status_="Paired with development session.";
                } else if(op_==Op::Feedback) {
                    if(result.getStr("feedback_id")!=expectedFeedback_)throw std::runtime_error("receipt");
                    lastFeedback_=expectedFeedback_;status_="Feedback received by bridge. Agent must read it.";
                } else {
                    if(!result.isArray()||result.size()>128)throw std::runtime_error("queue");
                    queued_=0;
                    for(const auto& item:result.items())
                        if(item.getStr("feedback")==lastFeedback_&&!lastFeedback_.empty()&&
                           item.getStr("status")=="queued")++queued_;
                }
            }catch(...) {status_="Invalid bridge reply; no changes applied.";}
        }
        const auto now=std::chrono::steady_clock::now();
        if(pollAllowed&&paired()&&!lastFeedback_.empty()&&!busy()&&now>=nextPoll_) {
            nextPoll_=now+std::chrono::seconds(5);
            request(Op::Poll,"/v1/patches",Json::object());
        }
    }
private:
    bool request(Op op,const char* route,const Json& data) {
        if(busy())return false;
        pack::HttpCall call;
        call.method="POST";call.url=std::string(AIVERSE_BRIDGE_ORIGIN)+route;
        call.headers.emplace_back("Content-Type","application/json");
        if(op!=Op::Pair)call.headers.emplace_back("Authorization","Bearer "+token_);
        call.body=data.dump(-1);call.timeoutMs=15000;
        call.forbidRedirects=true;call.maxReplyBytes=2u*1024u*1024u;
        auto slot=std::make_shared<Reply>();
        if(!pack::httpRequest(call,[slot](pack::HttpReply result){
            std::lock_guard guard(slot->lock);
            slot->result=std::move(result);slot->done=true;
        })) {status_="HTTPS unavailable.";return false;}
        reply_=std::move(slot);op_=op;
        if(op!=Op::Poll)status_="Sending request...";
        return true;
    }
    Op op_=Op::Pair;
    std::shared_ptr<Reply> reply_;
    std::string session_,token_,status_="Not paired.",expectedFeedback_,lastFeedback_;
    std::size_t queued_=0;
    std::chrono::steady_clock::time_point nextPoll_{};
};
} // namespace aiverse::agent_bridge
#endif
