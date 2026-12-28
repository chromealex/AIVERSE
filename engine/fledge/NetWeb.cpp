#include "NetWeb.h"
#include "Call.h"

namespace nemi::fledge::web {
using namespace detail;

namespace {
template <class T> Items one(T& x) { return {&x, 1, sizeof(T)}; }

struct Names {
    std::vector<fl_str> list;
    explicit Names(const Headers& headers) {
        for (const auto& [name, value] : headers) {
            list.push_back(given(name));
            list.push_back(given(value));
        }
    }
    operator fl_arr_str() { return {list.data(), int64_t(list.size())}; }
};

Headers pairs(const std::vector<std::string>& list, size_t first) {
    Headers out;
    for (size_t i = first; i + 1 < list.size(); i += 2) out.emplace_back(list[i], list[i + 1]);
    return out;
}
} // namespace

size_t headEnd(std::span<const uint8_t> bytes) {
    if (bytes.size() < 4) return 0;
    const ThreadMemory memory;
    const int at = nemi_fdg_web_head_end(items(bytes));
    return at < 0 ? 0 : size_t(at);
}

bool splitHost(std::string_view address, std::string& host, uint16_t& port) {
    int32_t number = port;
    const ThreadMemory memory;
    host = text(nemi_fdg_web_host(given(address), one(number)));
    port = uint16_t(number);
    return !host.empty();
}

bool splitUrl(std::string_view url, Url& out) {
    int32_t port = 0;
    const ThreadMemory memory;
    const auto parts = texts(nemi_fdg_web_url(given(url), one(port)));
    if (parts.size() != 3) return false;
    out = {parts[0], parts[1], parts[2], uint16_t(port)};
    return true;
}

std::string acceptKey(std::string_view key) {
    const ThreadMemory memory;
    return text(nemi_fdg_web_accept_key(given(key)));
}

std::string question(std::string_view host, std::string_view path, std::string_view key) {
    const ThreadMemory memory;
    return text(nemi_fdg_web_question(given(host), given(path), given(key)));
}

std::string answer(std::string_view head, bool& good) {
    const ThreadMemory memory;
    return text(nemi_fdg_web_answer(given(head), one(good)));
}

bool agreed(std::string_view head, std::string_view key) {
    const ThreadMemory memory;
    return nemi_fdg_web_agreed(given(head), given(key));
}

std::vector<Frame> frames(std::span<uint8_t> bytes, bool server, Reading& reading) {
    const ThreadMemory memory;
    return copiedAs<Frame>(nemi_fdg_web_frames(items(bytes), server, one(reading)));
}

std::vector<uint8_t> frame(int code, std::span<const uint8_t> bytes, bool server, uint32_t& masks) {
    const ThreadMemory memory;
    return copiedAs<uint8_t>(nemi_fdg_web_frame(code, items(bytes), server, one(masks)));
}

bool readResponse(std::string_view raw, bool closed, Response& out) {
    int32_t status = 0;
    const ThreadMemory memory;
    auto parts = texts(nemi_fdg_web_response(given(raw), closed, one(status)));
    if (parts.empty()) return false;
    out = {status, pairs(parts, 1), std::move(parts[0])};
    return true;
}

std::string request(std::string_view method, const Url& to, const Headers& headers, std::string_view body) {
    Names names(headers);
    const ThreadMemory memory;
    return text(nemi_fdg_web_request(given(method), given(to.host), to.port, given(to.path), names, given(body)));
}

Request readRequest(std::string_view head) {
    int64_t length = 0;
    const ThreadMemory memory;
    const auto parts = texts(nemi_fdg_web_question_of(given(head), one(length)));
    if (parts.size() < 2) return {};
    return {parts[0], parts[1], pairs(parts, 2), uint64_t(length)};
}

std::string reply(int status, const Headers& headers, std::string_view body) {
    Names names(headers);
    const ThreadMemory memory;
    return text(nemi_fdg_web_reply(status, names, given(body)));
}

} // namespace nemi::fledge::web
