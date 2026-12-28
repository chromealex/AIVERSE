// Spline road network: map "roadNetwork" parsing and the shared geometry (RoadNet.h, docs/roads.md).
#include "RoadNet.h"
#include <algorithm>
#include <stdexcept>
#include "engine/fledge/RoadNet.h"

namespace nemi::roads {

namespace {

const Real kOne = Real::fromInt(1), kHalf = Real::fromRatio(1, 2);

Vec2 unit(Vec2 v, Vec2 def = {Real::fromInt(1), {}}) {
    const Real l = v.length();
    return q16(l) > 8 ? v / l : def;
}
Vec2 lerp(Vec2 a, Vec2 b, Real t) { return a + (b - a) * t; }
Real lerpF(Real a, Real b, Real t) { return a + (b - a) * t; }

} // namespace

Vec2 roadNormal(Vec2 t) { return {-t.y, t.x}; }

Real roadBayWidth(const RoadEdgeGeom& g, int side, Real s) {
    Real w{};
    for (auto& b : g.bays) {
        if (b.side != side || s <= b.s0 || s >= b.s3) continue;
        Real k = kOne;
        if (s < b.s1) k = (s - b.s0) / (b.s1 - b.s0);
        else if (s > b.s2) k = (b.s3 - s) / (b.s3 - b.s2);
        k = k * k * (Real::fromInt(3) - k * 2);   // smoothstep: the kerb bends in and out gently
        w = fxMax(w, b.width * k);
    }
    return w;
}

Vec2 roadBezier(Vec2 a, Vec2 c1, Vec2 c2, Vec2 b, Real t) {
    const Real u = kOne - t;
    return a * (u * u * u) + c1 * (u * u * t * 3) + c2 * (u * t * t * 3) + b * (t * t * t);
}
Real roadBezierScalar(Real a, Real c1, Real c2, Real b, Real t) {
    const Real u = kOne - t;
    return a * (u * u * u) + c1 * (u * u * t * 3) + c2 * (u * t * t * 3) + b * (t * t * t);
}

Real roadLaneOffset(const RoadTypeDef& t, int dir, int k, bool leftHand) {
    const auto& v = t.lanesOf(dir);
    Real off = t.median / 2;
    for (int i = 0; i < k && i < int(v.size()); ++i) off += v[size_t(i)].width;
    if (k >= 0 && k < int(v.size())) off += v[size_t(k)].width / 2;
    else off += (v.empty() ? Real::fromRatio(7, 8) : v.back().width) / 2;
    // forward lanes on the right of the centre line (right-hand traffic)
    const int s = (dir > 0) != leftHand ? 1 : -1;
    return off * s;
}

// ------------------------------------------------------------------ geometry

RoadSample roadSampleAt(const RoadEdgeGeom& g, Real s) {
    if (g.pts.empty()) return {};
    if (s <= g.pts.front().s) return g.pts.front();
    if (s >= g.pts.back().s) return g.pts.back();
    size_t lo = 0, hi = g.pts.size() - 1;
    while (hi - lo > 1) { const size_t m = (lo + hi) / 2; (g.pts[m].s <= s ? lo : hi) = m; }
    const RoadSample& a = g.pts[lo];
    const RoadSample& b = g.pts[hi];
    const Real span = b.s - a.s;
    const Real t = span > Real{} ? (s - a.s) / span : Real{};
    RoadSample r;
    r.p = lerp(a.p, b.p, t);
    r.t = unit(lerp(a.t, b.t, t), a.t);
    r.s = s;
    r.y = lerpF(a.y, b.y, t);
    r.e = lerpF(a.e, b.e, t);
    return r;
}

void roadProject(const RoadEdgeGeom& g, Vec2 p, Real& s, Real& lateral) {
    s = {}; lateral = {};
    if (g.pts.size() < 2) return;
    Real best{};
    bool have = false;
    for (size_t i = 0; i + 1 < g.pts.size(); ++i) {
        const Vec2 a = g.pts[i].p, d = g.pts[i + 1].p - a;
        const Real L2 = d.lengthSq();
        Real t = L2 > Real{} ? fxClamp((p - a).dot(d) / L2, {}, kOne) : Real{};
        const Vec2 q = a + d * t;
        const Real dist = (p - q).lengthSq();
        if (!have || dist < best) {
            have = true; best = dist;
            s = lerpF(g.pts[i].s, g.pts[i + 1].s, t);
            lateral = (p - q).dot(roadNormal(unit(d)));
        }
    }
}

Vec2 roadLanePoint(const RoadTypeDef& t, const RoadEdgeGeom& g, int dir, int k, Real s, bool leftHand) {
    const RoadSample r = roadSampleAt(g, s);
    return r.p + roadNormal(r.t) * roadLaneOffset(t, dir, k, leftHand);
}

void roadStripPolygons(const RoadEdgeGeom& g, Real s0, Real s1, Real left, Real right, std::vector<std::vector<Vec2>>& out) {
    if (g.pts.size() < 2 || s1 <= s0) return;
    std::vector<RoadSample> pts;
    pts.push_back(roadSampleAt(g, s0));
    for (auto& p : g.pts) if (p.s > s0 && p.s < s1) pts.push_back(p);
    pts.push_back(roadSampleAt(g, s1));
    for (size_t i = 0; i + 1 < pts.size(); ++i) {
        const Vec2 na = roadNormal(pts[i].t), nb = roadNormal(pts[i + 1].t);
        out.push_back({pts[i].p + na * left, pts[i + 1].p + nb * left, pts[i + 1].p + nb * right, pts[i].p + na * right});
    }
}

void roadFillPolygon(const std::vector<Vec2>& poly, int w, int h, const std::function<void(int)>& fn) {
    if (poly.size() < 3) return;
    Real x0 = poly[0].x, x1 = x0, z0 = poly[0].y, z1 = z0;
    for (auto& p : poly) { x0 = fxMin(x0, p.x); x1 = fxMax(x1, p.x); z0 = fxMin(z0, p.y); z1 = fxMax(z1, p.y); }
    const int cx0 = std::max(0, int(x0.floorInt())), cx1 = std::min(w - 1, int(x1.floorInt()));
    const int cz0 = std::max(0, int(z0.floorInt())), cz1 = std::min(h - 1, int(z1.floorInt()));
    std::vector<Real> xs;
    for (int z = cz0; z <= cz1; ++z) {
        const Real zc = Real::fromInt(z) + kHalf;
        xs.clear();
        for (size_t i = 0; i < poly.size(); ++i) {   // crossings of the row through the cell centres (even-odd)
            const Vec2 a = poly[i], b = poly[(i + 1) % poly.size()];
            if ((a.y <= zc) == (b.y <= zc)) continue;
            xs.push_back(a.x + (b.x - a.x) * ((zc - a.y) / (b.y - a.y)));
        }
        std::sort(xs.begin(), xs.end());
        for (size_t k = 0; k + 1 < xs.size(); k += 2)
            for (int x = std::max(cx0, int((xs[k] - kHalf).floorInt()) + 1); x <= cx1; ++x) {
                const Real xc = Real::fromInt(x) + kHalf;
                if (xc < xs[k]) continue;
                if (xc >= xs[k + 1]) break;
                fn(z * w + x);
            }
    }
}

namespace {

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

// The shape that road_rows.fdg wrote.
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

} // namespace

RoadGeometry buildRoadGeometry(const RoadNetwork& n, const std::vector<RoadTypeDef>& types, const RoadGround& ground, Real step, Real cellMetres) {
    const Row net(n, types, fxMax(step, Real::fromRatio(1, 8)), cellMetres);
    RoadGeometry G;
    const std::vector<Real> row = fledge::roadShapeRow<Real>(net.items, net.kinds, ground, G.issues);
    if (row.empty()) throw std::runtime_error("roads: the shape of the network could not be made");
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

std::vector<uint8_t> rasterizeRoads(const RoadNetwork& n, const std::vector<RoadTypeDef>& types, int w, int h) {
    const Row net(n, types, Real::fromRatio(1, 2), Real::fromInt(4));
    return fledge::roadCells<Real>(net.items, net.kinds, w, h);
}

Json roadDecks(const RoadNetwork& n, const std::vector<RoadTypeDef>& types, const RoadGeometry& G) {
    Json list = Json::array();
    for (size_t i = 0; i < n.edges.size(); ++i) {
        const RoadEdgeGeom& g = G.edges[i];
        const RoadTypeDef& t = types[size_t(n.edges[i].typeIndex)];
        int k = 0;
        for (auto& sp : g.spans) {
            // Open movable drawbridges are not drivable decks (vehicles must stop before the lifted/swung span).
            if (!sp.tunnel && !n.edges[i].bridge.passable()) { ++k; continue; }
            // the deck reaches a little past the span onto the ground, so cars drive up onto it
            const Real s0 = fxMax(sp.s0 - Real::fromInt(2), Real{}), s1 = fxMin(sp.s1 + Real::fromInt(2), g.length);
            Json d = Json::object();
            d.set("id", Json::string("road_" + std::to_string(n.edges[i].id) + "_" + std::to_string(k++)));
            d.set("width", Json::number((t.carriageway(1) + t.carriageway(-1)) + Real::fromRatio(1, 2)));
            if (!sp.tunnel && n.edges[i].bridge.hasScheme()) {
                d.set("bridgeScheme", Json::string(n.edges[i].bridge.scheme));
                d.set("bridgeMaterial", Json::string(n.edges[i].bridge.material));
            }
            Json path = Json::array();
            Real last = Real::fromInt(-1000);
            auto add = [&](const RoadSample& r) {
                if (r.s - last < Real::fromRatio(1, 4)) return;
                last = r.s;
                Json p = Json::array();
                p.push(Json::number(r.p.x)); p.push(Json::number(r.p.y)); p.push(Json::number(r.e));
                path.push(p);
            };
            add(roadSampleAt(g, s0));
            for (auto& p : g.pts) if (p.s > s0 && p.s < s1) add(p);
            add(roadSampleAt(g, s1));
            if (path.size() < 2) continue;
            d.set("path", path);
            if (sp.tunnel) d.set("tunnel", Json::fromBool(true));
            list.push(d);
        }
    }
    return list;
}

} // namespace nemi::roads
