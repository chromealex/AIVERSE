#include "Http1.h"
#include "Transport.h"
#include "engine/fledge/Call.h"
#include "engine/fledge/NetWeb.h"
#include <random>

namespace nemi::grpc::http1 {
using namespace nemi::fledge::detail;

namespace {
template <class T> Items one(T &x) { return {&x, 1, sizeof(T)}; }
} // namespace

Parser::Parser(bool response) {
    const auto state = nemi_fdg_http_start(response);
    static_assert(sizeof state == sizeof state_);
    std::memcpy(&state_, &state, sizeof state_);
}

Parser::Result Parser::fail(int fault) {
    const SmallMemory memory;
    error_ = text(nemi_fdg_http_fault(fault));
    return Result::Error;
}

Parser::Result Parser::feed(std::string &inbox, bool headOnly) {
    if (state_.stage == HttpStage_Head) {
        HttpTake take{};
        HeadLine first[16];
        std::vector<HeadLine> more;
        std::span<HeadLine> lines(first);
        const Items bytes{inbox.data(), std::min(inbox.size(), kMost), 1};
        size_t n = size_t(nemi_fdg_http_head(one(state_), bytes, headOnly, one(take), items(lines)));
        if (n > lines.size()) {
            more.resize(n);
            lines = more;
            n = size_t(nemi_fdg_http_head(one(state_), bytes, headOnly, one(take), items(lines)));
        }
        if (take.fault)
            return fail(take.fault);
        if (!n)
            return Result::NeedMore;
        msg_.status = state_.status;
        const auto part = [&](int at, int size) { return inbox.substr(size_t(at), size_t(size)); };
        (state_.answer ? msg_.reason : msg_.method) = part(lines[0].name, lines[0].name_size);
        msg_.target = part(lines[0].value, lines[0].value_size);
        msg_.headers.reserve(n - 1);
        for (const HeadLine &l : lines.subspan(1, n - 1))
            msg_.headers.emplace_back(part(l.name, l.name_size), part(l.value, l.value_size));
        inbox.erase(0, size_t(take.used));
        if (state_.stage == HttpStage_Ready)
            return Result::Head;
    }
    size_t at = 0;
    int fault = 0;
    while (state_.stage != HttpStage_Ready) {
        const auto take = nemi_fdg_http_body(one(state_), Items{inbox.data(), std::min(inbox.size(), kMost), 1}, int32_t(at));
        msg_.body.append(inbox, size_t(take.start), size_t(take.size));
        at += size_t(take.used);
        fault = take.fault;
        if (!take.used)
            break;
    }
    inbox.erase(0, at);
    if (fault)
        return fail(fault);
    return state_.stage == HttpStage_Ready ? Result::Complete : Result::NeedMore;
}

Parser::Result Parser::finishOnClose() {
    if (state_.stage == HttpStage_Body && state_.rest < 0)
        state_.stage = HttpStage_Ready;
    return state_.stage == HttpStage_Ready ? Result::Complete : fail(6);
}

} // namespace nemi::grpc::http1

namespace nemi::grpc::ws {
using namespace nemi::fledge::detail;

namespace {
std::mt19937 &rng() {
    static std::mt19937 r{std::random_device{}()};
    return r;
}
template <class T> Items one(T &x) { return {&x, 1, sizeof(T)}; }
} // namespace

void writeFrame(std::string &out, uint8_t opcode, std::string_view payload, bool masked) {
    uint32_t masks = masked ? uint32_t(rng()()) : 0;
    const size_t from = out.size();
    out.resize(from + payload.size() + 14);
    const int size = nemi_fdg_web_frame_into(opcode, Items{const_cast<char *>(payload.data()), payload.size(), 1}, !masked, one(masks),
                                             Items{out.data() + from, out.size() - from, 1});
    out.resize(from + size_t(size));
}

int readFrame(std::string &inbox, Frame &f, bool expectMasked, size_t maxPayload) {
    auto *p = reinterpret_cast<uint8_t *>(inbox.data());
    const auto found = nemi_fdg_web_first_frame(Items{p, std::min(inbox.size(), kMost), 1}, expectMasked, int64_t(maxPayload));
    if (found.start <= 0)
        return found.start;
    f.fin = found.last;
    f.opcode = p[0] & 0x0f;
    const size_t start = size_t(found.start), size = size_t(found.size);
    f.payload.assign(inbox, start, size);
    if (expectMasked)
        for (size_t i = 0; i < size; ++i)
            f.payload[i] = char(uint8_t(f.payload[i]) ^ p[start - 4 + (i & 3)]);
    inbox.erase(0, start + size);
    return 1;
}

std::string randomKey() {
    std::string raw(16, '\0');
    for (char &c : raw)
        c = char(rng()() & 0xff);
    return base64Encode(raw);
}

std::string acceptFor(const std::string &key) {
    return nemi::fledge::web::acceptKey(key);
}

} // namespace nemi::grpc::ws
