#pragma once
// What someone remembers to have seen: sightings.fdg.
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <vector>

namespace nemi::fledge {

struct SeenThing {
    int64_t entity = 0, x = 0, y = 0, z = 0, threat = 0;
    uint64_t seenAt = 0;
};
using SeenThings = std::map<int64_t, SeenThing>;
bool noteSighting(SeenThings& known, uint64_t most, const SeenThing& one);
bool forgetSightings(SeenThings& known, uint64_t now, uint64_t life);
std::optional<SeenThing> worstSighting(const SeenThings& known, uint64_t now, uint64_t life);

struct AwareOf {
    int64_t watcher, target;
    int32_t level;
    bool visible;
};
// Twice the place of what a bot is told, and one more for what it may fight.
std::vector<int32_t> tellBot(std::span<const AwareOf> list, int64_t watcher, int32_t remember, int32_t engage, bool (*told)(void*, int32_t), void* owner);

} // namespace nemi::fledge
