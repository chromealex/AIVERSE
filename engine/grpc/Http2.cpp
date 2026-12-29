#include "Http2.h"
#include "engine/fledge/Call.h"
#include <algorithm>

namespace nemi::grpc::h2 {
using namespace nemi::fledge::detail;

namespace {
template <class T> Items one(T &x) { return {&x, 1, sizeof(T)}; }
void add(std::string &out, const uint8_t *from, size_t size) { out.append(reinterpret_cast<const char *>(from), size); }
template <class List> void add(std::string &out, const List &bytes) { add(out, bytes.ptr, size_t(bytes.len)); }
Items bytesOf(const std::string &s) { return {const_cast<char *>(s.data()), std::min(s.size(), kMost), 1}; }
} // namespace

Connection::Connection(bool client, Handler *handler) : handler_(handler), streams_(4) {
    const auto link = nemi_fdg_link_start(client);
    static_assert(sizeof link == sizeof link_);
    std::memcpy(&link_, &link, sizeof link_);
}

void Connection::start(std::string &out) {
    const SmallMemory memory;
    add(out, nemi_fdg_link_hello(link_.client));
}

uint32_t Connection::newStreamId() {
    const uint32_t sid = uint32_t(link_.next);
    link_.next += 2;
    return sid;
}

void Connection::makeRoom() {
    if (size_t(link_.open) == streams_.size())
        streams_.resize(streams_.size() * 2);
}

void Connection::sendHeaders(uint32_t sid, const hpack::HeaderList &headers, bool endStream, std::string &out) {
    makeRoom();
    std::vector<fl_str> list;
    list.reserve(headers.size() * 2);
    size_t room = 0;
    for (const auto &[name, value] : headers) {
        list.push_back(given(name));
        list.push_back(given(value));
        room += name.size() + value.size() + 11;
    }
    room += 9 * (room / 16384 + 2);
    const size_t from = out.size();
    out.resize(from + room);
    const int n = nemi_fdg_link_heads(one(link_), items(std::span(streams_)), sid, {list.data(), int64_t(list.size())}, endStream,
                                      Items{out.data() + from, room, 1});
    out.resize(from + size_t(n));
}

void Connection::sendData(uint32_t sid, std::string_view data, bool endStream, std::string &out) {
    if (nemi_fdg_link_say(one(link_), items(std::span(streams_)), sid, int64_t(data.size()), endStream))
        send(sid, data, out);
}

bool Connection::streamPending(uint32_t sid) const {
    return nemi_fdg_link_waiting(value(link_), items(std::span(streams_)), sid);
}

void Connection::flush(std::string &out) {
    if (!waiting_.empty())
        send(0, {}, out);
}

void Connection::send(uint32_t sid, std::string_view fresh, std::string &out) {
    struct Cut {
        int64_t id;
        int32_t size;
        bool last;
    } cuts[16];
    uint8_t starts[16 * 9];
    if (const auto it = waiting_.find(sid); it != waiting_.end()) { // what waits goes first
        it->second.bytes += fresh;
        fresh = {};
    }
    int n;
    do {
        n = nemi_fdg_link_cuts(one(link_), items(std::span(streams_)), items(std::span(cuts)), items(std::span(starts)));
        for (int i = 0; i < n; ++i) {
            const size_t size = size_t(cuts[i].size);
            add(out, starts + i * 9, 9);
            const auto it = waiting_.find(uint32_t(cuts[i].id));
            if (it == waiting_.end()) {
                out += fresh.substr(0, size);
                fresh.remove_prefix(size);
                continue;
            }
            Waiting &w = it->second;
            out.append(w.bytes, w.at, size);
            w.at += size;
            if (w.at == w.bytes.size())
                waiting_.erase(it);
        }
    } while (n == 16);
    if (!fresh.empty())
        waiting_[sid].bytes = fresh;
}

void Connection::reset(uint32_t sid, uint32_t code, std::string &out) {
    uint8_t bytes[13];
    nemi_fdg_link_reset(one(link_), items(std::span(streams_)), sid, code, items(std::span(bytes)));
    waiting_.erase(sid);
    add(out, bytes, sizeof bytes);
}

void Connection::goaway(uint32_t code, const std::string &debug, std::string &out) {
    const SmallMemory memory;
    add(out, nemi_fdg_link_away(value(link_), code, given(debug)));
}

void Connection::ping(std::string &out) {
    const SmallMemory memory;
    add(out, nemi_fdg_link_ping());
}

bool Connection::fail(int fault, std::string &out) {
    const SmallMemory memory;
    error_ = text(nemi_fdg_link_fault(fault));
    goaway(uint32_t(nemi_fdg_link_fault_code(fault)), error_, out);
    return false;
}

bool Connection::receive(std::string &inbox, std::string &out) {
    constexpr int kBadHeaders = 16; // in `fault` of grpc_link.fdg
    uint8_t answer[256];
    size_t at = 0;
    bool ok = true;
    for (bool more = true; ok && more;) {
        const auto step = nemi_fdg_link_hear(one(link_), items(std::span(streams_)), bytesOf(inbox), int32_t(at), items(std::span(answer)));
        add(out, answer, size_t(step.said));
        at = size_t(step.used);
        const uint32_t sid = uint32_t(step.id);
        const auto part = [&] { return std::string_view(inbox).substr(size_t(step.start), size_t(step.size)); };
        switch (step.event) {
        case LinkEvent_Nothing: more = false; break;
        case LinkEvent_Room: makeRoom(); break;
        case LinkEvent_Said: break;
        case LinkEvent_Data: handler_->onData(sid, part(), step.last); break;
        case LinkEvent_HeadsPart: headerBlock_ += part(); break;
        case LinkEvent_Heads: {
            hpack::HeaderList list;
            if (headerBlock_.empty()) {
                ok = decoder_.decode(part(), list);
            } else {
                headerBlock_ += part();
                ok = decoder_.decode(headerBlock_, list);
                headerBlock_.clear();
            }
            if (!ok)
                fail(kBadHeaders, out);
            else if (step.known)
                handler_->onHeaders(sid, std::move(list), step.last);
            break;
        }
        case LinkEvent_Reset:
            waiting_.erase(sid);
            handler_->onReset(sid, uint32_t(step.code));
            break;
        case LinkEvent_Away: handler_->onGoaway(sid, uint32_t(step.code), std::string(part())); break;
        default: ok = fail(int(step.code), out); break;
        }
    }
    inbox.erase(0, at);
    if (ok)
        flush(out);
    return ok;
}

} // namespace nemi::grpc::h2
