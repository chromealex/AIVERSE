// Reliable ordered messages over an unreliable datagram path (our UDP transport).
//
// Each datagram carries a cumulative ack and as many unacknowledged messages as fit, so in the
// steady state of a match (a few small messages per tick) every packet repeats whatever the
// peer has not confirmed yet: one lost packet costs no extra round trip. Messages larger than a
// datagram are split into fragments that are reassembled in order.
#pragma once
#include <cstdint>
#include <functional>
#include <span>
#include "Conn.h"
#include "../sim/Command.h"

namespace nemi::net {

// Datagram header: magic, kind, session token. Shared by the client and the server listener.
enum class PacketKind : uint8_t { Connect = 0, Accept = 1, Data = 2, Disconnect = 3, Latest = 4, Datagram = 5 };
constexpr uint16_t kPacketMagic = 0x4E52; // "RN"
constexpr size_t kMaxDatagram = 1200;     // stays under typical path MTU (incl. mobile/IPv6 tunnels)
constexpr size_t kPacketHeader = 7;
constexpr uint32_t kUdpProtocolVersion = 1;

void writePacketHeader(ByteWriter& w, PacketKind kind, uint32_t token);
bool readPacketHeader(std::span<const uint8_t> packet, PacketKind& kind, uint32_t& token);
inline std::span<const uint8_t> packetBody(std::span<const uint8_t> packet) { return packet.subspan(kPacketHeader); }

struct UdpTestFaults { uint32_t dropPercent = 0; uint64_t seed = 1; }; // for tests only

// One side of a connection: messages that arrive whole and in their order, and next to them snapshots of which only the newest
// counts, so that a lost one never holds up the messages. All of it, with what waits, is a Fledge object (engine/fledge/net_channel.fdg)
// in a memory of its own; any thread may use it, one at a time.
class Channel {
public:
    Channel();
    ~Channel();
    Channel(const Channel&) = delete;
    Channel& operator=(const Channel&) = delete;

    void queue(const Bytes& msg);
    void queueLatest(const Bytes& snapshot);   // takes the place of one that has not gone yet; more than 128 KiB are dropped
    // Payload of a Data or a Latest packet (after the header). Returns false on malformed input.
    bool onData(std::span<const uint8_t> body, uint64_t now);
    bool onLatest(std::span<const uint8_t> body);
    // The next message, or when none waits the newest snapshot.
    bool recv(Bytes& msg);
    // Emits the Data packets that are due, at least an ack or a keepalive when needed, and then the snapshot.
    void flush(uint64_t now, uint32_t token, const std::function<void(const Bytes&)>& out);
    uint32_t rttMs() const { return uint32_t(facts_[2]); }
    uint64_t lastHeard() const { return lastHeard_; }
    void heard(uint64_t now) { lastHeard_ = now; }
    size_t unacked() const { return size_t(facts_[3]); }
    bool failed() const { return facts_[4] != 0; }
    // Lossy mobile links: repeat small unacknowledged messages (input frames, tick batches) in the
    // first datagram of every flush at most this often, instead of waiting a full RTO. 0 = off (default).
    void setRedundancy(uint32_t ms);

private:
    int64_t call(int op, int64_t x, int64_t y, const void* bytes);

    void* memory_ = nullptr;
    void* self_ = nullptr;
    int64_t (*call_)(void*, uint8_t, int64_t, int64_t, void*) = nullptr;
    const std::function<void(const Bytes&)>* out_ = nullptr;
    int32_t facts_[5] = {};   // READY, SIZE, ROUND, UNANSWERED and FAILED in net_channel.fdg
    uint64_t lastHeard_ = 0;
};

} // namespace nemi::net
