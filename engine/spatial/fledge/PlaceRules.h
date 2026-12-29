#pragma once
// The door of a place server, a player's link to it and players without a person, over place_door.fdg, place_link.fdg and
// place_bot.fdg. Connections, keys and the world are in apps/place.
#include "engine/spatial/FloatVector.h"
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge::place {
using Wire = std::span<const uint8_t>;

inline constexpr uint8_t kChallenge = 'C', kProof = 'P', kAdmit = 'A', kReject = 'R';
std::string guestName(std::string_view name); // what of it may be a name
std::vector<uint8_t> message(uint8_t kind, Wire rest);
std::vector<uint8_t> hello(std::string_view name, Wire ticket);
struct Hello {
    int32_t name = 0, ticket = 0, ticketSize = 0; // the name begins at byte 5
    bool good = false;
};
Hello readHello(Wire message);
bool isProof(Wire message, size_t size); // the proof begins at byte 3
struct Reply {
    int32_t kind = 0, reason = 0; // kChallenge: the number begins at byte 3; kAdmit: the name at byte 4; kReject
};
Reply reply(Wire message, bool hasTicket);
std::string source(std::string_view connection); // the address without its port

struct Bucket {
    double left = 0;
    uint64_t at = 0;
};
bool may(Bucket& bucket, double perSecond, double most, uint64_t now);
bool full(const Bucket& bucket, double perSecond, double most, uint64_t now);

struct Trip {
    uint64_t attemptAt, snapshotAt, snapshots, retryAt, suspendedAt, pingAt, chance;
    uint32_t backoff, attempts, reconnects, pings, ping[5];
    int32_t status;
    bool ever, was;
};
struct Patience {
    uint32_t unstable, stale, attempt, backoff, backoffMost, resume;
};
struct Sight {
    uint64_t snapshots;
    uint32_t ping;
    bool ready, connected, seated;
};
enum class Look { GoOn, Began, Lost };
Trip tripStart(uint64_t seed);
void tripDial(Trip& trip, uint64_t now);
void tripLost(Trip& trip, const Patience& patience, uint64_t now, int status);
Look tripLook(Trip& trip, const Patience& patience, const Sight& sight, uint64_t now);
void tripSuspend(Trip& trip, uint64_t now);
bool tripResume(Trip& trip, const Patience& patience, uint64_t now); // true: dial at once
uint32_t tripPing(const Trip& trip);

struct Bot {
    uint64_t state, step, ticks, aimAt, spawnAt;
    float yaw, wander;
    bool run;
};
struct BotView {
    render::float3 at, goal;
    bool hasGoal, walks, push, jump, spawn;
};
struct BotMove {
    float yaw;
    bool run, jump, push, spawn, reached;
};
Bot botStart(uint32_t seed);
bool botTick(Bot& bot, float turn, bool there); // true: it wants another body to go to
int botChoose(Bot& bot, size_t bodies);
BotMove botThink(Bot& bot, const BotView& view);
} // namespace nemi::fledge::place
