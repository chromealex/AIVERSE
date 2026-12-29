// Networks of roads as rows of numbers, for the .cpp files of engine/roads that hand them to Fledge (road_rows.fdg).
#pragma once
#include <span>
#include "RoadNet.h"

namespace nemi::roads::detail {

// Asks a document of roads for every key that Fledge reads from it, for rules_lint and rules_schema, which listen to the loader.
void markRead(const Json& roads);

// A network as a row of numbers for road_rows.fdg, which reads it in the same order.
struct Row {
    std::vector<Real> items;
    std::vector<std::string> kinds;

    void put(Real x) { items.push_back(x); }
    void put(Vec2 p) { items.insert(items.end(), {p.x, p.y}); }
    void count(int64_t n) { items.push_back(Real::fromInt(n)); }
    void lanes(const std::vector<RoadLaneDef>& list) {
        count(int64_t(list.size()));
        for (const auto& lane : list) {
            count(int64_t(lane.use));
            put(lane.width);
        }
    }

    Row(const RoadNetwork& n, const std::vector<RoadTypeDef>& types, Real step, Real cellMetres) {
        put(step);
        put(cellMetres);
        for (const auto& t : types) {
            kinds.push_back(t.id);
            count(t.category == "highway");
            count(t.unpaved());
            for (const Real x : {t.median, t.left.shoulder, t.left.sidewalk, t.right.shoulder, t.right.sidewalk}) put(x);
            lanes(t.forward);
            lanes(t.backward);
        }
        roads(n);
    }

    // The network alone. Its first number gives the others their type.
    explicit Row(const RoadNetwork& n) {
        count(0);
        roads(n);
    }

    void roads(const RoadNetwork& n) {
        count(int64_t(n.nodes.size()));
        for (const auto& node : n.nodes) {
            count(node.id);
            put(node.p);
            put(node.y);
        }
        count(int64_t(n.edges.size()));
        for (const auto& e : n.edges) edge(e);
    }

    void edge(const RoadEdge& e) {
        for (const int64_t x : {int64_t(e.id), int64_t(e.a), int64_t(e.b), int64_t(e.typeIndex), int64_t(e.curved), int64_t(e.reversed)}) count(x);
        put(e.c1);
        put(e.c2);
        put(e.y1);
        put(e.y2);
        for (const auto& at : e.attach)
            for (const int x : {int(at.edge), int(at.dir), int(at.lane0), int(at.lane1)}) count(x);
        count(int64_t(e.bays.size()));
        for (const auto& b : e.bays) {
            for (const Real x : {b.at, b.length, b.taper, b.width, b.stall}) put(x);
            for (const int x : {int(b.side), int(b.shelter), int(b.parking), int(b.inside)}) count(x);
        }
        count(int64_t(e.driveways.size()));
        for (const auto& d : e.driveways) {
            for (const Real x : {d.at, d.width, d.depth}) put(x);
            count(d.side);
        }
    }
};

// What road_rows.fdg, road_types.fdg and road_data.fdg wrote.
struct Reader {
    std::span<const Real> items;
    size_t at = 1;

    Real real() { return items[at++]; }
    int count() { return int(real().toInt()); }
    bool yes() { return count() != 0; }
    Vec2 place() {
        const Real x = real();
        return {x, real()};
    }
    std::vector<Vec2> places() {
        std::vector<Vec2> out;
        out.resize(size_t(count()));
        for (auto& p : out) p = place();
        return out;
    }

    template <class E> E choice() { return E(count()); }

    std::vector<RoadLaneDef> lanes() {
        std::vector<RoadLaneDef> out;
        out.resize(size_t(count()));
        for (auto& l : out) {
            l.use = choice<RoadLaneUse>();
            l.width = real();
        }
        return out;
    }

    RoadSideDef side() {
        RoadSideDef s;
        s.curb = choice<RoadCurb>();
        s.curbHeight = real();
        s.shoulder = real();
        s.shoulderSurface = choice<RoadSurface>();
        s.sidewalk = real();
        s.sidewalkSurface = choice<RoadSurface>();
        s.barrier = choice<RoadBarrier>();
        s.barrierHeight = real();
        return s;
    }

    RoadEdge edge() {
        RoadEdge e;
        for (int32_t* x : {&e.id, &e.a, &e.b, &e.typeIndex}) *x = count();
        e.curved = yes();
        e.reversed = yes();
        e.c1 = place();
        e.c2 = place();
        e.y1 = real();
        e.y2 = real();
        for (auto& at : e.attach) {
            at.edge = count();
            for (int8_t* x : {&at.dir, &at.lane0, &at.lane1}) *x = int8_t(count());
        }
        e.bays.resize(size_t(count()));
        for (auto& b : e.bays) {
            for (Real* x : {&b.at, &b.length, &b.taper, &b.width, &b.stall}) *x = real();
            b.side = int8_t(count());
            for (bool* x : {&b.shelter, &b.parking, &b.inside}) *x = yes();
        }
        e.driveways.resize(size_t(count()));
        for (auto& d : e.driveways) {
            for (Real* x : {&d.at, &d.width, &d.depth}) *x = real();
            d.side = int8_t(count());
        }
        return e;
    }

    RoadEdgeGeom line() {
        RoadEdgeGeom g;
        g.pts.resize(size_t(count()));
        for (auto& p : g.pts) {
            p.p = place();
            p.t = place();
            p.s = real();
            p.y = real();
            p.e = real();
        }
        g.length = real();
        g.trim0 = real();
        g.trim1 = real();
        for (auto& p : g.lateral) p = place();
        for (auto& side : g.gaps) {
            side.resize(size_t(count()));
            for (auto& [s0, s1] : side) {
                s0 = real();
                s1 = real();
            }
        }
        g.spans.resize(size_t(count()));
        for (auto& s : g.spans) {
            s.s0 = real();
            s.s1 = real();
            s.tunnel = yes();
        }
        g.bays.resize(size_t(count()));
        for (auto& b : g.bays) {
            for (Real* x : {&b.s0, &b.s1, &b.s2, &b.s3, &b.width, &b.laneWidth, &b.stall}) *x = real();
            b.side = int8_t(count());
            for (bool* x : {&b.shelter, &b.parking, &b.inLane}) *x = yes();
        }
        g.driveways.resize(size_t(count()));
        for (auto& d : g.driveways) {
            for (Real* x : {&d.s, &d.half, &d.flare, &d.depth}) *x = real();
            d.side = int8_t(count());
        }
        for (size_t end = 0; end < 2; ++end) {
            g.wear[end] = real();
            g.wearInto[end] = count();
            g.worn[end] = yes();
        }
        return g;
    }

    RoadJunctionGeom junction() {
        RoadJunctionGeom j;
        j.node = count();
        j.centre = place();
        j.y = real();
        for (int left = count(); left > 0; --left) {
            j.arms.push_back(count());
            j.armEnd.push_back(int8_t(count()));
        }
        j.outline = places();
        for (int left = count(); left > 0; --left) {
            j.corners.push_back(places());
            const int arm = count();
            j.cornerArms.push_back({arm, count()});
        }
        j.signal = yes();
        j.split = yes();
        return j;
    }
};

// `row` is what road_rows.write_shape gave.
inline RoadGeometry readShape(std::span<const Real> row, std::vector<std::string> issues) {
    RoadGeometry G;
    G.issues = std::move(issues);
    Reader from{row};
    for (int left = from.count(); left > 0; --left) G.edges.push_back(from.line());
    for (int left = from.count(); left > 0; --left) G.junctions.push_back(from.junction());
    for (int left = from.count(); left > 0; --left) G.nodeJunction.push_back(from.count());
    for (int left = from.count(); left > 0; --left) {
        G.cuts.push_back(from.places());
        G.cutEdge.push_back(from.count());
    }
    return G;
}

} // namespace nemi::roads::detail
