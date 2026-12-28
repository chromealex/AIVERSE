// Delaunay triangulations and exact signs (engine/fledge/Delaunay.h). The recorded results are those of the C++ that it
// took the place of: they must not change with the platform.
#include "engine/fledge/Delaunay.h"
#include <cmath>
#include <cstdio>
#include <cstring>
using namespace nemi::fledge;

static int failures = 0;
static void check(bool ok, const char* what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

template<class T> static void recorded(const char* what, const std::vector<T>& list, size_t count, uint32_t wanted) {
    uint32_t hash = 2166136261u;
    for (const T& item : list) {
        uint32_t words[sizeof(T) / 4];
        std::memcpy(words, &item, sizeof(T));
        for (uint32_t w : words) {
            hash = (hash ^ w) * 16777619u;
            hash ^= hash >> 15;
        }
    }
    if (list.size() != count || hash != wanted) std::fprintf(stderr, "%s: %zu, 0x%08x\n", what, list.size(), hash);
    check(list.size() == count && hash == wanted, what);
}

static uint32_t state = 1;
static uint32_t random(uint32_t below) {
    state = state * 1664525u + 1013904223u;
    return (state >> 8) % below;
}

static void signs() {
    const double far = 16777216;
    const ExactPoint a{far, far, far}, b{far + 1, far, far}, c{far, far + 1, far}, d{far, far, far + 1};
    check(exactSide(a, b, c, d) == 1 && exactSide(a, c, b, d) == -1, "a side");
    check(exactSide(a, {far + 1, far + 1, far}, {far + 2, far + 2, far}, {far, far + 3, far + 7}) == 0, "no side of a line");
    check(exactSphere(a, b, c, d, {far + 1, far + 1, far + 1}) == 0, "on the sphere");
    check(exactSphere(a, b, c, d, {far + .25, far + .25, far + .25}) == -1 && exactSphere(a, b, c, d, {far + 5, far, far}) == 1, "in and out");
    check(exactTurn({0, 0, 0}, {1, 1, 0}, {1e-30, 1.1e-30, 0}) == 1, "a turn that rounding would lose");
    int same = 0;
    for (int i = 0; i < 500; ++i) {
        ExactPoint p[5];
        for (auto& q : p) q = {random(5) * .1, random(5) * .1, random(5) * .1};
        same += exactSide(p[0], p[1], p[2], p[3]) == exactSide(p[0], p[1], p[2], p[3], true) &&
                exactSphere(p[0], p[1], p[2], p[3], p[4]) == exactSphere(p[0], p[1], p[2], p[3], p[4], true);
    }
    check(same == 500, "the short way gives the same signs");
}

static void plane() {
    std::vector<PlaneDot> dots(400), lattice, line;
    for (auto& p : dots) p = {int32_t(random(2000)) - 1000, int32_t(random(2000)) - 1000};
    recorded("loose dots", triangulatePlane(dots), 785, 0x43551aa0);
    for (int y = 0; y < 12; ++y)
        for (int x = 0; x < 12; ++x) lattice.push_back({x * 1000, y * 1000});
    recorded("a lattice", triangulatePlane(lattice), 242, 0x226928d1);
    for (int i = 0; i < 9; ++i) line.push_back({i, i});
    check(triangulatePlane(line).empty() && triangulatePlane({}).empty(), "nothing without an area");
    const std::vector<PlaneDot> wide{{-1048576, -1048576}, {1048576, -1048576}, {1048576, 1048576}, {1048576, 1048576}};
    check(triangulatePlane(wide).size() == 1, "the farthest corners, one of them twice");
}

static void space() {
    std::vector<ExactPoint> loose(300), lattice;
    for (auto& p : loose) p = {random(1000) * .125, random(1000) * .125, random(1000) * .125};
    const auto mesh = triangulateSpace(loose);
    check(mesh.failure == SpaceMesh::None && mesh.places == 300, "loose points");
    recorded("loose points", mesh.cells, 1766, 0xa7c641f3);
    for (int i = 0; i < 125; ++i) lattice.push_back({double(i % 5), double(i / 5 % 5), double(i / 25)});
    lattice.push_back(lattice[7]);
    const auto cells = triangulateSpace(lattice);
    check(cells.places == 125 && cells.first[125] == 7, "a point given twice");
    recorded("a lattice in space", cells.cells, 384, 0x20eb0974);

    std::vector<SpaceSide> sides;
    double volume = 0;
    for (uint32_t i = 0; i < cells.cells.size(); ++i) {
        const auto& c = cells.cells[i];
        const auto &a = lattice[c.v[0]], &b = lattice[c.v[1]], &d = lattice[c.v[2]], &e = lattice[c.v[3]];
        volume += ((b.x - a.x) * ((d.y - a.y) * (e.z - a.z) - (d.z - a.z) * (e.y - a.y)) - (b.y - a.y) * ((d.x - a.x) * (e.z - a.z) - (d.z - a.z) * (e.x - a.x)) +
                   (b.z - a.z) * ((d.x - a.x) * (e.y - a.y) - (d.y - a.y) * (e.x - a.x))) / 6;
        for (uint32_t s = 0; s < 4; ++s)
            if (c.n[s] == 0xffffffffu) sides.push_back({i, s});
    }
    check(std::abs(volume - 64) < 1e-9, "the cells fill the lattice");
    const auto in = findInSpace(lattice, cells.cells, sides, {1.25, 2.5, 3.125}, 0);
    double x = 0, y = 0, z = 0;
    for (int i = 0; i < 4; ++i) x += in.weights[i] * lattice[in.v[i]].x, y += in.weights[i] * lattice[in.v[i]].y, z += in.weights[i] * lattice[in.v[i]].z;
    check(in.inside && std::abs(x - 1.25) < 1e-6 && std::abs(y - 2.5) < 1e-6 && std::abs(z - 3.125) < 1e-6, "a point in the lattice");
    const auto out = findInSpace(lattice, cells.cells, sides, {2, 2, 7}, 3);
    check(!out.inside && out.distance == 3 && out.v[3] == 0xffffffffu, "a point above it");

    check(triangulateSpace(std::span(lattice).first(3)).failure == SpaceMesh::TooFewPlaces, "three points");
    check(triangulateSpace(std::span(lattice).first(25)).failure == SpaceMesh::OnOnePlane, "points on one plane");
}

int main() {
    signs();
    plane();
    space();
    if (!failures) std::puts("delaunay: OK");
    return failures != 0;
}
