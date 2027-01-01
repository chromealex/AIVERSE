// The C++ side of BuildingRouteExecutor.h and BuildingStreamPolicy.h: the rules are in engine/fledge/building_steps.fdg and building_stream.fdg.
#include "engine/toolkit/BuildingRouteExecutor.h"
#include "engine/toolkit/BuildingStreamPolicy.h"

#include "engine/fledge/Call.h"

namespace nemi::lib::systems {
using namespace nemi::fledge::detail;

namespace {

template <class List, class Of> std::vector<fl_str> words(const List& from, Of of) {
    std::vector<fl_str> out;
    out.reserve(from.size());
    for (const auto& x : from) out.push_back(given(std::invoke(of, x)));
    return out;
}
template <class List, class Of> std::vector<int32_t> kinds(const List& from, Of of) {
    std::vector<int32_t> out;
    for (const auto& x : from) out.push_back(int32_t(std::invoke(of, x)));
    return out;
}
std::vector<fl_str> liftPlaces(const BuildingStructureGraph& graph) {
    std::vector<fl_str> out;
    for (const auto& s : graph.sockets)
        if (s.kind == BuildingFeatureKind::Elevator) out.push_back(given(s.id));
    return out;
}

// Eleven numbers: sizes, corners, and the eye from the corner of the building.
void addRow(std::vector<double>& to, const BuildingPlacedInstance& i, Vec3 eye) {
    const auto& b = i.resource.local->building;
    const auto& m = b.mesh;
    const auto& o = i.placement.origin;
    to.insert(to.end(), {b.constructionSize.width, b.constructionSize.depth, m.boundsMin[0], m.boundsMin[1], m.boundsMin[2], m.boundsMax[0], m.boundsMax[1], m.boundsMax[2],
                         eye.x.toDouble() - o.x.toDouble(), eye.y.toDouble() - o.y.toDouble(), eye.z.toDouble() - o.z.toDouble()});
}

} // namespace

namespace routeRules {

std::string fault(const BuildingRoomRoute& route, const BuildingStructureGraph& graph, const std::string& room) {
    const ThreadMemory memory;
    const auto names = words(graph.rooms, &BuildingGraphRoom::id);
    using Edge = BuildingGraphConnection;
    const auto ids = words(graph.connections, &Edge::id), from = words(graph.connections, &Edge::from), to = words(graph.connections, &Edge::to), lifts = liftPlaces(graph);
    using Step = BuildingRouteStep;
    const auto edges = words(route.steps, &Step::edgeId), here = words(route.steps, &Step::fromRoom), there = words(route.steps, &Step::toRoom);
    const auto how = kinds(graph.connections, &Edge::kind), actions = kinds(route.steps, &Step::action);
    return text(nemi_fdg_building_way_fault(items(std::span(names)), items(std::span(ids)), items(std::span(from)), items(std::span(to)), items(std::span(how)),
                                            items(std::span(lifts)), items(std::span(edges)), items(std::span(here)), items(std::span(there)), items(std::span(actions)), given(room)));
}

std::optional<uint32_t> lift(const std::string& edge, const BuildingStructureGraph& graph) {
    const ThreadMemory memory;
    const auto places = liftPlaces(graph);
    const int32_t feature = nemi_fdg_building_way_lift(given(edge), items(std::span(places)));
    if (feature < 0) return {};
    return uint32_t(feature);
}

BuildingRoutePhase first(BuildingRouteAction action) { return BuildingRoutePhase(nemi_fdg_building_way_first(int32_t(action))); }

BuildingRoutePhase pump(BuildingRoutePhase phase, uint32_t from, uint32_t to, BuildingLiftController& lift) {
    const auto ready = [](void* l, int32_t floor) { return static_cast<BuildingLiftController*>(l)->readyAt(uint32_t(floor)); };
    const auto call = [](void* l, int32_t floor) { return static_cast<BuildingLiftController*>(l)->call(uint32_t(floor)); };
    const auto go = [](void* l, int32_t floor) { return static_cast<BuildingLiftController*>(l)->requestDestination(uint32_t(floor)); };
    return BuildingRoutePhase(nemi_fdg_building_way_pump(int32_t(phase), int32_t(from), int32_t(to), {ready, &lift}, {call, &lift}, {go, &lift}));
}

} // namespace routeRules

bool validBuildingStreamPolicy(const BuildingStreamPolicy& p) {
    return nemi_fdg_building_stream_sound(p.enterDistance, p.exitDistance, p.maxInstances, p.maxModels, p.maxNewModels);
}

bool buildingStreamDistanceSquared(const BuildingPlacedInstance& i, Vec3 eye, double& out) {
    std::vector<double> row;
    addRow(row, i, eye);
    const double far = nemi_fdg_building_stream_away(items(std::span(row)), int32_t(i.placement.yaw & 0xff));
    if (far < 0) return false;
    out = far;
    return true;
}

bool planBuildingStream(std::span<const BuildingPlacedInstance> input, Vec3 eye, const BuildingStreamPolicy& policy, const std::set<uint64_t>& previous,
                        const std::function<bool(const std::string&)>& isResident, BuildingStreamPlan& out, std::string* error) {
    const auto fail = [&](std::string why) {
        if (error) *error = std::move(why);
        return false;
    };
    if (input.size() > 65536 || !validBuildingStreamPolicy(policy)) return fail("Invalid building stream policy or candidate budget");
    std::vector<uint64_t> ids;
    std::vector<int32_t> turns, models;
    std::vector<double> sizes;
    std::vector<uint8_t> shown;
    std::map<std::string_view, int32_t> known;
    std::vector<const std::string*> keys;
    sizes.reserve(input.size() * 11);
    for (const auto& i : input) {
        const bool sound = i.resource && validBuildingInstancePlacement(i.placement);
        ids.push_back(i.placement.id);
        turns.push_back(sound ? int32_t(i.placement.yaw) : -1);
        shown.push_back(previous.contains(i.placement.id));
        if (sound) addRow(sizes, i, eye);
        else sizes.resize(sizes.size() + 11);
        const auto [at, added] = known.try_emplace(i.resource.modelKey, int32_t(keys.size()));
        if (added) keys.push_back(&i.resource.modelKey);
        models.push_back(at->second);
    }
    struct Host { const std::function<bool(const std::string&)>& ask; const std::vector<const std::string*>& keys; } host{isResident, keys};
    const auto ready = [](void* user, int32_t model) { const auto& h = *static_cast<Host*>(user); return h.ask(*h.keys[size_t(model)]); };
    const ThreadMemory memory;
    fl_arr_int said{};
    if (nemi_fdg_building_stream_plan(policy.enterDistance, policy.exitDistance, int32_t(policy.maxInstances), int32_t(policy.maxNewModels), int32_t(policy.maxModels),
                                      items(std::span(ids)), items(std::span(turns)), items(std::span(sizes)), items(std::span(shown)), items(std::span(models)), {ready, &host}, &said))
        return fail(nemi_fdg_error());
    BuildingStreamPlan next;
    next.outside = size_t(said.ptr[0]);
    next.deferred = size_t(said.ptr[1]);
    next.newModels = size_t(said.ptr[2]);
    for (int64_t k = 3; k < int64_t(said.len); ++k) {
        const auto& chosen = input[size_t(said.ptr[k])];
        next.instances.push_back(&chosen);
        next.selectedIds.insert(chosen.placement.id);
        next.selectedModels.insert(chosen.resource.modelKey);
    }
    out = std::move(next);
    if (error) error->clear();
    return true;
}

} // namespace nemi::lib::systems
