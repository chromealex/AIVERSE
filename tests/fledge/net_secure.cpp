// The encrypted way to a battle server, its tickets, a bad network and hosts in the local one (engine/fledge/NetSecure.cpp). The
// digest is that of the C++ that the Fledge code took the place of; nemi_battle_tests plays whole matches over it.
#include "by_order.h"
#include "engine/net/Conn.h"
#include "engine/net/MatchTicket.h"
#include "engine/net/SimNet.h"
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
static void add(const uint8_t* bytes, size_t size) {
    add(size);
    for (size_t i = 0; i < size; ++i) add(bytes[i]);
}
static Bytes some(uint32_t most) {
    Bytes bytes(below(most));
    for (auto& b : bytes) b = uint8_t(below(256));
    return bytes;
}

static LinkProfile profile() {
    static const char* const names[] = {"lan", "wifi", "4g", "3g", "bad", "none"};
    if (below(2)) return linkPreset(names[below(6)]);
    LinkProfile p;
    p.lossPercent = below(40);
    p.burstPercent = below(10);
    p.burstLength = below(6);
    p.latencyMs = below(200);
    p.jitterMs = below(100);
    p.duplicatePercent = below(40);
    return p;
}

static void air() {
    SimNetwork net(below(1000));
    std::vector<std::unique_ptr<DatagramPort>> ports;
    std::vector<Address> places;
    for (uint16_t i = 0; i < 3; ++i) {
        const std::string ip = "10.0.0." + std::to_string(i + 1);
        const auto link = profile();
        ports.push_back(net.open(ip, i, link));
        places.push_back(SimNetwork::address(ip, i));
    }
    SimulatedPort bad(std::move(ports[2]), below(1000));
    bad.setProfile(profile());
    uint64_t now = 0;
    for (int step = 0; step < 300; ++step) {
        now += below(40);
        net.setTime(now);
        bad.advance(now);
        DatagramPort* const all[] = {ports[0].get(), ports[1].get(), &bad};
        const auto packet = some(40);
        auto* const from = all[below(3)];
        add(from->sendTo(places[below(3)], packet.data(), packet.size()));
        for (auto* port : all) {
            uint8_t bytes[64];
            Address sender;
            for (int n = 0; (n = port->recvFrom(sender, bytes, sizeof bytes)) >= 0;) add(bytes, size_t(n));
        }
    }
    for (const auto& s : {net.stats(), bad.stats()}) add(s.dropped * 7 + s.delivered * 5 + s.duplicated * 3 + s.bytes);
}

static void loopback() {
    LoopbackOptions way;
    way.latencyMs = below(100);
    way.jitterMs = below(80);
    way.seed = below(1000);
    way.datagramLossPercent = below(50);
    const auto ends = makeLoopbackPair(way);
    uint64_t now = 0;
    for (int step = 0; step < 300; ++step) {
        now += below(20);
        for (auto* end : {ends.first.get(), ends.second.get()}) {
            end->update(now);
            const auto message = some(12);
            if (below(2)) end->send(message);
            else add(end->sendDatagram(message));
            Bytes got;
            while (end->recv(got)) add(got.data(), got.size());
            while (end->recvDatagram(got)) add(got.data(), got.size());
        }
    }
}

static bool same(const TicketClaims& a, const TicketClaims& b) {
    return a.matchId == b.matchId && a.playerId == b.playerId && a.slot == b.slot && a.compatHash == b.compatHash &&
           a.expiresAtMs == b.expiresAtMs && a.c2s == b.c2s && a.s2c == b.s2c;
}

static bool tickets() {
    ClientTicket t;
    for (int round = 0; round < 200; ++round) {
        t.server = std::string(below(257), 'h');
        t.claims.matchId = below(1u << 30u) * 0x9E3779B97F4A7C15u;
        t.claims.playerId = std::string(1 + below(64), char('a' + below(26)));
        t.claims.slot = uint8_t(1 + below(255));
        t.claims.compatHash = below(1u << 30u) * 0x9E3779B97F4A7C15u;
        t.claims.expiresAtMs = 1 + below(1u << 30u);
        for (auto& b : t.claims.c2s) b = uint8_t(1 + below(255));
        for (auto& b : t.claims.s2c) b = uint8_t(1 + below(255));
        t.sealed = some(513);
        auto text = t.encode();
        add(reinterpret_cast<const uint8_t*>(text.data()), text.size());
        const auto back = ClientTicket::decode(text);
        if (!back || !same(back->claims, t.claims) || back->server != t.server || back->sealed != t.sealed) return false;
        text[6 + below(uint32_t(text.size() - 6))] = "0123456789abcdef"[below(16)];
        const auto damaged = ClientTicket::decode(text);
        add(damaged.has_value());
        text.resize(below(uint32_t(text.size())));
        if (ClientTicket::decode(text)) return false;

        Key key{};
        key[0] = uint8_t(round);
        auto sealed = issueTicket(key, t.claims, "host:1").sealed;
        const auto open = openTicket(key, sealed, t.claims.expiresAtMs - 1);
        if (!open || !same(*open, t.claims) || openTicket(key, sealed, t.claims.expiresAtMs)) return false;
        sealed[below(uint32_t(sealed.size()))] ^= uint8_t(1 + below(255));
        if (openTicket(key, sealed, 0)) return false;
    }
    return true;
}

#ifndef OLD_CODE
#include "engine/fledge/NetSecure.h"
#include <set>

static bool window() {
    using fledge::net::ReplayWindow;
    for (int round = 0; round < 50; ++round) {
        ReplayWindow seen;
        std::set<uint64_t> came;
        uint64_t at = below(3) ? 1000 + below(1000) : UINT64_MAX - 5000;
        for (int i = 0; i < 600; ++i) {
            at += below(20) ? below(4) : below(400);
            const uint64_t number = at - below(300);
            const bool fresh = came.empty() || number > *came.rbegin() || (*came.rbegin() - number < 256 && !came.contains(number));
            if (seen.fresh(number) != fresh || seen.newest(number) != (came.empty() || number > *came.rbegin())) return false;
            if (!fresh || !below(3)) continue;
            seen.mark(number);
            came.insert(number);
        }
    }
    return true;
}

static bool lan() {
    using namespace fledge::net;
    auto packet = lanWrite(kLanAnswer, 0x1122334455667788u, 9, 27015, std::string(70, 'n'));
    const uint8_t head[] = {0x41, 0x56, 0x4c, 0x4e, 3, 0, 0, 0, 2, 0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11, 9, 0, 0, 0, 0, 0, 0, 0, 0x87, 0x69, 60, 0, 0, 0, 'n'};
    if (packet.size() != 91 || !std::equal(std::begin(head), std::end(head), packet.begin())) return false;
    const auto word = lanRead(packet, 0x1122334455667788u);
    if (word.kind != kLanAnswer || word.call != 9 || word.port != 27015 || word.labelSize != 60) return false;
    if (lanRead(packet, 1).kind) return false;
    packet.pop_back();
    if (lanRead(packet, 0x1122334455667788u).kind) return false;
    const auto call = lanWrite(kLanCall, 5, 6, 0, {});
    return call.size() == 96 && lanRead(call, 5).kind == kLanCall && lanRead(call, 5).call == 6;
}
#endif

int main() {
    for (int i = 0; i < 40; ++i) {
        air();
        loopback();
    }
    if (!tickets()) return std::puts("a ticket is wrong"), 1;
    std::printf("digest %08x\n", hash);
#ifndef OLD_CODE
    if (!window()) return std::puts("a packet number is wrong"), 1;
    if (!lan()) return std::puts("a word in the local network is wrong"), 1;
    if (hash != BY_ORDER(0x0bbe9c06u, 0x9d850e3eu)) return 1;
#endif
    return 0;
}
