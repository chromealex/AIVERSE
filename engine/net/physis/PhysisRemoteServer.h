// PHYSIS Stage 25: authenticated server-side reliable edit ingress.
// Actual Conn authentication is the host's responsibility, not Command.player.
// Compatible with any net::Conn (UDP, WebSocket or in-process loopback).
#pragma once
#include "PhysisRemoteProtocol.h"
#include <algorithm>
#include <cstdint>
#include <functional>
#include <exception>
#include <iterator>
#include <map>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace nemi::physis::remote {

class ServerGateway {
public:
    static constexpr std::size_t kMaxEntries=256;
    struct Key {
        std::string principal;
        std::uint64_t instance=0, request=0;
        bool operator<(const Key& rhs) const {
            return std::tie(principal,instance,request) <
                   std::tie(rhs.principal,rhs.instance,rhs.request);
        }
    };
    struct Entry {
        net::Bytes originalFrame;
        Receipt receipt{};
        std::uint64_t expectedRevision=0;
        std::map<std::string,std::pair<AuthoredFieldKind,std::string>> desired;
        std::uint32_t observedTick=0;
        std::uint64_t lastTouchedMs=0;
    };

    const std::map<Key,Entry>& entries() const { return entries_; }
    // Enforce the game-specific PHYSIS command ID in privileged endpoints.
    // Legacy direct gateways still rely on explicit host canWrite ACL.
    void setReservedCommandType(std::uint16_t type) {reservedCommandType_=type;}

    // The host can install a durable journal writer BEFORE opening its admin
    // endpoint. Every new submission is journaled as intent BEFORE enqueue;
    // writer failures fail closed. Snapshot persistence for statuses is
    // best-effort AFTER enqueue (intent remains on disk if post-write fails).
    using JournalWriter=std::function<bool(const std::map<Key,Entry>&,
                                            std::string*)>;
    void setJournalWriter(JournalWriter writer) {journalWriter_=std::move(writer);}
    bool restoreJournal(std::map<Key,Entry> saved,std::string* error=nullptr) {
        if(saved.size()>kMaxEntries) {
            return protocolError(error,101);
        }
        for(const auto& [key,entry]:saved) {
            Packet packet;
            if(key.principal.empty() || !key.instance || !key.request ||
               !decode(entry.originalFrame,packet) ||
               packet.kind!=Message::Submit ||
               packet.clientInstance!=key.instance ||
               packet.requestId!=key.request ||
               (reservedCommandType_ &&
                packet.command.type!=reservedCommandType_))
                return protocolError(error,102);
        }
        // Stage 26 recovery: a Queued receipt persisted BEFORE an ECS tick
        // is not evidence that the command survived a server restart.
        // Pending Simulation commands are outside the journal and may have
        // vanished with the process. Reconcile against the restored World
        // first; if the edit was not applied, the SAME authenticated Submit
        // can safely requeue its original expected revision. Never emit a
        // terminal Rejected just because the old scheduled tick elapsed.
        for(auto& [key,entry]:saved) {
            if(entry.receipt.result==Result::Queued) {
                entry.receipt.result=Result::Unknown;
                entry.receipt.scheduledTick=0;
                entry.receipt.detail=fledge::edits::words(48);
            }
        }
        entries_=std::move(saved);
        if(error)error->clear();
        return true;
    }
    bool persistJournal(std::string* error=nullptr) const {
        if(!journalWriter_)return true; // legacy in-memory mode
        try{return journalWriter_(entries_,error);}
        catch(const std::exception& e) {
            if(error)*error=e.what();
            return false;
        }
    }


    // Must be called after each authoritative Simulation::step, independent
    // of connection liveness. Pending queue state is not gameplay authority.
    void observe(const Simulation& sim) {
        if(!sim.hasLocalAuthority())return;
        const auto* state=sim.world().resourceConst<FieldRuntimeState>();
        bool changed=false;
        for(auto& [key,entry]:entries_) {
            const bool same=state && state->revision==entry.expectedRevision+1 && matches(*state,entry.desired);
            const auto now=fledge::edits::observe(rowOf(entry),state!=nullptr,state?state->revision:0,sim.tick(),same);
            if(!now.text)continue;
            entry.receipt.result=Result(now.result);
            entry.receipt.revision=now.revision;
            entry.receipt.detail=fledge::edits::words(now.text);
            changed=true;
        }
        if(changed) {
            std::string error;
            if(!persistJournal(&error))journalHealthy_=false;
        }
    }

    bool journalHealthy() const {return journalHealthy_;}
    // Privileged endpoint lost ownership of its lock path. Keep failure
    // sticky: restarting/reconciling is required before admitting edits.
    void suspendJournal() {journalHealthy_=false;}


    template<class ReadAcl,class WriteAcl>
    void poll(Simulation& simulation,net::Conn& authenticatedConn,
              const std::string& authenticatedPrincipal,
              ReadAcl&& canRead,WriteAcl&& canWrite,
              std::uint64_t nowMs) {
        authenticatedConn.update(nowMs);
        observe(simulation);
        net::Bytes wire;
        int processed=0;
        // Bound unauthenticated flood cost, even if Conn has many frames.
        while(processed++<64 && authenticatedConn.recv(wire)) {
            Packet request;
            if(!decode(wire,request)) continue;
            if(request.kind==Message::Receipt) continue;
            Packet reply;
            reply.kind=Message::Receipt;
            reply.clientInstance=request.clientInstance;
            reply.requestId=request.requestId;
            reply.receipt=answer(simulation,authenticatedPrincipal,request,wire,canRead,canWrite,nowMs);
            // A receipt that exists only in RAM is not a durable ACK.
            // In particular, observe() may have applied ECS successfully but
            // failed to persist the Applied transition. Never advertise a
            // confirmed Queued/Applied outcome until the journal is healthy.
            // The authority must stop new edits; the current ECS revision can
            // still be inspected for reconciliation after a safe restart.
            if(!journalHealthy_ &&
               (reply.receipt.result==Result::Queued ||
                reply.receipt.result==Result::Applied)) {
                reply.receipt.result=Result::Unknown;
                reply.receipt.scheduledTick=0;
                reply.receipt.detail=fledge::edits::words(67);
            }
            net::Bytes response;
            if(encode(reply,response))authenticatedConn.send(response);
        }
    }

private:
    static fledge::edits::Entry rowOf(const Entry& e) {
        return {e.expectedRevision,e.receipt.revision,e.lastTouchedMs,e.receipt.scheduledTick,e.observedTick,int32_t(e.receipt.result),0};
    }
    void persist() {
        std::string error;
        if(!persistJournal(&error))journalHealthy_=false;
    }

    // field_edits.fdg decides what a request gets; here are the world, the permissions and the journal.
    template<class ReadAcl,class WriteAcl>
    Receipt answer(Simulation& simulation,const std::string& principal,const Packet& request,const net::Bytes& wire,
                   ReadAcl&& canRead,WriteAcl&& canWrite,std::uint64_t nowMs) {
        using namespace fledge::edits;
        const auto existing=entries_.find({principal,request.clientInstance,request.requestId});
        const bool known=existing!=entries_.end();
        int facts=(journalHealthy_ ? kHealthy : 0)|(known ? kKnown : 0)|(hasPendingEdit() ? kBusy : 0);
        if(request.kind==Message::Query)facts|=kAsks;
        if(!reservedCommandType_ || request.command.type==reservedCommandType_)facts|=kFits;
        if(!principal.empty() && canRead(principal))facts|=kReads;
        if(simulation.hasLocalAuthority())facts|=kRules;
        constexpr int kMayAsk=kReads|kRules|kFits;
        if(!(facts&kAsks) && (facts&kMayAsk)==kMayAsk && canWrite(principal,request.command))facts|=kWrites;
        if(known && existing->second.originalFrame==wire)facts|=kSame;
        const auto say=[](int result,int text) {
            Receipt r;
            r.result=Result(result);r.detail=words(text);
            return r;
        };
        const auto* state=simulation.world().resourceConst<FieldRuntimeState>();
        const auto a=fledge::edits::answer(facts,known ? int32_t(existing->second.receipt.result) : 0);
        if(a.step==Step::Say) {
            Receipt r=say(a.result,a.text);
            if((facts&kReads) && (facts&kRules) && (facts&kAsks) && state)r.revision=state->revision;
            return r;
        }
        std::uint32_t tick=0;
        std::string error;
        const auto queued=[&](std::uint64_t revision,int text) {
            Receipt r=say(int32_t(Result::Queued),text);
            r.scheduledTick=tick;r.revision=revision;
            return r;
        };
        if(a.step!=Step::Admit) {
            Entry& entry=existing->second;
            entry.lastTouchedMs=nowMs;
            // An intent persisted BEFORE enqueue may have been
            // interrupted by server crash. Retry only this exact
            // authorized original frame and revision, never a
            // different request with the same ID.
            if(a.step==Step::Requeue && state && state->revision==entry.expectedRevision &&
               admitAuthorizedFieldEdit(simulation,request.command,request.command.type,principal,canWrite,tick,&error)) {
                entry.receipt=queued(entry.expectedRevision,66);
                Receipt r=entry.receipt;
                persist();
                return r;
            }
            return entry.receipt;
        }
        if(!makeRoom(nowMs))return say(int32_t(Result::Rejected),60);
        FieldEditBatch edit;
        if(!decodeFieldEditCommand(request.command,edit,&error))return say(int32_t(Result::Rejected),61);
        // Persist an INTENT before allowing any Simulation
        // submission. A crash before enqueue then leaves a
        // recoverable unresolved request, not a missing ID.
        const Key key{principal,request.clientInstance,request.requestId};
        Entry& entry=entries_[key];
        entry.originalFrame=wire;
        entry.expectedRevision=edit.expectedRevision;
        entry.observedTick=simulation.tick();
        entry.lastTouchedMs=nowMs;
        for(const auto& field:edit.desired)
            entry.desired.emplace(field.id,std::make_pair(field.kind,authoredFingerprint(field)));
        entry.receipt=say(int32_t(Result::Unknown),62);
        entry.receipt.revision=edit.expectedRevision;
        if(!persistJournal(&error)) {
            entries_.erase(key);
            journalHealthy_=false;
            return say(int32_t(Result::Rejected),63);
        }
        // Explicitly refuse client-controlled CommandSinks on
        // authoritative server; this must enter the server's
        // own Simulation command queue, not prediction.
        error.clear();
        Receipt r;
        if(!simulation.hasLocalAuthority())r=say(int32_t(Result::Rejected),51);
        else if(admitAuthorizedFieldEdit(simulation,request.command,request.command.type,principal,canWrite,tick,&error))
            r=queued(edit.expectedRevision,65);
        else r=say(refused(error),64);
        // A refusal is kept as well: the intent exists but no command was accepted.
        entry.receipt=r;
        persist();
        return r;
    }

    bool hasPendingEdit() const {
        return std::any_of(entries_.begin(),entries_.end(),
            [](const auto& pair){
                return pair.second.receipt.result==Result::Queued;
            });
    }
    static bool matches(
      const FieldRuntimeState& state,
      const std::map<std::string,std::pair<AuthoredFieldKind,std::string>>& desired) {
        if(state.byId.size()!=desired.size())return false;
        for(const auto& [id,value]:desired) {
            const auto it=state.byId.find(id);
            if(it==state.byId.end() || it->second.kind!=value.first ||
               it->second.fingerprint!=value.second)return false;
        }
        return true;
    }
    // Terminal receipts remain available for a bounded reconnect window;
    // never evict in-flight requests just to accept new work.
    bool makeRoom(std::uint64_t nowMs) {
        if(entries_.size()<kMaxEntries)return true;
        std::vector<fledge::edits::Entry> rows;
        for(const auto& [key,entry]:entries_)rows.push_back(rowOf(entry));
        const int at=fledge::edits::room(rows,nowMs);
        if(at>=0)entries_.erase(std::next(entries_.begin(),at));
        return at>=0;
    }
    std::map<Key,Entry> entries_;
    JournalWriter journalWriter_;
    bool journalHealthy_=true;
    std::uint16_t reservedCommandType_=0;
};

} // namespace nemi::physis::remote
