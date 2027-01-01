// Road types: the built-in library and rules "roadTypes" (docs/roads.md § Road types), read by engine/fledge/road_types.fdg.
#include "RoadRows.h"
#include "engine/fledge/RoadNet.h"

namespace nemi::roads {

Real RoadTypeDef::carriageway(int dir) const {
    Real w = median / 2;
    for (auto& l : lanesOf(dir)) w += l.width;
    return w;
}
Real RoadTypeDef::halfWidth(int side) const {
    // right-hand: the forward lanes are on the right side of the centre line; the view / traffic mirror for left-hand
    const RoadSideDef& s = side > 0 ? right : left;
    return carriageway(side > 0 ? 1 : -1) + s.shoulder + s.sidewalk;
}
bool RoadTypeDef::drivable() const {
    for (auto* v : {&forward, &backward})
        for (auto& l : *v) if (l.use == RoadLaneUse::Car || l.use == RoadLaneUse::Bus) return true;
    return false;
}

Real roadCellMeters(const Json& rules) {
    const Real cm = rules.isObject() && rules.has("cellMeters") ? rules.getFx("cellMeters") : Real::fromInt(4);
    return cm > Real{} ? cm : Real::fromInt(4);
}

std::vector<RoadTypeDef> loadRoadTypes(const Json& rules) {
    detail::markRead(rules);
    std::vector<std::string> texts;
    const std::vector<Real> row = fledge::roadTypesRow<Real>(rules.dump(-1), texts);
    detail::Reader read{row, 0};
    size_t next = 0;
    const auto word = [&] { return std::move(texts[next++]); };
    std::vector<RoadTypeDef> out(size_t(read.count()));
    for (RoadTypeDef& t : out) {
        for (std::string* s : {&t.id, &t.name, &t.category}) *s = word();
        if (const std::string look = word(); !look.empty()) t.look = Json::parse(look);
        t.forward = read.lanes();
        t.backward = read.lanes();
        t.median = read.real();
        t.left = read.side();
        t.right = read.side();
        t.medianSurface = read.choice<RoadSurface>();
        t.medianBarrier = read.choice<RoadBarrier>();
        t.surface = read.choice<RoadSurface>();
        t.centre = read.choice<RoadMarking>();
        for (bool* x : {&t.laneLines, &t.crossings, &t.builtin}) *x = read.yes();
        t.speed = read.real();
        t.props.resize(size_t(read.count()));
        for (RoadPropDef& p : t.props) {
            for (std::string* s : {&p.shape, &p.model, &p.type}) *s = word();
            p.side = int8_t(read.count());
            p.onBridges = read.yes();
            for (Real* x : {&p.spacing, &p.phase, &p.offset, &p.scale}) *x = read.real();
        }
    }
    return out;
}

Json roadTypesToJson(const Json& rules) { return Json::parse(fledge::roadTypesSaid<Real>(rules.dump(-1))); }

int findRoadType(const std::vector<RoadTypeDef>& types, const std::string& id) {
    for (size_t i = 0; i < types.size(); ++i) if (types[i].id == id) return int(i);
    return -1;
}

} // namespace nemi::roads
