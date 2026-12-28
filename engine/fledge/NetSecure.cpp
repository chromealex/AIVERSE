#include "NetSecure.h"
#include "Call.h"
#include "engine/core/Random.h"

namespace nemi::fledge::net {
using namespace nemi::fledge::detail;

namespace {
template <class T> Items one(T& x) { return {&x, 1, sizeof(T)}; }
template <class T> Items all(const T& list) { return items(std::span(list)); }
Items letters(std::string_view text) { return items(std::span(text)); }

Ticket ticket(const SecureTicket& from) {
    Ticket out;
    static_assert(sizeof(Ticket) == sizeof(SecureTicket));
    std::memcpy(static_cast<void*>(&out), &from, sizeof(out));
    return out;
}

// The chance of the engine for a call, which moves it on.
struct Chance {
    explicit Chance(Random& random) : random_(random), now_{random.state(), random.increment()} {}
    ~Chance() { random_.restore(now_.state, now_.step); }
    Chance(const Chance&) = delete;
    Chance& operator=(const Chance&) = delete;
    Items items() { return one(now_); }

private:
    Random& random_;
    AirChance now_;
};

AirFate fate(const ::AirFate& from) { return {from.delay, from.again, from.lost}; }
} // namespace

bool ReplayWindow::fresh(uint64_t number) const {
    static_assert(sizeof(ReplayWindow) == sizeof(SecureWindow));
    const SmallMemory memory;
    return nemi_fdg_secure_fresh(Items{const_cast<ReplayWindow*>(this), 1, sizeof(*this)}, number);
}

void ReplayWindow::mark(uint64_t number) {
    const SmallMemory memory;
    nemi_fdg_secure_mark(one(*this), number);
}

PacketLock packetLock(uint8_t kind, uint32_t session, uint64_t number) {
    PacketLock out;
    const SmallMemory memory;
    nemi_fdg_secure_head(kind, session, number, all(out.head), all(out.nonce));
    return out;
}

std::optional<PacketName> packetName(Wire packet) {
    uint64_t number = 0;
    const SmallMemory memory;
    const int64_t session = nemi_fdg_secure_session(items(packet), one(number));
    if (session < 0) return {};
    return PacketName{uint32_t(session), number};
}

std::optional<std::array<uint8_t, 24>> packetNew(const ReplayWindow& window, Wire packet) {
    std::array<uint8_t, 24> nonce;
    const SmallMemory memory;
    if (!nemi_fdg_secure_meet(Items{const_cast<ReplayWindow*>(&window), 1, sizeof(window)}, items(packet), all(nonce))) return {};
    return nonce;
}

std::array<uint8_t, kKeyMessage> keyMessage(bool toServer, uint32_t session, std::span<const uint8_t, kSaltSize> salt) {
    std::array<uint8_t, kKeyMessage> out;
    const SmallMemory memory;
    nemi_fdg_secure_key_message(toServer, session, items(salt), all(out));
    return out;
}

std::vector<uint8_t> request(Wire sealed) {
    std::vector<uint8_t> out(1000);
    const SmallMemory memory;
    if (!nemi_fdg_secure_request(items(sealed), all(out))) out.clear();
    return out;
}

std::optional<Wire> requestedTicket(Wire packet) {
    const SmallMemory memory;
    const int32_t size = nemi_fdg_secure_requested(items(packet));
    if (size < 0) return {};
    return packet.subspan(4, size_t(size));
}

std::array<uint8_t, kChallengeHead> challengeHead(uint32_t session) {
    std::array<uint8_t, kChallengeHead> out;
    const SmallMemory memory;
    nemi_fdg_secure_challenge(session, all(out));
    return out;
}

std::array<uint8_t, kPingSize> ping(uint64_t now) {
    std::array<uint8_t, kPingSize> out;
    const SmallMemory memory;
    nemi_fdg_secure_ping(now, all(out));
    return out;
}

std::optional<std::array<uint8_t, kPongSize>> pong(Wire ping, uint8_t load) {
    std::array<uint8_t, kPongSize> out;
    const SmallMemory memory;
    if (!nemi_fdg_secure_pong(items(ping), load, all(out))) return {};
    return out;
}

std::optional<uint32_t> answered(Wire pong, uint64_t now) {
    const SmallMemory memory;
    const int32_t late = nemi_fdg_secure_answered(items(pong), now);
    if (late < 0) return {};
    return uint32_t(late);
}

std::array<uint8_t, kTicketHead> ticketHead(uint64_t match, uint64_t expires, uint64_t build) {
    std::array<uint8_t, kTicketHead> out;
    const SmallMemory memory;
    nemi_fdg_ticket_head(match, expires, build, all(out));
    return out;
}

Ticket ticketOpen(Wire sealed, uint64_t now) {
    const SmallMemory memory;
    return ticket(nemi_fdg_ticket_open(items(sealed), now));
}

size_t ticketSecret(std::string_view player, uint8_t slot, std::span<const uint8_t, kTicketKeys> keys, std::span<uint8_t, kTicketSecret> out) {
    const SmallMemory memory;
    return size_t(nemi_fdg_ticket_secret(letters(player), slot, items(keys), items(out)));
}

Ticket ticketReadSecret(Wire plain) {
    const SmallMemory memory;
    return ticket(nemi_fdg_ticket_read_secret(items(plain)));
}

std::vector<uint8_t> ticketPack(const Ticket& numbers, std::string_view server, std::string_view player, std::span<const uint8_t, kTicketKeys> keys, Wire sealed) {
    const SmallMemory memory;
    std::vector<uint8_t> out(size_t(nemi_fdg_ticket_size(int32_t(server.size()), int32_t(player.size()), int32_t(sealed.size()))));
    nemi_fdg_ticket_pack(value(numbers), letters(server), letters(player), items(keys), items(sealed), all(out));
    return out;
}

Ticket ticketUnpack(Wire bytes) {
    const SmallMemory memory;
    return ticket(nemi_fdg_ticket_unpack(items(bytes)));
}

std::optional<Air> airNamed(const std::string& name) {
    bool known = false;
    const SmallMemory memory;
    const AirLink link = nemi_fdg_air_link(given(name), one(known));
    if (!known) return {};
    return std::bit_cast<Air>(link);
}

AirFate airCross(const Air& link, Random& random, uint32_t& burst) {
    Chance chance(random);
    const SmallMemory memory;
    return fate(nemi_fdg_air_cross(value(link), chance.items(), one(burst)));
}

AirFate airBetween(AirEnd& from, AirEnd& to, Random& random) {
    Chance chance(random);
    const bool itself = &from == &to;
    uint32_t bursts[2] = {from.burst, to.burst};
    const SmallMemory memory;
    const auto out = fate(nemi_fdg_air_between(value(from.link), value(to.link), from.off, to.off, chance.items(), Items{bursts, itself ? 1u : 2u, sizeof(uint32_t)}));
    from.burst = bursts[0];
    if (!itself) to.burst = bursts[1];
    return out;
}

std::vector<uint8_t> lanWrite(int32_t kind, uint64_t game, uint64_t call, uint16_t port, std::string_view label) {
    std::vector<uint8_t> out(kLanSize);
    const SmallMemory memory;
    out.resize(size_t(nemi_fdg_lan_write(kind, game, call, port, letters(label), all(out))));
    return out;
}

LanWord lanRead(Wire packet, uint64_t game) {
    const SmallMemory memory;
    const auto word = nemi_fdg_lan_read(items(packet), game);
    return {word.call, word.kind, word.port, word.label_size};
}

} // namespace nemi::fledge::net
