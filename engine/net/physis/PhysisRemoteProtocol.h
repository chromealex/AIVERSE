// PHYSIS Stage 25: versioned remote editor envelopes over net::Conn.
// Independent of game-module gameplay input, editor GUI and platform transport.
// The bytes, the rules of both sides and the texts are Fledge (engine/fledge/field_edits.fdg).
#pragma once
#include "engine/physis/PhysisFieldRuntime.h"
#include "engine/fledge/FieldEdits.h"
#include "engine/net/Conn.h"
#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <utility>

namespace nemi::physis::remote {
inline constexpr std::size_t kMaxFrame=40u*1024u;
inline constexpr std::size_t kMaxText=240;
// Stable V1 receipt diagnostics: when the durable journal is unavailable,
// Unknown must NOT trigger automatic Submit retries. Keeping this as V1
// receipt detail preserves existing binary layouts and journal schemas.
inline bool journalRetrySuspended(const std::string& detail) {
    return detail==fledge::edits::words(67) || detail==fledge::edits::words(53);
}

enum class Message : std::uint8_t { Submit=1, Query=2, Receipt=3 };
enum class Result : std::uint8_t {
    Unknown=0, Queued=1, Applied=2, Rejected=3, Conflict=4, Denied=5
};
struct Receipt {
    Result result=Result::Unknown;
    std::uint32_t scheduledTick=0;
    std::uint64_t revision=0;
    std::string detail;
};
struct Packet {
    Message kind=Message::Query;
    // Client instance ID comes from secure host randomness, persisted over
    // reconnect; never a permission/identity claim.
    std::uint64_t clientInstance=0, requestId=0;
    Command command{};
    Receipt receipt{};
};
inline Receipt receiptOf(const fledge::edits::Packet& p,std::span<const std::uint8_t> bytes) {
    return {Result(p.result),std::uint32_t(p.planned),p.revision,
            {reinterpret_cast<const char*>(bytes.data())+p.at,std::size_t(p.size)}};
}
inline bool protocolError(std::string* e,int text) {
    if(e)*e=fledge::edits::words(text);
    return false;
}
inline bool encode(const Packet& p,net::Bytes& result,std::string* error=nullptr) {
    ByteWriter command;
    const bool submit=p.kind==Message::Submit && p.clientInstance && p.requestId;
    if(submit) {
        if(p.command.args.empty() || p.command.args.size()>4096)return protocolError(error,24);
        writeCommand(command,p.command);
    }
    fledge::edits::Packet head;
    head.editor=p.clientInstance;head.request=p.requestId;head.kind=int32_t(p.kind);
    head.size=int32_t(submit ? command.buf.size() : p.receipt.detail.size());
    head.result=int32_t(p.receipt.result);head.planned=p.receipt.scheduledTick;head.revision=p.receipt.revision;
    std::array<std::uint8_t,fledge::edits::kHead> front;
    const int size=fledge::edits::write(head,front);
    if(size<0)return protocolError(error,-size);
    const char* detail=p.receipt.detail.data();
    result.clear();
    result.reserve(std::size_t(size+head.size));
    result.insert(result.end(),front.begin(),front.begin()+size);
    if(submit)result.insert(result.end(),command.buf.begin(),command.buf.end());
    else if(p.kind==Message::Receipt)result.insert(result.end(),detail,detail+head.size);
    if(error)error->clear();
    return true;
}
inline bool decode(const net::Bytes& bytes,Packet& output,std::string* error=nullptr) {
    const auto p=fledge::edits::read(bytes);
    if(p.fault && !p.late)return protocolError(error,p.fault);
    Packet candidate;
    candidate.kind=Message(p.kind);
    candidate.clientInstance=p.editor;candidate.requestId=p.request;
    if(candidate.kind==Message::Submit) {
        ByteReader nested(bytes.data()+p.at,std::size_t(p.size));
        candidate.command=readCommand(nested);
        if(!nested.ok()||!nested.atEnd()||candidate.command.args.empty()||
           candidate.command.args.size()>4096)
            return protocolError(error,5);
    } else if(candidate.kind==Message::Receipt)candidate.receipt=receiptOf(p,bytes);
    if(p.fault)return protocolError(error,p.fault);
    output=std::move(candidate);
    if(error)error->clear();
    return true;
}
} // namespace nemi::physis::remote
