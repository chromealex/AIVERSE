#include "MatchTicket.h"
#include "LockstepMode.h"
#include <chrono>
#include <cstring>
#include "../core/Hash.h"
#include "engine/fledge/NetSecure.h"

namespace nemi::net {

namespace {
using Keys = std::array<uint8_t, fledge::net::kTicketKeys>;   // to the server, then to the client
static_assert(kMacSize == 16);

Keys joined(const TicketClaims& c) {
    Keys both;
    std::memcpy(both.data(), c.c2s.data(), 32);
    std::memcpy(both.data() + 32, c.s2c.data(), 32);
    return both;
}

void take(TicketClaims& c, const fledge::net::Ticket& t, const Bytes& bytes) {
    c.playerId.assign(bytes.begin() + t.player, bytes.begin() + t.player + t.playerSize);
    c.slot = uint8_t(t.slot);
    std::memcpy(c.c2s.data(), bytes.data() + t.keys, 32);
    std::memcpy(c.s2c.data(), bytes.data() + t.keys + 32, 32);
}
} // namespace

uint64_t unixMs() {
    using namespace std::chrono;
    return uint64_t(duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count());
}

ClientTicket issueTicket(const Key& serverKey, TicketClaims claims, const std::string& serverAddress) {
    if (isZero(claims.c2s)) claims.c2s = randomKey();
    if (isZero(claims.s2c)) claims.s2c = randomKey();
    if (claims.playerId.size() > 64) claims.playerId.resize(64);
    std::array<uint8_t, fledge::net::kTicketSecret> secret;
    Keys keys = joined(claims);
    const size_t size = fledge::net::ticketSecret(claims.playerId, claims.slot, keys, secret);
    Nonce nonce;
    secureRandom(nonce.data(), nonce.size());
    const auto head = fledge::net::ticketHead(claims.matchId, claims.expiresAtMs, claims.compatHash);
    Bytes sealed(head.begin(), head.end());   // sealed = public header || nonce || cipher || mac
    sealed.insert(sealed.end(), nonce.begin(), nonce.end());
    const Bytes c = aeadSeal(serverKey, nonce, head.data(), head.size(), secret.data(), size);
    sealed.insert(sealed.end(), c.begin(), c.end());
    wipe(secret.data(), secret.size());
    wipe(keys.data(), keys.size());
    ClientTicket t;
    t.server = serverAddress;
    t.claims = claims;
    t.sealed = std::move(sealed);
    return t;
}

std::optional<TicketClaims> openTicket(const Key& serverKey, const Bytes& sealed, uint64_t nowUnixMs) {
    const auto open = fledge::net::ticketOpen(sealed, nowUnixMs);
    if (!open.good) return std::nullopt;
    constexpr size_t kHead = fledge::net::kTicketHead;
    Nonce nonce;
    std::memcpy(nonce.data(), sealed.data() + kHead, nonce.size());
    Bytes plain;
    if (!aeadOpen(serverKey, nonce, sealed.data(), kHead, sealed.data() + kHead + 24, sealed.size() - kHead - 24, plain)) return std::nullopt;
    TicketClaims c;
    c.matchId = open.match; c.expiresAtMs = open.expires; c.compatHash = open.build;
    const auto secret = fledge::net::ticketReadSecret(plain);
    if (secret.good) take(c, secret, plain);
    wipe(plain.data(), plain.size());
    if (!secret.good) return std::nullopt;
    return c;
}

std::string ClientTicket::encode() const {
    fledge::net::Ticket numbers;
    numbers.match = claims.matchId; numbers.expires = claims.expiresAtMs; numbers.build = claims.compatHash; numbers.slot = claims.slot;
    Keys keys = joined(claims);
    Bytes bytes = fledge::net::ticketPack(numbers, server, claims.playerId, keys, sealed);
    wipe(keys.data(), keys.size());
    std::string s = "aivt1." + toHexString(bytes.data(), bytes.size());
    wipe(bytes.data(), bytes.size());
    return s;
}

std::optional<ClientTicket> ClientTicket::decode(const std::string& text) {
    if (text.rfind("aivt1.", 0) != 0 || text.size() > 4096) return std::nullopt;
    Bytes b;
    if (!fromHexString(text.substr(6), b)) return std::nullopt;
    const auto parts = fledge::net::ticketUnpack(b);
    ClientTicket t;
    if (parts.good) {
        t.server.assign(b.begin() + parts.server, b.begin() + parts.server + parts.serverSize);
        t.claims.matchId = parts.match; t.claims.compatHash = parts.build; t.claims.expiresAtMs = parts.expires;
        take(t.claims, parts, b);
        t.sealed.assign(b.begin() + parts.sealed, b.begin() + parts.sealed + parts.sealedSize);
    }
    wipe(b.data(), b.size());
    if (!parts.good) return std::nullopt;
    return t;
}

std::string compatibilityKey(const std::string& appVersion, uint32_t protocol, const std::string& mapId) {
    // A float build adds its mode, so it never meets deterministic players (LockstepMode.h); the deterministic
    // key keeps the original format.
    return appVersion + "|protocol:" + std::to_string(protocol) + "|map:" + mapId + (lockstepSupported() ? "" : "|numeric:float");
}

uint64_t compatibilityHash(const std::string& key) {
    Hasher h;
    h.bytes(key.data(), key.size());
    return h.value();
}

} // namespace nemi::net
