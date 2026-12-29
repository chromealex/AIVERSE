#include "Transport.h"
#include "../data/Base64.h"
#include "Tls.h"
#include "engine/fledge/Call.h"

namespace nemi::grpc {
using namespace nemi::fledge::detail;

namespace {
template <class T> Items one(T &x) { return {&x, 1, sizeof(T)}; }
} // namespace

#if !defined(__ANDROID__) && !defined(NEMI_GRPC_JNI_TLS)
void setAndroidJavaVM(void *) {}
#endif

const char *statusName(StatusCode c) {
    static const char *names[] = {"OK", "CANCELLED", "UNKNOWN", "INVALID_ARGUMENT", "DEADLINE_EXCEEDED",
                                  "NOT_FOUND", "ALREADY_EXISTS", "PERMISSION_DENIED", "RESOURCE_EXHAUSTED",
                                  "FAILED_PRECONDITION", "ABORTED", "OUT_OF_RANGE", "UNIMPLEMENTED", "INTERNAL",
                                  "UNAVAILABLE", "DATA_LOSS", "UNAUTHENTICATED"};
    const int i = int(c);
    return i >= 0 && i <= 16 ? names[i] : "UNKNOWN";
}

std::string Status::str() const {
    return message.empty() ? statusName(code) : std::string(statusName(code)) + ": " + message;
}

const std::string *findMetadata(const Metadata &md, std::string_view key) {
    for (const auto &[k, v] : md)
        if (k == key)
            return &v;
    return nullptr;
}

std::string Target::authority() const {
    const bool defaultPort = (tls && port == 443) || (!tls && port == 80);
    const bool v6 = host.find(':') != std::string::npos;
    std::string h = v6 ? "[" + host + "]" : host;
    return defaultPort ? h : h + ":" + std::to_string(port);
}

bool parseTarget(std::string_view url, Target &out) {
    int32_t port = 0;
    bool tls = false;
    const SmallMemory memory;
    const auto parts = texts(nemi_fdg_grpc_target(given(url), one(port), one(tls)));
    out = Target{};
    if (parts.size() != 2)
        return false;
    out.host = parts[0];
    out.pathPrefix = parts[1];
    out.port = uint16_t(port);
    out.tls = tls;
    return true;
}

std::string encodeTimeout(uint64_t ms) {
    const SmallMemory memory;
    return text(nemi_fdg_grpc_timeout(ms));
}

StatusCode statusFromHttp(int http) { return StatusCode(nemi_fdg_grpc_from_http(http)); }

std::string percentEncode(std::string_view s) {
    std::string out(s.size() * 3, '\0');
    out.resize(size_t(nemi_fdg_grpc_escaped(given(s), Items{out.data(), out.size(), 1})));
    return out;
}

std::string percentDecode(std::string_view s) {
    std::string out(s);
    out.resize(size_t(nemi_fdg_grpc_unescaped(Items{out.data(), out.size(), 1})));
    return out;
}

std::string base64Encode(std::string_view in) { return data::base64Encode(in); }

bool base64Decode(std::string_view in, std::string &out) { return data::base64DecodeLenient(in, out); }

namespace detail {

void Deframer::feed(std::string_view bytes) {
    if (piece_ == pieceCount_ && pos_ > 0) {
        buf_.erase(0, pos_);
        pos_ = 0;
    }
    buf_.append(bytes.data(), bytes.size());
}

bool Deframer::find() {
    piece_ = pieceCount_ = 0;
    if (buffered() >= 5)
        pieceCount_ = nemi_fdg_grpc_pieces(Items{buf_.data(), std::min(buf_.size(), kMost), 1}, int32_t(pos_), items(std::span(pieces_)));
    return pieceCount_ > 0;
}

// The piece stays, for whoever asks again.
Deframer::Result Deframer::refused(uint8_t kind, std::string *error) {
    static_assert(PieceKind_Message == 0 && PieceKind_Block == 1);
    if (error)
        *error = kind == PieceKind_Packed ? "compressed messages are not supported (we advertise identity only)"
                                          : "message larger than " + std::to_string(kMaxMessageBytes) + " bytes";
    return Result::Error;
}

Metadata parseHeaderBlock(std::string_view block) {
    std::string d(block);
    HeadLine first[16];
    std::vector<HeadLine> more;
    std::span<HeadLine> lines(first);
    const Items bytes{d.data(), std::min(d.size(), kMost), 1};
    const size_t n = size_t(nemi_fdg_grpc_lines(bytes, items(lines)));
    if (n > lines.size()) {
        more.resize(n);
        lines = more;
        nemi_fdg_grpc_lines(bytes, items(lines));
    }
    Metadata md;
    md.reserve(n);
    for (const HeadLine &l : lines.first(n))
        md.emplace_back(d.substr(size_t(l.name), size_t(l.name_size)), d.substr(size_t(l.value), size_t(l.value_size)));
    return md;
}

void writeHeaderBlock(const Metadata &md, std::string &out) {
    for (const auto &[k, v] : md) {
        out += k;
        out += ": ";
        out += v;
        out += "\r\n";
    }
}

void decodeBinaryValues(Metadata &md) {
    for (auto &[k, v] : md) {
        if (k.size() > 4 && k.compare(k.size() - 4, 4, "-bin") == 0) {
            std::string raw;
            if (base64Decode(v, raw))
                v = std::move(raw);
        }
    }
}

namespace {
struct Row { // names and values in turn
    std::vector<fl_str> list;
    explicit Row(const Metadata &md) {
        list.reserve(md.size() * 2);
        for (const auto &[k, v] : md) {
            list.push_back(given(k));
            list.push_back(given(v));
        }
    }
    operator fl_arr_str() { return {list.data(), int64_t(list.size())}; }
};

Metadata pairs(const fl_arr_str &list, int64_t from) {
    Metadata md;
    md.reserve(size_t(list.len / 2));
    for (int64_t i = from; i + 1 < list.len; i += 2)
        md.emplace_back(text(list.ptr[i]), text(list.ptr[i + 1]));
    return md;
}

template <class Ask> Heard heard(Ask ask, bool plain = false) {
    const ThreadMemory memory;
    Answer answer{};
    const fl_arr_str list = ask(one(answer));
    Heard h;
    h.goesOn = answer.kind == AnswerKind_GOES_ON;
    if (h.goesOn) {
        h.heads = pairs(list, 0);
        decodeBinaryValues(h.heads);
        return h;
    }
    const std::string why = text(list.ptr[0]);
    h.status = {StatusCode(answer.code), answer.kind == AnswerKind_SAID ? percentDecode(why) : why, pairs(list, 1)};
    if (!plain)
        decodeBinaryValues(h.status.trailers);
    return h;
}
} // namespace

Heard heardH2(const Metadata &heads, bool later, bool last, bool rest) {
    return heard([&](Items out) { return nemi_fdg_answer_h2(Row(heads), later, last, rest, out); });
}
Heard heardWeb(const Metadata &heads, int status, const std::string *reason) {
    return heard([&](Items out) { return nemi_fdg_answer_web(Row(heads), status, given(reason ? std::string_view(*reason) : ""), !reason, out); });
}
Status heardEnd(const Metadata &heads, std::string_view missing, bool plain) {
    return heard([&](Items out) { return nemi_fdg_answer_end(Row(heads), given(missing), out); }, plain).status;
}
Heard heardBridge(const Metadata &heads, bool seen) {
    return heard([&](Items out) { return nemi_fdg_answer_bridge(Row(heads), seen, out); });
}
Heard heardUpgrade(const Metadata &heads, int status, const std::string &accept) {
    return heard([&](Items out) { return nemi_fdg_answer_agreed(Row(heads), status, given(accept), out); });
}
Status heardReset(uint32_t code) {
    return heard([&](Items out) { return nemi_fdg_answer_reset(code, out); }).status;
}

Metadata askH2(const Target &t, const std::string &agent, const StreamRequest &req) {
    const ThreadMemory memory;
    return pairs(nemi_fdg_grpc_h2_question(given(req.path), given(t.authority()), given(agent), t.tls, Row(req.headers)), 0);
}
std::string askWeb(const Target &t, const std::string &agent, const StreamRequest &req, size_t size) {
    const ThreadMemory memory;
    return text(nemi_fdg_grpc_web_question(given(req.path), given(t.authority()), given(agent), Row(req.headers), int64_t(size)));
}
std::string askBridge(const Target &t, const std::string &agent, const std::string &path, const std::string &key) {
    const ThreadMemory memory;
    return text(nemi_fdg_grpc_bridge_question(given(path), given(t.authority()), given(agent), given(key)));
}

std::string wireValue(const std::string &key, const std::string &value) {
    if (key.size() > 4 && key.compare(key.size() - 4, 4, "-bin") == 0)
        return base64Encode(value);
    return value;
}

std::string ownHeader(std::string_view k) {
    const SmallMemory memory;
    return text(nemi_fdg_grpc_own_header(given(k)));
}

int64_t retryAfter(const RetryPolicy &p, int attempts, const std::string *pushback) {
    return nemi_fdg_grpc_again(attempts, int64_t(p.initialBackoffMs), int64_t(p.maxBackoffMs), int64_t(p.multiplierPercent),
                               pushback != nullptr, pushback ? given(*pushback) : fl_str{"", 0});
}

} // namespace detail
} // namespace nemi::grpc
