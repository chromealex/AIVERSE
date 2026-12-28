#include "SphereWays.h"
#include "Call.h"
#include <stdexcept>

namespace nemi::fledge {
using namespace detail;
namespace {

#define SPHERE(s) (s).frequency, items(std::span((s).cost)), items(row((s).joins))

std::span<const int64_t> row(const std::vector<GridJoin>& joins) {
    return {reinterpret_cast<const int64_t*>(joins.data()), joins.size() * 6};
}

std::span<const int32_t> ints(std::span<const GridEnds> ends) {
    return {reinterpret_cast<const int32_t*>(ends.data()), ends.size() * 2};
}

template <class T> struct Reader {
    std::span<const T> row;
    size_t at = 0;

    // Nothing comes back for a sphere that is not valid.
    template <class List> Reader(const List& from, bool wanted) : row(reinterpret_cast<const T*>(from.ptr), size_t(from.len)) {
        if (wanted && row.empty()) throw std::invalid_argument("sphere: the sphere or a join is not valid");
    }
    bool more() const { return at < row.size(); }
    T next() { return row[at++]; }
    template <class Out> std::vector<Out> list(size_t n) {
        const auto from = row.subspan(at, n);
        at += n;
        return {from.begin(), from.end()};
    }
    SphereVector point() {
        at += 3;
        return {row[at - 3], row[at - 2], row[at - 1]};
    }
    void way(GridWay& out, size_t n) {
        for (; n > 0; --n) {
            out.cells.push_back(int32_t(next()));
            out.joins.push_back(int32_t(next()));
        }
    }
};

std::vector<int32_t> flat(const GridWay& way) {
    if (way.cells.empty() || way.cells.size() != way.joins.size()) throw std::invalid_argument("sphere: the way is not valid");
    std::vector<int32_t> out;
    for (size_t i = 0; i < way.cells.size(); ++i) {
        out.push_back(way.cells[i]);
        out.push_back(way.joins[i]);
    }
    return out;
}

} // namespace

std::vector<SphereWay> sphereWays(const SphereCosts& sphere, std::span<const GridEnds> ends, bool coarseFirst, int32_t most) {
    const ThreadMemory memory;
    Reader<int64_t> r(nemi_fdg_sphere_ways(coarseFirst, SPHERE(sphere), items(ints(ends)), most), !ends.empty());
    std::vector<SphereWay> out;
    while (r.more()) {
        SphereWay& way = out.emplace_back();
        way.cost = r.next();
        way.reached = r.next() != 0;
        way.looked = r.next();
        r.way(way, size_t(r.next()));
    }
    return out;
}

GridField sphereField(const SphereCosts& sphere, std::span<const int32_t> goals) {
    const ThreadMemory memory;
    Reader<int64_t> r(nemi_fdg_sphere_field(SPHERE(sphere), items(goals)), true);
    GridField out;
    out.cost = r.list<int64_t>(sphere.cost.size());
    out.next = r.list<int32_t>(sphere.cost.size());
    return out;
}

std::vector<SphereWalk> sphereWalks(const SphereCosts& sphere, std::span<const GridEnds> ends) {
    const ThreadMemory memory;
    Reader<int64_t> r(nemi_fdg_sphere_walks(sphere.frequency, items(std::span(sphere.cost)), items(ints(ends))), !ends.empty());
    std::vector<SphereWalk> out;
    while (r.more()) {
        SphereWalk& walk = out.emplace_back();
        walk.clear = r.next() != 0;
        walk.stop = int32_t(r.next());
        walk.cost = r.next();
        walk.entered = int32_t(r.next());
    }
    return out;
}

GridWay spherePull(const SphereCosts& sphere, const GridWay& way, int32_t most) {
    const auto cells = flat(way);
    const ThreadMemory memory;
    Reader<int64_t> r(nemi_fdg_sphere_pull(SPHERE(sphere), items(std::span(cells)), most), true);
    GridWay out;
    out.cost = r.next();
    r.way(out, r.row.size() / 2);
    return out;
}

SphereRoute sphereRoute(const SphereCosts& sphere, const GridWay& way, double radius, std::span<const double> distances) {
    const auto cells = flat(way);
    const ThreadMemory memory;
    Reader<double> r(nemi_fdg_sphere_route(SPHERE(sphere), items(std::span(cells)), radius, items(distances)), true);
    SphereRoute out;
    out.length = r.next();
    const size_t through = size_t(r.next()), pieces = size_t(r.next());
    out.cells = r.list<int32_t>(through);
    out.radii = r.list<double>(way.cells.size());
    for (size_t i = 0; i < pieces; ++i) {
        SpherePiece& p = out.pieces.emplace_back();
        p.kind = SpherePiece::Kind(int32_t(r.next()));
        p.join = int32_t(r.next());
        for (SphereVector* x : {&p.a, &p.b, &p.c, &p.axis}) *x = r.point();
        for (double* x : {&p.weight, &p.from, &p.to, &p.start, &p.length}) *x = r.next();
    }
    while (r.more()) {
        SpherePlace& p = out.places.emplace_back();
        p.place = r.point();
        p.heading = r.point();
        p.piece = int32_t(r.next());
        p.end = r.next() != 0;
    }
    return out;
}

std::vector<SphereLevel> sphereLevels(const SphereCosts& sphere) {
    const ThreadMemory memory;
    Reader<int32_t> r(nemi_fdg_sphere_levels(SPHERE(sphere)), false); // a small sphere has none
    std::vector<SphereLevel> out;
    while (r.more()) {
        SphereLevel& level = out.emplace_back();
        const int32_t f = level.costs.frequency = r.next();
        level.above = r.list<uint32_t>(sphere.cost.size());
        level.costs.cost = r.list<uint8_t>(size_t(10 * f * f + 2));
    }
    return out;
}

std::vector<uint32_t> sphereSteps(const SphereCosts& sphere, SphereSteps which, int32_t level) {
    const ThreadMemory memory;
    Reader<uint32_t> r(nemi_fdg_sphere_steps(int32_t(which), level, SPHERE(sphere)), true);
    return r.list<uint32_t>(r.row.size());
}

std::vector<uint32_t> sphereBounds(const SphereCosts& sphere, std::span<const int32_t> goals, int32_t level) {
    const ThreadMemory memory;
    Reader<uint32_t> r(nemi_fdg_sphere_bounds(level, SPHERE(sphere), items(goals)), !goals.empty());
    return r.list<uint32_t>(r.row.size());
}

} // namespace nemi::fledge
