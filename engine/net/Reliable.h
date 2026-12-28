// Reliable ordered messages over an unreliable datagram path (our UDP transport).
//
// Each datagram carries a cumulative ack and as many unacknowledged messages as fit, so in the
// steady state of a match (a few small messages per tick) every packet repeats whatever the
// peer has not confirmed yet: one lost packet costs no extra round trip. Messages larger than a
// datagram are split into fragments that are reassembled in order. The code is Fledge (engine/fledge/net_link.fdg).
#pragma once
#include <cstdint>
#include <deque>
#include <functional>
#include <span>
#include <vector>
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

class ReliableChannel {
public:
    void queue(const Bytes& msg);
    // Payload of a Data packet (after the header). Returns false on malformed input.
    bool onData(std::span<const uint8_t> body, uint64_t now);
    bool recv(Bytes& msg);
    // Emit Data packets that are due. Always sends at least an ack/keepalive when needed.
    void flush(uint64_t now, uint32_t token, const std::function<void(const Bytes&)>& out);
    uint32_t rttMs() const { return link_.rttMs; }
    uint64_t lastHeard() const { return lastHeard_; }
    void heard(uint64_t now) { lastHeard_ = now; }
    size_t unacked() const { return sent_.size() - first_; }
    bool failed() const { return link_.failed; }
    // Lossy mobile links: repeat small unacknowledged messages (input frames, tick batches) in the
    // first datagram of every flush at most this often, instead of waiting a full RTO. 0 = off (default).
    void setRedundancy(uint32_t ms) { link_.redundancyMs = ms; }

private:
    // Laid out as in engine/fledge/net_link.fdg.
    struct Link {
        int64_t lastSend = 0;
        int64_t base = 0;                  // place of bytes_[0] in the stream of all bytes sent
        uint32_t next = 0, expect = 0;     // numbers of the next pieces to send and to get
        uint32_t rttMs = 100, rttVar = 50, redundancyMs = 0;
        int32_t partial = 0, waiting = 0, held = 0;
        bool ackDirty = false, failed = false, damaged = false;
    };
    struct Piece {
        int64_t start = 0, firstSent = 0, lastSent = 0;
        uint32_t seq = 0, sends = 0;
        uint16_t size = 0;
        bool more = false;
    };
    struct Part {
        uint32_t seq = 0;
        int32_t start = 0;
        uint16_t size = 0;
        bool more = false;
    };
    Link link_;
    std::vector<Piece> sent_;              // from first_ on: without an answer yet
    size_t first_ = 0;
    Bytes bytes_;                          // of these pieces
    std::vector<Part> waiting_;            // received out of order
    Bytes held_;                           // their bytes
    Bytes partial_;                        // message being reassembled
    std::deque<Bytes> in_;
    uint64_t lastHeard_ = 0;
};

} // namespace nemi::net
