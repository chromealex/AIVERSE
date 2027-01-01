// Sockets and addresses that Fledge code works with (engine/system/fledge/sockets.fdg), on the loopback of this computer.
#include "engine/net/Socket.h"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <string>
#include <thread>
#include <vector>

using namespace nemi::net;

namespace {

int failed = 0;
void check(bool ok, const char* what) {
    if (!ok) { std::printf("FAILED: %s\n", what); ++failed; }
}

template<class F> bool soon(F done) {
    for (int i = 0; i < 2000; ++i) {
        if (done()) return true;
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    return false;
}

const uint8_t* bytes(const char* s) { return reinterpret_cast<const uint8_t*>(s); }

void addresses() {
    Address a, b, c, none;
    check(!none.valid() && none.str() == "?" && none.family() == 0 && none == Address{}, "no address");
    check(Address::resolve("127.0.0.1", 65535, a) && a.str() == "127.0.0.1:65535" && a.len == 16, "IPv4 as text");
    check(Address::resolve("::1", 80, b) && b.str() == "[::1]:80" && b.len == 28, "IPv6 as text");
    check(Address::resolve("2001:db8::ff:0", 1, c) && c.str() == "[2001:db8::ff:0]:1", "a long IPv6 as text");
    check(!(a == b) && !(b == c) && a == Address(a) && !(a == none), "different addresses");
    Address d;
    check(Address::resolve("127.0.0.1", 65534, d) && !(a == d) && d.family() == a.family(), "another port");
    check(Address::resolve("127.0.0.2", 65535, d) && !(a == d), "another computer");
    check(Address::resolve("localhost", 5, d, true) && d.str() == "127.0.0.1:5", "a name, IPv4 first");
    check(!Address::resolve("no such computer", 5, d) && d.str() == "127.0.0.1:5", "an unknown name leaves the address alone");
}

void packets(int family) {
    UdpSocket one, two;
    check(!one.isOpen() && one.localPort() == 0 && !one.sendTo({}, bytes("x"), 1), "a closed socket");
    if (!one.open(0, family) || !two.open(0, family)) { check(family == 0, "open"); return; }
    check(one.localPort() && one.localPort() != two.localPort(), "ports");
    Address to, from;
    uint8_t in[2000];
    check(Address::resolve("127.0.0.1", two.localPort(), to), "the loopback");
    check(two.recvFrom(from, in, sizeof(in)) == -1, "nothing waits");
    std::vector<uint8_t> out(1400);
    for (size_t i = 0; i < out.size(); ++i) out[i] = uint8_t(i * 7);
    int got = -1;
    check(one.sendTo(to, out.data(), out.size()) && soon([&] { return (got = two.recvFrom(from, in, sizeof(in))) >= 0; }) && got == 1400 &&
              std::memcmp(in, out.data(), out.size()) == 0, "a packet");
    check(from.str() == "127.0.0.1:" + std::to_string(one.localPort()), "its sender is a plain IPv4 address");
    check(two.sendTo(from, out.data(), 0) && soon([&] { return (got = one.recvFrom(from, in, sizeof(in))) >= 0; }) && got == 0 && from == to,
          "an empty packet back");
    UdpSocket third;
    check(!third.open(one.localPort(), family) && !third.isOpen(), "a taken port");
    const uint16_t port = one.localPort();
    one.close();
    check(!one.isOpen() && third.open(port, family) && third.localPort() == port, "a port given back");
}

void broadcast() {
    UdpSocket s;
    check(s.openBroadcast(0), "a socket for broadcast");
    Address all, one;
    check(Address::resolve("255.255.255.255", 9, all) && Address::resolve("127.0.0.1", s.localPort(), one), "addresses");
    s.sendBroadcast(all, bytes("hello"), 5); // a computer without a network may refuse it
    Address v6;
    check(!Address::resolve("::1", 9, v6) || !s.sendBroadcast(v6, bytes("hello"), 5), "no broadcast with IPv6");
    uint8_t in[16];
    Address from;
    check(s.sendBroadcast(one, bytes("hello"), 5) && soon([&] { return s.recvFrom(from, in, sizeof(in)) == 5; }) && from == one, "to one address");
}

void streams(bool loopback) {
    TcpListener door;
    check(!door.accept() && door.listen(0, loopback) && door.localPort() && !door.accept(), "a listener");
    Address to, from;
    check(Address::resolve("127.0.0.1", door.localPort(), to), "its address");
    TcpSocket a;
    check(!a.isOpen() && a.pollConnected() == -1 && a.connect(to) && soon([&] { return a.pollConnected() == 1; }), "connect");
    std::unique_ptr<TcpSocket> b;
    check(soon([&] { return (b = door.accept(&from)) != nullptr; }) && from.valid(), "accept");
    if (!b) return;
    uint8_t in[65536];
    check(b->recv(in, sizeof(in)) == 0, "nothing yet");
    std::vector<uint8_t> out(1 << 22), back;
    for (size_t i = 0; i < out.size(); ++i) out[i] = uint8_t(i * 31 >> 3);
    size_t gone = 0;
    bool full = false;
    check(soon([&] {
        while (gone < out.size()) {
            const int n = a.send(out.data() + gone, out.size() - gone);
            if (n < 0) return true;
            if (n == 0) { full = true; break; }
            gone += size_t(n);
        }
        for (int n; (n = b->recv(in, sizeof(in))) > 0;) back.insert(back.end(), in, in + n);
        return back.size() == out.size();
    }) && back == out && full, "4 MB in order, with waits");
    a.close();
    check(soon([&] { return b->recv(in, sizeof(in)) == -1; }), "the other side has closed it");
    soon([&] { return b->send(out.data(), 1000) == -1; });
    check(b->send(out.data(), 1000) == -1, "nobody to send to, and no signal");
    const uint16_t port = door.localPort();
    door.close();
    TcpSocket late;
    if (late.connect(to)) check(soon([&] { return late.pollConnected() == -1; }), "nobody listens");
    TcpListener again;
    check(again.listen(port, loopback), "the port again");
}

} // namespace

int main() {
    addresses();
    for (int family : {0, 2}) packets(family);
    broadcast();
    streams(true);
    streams(false);
    // the memory of each thread is its own
    std::vector<std::thread> threads;
    for (int i = 0; i < 8; ++i) threads.emplace_back([] {
        for (int k = 0; k < 200; ++k) {
            Address a;
            if (!Address::resolve("10.0.0.1", uint16_t(k), a) || a.str() != "10.0.0.1:" + std::to_string(k)) std::abort();
        }
    });
    for (auto& t : threads) t.join();
    std::puts(failed ? "sockets: failed" : "sockets: ok");
    return failed != 0;
}
