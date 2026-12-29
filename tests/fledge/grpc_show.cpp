// HPACK, HTTP/2, HTTP/1.1, frames and texts of gRPC (engine/fledge/hpack.fdg, grpc_link.fdg, grpc_text.fdg) give the bytes and events
// of the C++ they replaced: `want` holds its sums.
#include "engine/grpc/Http1.h"
#include "engine/grpc/Http2.h"
#include "engine/grpc/Transport.h"

#include <cstdint>
#include <cstdio>
#include <string>

using namespace nemi::grpc;

namespace {
uint32_t seed = 1;
uint32_t R() {
    seed = seed * 1664525u + 1013904223u;
    return (seed >> 8) ^ (seed << 13);
}
uint32_t below(uint32_t n) { return R() % n; }

struct Sum {
    uint64_t h = 0xcbf29ce484222325ull;
    void byte(uint8_t b) { h = (h ^ b) * 0x100000001b3ull; }
    void add(uint64_t x) { for (int i = 0; i < 8; ++i) byte(uint8_t(x >> (8 * i))); }
    void add(std::string_view s) {
        add(uint64_t(s.size()));
        for (const char c : s) byte(uint8_t(c));
    }
    void add(const Metadata& list) {
        add(uint64_t(list.size()));
        for (const auto& [k, v] : list) { add(std::string_view(k)); add(std::string_view(v)); }
    }
};

std::string bytes(uint32_t most, bool plain) {
    std::string s;
    const uint32_t n = below(most + 1);
    for (uint32_t i = 0; i < n; ++i) s.push_back(plain ? char(32 + below(95)) : char(R() & 255));
    return s;
}

const char* const kNames[] = {":method", ":path", ":status", "content-type", "authorization", "cookie", "x-own", "grpc-status",
                              "accept-encoding", "via", "www-authenticate", ":authority", "", "x-another-name"};
const char* const kValues[] = {"GET", "POST", "/", "200", "404", "", "gzip, deflate", "application/grpc", "https", "a value"};

hpack::HeaderList headers() {
    hpack::HeaderList list;
    const uint32_t n = below(9);
    for (uint32_t i = 0; i < n; ++i) {
        std::string name = below(5) ? kNames[below(14)] : bytes(20, true);
        std::string value = below(3) ? std::string(kValues[below(10)]) : bytes(60, below(3) != 0);
        list.emplace_back(std::move(name), std::move(value));
    }
    return list;
}

void number(std::string& out, uint8_t flags, int bits, uint64_t v) {
    const uint64_t mask = (1u << bits) - 1;
    if (v < mask) { out.push_back(char(flags | v)); return; }
    out.push_back(char(flags | mask));
    for (v -= mask; v >= 128; v >>= 7) out.push_back(char((v & 127) | 128));
    out.push_back(char(v));
}

void word(std::string& out, const std::string& s) {
    std::string coded;
    if (below(2)) hpack::huffmanEncode(s, coded);
    const bool use = !coded.empty();
    number(out, use ? 0x80 : 0, 7, use ? coded.size() : s.size());
    out += use ? coded : s;
}

// A block of another writer, which uses the table.
std::string block() {
    std::string out;
    while (!below(6)) number(out, 0x20, 5, below(3) ? below(300) : below(5000));
    const uint32_t n = below(10);
    for (uint32_t i = 0; i < n; ++i) {
        const uint32_t kind = below(8);
        if (kind < 3) { number(out, 0x80, 7, below(70)); continue; }
        const bool named = below(2) != 0;
        number(out, kind < 6 ? 0x40 : kind == 6 ? 0x10 : 0, kind < 6 ? 6 : 4, named ? 1 + below(66) : 0);
        if (!named) word(out, bytes(30, true));
        const uint32_t most = below(20) ? 60 : 5000;
        word(out, bytes(most, below(4) != 0));
    }
    if (!below(12) && !out.empty()) out[below(uint32_t(out.size()))] = char(R());
    if (!below(30)) out.resize(below(uint32_t(out.size() + 1)));
    return out;
}

uint64_t packing() {
    Sum sum;
    seed = 5;
    for (int i = 0; i < 3000; ++i) {
        std::string coded, back;
        const std::string s = bytes(80, below(2) != 0);
        hpack::huffmanEncode(s, coded);
        sum.add(coded);
        const bool good = hpack::huffmanDecode(coded, back) && back == s && hpack::huffmanLength(s) == coded.size();
        std::string any = bytes(4, false), out;
        if (below(2)) any += char(255);
        const bool fine = hpack::huffmanDecode(any, out);
        sum.add(uint64_t(good) * 2 + uint64_t(fine));
        if (fine) sum.add(out);
    }
    for (int run = 0; run < 400; ++run) {
        hpack::Decoder decoder(below(4) ? 4096 : 200);
        for (int k = 0; k < 40; ++k) {
            hpack::HeaderList list;
            const std::string b = block();
            const bool good = decoder.decode(b, list, below(20) ? 262144 : 500);
            sum.add(uint64_t(good));
            if (!good) break;
            sum.add(list);
        }
        std::string own;
        hpack::Encoder().encode(headers(), own);
        sum.add(own);
    }
    return sum.h;
}

struct Seen : h2::Connection::Handler {
    Sum* sum = nullptr;
    void onHeaders(uint32_t sid, hpack::HeaderList list, bool end) override { sum->add(uint64_t(sid) * 2 + end); sum->add(list); }
    void onData(uint32_t sid, std::string_view data, bool end) override { sum->add(uint64_t(sid) * 2 + end + 1000000); sum->add(data); }
    void onReset(uint32_t sid, uint32_t code) override { sum->add(uint64_t(sid) << 32 | code); }
    void onGoaway(uint32_t last, uint32_t code, const std::string& why) override { sum->add(uint64_t(last) << 32 | code); sum->add(why); }
};

void frame(std::string& out, uint32_t size, uint32_t kind, uint32_t flags, uint32_t id, const std::string& body) {
    for (const uint32_t x : {size >> 16, size >> 8, size, kind, flags, id >> 24, id >> 16, id >> 8, id}) out.push_back(char(x));
    out += body;
}

// Two sides that talk; the bytes arrive in parts.
void talk(Sum& sum) {
    Seen ears[2];
    h2::Connection client(true, &ears[0]), server(false, &ears[1]);
    h2::Connection* sides[2] = {&client, &server};
    std::string sent[2], came[2];
    ears[0].sum = ears[1].sum = &sum;
    client.start(sent[0]);
    server.start(sent[1]);
    if (!below(3)) frame(sent[1], 12, 4, 0, 0, {"\0\4\0\0\3\0\0\5\0\0\x50\0", 12});
    std::vector<uint32_t> open;
    for (int step = 0; step < 60; ++step) {
        const uint32_t who = below(2), what = below(10);
        std::string& out = sent[who];
        if (what < 2 && who == 0) {
            const uint32_t id = client.newStreamId();
            const auto list = headers();
            client.sendHeaders(id, list, !below(5), out);
            open.push_back(id);
        } else if (!open.empty() && what < 7) {
            const uint32_t id = open[below(uint32_t(open.size()))];
            if (what < 5) {
                const uint32_t size = below(4) ? below(300) : below(90000);
                const std::string data(size, char(R()));
                sides[who]->sendData(id, data, !below(6), out);
            }
            else if (what == 5 && who == 1) {
                const auto list = headers();
                server.sendHeaders(id, list, !below(3), out);
            }
            else if (!below(4)) sides[who]->reset(id, 8, out);
            sum.add(uint64_t(sides[who]->streamPending(id)));
        } else if (what == 7) sides[who]->ping(out);
        const uint32_t to = below(2);
        const size_t n = below(2) ? sent[1 - to].size() : below(uint32_t(sent[1 - to].size() + 1));
        came[to] += sent[1 - to].substr(0, n);
        sent[1 - to].erase(0, n);
        const bool good = sides[to]->receive(came[to], sent[to]);
        sum.add(uint64_t(good) * 2 + uint64_t(sides[to]->canOpenStream()));
        sum.add(sent[to]);
        sum.add(uint64_t(came[to].size()));
        if (!good) { sum.add(sides[to]->error()); return; }
    }
}

// Frames of any kind and form.
void noise(Sum& sum) {
    Seen ear;
    ear.sum = &sum;
    const bool asClient = below(2) != 0;
    h2::Connection side(asClient, &ear);
    std::string out, in;
    side.start(out);
    if (!asClient) in = below(30) ? "PRI * HTTP/2.0\r\n\r\nSM\r\n\r\n" : "GET / HTTP/1.1\r\n\r\nand more bytes";
    for (int i = 0; asClient && i < 4; ++i) {
        const auto list = headers();
        const uint32_t id = side.newStreamId();
        side.sendHeaders(id, list, below(2) != 0, out);
    }
    for (int k = 0; k < 40; ++k) {
        const uint32_t kind = below(11);
        std::string body = bytes(20, false);
        uint32_t flags = below(3) ? (below(2) ? 4 : 5) : R() & 255, id = below(4) ? below(6) * 2 + 1 : below(12);
        if (kind == 1 || kind == 9) hpack::Encoder().encode(headers(), body);
        if (kind == 0 && !below(3)) body.resize(below(16385));
        if (kind == 4 || kind == 6 || kind == 7) id = below(12) ? 0 : id;
        if (kind == 4) { flags = below(8) ? 0 : 1; body.resize(below(8) ? 6 * below(4) : below(20)); for (size_t i = 0; i < body.size(); i += 6) { body[i] = 0; } }
        if (kind == 2 && below(9)) body.resize(5);
        if ((kind == 3 || kind == 8) && below(9)) { body.resize(4); if (below(3)) body[0] = body[1] = 0; }
        if (kind == 6 && below(9)) body.resize(8);
        if (kind == 5 && below(9)) continue;
        frame(in, below(60) ? uint32_t(body.size()) : 20000, kind, flags, id, body);
        if (below(3)) continue;
        out.clear();
        const bool good = side.receive(in, out);
        sum.add(out);
        sum.add(uint64_t(good) * 2 + uint64_t(side.goawayReceived()));
        if (!good) { sum.add(side.error()); return; }
    }
}

uint64_t connections() {
    Sum sum;
    seed = 6;
    for (int i = 0; i < 300; ++i) talk(sum);
    for (int i = 0; i < 6000; ++i) noise(sum);
    return sum.h;
}

uint64_t answers() {
    Sum sum;
    seed = 7;
    for (int i = 0; i < 4000; ++i) {
        const bool answer = below(2) != 0;
        const uint32_t how = below(4), status = below(4) ? 200 : below(2) ? 204 : below(2) ? 101 : 100 + below(500);
        std::string s = !answer ? "POST /a/b?c HTTP/1.1" : below(9) ? "HTTP/1.1 " : "HTTP/1.0 ";
        if (answer) {
            s += std::to_string(status);
            if (below(2)) s += " All is well";
        }
        s += "\r\nX-One:  two \r\nAccept: a:b\r\nno header\r\n";
        if (!below(3)) s += below(2) ? "Connection: Close\r\n" : "connection: Keep-Alive\r\n";
        const std::string body = bytes(below(10) ? 100 : 5000, false);
        if (how == 0) s += "Content-Length: " + std::to_string(body.size()) + "\r\n\r\n" + body;
        else if (how == 1) {
            s += "Transfer-Encoding: chunked\r\n\r\n";
            for (size_t at = 0; at < body.size();) {
                const size_t n = std::min<size_t>(body.size() - at, 1 + below(200));
                char head[32];
                std::snprintf(head, sizeof head, below(2) ? "%zx\r\n" : "%zX;name=1\r\n", n);
                s += head + body.substr(at, n);
                s += below(400) ? "\r\n" : "xx";
                at += n;
            }
            s += below(2) ? "0\r\n\r\n" : "0\r\nLate: header\r\n\r\n";
        } else s += "\r\n" + body;
        if (!below(40)) s = "nothing of HTTP\r\n\r\n";
        if (below(3)) s += "HTTP";
        http1::Parser parser(answer);
        const bool only = !below(6);
        std::string in;
        auto result = http1::Parser::Result::NeedMore;
        for (size_t at = 0; at < s.size() && result == http1::Parser::Result::NeedMore;) {
            const size_t n = std::min<size_t>(s.size() - at, 1 + below(below(2) ? 9 : 2000));
            in.append(s, at, n);
            at += n;
            result = parser.feed(in, only);
        }
        if (result == http1::Parser::Result::NeedMore) result = parser.finishOnClose();
        sum.add(uint64_t(result) * 2 + uint64_t(parser.keepAlive()));
        sum.add(parser.error());
        const auto& m = parser.message();
        sum.add(uint64_t(m.status));
        for (const std::string* t : {&m.reason, &m.method, &m.target, &m.body}) sum.add(*t);
        sum.add(m.headers);
    }
    for (int i = 0; i < 2000; ++i) {
        const bool masked = below(2) != 0;
        std::string wire;
        for (int k = 0; k < 4; ++k) {
            const auto code = below(2) ? ws::Binary : ws::Ping;
            const std::string body = bytes(below(9) ? 125 : 70000, false);
            if (!masked) { ws::writeFrame(wire, code, body, false); continue; }
            // The masks of the engine are random: what it writes must come back, and the sum gets a frame with masks of ours.
            std::string own;
            ws::Frame f;
            ws::writeFrame(own, code, body, true);
            sum.add(uint64_t(body.size() > 125 && code == ws::Ping ? 1 : ws::readFrame(own, f, true) == 1 && f.payload == body && own.empty()));
            std::string head;
            ws::writeFrame(head, code, body, false);
            head.resize(head.size() - body.size());
            head[1] = char(head[1] | 0x80);
            wire += head + "\1\2\3\4";
            for (size_t at = 0; at < body.size(); ++at) wire.push_back(char(body[at] ^ char((at & 3) + 1)));
        }
        if (!below(5)) wire[below(3)] = char(R());
        if (!below(5)) wire.resize(below(uint32_t(wire.size())));
        ws::Frame f;
        int r = 1;
        while (r == 1 && (r = ws::readFrame(wire, f, masked != !below(40), 60000)) == 1) {
            sum.add(uint64_t(f.opcode) * 2 + f.fin);
            sum.add(uint64_t(f.payload.size()));
            sum.add(f.payload);
        }
        sum.add(uint64_t(r + 1));
    }
    return sum.h;
}

uint64_t words() {
    Sum sum;
    seed = 8;
    for (const char* s : {"https://api.game.io", "http://1.2.3.4:50051/", "https://[::1]:50051/a/b//", "http://h", "http://h/", "h:80", "", "http://",
                          "https://h:", "http://h:0", "http://h:70000", "http://[::1", "http://[::1]x", "ftp://h", "http://h:8x/a", "https://h:443/p"}) {
        Target t;
        const bool good = parseTarget(s, t);
        sum.add(uint64_t(good));
        if (!good) continue;
        sum.add(t.host);
        sum.add(t.pathPrefix);
        sum.add(t.authority());
        sum.add(uint64_t(t.port) * 2 + t.tls);
    }
    for (int i = 0; i < 3000; ++i) {
        const uint64_t ms = (uint64_t(R()) << 32 | R()) >> below(64);
        sum.add(encodeTimeout(ms));
        const std::string any = bytes(40, below(2) != 0);
        const std::string coded = percentEncode(any);
        sum.add(coded);
        sum.add(uint64_t(percentDecode(coded) == any));
        std::string cut = coded;
        if (!cut.empty()) cut[below(uint32_t(cut.size()))] = '%';
        sum.add(percentDecode(cut));
        sum.add(uint64_t(statusFromHttp(int(below(600)))));
        Metadata md{{"Grpc-Status", std::to_string(below(20))}, {"grpc-message", percentEncode(any)}, {" X-A-bin\t", " YWJj \t"}, {"b", ""}};
        if (!below(9)) md[0].second = below(2) ? "" : "1x";
        std::string wire;
        detail::writeHeaderBlock(md, wire);
        if (!below(4)) wire += "no line\r\nlast: one";
        Metadata back = detail::parseHeaderBlock(wire);
        detail::decodeBinaryValues(back);
        sum.add(back);
        Status s = detail::heardEnd(back, "?", true);
        const bool said = s.message != "?";
        if (!said) s = {};
        sum.add(uint64_t(said));
        sum.add(uint64_t(s.code));
        sum.add(s.message);
        sum.add(s.trailers);
    }
    for (int i = 0; i < 1500; ++i) {
        std::string wire, out, error;
        const uint32_t n = below(30);
        for (uint32_t k = 0; k < n; ++k) {
            const std::string body = bytes(below(5) ? 40 : 3000, false);
            detail::frameMessage(wire, body, below(50) ? 0 : below(2) ? 0x80 : 1);
        }
        if (!below(20)) wire += "\1\2\3\4\5";
        detail::Deframer d;
        for (size_t at = 0; at < wire.size();) {
            const size_t part = std::min<size_t>(wire.size() - at, 1 + below(below(2) ? 50 : 5000));
            d.feed(std::string_view(wire).substr(at, part));
            at += part;
            auto r = detail::Deframer::Result::Message;
            while (r == detail::Deframer::Result::Message || r == detail::Deframer::Result::Block) {
                r = d.next(out, &error);
                sum.add(uint64_t(r));
                if (r == detail::Deframer::Result::Message || r == detail::Deframer::Result::Block) sum.add(out);
            }
            if (r == detail::Deframer::Result::Error) { sum.add(error); break; }
            sum.add(uint64_t(d.buffered()));
        }
    }
    return sum.h;
}
} // namespace

int main() {
    int bad = 0;
    const struct { const char* name; uint64_t (*run)(); uint64_t want; } all[] = {
        {"packing", packing, 0x93fd1cd9d3cbfd34},
        {"connections", connections, 0x5252ce84531fd1c8},
        {"answers", answers, 0xd6d6d1d5e3355b9a}, {"words", words, 0xc8b9ae504c747f25}};
    for (const auto& t : all) {
        const uint64_t got = t.run();
        std::printf("%s %016llx%s\n", t.name, (unsigned long long)got, got == t.want ? "" : " WRONG");
        bad += got != t.want;
    }
    return bad != 0;
}
