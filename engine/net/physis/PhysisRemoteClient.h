// PHYSIS Stage 25: reliable remote editor request client.
// Uses existing net::Conn; connection identity/TLS credentials come from host.
// One outstanding edit at a time to preserve revision order and avoid races.
#pragma once
#include "PhysisRemoteProtocol.h"
#include <cstdint>
#include <limits>
#include <string>
#include <utility>

namespace nemi::physis::remote {

enum class ClientStatus : std::uint8_t {
    Idle, Offline, AwaitingReceipt, Queued, Applied,
    Rejected, Conflict, Denied, Uncertain
};

class RemoteClient {
public:
    // Host must supply a nonzero randomly generated client instance ID that
    // survives reconnect. Do NOT derive this token from std::hash or a name.
    explicit RemoteClient(std::uint64_t clientInstance) {desk_.editor=clientInstance;}
    std::uint64_t instance() const {return desk_.editor;}
    ClientStatus status() const {return ClientStatus(desk_.status);}
    const Receipt& receipt() const {return receipt_;}
    std::uint64_t requestId() const {return desk_.request;}
    std::uint64_t nextRequestId() const {return desk_.next;}
    bool hasRemoteRevision() const {return desk_.known;}
    std::uint64_t remoteRevision() const {return desk_.revision;}
    bool probingRevision() const {return desk_.probe!=0;}
    // Query a fresh, never-used request ID. The server's Unknown response
    // contains its authoritative CURRENT revision. This is discovery, not
    // a command, and requires the authenticated host's read permission.
    bool requestRevision() {return fledge::edits::ask(desk_);}
    bool unresolved() const {
        return desk_.request && (receipt_.result==Result::Unknown || receipt_.result==Result::Queued);
    }
    bool waiting() const {
        return unresolved() && status()!=ClientStatus::Uncertain;
    }

    bool begin(const FieldEditBatch& edit,std::uint16_t hostCommandType,
               std::uint8_t authorizedClientSlot,
               std::string* error=nullptr) {
        if(const int fault=fledge::edits::mayBegin(desk_,authorizedClientSlot,hostCommandType))
            return protocolError(error,fault);
        Command command;
        if(!encodeFieldEditCommand(edit,hostCommandType,command,error))return false;
        command.player=authorizedClientSlot;
        command.tick=0;command.seq=0;
        Packet packet;
        packet.kind=Message::Submit;
        packet.clientInstance=desk_.editor;
        packet.requestId=desk_.next++;
        packet.command=std::move(command);
        net::Bytes encoded;
        if(!encode(packet,encoded,error))return false;
        start(std::move(packet),false);
        if(error)error->clear();
        return true;
    }

    // Persist this exact request envelope from application-owned secure
    // storage; restoring it after process restart preserves the same IDs.
    net::Bytes exportOutstanding() const {
        net::Bytes raw;
        if(unresolved())(void)encode(active_,raw);
        return raw;
    }
    bool restoreOutstanding(const net::Bytes& raw,std::string* error=nullptr) {
        Packet restored;
        if(!decode(raw,restored,error))return false;
        if(restored.kind!=Message::Submit ||
           restored.clientInstance!=desk_.editor ||
           restored.requestId==std::numeric_limits<std::uint64_t>::max() ||
           restored.command.player==0)
            return protocolError(error,32);
        FieldEditBatch decoded;
        if(!decodeFieldEditCommand(restored.command,decoded,error))return false;
        start(std::move(restored),true); // query first: an earlier process might have submitted
        if(error)error->clear();
        return true;
    }

    // A connection loss never lifts the wait for an explicit retry.
    void disconnected() {fledge::edits::link(desk_,false);}
    // Explicit user action after an indeterminate network timeout.
    // Original request ID/payload are preserved. If an already-Applied
    // request's verification timed out, only Query it; never resend Submit.
    void retry() {fledge::edits::retry(desk_);}

    void poll(net::Conn& conn,std::uint64_t nowMs) {
        conn.update(nowMs);
        const bool up=conn.state()==net::ConnState::Connected;
        fledge::edits::link(desk_,up);
        if(!up)return;
        net::Bytes wire;
        int maxReceive=64;
        while(maxReceive-- > 0 && conn.recv(wire)) {
            const auto message=fledge::edits::read(wire);
            if(message.fault || message.kind!=int32_t(Message::Receipt))continue;
            Receipt told=receiptOf(message,wire);
            const auto text=fledge::edits::heard(desk_,message,told.detail,nowMs);
            if(text==fledge::edits::Text::Stays)continue;
            if(text==fledge::edits::Text::None)told=Receipt{};
            if(text==fledge::edits::Text::Missing)told.detail=fledge::edits::words(fledge::edits::kMissing);
            receipt_=std::move(told);
        }
        // Backoff is only network timing, never fed into deterministic ECS.
        const int send=fledge::edits::due(desk_,nowMs);
        net::Bytes bytes;
        Packet question;
        question.kind=Message::Query;
        question.clientInstance=desk_.editor;
        question.requestId=desk_.probe;
        if((send&fledge::edits::kProbe) && encode(question,bytes))conn.send(bytes);
        question.requestId=desk_.request;
        if(!(send&(fledge::edits::kQuery|fledge::edits::kEdit)))return;
        if(encode(send&fledge::edits::kQuery ? question : active_,bytes)) {conn.send(bytes);return;}
        fledge::edits::unsent(desk_);
        receipt_.result=Result::Rejected;
        receipt_.detail=fledge::edits::words(fledge::edits::kUnwritable);
    }

private:
    void start(Packet packet,bool sent) {
        fledge::edits::begin(desk_,packet.requestId,sent);
        active_=std::move(packet);
        receipt_=Receipt{};
    }
    fledge::edits::Desk desk_;   // what is asked and when; changed only by field_edits.fdg
    Packet active_;              // the edit of desk_.request
    Receipt receipt_{};
};

} // namespace nemi::physis::remote
