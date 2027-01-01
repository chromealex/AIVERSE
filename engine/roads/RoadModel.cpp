#include "RoadModel.h"
#include <algorithm>
#include "RoadBridgeAdapter.h"
#include "RoadRows.h"

namespace nemi::roads {
namespace {

float f(Real v) { return float(v.toDouble()); }

// road_model.fdg reads these in the same order.
struct Looks : fledge::RoadLooks {
    void put(std::initializer_list<float> list) { numbers.insert(numbers.end(), list); }

    void side(const RoadSideDef& s) {
        put({float(s.curb), float(s.barrier), float(s.shoulderSurface), float(s.sidewalkSurface), f(s.curbHeight), f(s.barrierHeight)});
    }

    void kind(const RoadTypeDef& t) {
        put({float(t.surface), float(t.medianSurface), float(t.medianBarrier), float(t.laneLines || t.centre != RoadMarking::None),
             float(t.crossings), float(t.look["median"].getBool("curb", false)),
             std::clamp(f(t.look.getFx("wear", Real::fromInt(1))), 0.0f, 3.0f)});
        side(t.left);
        side(t.right);
        const size_t count = numbers.size();
        put({0});
        for (const RoadPropDef& p : t.props) {
            if (!p.type.empty()) continue; // the simulation places these
            ++numbers[count];
            names.insert(names.end(), {p.shape, p.model});
            put({float(p.side), f(p.spacing), f(p.phase), f(p.offset), f(p.scale), float(p.onBridges)});
        }
    }
};

} // namespace

RoadModel buildRoadModel(const RoadNetwork& n, const std::vector<RoadTypeDef>& types, const RoadModelOptions& options) {
    const detail::Row net(n, types, Real::fromRatio(1, 2), Real::fromInt(4));
    Looks looks;
    for (const RoadTypeDef& t : types) looks.kind(t);
    for (const RoadEdge& e : n.edges) looks.put({float(e.bridge.hasScheme())});
    looks.cell = options.cellMetres;
    looks.ground = options.heightAt;
    looks.bridge = [&](int road, float length, float wide, float high) { return roadBridgeRow(n.edges[size_t(road)], length, wide, high); };
    looks.signals = n.signals;
    looks.single = options.single;
    looks.group = options.group;
    RoadModel out;
    std::vector<Real> shape;
    std::vector<std::string> issues;
    out.parts = fledge::roadParts<Real>(net.items, net.kinds, looks, shape, issues);
    out.geometry = detail::readShape(shape, std::move(issues));
    return out;
}

} // namespace nemi::roads
