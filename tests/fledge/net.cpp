// Messages over a bad network and HTTP texts (engine/net/fledge/NetLink.cpp, NetWeb.cpp). The digest is that of the C++ that the Fledge code
// took the place of.
#include "engine/net/LatestChannel.h"
#include "engine/net/PlainHttp.h"
#include "engine/net/WebSocket.h"
#include <cstdio>
#include <string>
using namespace nemi;
using namespace nemi::net;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state >> 20u) % n;
}
static uint32_t hash = 2166136261u;
static void add(uint64_t x) { hash = (hash ^ uint32_t(x ^ x >> 32u)) * 16777619u; }
static void add(const Bytes& bytes) {
    add(bytes.size());
    for (const auto b : bytes) add(b);
}
static void add(const std::string& s) { add(Bytes(s.begin(), s.end())); }

struct Side {
    ReliableChannel stream;
    LatestChannel latest;
};

static void take(Side& to, const Bytes& packet, uint64_t now) {
    PacketKind kind{};
    uint32_t token = 0;
    const bool good = readPacketHeader(packet, kind, token);
    add(good);
    if (!good) return;
    add(uint64_t(kind) + token);
    if (kind == PacketKind::Data) add(to.stream.onData(packetBody(packet), now));
    if (kind == PacketKind::Latest) add(to.latest.receive(packetBody(packet)));
    Bytes message;
    while (to.stream.recv(message)) add(message);
    while (to.latest.recv(message)) add(message);
    add(to.stream.rttMs() + to.stream.unacked() * 65536);
    add(to.stream.failed());
}

static void channels() {
    struct Flying {
        uint64_t at;
        int to;
        Bytes bytes;
    };
    for (int round = 0; round < 60; ++round) {
        Side sides[2];
        for (auto& s : sides) if (below(2)) s.stream.setRedundancy(5 + below(60));
        std::vector<Flying> air;
        uint64_t now = below(100000);
        const uint32_t loss = below(40), delay = below(150), spread = 1 + below(100);
        const bool damage = below(3) == 0;
        for (int step = 0; step < 120; ++step) {
            now += below(30) ? below(60) : below(3000);
            for (int side = 0; side < 2; ++side) {
                auto& s = sides[side];
                for (uint32_t n = below(3); n > 0; --n) {
                    Bytes message(below(9) ? below(80) : below(5000), uint8_t(step));
                    for (size_t i = 0; i < message.size(); i += 5) message[i] = uint8_t(below(256));
                    s.stream.queue(message);
                }
                if (below(3) == 0) s.latest.queue(Bytes(below(4000), uint8_t(step)));
                const auto send = [&](const Bytes& packet) {
                    add(packet);
                    if (below(100) < loss) return;
                    for (uint32_t copies = below(20) ? 1 : 2; copies > 0; --copies) {
                        Flying f{now + delay + below(spread), 1 - side, packet};
                        if (damage && below(40) == 0) f.bytes[below(uint32_t(f.bytes.size() < 24 ? f.bytes.size() : 24))] = uint8_t(below(256));
                        if (damage && below(60) == 0) f.bytes.resize(below(uint32_t(f.bytes.size())));
                        air.push_back(std::move(f));
                    }
                };
                s.stream.flush(now, uint32_t(round), send);
                s.latest.flush(uint32_t(round) + 1, send);
            }
            for (size_t i = 0; i < air.size();) {
                if (air[i].at > now) {
                    ++i;
                    continue;
                }
                const Flying f = air[i];
                air.erase(air.begin() + long(i));
                take(sides[f.to], f.bytes, now);
            }
        }
    }
}

static void texts() {
    const char* const words[] = {"200", " ", "OK", "\r\n", "\r\n\r\n", "Content-Length: 5\r\n", "Transfer-Encoding: chunked\r\n", "3\r\nabc\r\n", "0\r\n\r\n", "X-A: b\r\n", "1a", ":", "chunk"};
    for (int i = 0; i < 20000; ++i) {
        std::string raw = "HTTP/1.1 200 OK\r\n";
        for (uint32_t n = below(4); n > 0; --n) raw += words[below(13)];
        if (below(4)) raw += "\r\n\r\n";
        for (uint32_t n = below(6); n > 0; --n) raw += words[below(13)];
        pack::HttpReply reply;
        const bool good = parseHttpResponse(raw, reply, below(2) != 0);
        add(good);
        if (good) {
            add(uint64_t(reply.status));
            add(reply.body);
            for (const auto& [name, value] : reply.headers) add(name + "=" + value);
        }
        std::string key;
        for (uint32_t n = below(130); n > 0; --n) key += char(below(256));
        add(websocketAccept(key));
        UrlParts parts;
        std::string url = below(2) ? "http://" : "https://";
        url += below(3) ? "h.example" : "[::1]";
        if (below(2)) url += ":" + std::to_string(below(65536));
        if (below(2)) url += "/a?b";
        const bool known = parseUrl(url, parts);
        add(known);
        if (known) add(parts.scheme + parts.host + parts.path + std::to_string(parts.port));
    }
}

int main() {
    channels();
    texts();
    std::printf("messages and texts of the network: digest %08x\n", hash);
    return hash != 0xe4dbde21u;
}
