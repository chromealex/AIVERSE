// The C++ side of SceneAsset.h and SceneStreamingCells.h: the rules are in engine/fledge/scene_manifest.fdg and scene_cells.fdg.
#include "engine/data/fledge/FileBytes.h"
#include "engine/scene/SceneStreamingCells.h"

namespace nemi::scene {
using namespace nemi::fledge::detail;

bool SceneAsset::validKey(const std::string& key) { return nemi_fdg_scene_key(given(key)); }

bool SceneAsset::decodeId(const Json& node, uint64_t& out, bool allowZero) {
    if(!node.isNumber()) return false;
    const int64_t id = nemi_fdg_scene_whole(given(node.numberLiteral()));
    if(id < 0 || (id == 0 && !allowZero)) return false;
    out = uint64_t(id);
    return true;
}

bool SceneAsset::decode(const Json& data, SceneAsset& out, std::string* error) {
    const ThreadMemory memory;
    const Paper paper(data);
    std::string why;
    fl_arr_long rows{};
    if(!worked(rows, why, [&](auto* to) { return nemi_fdg_scene_manifest(PAPER(paper), to); })) {
        if(error) *error = why;
        return false;
    }
    SceneAsset made;
    made.id = data["id"].str();
    const int64_t* at = rows.ptr;
    const int64_t* const end = at + rows.len;
    const auto& needs = data["dependencies"].items();
    for(int64_t left = *at++; left > 0; --left) made.dependencies.push_back(needs[size_t(*at++)].str());
    const auto& things = data["objects"].items();
    for(; at != end; at += 3) {
        const Json& thing = things[size_t(at[0])];
        made.objects.push_back({uint64_t(at[1]), uint64_t(at[2]), thing["prefab"].str(), thing.has("properties") ? thing["properties"] : Json::object()});
    }
    out = std::move(made);
    if(error) error->clear();
    return true;
}

namespace {
vec3 point(const StreamingVec3& v) { return {v.x, v.y, v.z}; }
ScenePortal door(const StreamingPortal& p) {
    ScenePortal out{};
    out.point = point(p.point);
    out.normal = point(p.normal);
    out.enter = p.enterMargin;
    out.exit = p.exitMargin;
    out.shown = p.enabled;
    return out;
}
}

namespace cellRules {
std::string fault(const StreamingCellDesc& d) {
    const ThreadMemory memory;
    return text(nemi_fdg_scene_cell_fault(point(d.boundsMin), point(d.boundsMax), d.prefetchDistance, d.unloadDistance, d.minResidentSeconds, d.retrySeconds,
                                          d.releaseDelaySeconds));
}
bool openPortal(StreamingPortal& p) {
    const ScenePortal made = nemi_fdg_scene_portal(door(p));
    if(made.shown) p.normal = {made.normal.x, made.normal.y, made.normal.z};
    return made.shown;
}
float distance(const StreamingVec3& p, const StreamingVec3& lo, const StreamingVec3& hi) { return nemi_fdg_scene_away(point(p), point(lo), point(hi)); }
void reach(StreamingCellStatus& cell, std::span<const StreamingObserver> people) {
    static_assert(sizeof(StreamingObserver) == 7 * sizeof(float));
    const SceneReach now = nemi_fdg_scene_reach(point(cell.desc.boundsMin), point(cell.desc.boundsMax), door(cell.desc.portal), cell.behindPortal,
                                                items(std::span(reinterpret_cast<const float*>(people.data()), people.size() * 7)));
    cell.distance = now.seen;
    cell.boxDistance = now.box;
    cell.behindPortal = now.behind;
}
bool leaves(StreamingCellStatus& cell, double now) {
    const auto& d = cell.desc;
    SceneStay stay{};
    stay.since = cell.state == StreamingCellState::Resident ? cell.residentAt : cell.requestedAt;
    stay.away = cell.releaseSince;
    stay = nemi_fdg_scene_hold(stay, d.portal.enabled && !d.portal.releaseBehind ? cell.boxDistance : cell.distance, d.unloadDistance, d.minResidentSeconds,
                               d.releaseDelaySeconds, now);
    cell.releaseSince = stay.away;
    cell.releasesAvoided += stay.stayed;
    return stay.gone;
}
}

} // namespace nemi::scene
