#pragma once
#include "engine/game/Native.h"
#include "WaypointPolicy.h"
namespace ai_waypoint_demo {
struct RouteProgress { Progress progress; std::uint32_t accepted{}; };
inline void io(aiverse::Archive& a,RouteProgress& r) {
    a(r.progress.visited,r.progress.retryAt,r.progress.revision,r.accepted);
    if (!valid(r.progress)) a.fail();
}
}
std::unique_ptr<aiverse::game::NativeModule> createAiWaypoints();
