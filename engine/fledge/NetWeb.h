#pragma once
// WebSocket, HTTP/1.1 and their addresses as bytes and text: net_web.fdg. Sockets and time limits are the caller's.
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nemi::fledge::web {

using Headers = std::vector<std::pair<std::string, std::string>>;

// Where a head ends, after the empty line; 0 while it is not whole.
size_t headEnd(std::span<const uint8_t> bytes);
inline size_t headEnd(std::string_view s) { return headEnd(std::span(reinterpret_cast<const uint8_t*>(s.data()), s.size())); }

// "host", "host:80", "[::1]", "[::1]:80". False for anything else. The port stays if none is named.
bool splitHost(std::string_view address, std::string& host, uint16_t& port);
struct Url {
    std::string scheme, host, path;
    uint16_t port = 0;
};
bool splitUrl(std::string_view url, Url& out);   // scheme://host[:port][/path]

// The handshake of WebSocket. Heads go up to the end of their last header line.
std::string acceptKey(std::string_view key);
std::string question(std::string_view host, std::string_view path, std::string_view key);
std::string answer(std::string_view head, bool& good);
bool agreed(std::string_view head, std::string_view key);

enum class FrameKind : uint8_t { More, Text, Bytes, Close, Ping, Pong, Other };
struct Frame {   // laid out as in net_web.fdg
    int32_t start = 0, size = 0;
    FrameKind kind = FrameKind::Other;
    bool last = false;
};
struct Reading {
    int32_t used = 0, partial = 0;
    bool damaged = false;
};
// The whole frames at the start of `bytes`, unmasked in place.
std::vector<Frame> frames(std::span<uint8_t> bytes, bool server, Reading& reading);
// One message as a frame. `code` is that of RFC 6455; `masks` is the state of a client's masks.
std::vector<uint8_t> frame(int code, std::span<const uint8_t> bytes, bool server, uint32_t& masks);

struct Response {
    int status = 0;
    Headers headers;
    std::string body;
};
bool readResponse(std::string_view raw, bool closed, Response& out);   // false while it is not whole
std::string request(std::string_view method, const Url& to, const Headers& headers, std::string_view body);
struct Request {
    std::string method, path;
    Headers headers;
    uint64_t length = 0;   // of the body
};
Request readRequest(std::string_view head);
std::string reply(int status, const Headers& headers, std::string_view body);

} // namespace nemi::fledge::web
