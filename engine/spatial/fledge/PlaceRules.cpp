#include "engine/spatial/fledge/PlaceRules.h"
#include "engine/fledge/Call.h"
#include <array>
#include <bit>

namespace nemi::fledge::place {
using namespace nemi::fledge::detail;

namespace {
template <class T> Items one(T& x) { return {&x, 1, sizeof(T)}; }
Items letters(std::string_view text) { return items(std::span(text)); }
} // namespace

std::string guestName(std::string_view name) {
    std::array<char, 24> out;
    const SmallMemory memory;
    return {out.data(), size_t(nemi_fdg_door_guest(letters(name), items(std::span(out))))};
}

std::vector<uint8_t> message(uint8_t kind, Wire rest) {
    std::vector<uint8_t> out(3 + rest.size());
    const SmallMemory memory;
    nemi_fdg_door_head(kind, items(std::span(out)));
    if (!rest.empty()) std::memcpy(out.data() + 3, rest.data(), rest.size());
    return out;
}

std::vector<uint8_t> hello(std::string_view name, Wire ticket) {
    std::vector<uint8_t> out(7 + 24 + 512);
    const SmallMemory memory;
    out.resize(size_t(nemi_fdg_door_hello(letters(name), items(ticket), items(std::span(out)))));
    return out;
}

Hello readHello(Wire message) {
    const SmallMemory memory;
    return std::bit_cast<Hello>(nemi_fdg_door_read_hello(items(message)));
}

bool isProof(Wire message, size_t size) {
    const SmallMemory memory;
    return nemi_fdg_door_is_proof(items(message), int32_t(size));
}

Reply reply(Wire message, bool hasTicket) {
    const SmallMemory memory;
    return std::bit_cast<Reply>(nemi_fdg_door_reply(items(message), hasTicket));
}

std::string source(std::string_view connection) {
    const SmallMemory memory;
    const auto at = nemi_fdg_door_source(letters(connection));
    return std::string(connection.substr(size_t(at.at), size_t(at.size)));
}

bool may(Bucket& bucket, double perSecond, double most, uint64_t now) {
    const SmallMemory memory;
    return nemi_fdg_door_may(one(bucket), perSecond, most, now);
}

bool full(const Bucket& bucket, double perSecond, double most, uint64_t now) {
    const SmallMemory memory;
    return nemi_fdg_door_full(value(bucket), perSecond, most, now);
}

Trip tripStart(uint64_t seed) {
    const SmallMemory memory;
    const auto from = nemi_fdg_trip_start(seed);
    Trip out;
    static_assert(sizeof(out) == sizeof(from));
    std::memcpy(&out, &from, sizeof(out));
    return out;
}

void tripDial(Trip& trip, uint64_t now) {
    const SmallMemory memory;
    nemi_fdg_trip_dial(one(trip), now);
}

void tripLost(Trip& trip, const Patience& patience, uint64_t now, int status) {
    const SmallMemory memory;
    nemi_fdg_trip_lost(one(trip), value(patience), now, status);
}

Look tripLook(Trip& trip, const Patience& patience, const Sight& sight, uint64_t now) {
    const SmallMemory memory;
    return Look(nemi_fdg_trip_look(one(trip), value(patience), value(sight), now));
}

void tripSuspend(Trip& trip, uint64_t now) {
    const SmallMemory memory;
    nemi_fdg_trip_suspend(one(trip), now);
}

bool tripResume(Trip& trip, const Patience& patience, uint64_t now) {
    const SmallMemory memory;
    return nemi_fdg_trip_resume(one(trip), value(patience), now);
}

uint32_t tripPing(const Trip& trip) {
    const SmallMemory memory;
    return uint32_t(nemi_fdg_trip_ping(value(trip)));
}

Bot botStart(uint32_t seed) {
    Bot out{.state = seed * 0x9E3779B97F4A7C15ull + 1, .step = (uint64_t(seed) << 1) | 1, .ticks = 0, .aimAt = 0, .spawnAt = 0, .yaw = 0, .wander = 0, .run = false};
    const SmallMemory memory;
    nemi_fdg_bot_start(one(out));
    return out;
}

bool botTick(Bot& bot, float turn, bool there) {
    const SmallMemory memory;
    return nemi_fdg_bot_tick(one(bot), turn, there);
}

int botChoose(Bot& bot, size_t bodies) {
    const SmallMemory memory;
    return nemi_fdg_bot_choose(one(bot), int32_t(bodies));
}

BotMove botThink(Bot& bot, const BotView& view) {
    const SmallMemory memory;
    const auto from = nemi_fdg_bot_think(one(bot), value(view));
    BotMove out;
    static_assert(sizeof(out) == sizeof(from));
    std::memcpy(&out, &from, sizeof(out));
    return out;
}
} // namespace nemi::fledge::place
