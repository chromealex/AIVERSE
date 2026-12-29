// Voice on its way through the network (engine/voice/fledge/VoiceNet.cpp). The digest is that of the C++ that the Fledge code took the place of.
#include "by_order.h"
#include "engine/voice/JitterBuffer.h"
#include "engine/voice/VoiceRelay.h"
#include <cstdio>
#include <utility>
using namespace nemi::voice;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state >> 20u) % n;
}
static uint32_t hash = 2166136261u;
static void add(uint64_t x) { hash = (hash ^ uint32_t(x ^ x >> 32u)) * 16777619u; }

static void packets() {
    for (int i = 0; i < 3000; ++i) {
        VoicePacket p;
        p.speaker = below(1u << 31u) * 2 + below(2);
        p.channel = uint8_t(below(256));
        p.seq = uint16_t(below(65536));
        p.flags = uint8_t(below(256));
        p.payload.resize(below(6) ? below(30) : 395 + below(10));
        for (auto& b : p.payload) b = uint8_t(below(256));
        std::vector<uint8_t> bytes;
        add(encodeVoicePacket(p, bytes));
        if (!bytes.empty() && !below(3)) bytes[below(12)] ^= uint8_t(1u << below(8));
        if (!below(5)) bytes.resize(below(20));
        for (const auto b : bytes) add(b);
        const auto back = decodeVoicePacket(bytes.data(), bytes.size());
        add(back ? back->speaker + back->seq + back->payload.size() * 7 : 1);
    }
}

// A codec that takes every packet, so that only the choice of the next frame counts.
static int64_t takesAll(void*, uint8_t what, int64_t, void*, int32_t, void*, int32_t) { return what == 6 ? kVoiceFrameSamples : 1; }   // 6: READ

static void waiting() {
    std::vector<float> sound(kVoiceFrameSamples);
    for (int round = 0; round < 60; ++round) {
        JitterSettings s;
        s.minFrames = 1 + int(below(4));
        s.maxFrames = s.minFrames + int(below(12));
        JitterBuffer queue(s, takesAll);
        std::vector<std::pair<uint64_t, VoicePacket>> air;
        uint64_t now = below(100000);
        auto seq = uint16_t(below(65536));
        const uint32_t loss = below(4) ? below(20) : 60, spread = 1 + below(4) * below(60);
        for (int t = 0; t < 500; ++t) {
            now += below(120) ? 20 : below(700);
            if (!below(150)) seq = uint16_t(seq + below(200) - 60);
            if (below(100) >= loss) {
                VoicePacket p;
                p.seq = seq;
                p.flags = below(40) ? 0 : 1;
                p.payload.assign(below(25) ? 3 + below(60) : 0, uint8_t(0x78));
                air.push_back({now + below(spread), p});
                if (!below(30)) air.push_back(air.back());
            }
            ++seq;
            std::erase_if(air, [&](const auto& one) {
                if (one.first > now) return false;
                queue.push(one.second, one.first);
                return true;
            });
            add(uint64_t(queue.pull(sound)));
            const auto& n = queue.stats();
            for (const uint32_t x : {n.received, n.decoded, n.fec, n.concealed, n.late, n.duplicates, n.dropped, n.talkSpurts, n.held}) add(x);
            add(uint64_t(n.targetFrames * 100 + n.bufferedFrames));
        }
    }
}

static void relay() {
    const uint32_t ids[] = {0, 1, 2, 3, 7, 9, 0x80000001u, 0xffffffffu};
    for (int round = 0; round < 60; ++round) {
        RelaySettings s;
        s.proximityRadius = float(below(40));
        s.maxPacketsPerSec = below(80);
        s.burstPackets = below(25);
        s.spectatorsTalkToPlayers = below(2);
        s.spectatorsHearPlayers = below(2);
        VoiceRelay r(s);
        uint64_t now = 1000;
        for (int t = 0; t < 600; ++t) {
            now += below(8);
            const uint32_t a = ids[below(8)], b = ids[below(8)], on = below(3);
            switch (below(14)) {
            case 0:
            case 1: r.addMember(a, 1 + on / 2, uint8_t(b & 1u), now % 4 == 0); break;
            case 2: if (!on) r.removeMember(a); break;
            case 3: r.setPose(a, float(now % 40), float(on), float(now % 37)); break;
            case 4: r.clearPose(a); break;
            case 5: r.setServerMuted(a, !on); break;
            case 6: r.setMuted(a, b, on); break;
            case 7: r.setBlocked(a, b, !on); break;
            case 8: r.setWhisperTarget(a, b); break;
            case 9: r.subscribe(a, uint8_t(14 + now % 4), on); break;
            default: {
                VoicePacket p;
                p.speaker = b;
                p.channel = uint8_t(on ? below(4) : 14 + below(5));
                std::vector<uint8_t> bytes;
                encodeVoicePacket(p, bytes);
                if (!below(20)) bytes.pop_back();
                add(uint64_t(r.route(a, bytes, now, [](uint32_t to, std::span<const uint8_t> packet) { add(to + packet[2] + packet[5]); })));
                for (const uint32_t x : r.listeners(b, p.channel)) add(x);
            }
            }
            const auto& n = r.stats();
            for (const uint64_t x : {n.received, n.forwarded, n.malformed, n.rateLimited, n.refused, n.unknownSender}) add(x);
        }
        for (const uint32_t id : r.memberIds()) add(id);
    }
}

int main() {
    packets();
    waiting();
    relay();
    std::printf("voice on its way: digest %08x\n", hash);
    return hash != BY_ORDER(0x3b402295u, 0x0a7812cdu);
}
