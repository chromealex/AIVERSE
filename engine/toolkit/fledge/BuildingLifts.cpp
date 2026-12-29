// The C++ side of engine/toolkit/BuildingCirculationRuntime.h: the rules are in building_lift.fdg and building_route.fdg.
#include "engine/toolkit/BuildingCirculationRuntime.h"

#include "engine/fledge/Call.h"

namespace nemi::lib::systems {

using namespace nemi::fledge::detail;

namespace {

BuildingLift given(const BuildingLiftSnapshot& s, int64_t rest) {
    BuildingLift out{};
    out.revision = s.revision;
    out.y = s.platformYmm;
    out.rest = rest;
    out.feature = int32_t(s.featureIndex);
    out.phase = int32_t(s.phase);
    out.floor = int32_t(s.currentFloor);
    out.target = int32_t(s.targetFloor);
    out.elapsed = int32_t(s.phaseElapsedMs);
    out.passengers = int32_t(s.passengerCount);
    return out;
}

// A cabin as Fledge knows it; `back` gives the cabin what changed.
struct Known {
    BuildingLiftCabin& cabin;
    BuildingLift lift;
    explicit Known(BuildingLiftCabin& from) : cabin(from), lift(given(from.state, from.travelRemainder)) {
        if (!from.pendingMotion) return;
        lift.moved = true;
        lift.was = from.pendingMotion->oldYmm;
        lift.moved_at = from.pendingMotion->revision;
    }
    operator Items() { return items(std::span(&lift, 1)); }
    void back() {
        cabin.state = {.platformYmm = lift.y, .revision = lift.revision, .featureIndex = uint32_t(lift.feature), .currentFloor = uint32_t(lift.floor),
            .targetFloor = uint32_t(lift.target), .phaseElapsedMs = uint32_t(lift.elapsed), .passengerCount = uint32_t(lift.passengers),
            .phase = BuildingLiftPhase(lift.phase)};
        cabin.travelRemainder = lift.rest;
        auto& pose = cabin.pose;
        pose.yMm = lift.y;
        pose.revision = lift.revision;
        if (lift.moved)
            cabin.pendingMotion = BuildingLiftPlatformMotion{cabin.state.featureIndex, lift.was, lift.y, pose.x0, pose.z0, pose.x1, pose.z1, pose.thickness, lift.moved_at};
    }
};

Items rows(const std::vector<int64_t>& floors) {
    return items(std::span(floors));
}

} // namespace

namespace liftRules {

bool orderLift(BuildingLiftCabin& cabin, const std::vector<int64_t>& floors, LiftOrder order, uint32_t floor, uint32_t count) {
    Known known(cabin);
    const bool done = nemi_fdg_lift_order(Items(known), rows(floors), int32_t(order), int32_t(floor), int32_t(count));
    if (done) known.back();
    return done;
}

bool advanceLift(BuildingLiftCabin& cabin, const std::vector<int64_t>& floors, uint32_t ms, std::vector<BuildingLiftEvent>* events) {
    Known known(cabin);
    int64_t told[24];
    int32_t count = 0;
    const bool changed = nemi_fdg_lift_advance(Items(known), rows(floors), int32_t(std::min(ms, 1001u)), items(std::span(told)), items(std::span(&count, 1)));
    known.back();
    if (events)
        for (int i = 0; i < count; ++i)
            events->push_back({BuildingLiftEvent::Kind(told[i * 3]), cabin.state.featureIndex, uint32_t(told[i * 3 + 1]), uint64_t(told[i * 3 + 2])});
    return changed;
}

bool liftFits(const BuildingLiftCabin& cabin, const std::vector<int64_t>& floors, const BuildingLiftSnapshot& state) {
    BuildingLift own = given(cabin.state, cabin.travelRemainder), other = given(state, 0);
    return nemi_fdg_lift_fits(items(std::span(&own, 1)), items(std::span(&other, 1)), rows(floors));
}

bool takeLift(BuildingLiftCabin& cabin, const std::vector<int64_t>& floors, const BuildingLiftSnapshot& state, int64_t rest, bool live) {
    Known known(cabin);
    BuildingLift other = given(state, rest);
    const bool taken = nemi_fdg_lift_take(Items(known), items(std::span(&other, 1)), rows(floors), live);
    if (taken) known.back();
    return taken;
}

std::vector<int64_t> liftLandings(const BuildingStructureGraph& graph, uint32_t feature, std::string& error) {
    std::vector<int32_t> at;
    std::vector<float> y, roomY;
    GivenTexts rooms;
    for (const auto& socket : graph.sockets) {
        if (socket.kind != BuildingFeatureKind::Elevator || socket.featureIndex != feature) continue;
        at.push_back(int32_t(socket.repeatIndex));
        y.push_back(socket.y);
    }
    for (const auto& room : graph.rooms) {
        rooms.list.push_back(nemi::fledge::detail::given(room.id));
        roomY.push_back(room.y0);
    }
    const ThreadMemory memory;
    fl_arr_long out{};
    if (nemi_fdg_lift_landings(items(std::span(at)), items(std::span(y)), rooms, items(std::span(roomY)), &out) != 0) {
        error = nemi_fdg_error();
        return {};
    }
    return {out.ptr, out.ptr + out.len};
}

std::string liftWrong(const std::vector<int64_t>& floors, const BuildingLiftPlatformPose& pose) {
    const ThreadMemory memory;
    return text(nemi_fdg_lift_wrong(rows(floors), pose.x0, pose.z0, pose.x1, pose.z1, pose.thickness));
}

} // namespace liftRules

float buildingLiftOpenFraction(const BuildingLiftSnapshot& state) {
    return nemi_fdg_lift_opening(int32_t(state.phase), int32_t(std::min(state.phaseElapsedMs, BuildingLiftController::kDoorTimeMs)));
}

BuildingRoomRoute planBuildingRoomRoute(const BuildingStructureGraph& graph, const std::string& start, const std::string& goal, const BuildingRoutePolicy& policy,
    const std::map<uint32_t, BuildingLiftController>* lifts) {
    BuildingRoomRoute out;
    if (start.empty() || goal.empty() || graph.rooms.empty() || !graph) {
        out.error = "Invalid room route request";
        return out;
    }
    using nemi::fledge::detail::given;
    GivenTexts rooms, ids, from, to;
    std::vector<int32_t> kinds, working;
    rooms.list.reserve(graph.rooms.size());
    for (const auto& room : graph.rooms) rooms.list.push_back(given(room.id));
    for (GivenTexts* list : {&ids, &from, &to}) list->list.reserve(graph.connections.size());
    kinds.reserve(graph.connections.size());
    for (const auto& edge : graph.connections) {
        ids.list.push_back(given(edge.id));
        from.list.push_back(given(edge.from));
        to.list.push_back(given(edge.to));
        kinds.push_back(int32_t(edge.kind));
    }
    if (lifts && policy.allowElevators && policy.requireAvailableLift)
        for (const auto& [feature, lift] : *lifts)
            if (lift.online()) working.push_back(int32_t(feature));
    const ThreadMemory memory;
    fl_arr_int way{};
    if (nemi_fdg_building_route(rooms, ids, from, to, items(std::span(kinds)), given(start), given(goal), policy.allowStairs, policy.allowElevators, policy.requireAvailableLift,
            items(std::span(working)), &way) != 0) {
        out.error = nemi_fdg_error();
        return out;
    }
    out.reachable = true;
    out.steps.reserve(size_t(way.len));
    for (int64_t i = 0; i < way.len; ++i) {
        const bool back = way.ptr[i] < 0;
        const auto& edge = graph.connections[size_t(std::abs(way.ptr[i]) - 1)];
        out.steps.push_back({edge.id, back ? edge.to : edge.from, back ? edge.from : edge.to,
            edge.kind == BuildingConnectionKind::Stair          ? BuildingRouteAction::ClimbStairs
                : edge.kind == BuildingConnectionKind::Elevator ? BuildingRouteAction::RequestLift
                                                                : BuildingRouteAction::WalkThrough});
    }
    return out;
}

} // namespace nemi::lib::systems
