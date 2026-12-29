#pragma once
// Packets and tickets of the encrypted way to a battle server, a bad network made on purpose, and hosts in the local network: in
// Fledge (net_secure.fdg, net_air.fdg, net_lan.fdg). Sockets, locks and random keys are in engine/net.
#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace nemi {
class Random;
}

namespace nemi::fledge::net {

using Wire = std::span<const uint8_t>;

inline constexpr uint8_t kPing = 0xA0, kRequest = 0xA1, kChallenge = 0xA2, kResponse = 0xA3, kData = 0xA4, kPong = 0xA5;
inline constexpr size_t kPacketHead = 13, kPingSize = 32, kPongSize = 10, kSaltSize = 16, kKeyMessage = 23, kChallengeHead = 5;

// Which of the last 256 packet numbers came already.
class ReplayWindow {
public:
    bool fresh(uint64_t number) const;
    void mark(uint64_t number);
    bool newest(uint64_t number) const { return !any_ || number > highest_; }

private:
    uint64_t highest_ = 0;
    [[maybe_unused]] uint64_t last_[4] = {};   // only the Fledge code reads it
    bool any_ = false;
};

struct PacketLock {
    std::array<uint8_t, kPacketHead> head;
    std::array<uint8_t, 24> nonce;
};
PacketLock packetLock(uint8_t kind, uint32_t session, uint64_t number);

struct PacketName {
    uint32_t session;
    uint64_t number;
};
std::optional<PacketName> packetName(Wire packet);
// What the lock of a packet took, if its number did not come yet. `packet` has to have a name.
std::optional<std::array<uint8_t, 24>> packetNew(const ReplayWindow& window, Wire packet);

std::array<uint8_t, kKeyMessage> keyMessage(bool toServer, uint32_t session, std::span<const uint8_t, kSaltSize> salt);
std::vector<uint8_t> request(Wire sealed); // empty if the ticket does not fit
std::optional<Wire> requestedTicket(Wire packet);
std::array<uint8_t, kChallengeHead> challengeHead(uint32_t session);
std::array<uint8_t, kPingSize> ping(uint64_t now);
std::optional<std::array<uint8_t, kPongSize>> pong(Wire ping, uint8_t load);
std::optional<uint32_t> answered(Wire pong, uint64_t now);

// Numbers of a ticket, and where its parts are in the bytes that it was read from.
struct Ticket {
    uint64_t match = 0, expires = 0, build = 0;
    int32_t server = 0, serverSize = 0, player = 0, playerSize = 0, keys = 0, sealed = 0, sealedSize = 0, slot = 0;
    bool good = false;
};
inline constexpr size_t kTicketHead = 32, kTicketKeys = 64, kTicketSecret = 5 + 64 + kTicketKeys;
std::array<uint8_t, kTicketHead> ticketHead(uint64_t match, uint64_t expires, uint64_t build);
Ticket ticketOpen(Wire sealed, uint64_t now);
size_t ticketSecret(std::string_view player, uint8_t slot, std::span<const uint8_t, kTicketKeys> keys, std::span<uint8_t, kTicketSecret> out);
Ticket ticketReadSecret(Wire plain);
std::vector<uint8_t> ticketPack(const Ticket& numbers, std::string_view server, std::string_view player, std::span<const uint8_t, kTicketKeys> keys, Wire sealed);
Ticket ticketUnpack(Wire bytes);

// The numbers of a LinkProfile (engine/net/SimNet.h) in its order.
using Air = std::array<uint32_t, 6>;
struct AirFate {
    int64_t delay = 0;
    int32_t again = 0; // how much later once more; 0: only once
    bool lost = false;
};
std::optional<Air> airNamed(const std::string& name);
AirFate airCross(const Air& link, Random& random, uint32_t& burst);
struct AirEnd {
    Air link;
    bool off = false;
    uint32_t burst = 0;
};
AirFate airBetween(AirEnd& from, AirEnd& to, Random& random);

struct LanWord {
    uint64_t call = 0;
    int32_t kind = 0, port = 0, labelSize = 0;
};
inline constexpr size_t kLanSize = 96, kLanLabel = 31;
inline constexpr int32_t kLanCall = 1, kLanAnswer = 2;
std::vector<uint8_t> lanWrite(int32_t kind, uint64_t game, uint64_t call, uint16_t port, std::string_view label);
LanWord lanRead(Wire packet, uint64_t game);

} // namespace nemi::fledge::net
