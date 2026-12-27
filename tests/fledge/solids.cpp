// The booleans of closed bodies and the breaking of a box (engine/fledge/Solids.h). The recorded results are those of the
// C++ that it took the place of: a model must not change with the platform.
#include "engine/fledge/Solids.h"
#include <bit>
#include <cmath>
#include <cstdio>
#include <thread>
using namespace nemi::fledge;

static int failures = 0;
static void check(bool ok, const char* what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

using Body = std::vector<SolidCorner>;

// Six sides of `parts` x `parts` squares. With `bulge` the box swells. The numbers of the recorded bodies have few bits,
// so that no compiler rounds them.
static Body body(float x, float y, float z, float half, int parts, float bulge) {
    Body out;
    for (int side = 0; side < 6; ++side) {
        const auto corner = [&](int i, int j) {
            const float a = 2.f * float(i) / float(parts) - 1.f, b = 2.f * float(j) / float(parts) - 1.f;
            const float c = side < 3 ? 1.f : -1.f, d = side < 3 ? b : -b;
            float p[3];
            p[side % 3] = c;
            p[(side + 1) % 3] = a;
            p[(side + 2) % 3] = d;
            const float grow = half * (1.f + bulge * (2.f - (p[0] * p[0] * p[1] * p[1] + p[1] * p[1] * p[2] * p[2] + p[2] * p[2] * p[0] * p[0])));
            SolidCorner v{{x + p[0] * grow, y + p[1] * grow, z + p[2] * grow}, {0, 0, 0}, {a, b}, int32_t(out.size())};
            v.normal[side % 3] = c;
            return v;
        };
        for (int i = 0; i < parts; ++i)
            for (int j = 0; j < parts; ++j) {
                const SolidCorner a = corner(i, j), b = corner(i + 1, j), c = corner(i + 1, j + 1), d = corner(i, j + 1);
                for (const SolidCorner& v : {a, b, c, a, c, d}) out.push_back(v);
            }
    }
    for (size_t i = 0; i < out.size(); ++i) out[i].source = int32_t(i);
    return out;
}

static double volume(const Body& b) {
    double sum = 0;
    for (size_t i = 0; i < b.size(); i += 3) {
        const float *p = b[i].position, *q = b[i + 1].position, *r = b[i + 2].position;
        sum += double(p[0]) * (double(q[1]) * r[2] - double(q[2]) * r[1]) + double(p[1]) * (double(q[2]) * r[0] - double(q[0]) * r[2]) +
               double(p[2]) * (double(q[0]) * r[1] - double(q[1]) * r[0]);
    }
    return sum / 6;
}

static uint32_t hash(const Body& b) {
    uint32_t h = 2166136261u;
    const auto add = [&](uint32_t v) { h = (h ^ v) * 16777619u; };
    for (const SolidCorner& c : b) {
        for (float v : c.position) add(std::bit_cast<uint32_t>(v));
        for (float v : c.normal) add(std::bit_cast<uint32_t>(v));
        for (float v : c.uv) add(std::bit_cast<uint32_t>(v));
        add(uint32_t(c.source));
    }
    return h;
}

struct Recorded {
    size_t corners;
    uint32_t hash;
};

static void booleans() {
    const Body box = body(0, 0, 0, .5f, 1, 0), moved = body(.5f, 0, 0, .5f, 1, 0), round = body(.3125f, .1875f, .125f, .375f, 4, .25f);
    const struct {
        const Body *a, *b;
        SolidOperation operation;
        double volume;
        Recorded recorded;
    } cases[] = {
        {&box, &moved, SolidOperation::Union, 1.5, {96, 0x363b1a35u}},
        {&box, &moved, SolidOperation::Subtract, .5, {48, 0x3fcdb086u}},
        {&box, &moved, SolidOperation::Intersect, .5, {48, 0x5a00f546u}},
        {&box, &round, SolidOperation::Union, 0, {2736, 0x6ce4252bu}},
        {&box, &round, SolidOperation::Subtract, 0, {2613, 0x66735430u}},
        {&box, &round, SolidOperation::Intersect, 0, {1890, 0x1160ec94u}},
        {&round, &box, SolidOperation::Subtract, 0, {1800, 0xaca5d46fu}},
    };
    std::vector<double> volumes;
    for (const auto& c : cases) {
        const SolidResult r = combineSolids(*c.a, *c.b, c.operation);
        check(r.failure.empty(), "a boolean of two bodies");
        volumes.push_back(volume(r.corners));
        if (c.volume > 0) check(std::abs(volumes.back() - c.volume) < 1e-5, "the volume of two boxes");
        if (r.corners.size() != c.recorded.corners || hash(r.corners) != c.recorded.hash) {
            std::fprintf(stderr, "got {%zu, 0x%08xu}\n", r.corners.size(), hash(r.corners));
            check(false, "the recorded result");
        }
    }
    check(std::abs(volumes[4] + volumes[5] - volume(box)) < 1e-4, "both parts of the box make the box");
    check(std::abs(volumes[3] - volumes[4] - volume(round)) < 1e-4, "the union is the rest of the box and the other body");
    check(std::abs(volumes[5] + volumes[6] - volume(round)) < 1e-4, "both parts of the other body make it");
}

static void limits() {
    const Body box = body(0, 0, 0, .5f, 1, 0), far = body(9, 0, 0, .5f, 1, 0);
    const SolidResult apart = combineSolids(box, far, SolidOperation::Intersect);
    check(apart.failure.empty() && apart.corners.empty(), "bodies that do not touch share nothing");
    check(combineSolids({}, box, SolidOperation::Union).corners.size() == box.size(), "nothing and a box");
    // Each side of a round body gets a plane of its own, all behind each other.
    const SolidResult deep = combineSolids(body(0, 0, 0, 1, 16, .25f), box, SolidOperation::Union);
    check(deep.failure == "CSG depth budget exceeded" && deep.corners.empty(), "a body with too many planes");
    check(!combineSolids(std::span(box).first(4), box, SolidOperation::Union).failure.empty(), "a corner too many");
}

static void cells() {
    const CellPoint low{-1, -2, 0}, high{2, 1, 1};
    std::vector<CellPoint> sites;
    uint32_t state = 7;
    const auto unit = [&] { return double((state = state * 1664525u + 1013904223u) >> 8) / 16777216.; };
    for (int i = 0; i < 24; ++i) sites.push_back({-1 + 3 * unit(), -2 + 3 * unit(), unit()});
    const auto made = breakBox(low, high, sites);
    check(made.size() == sites.size(), "a cell for each site");
    double sum = 0, border = 0;
    for (size_t i = 0; i < made.size(); ++i) {
        check(made[i].size() >= 4, "a cell has four sides or more");
        for (const CellSide& side : made[i]) {
            // A pyramid from the site to the side.
            const CellPoint &p = side.points[0], &q = side.points[1], &r = side.points[2], &s = sites[i];
            const double ux = q.x - p.x, uy = q.y - p.y, uz = q.z - p.z, vx = r.x - p.x, vy = r.y - p.y, vz = r.z - p.z;
            const double nx = uy * vz - uz * vy, ny = uz * vx - ux * vz, nz = ux * vy - uy * vx;
            const double far = std::abs((p.x - s.x) * nx + (p.y - s.y) * ny + (p.z - s.z) * nz) / std::sqrt(nx * nx + ny * ny + nz * nz);
            sum += side.area * far / 3;
            if (side.neighbour < 0) {
                border += side.area;
                continue;
            }
            bool back = false;
            for (const CellSide& other : made[size_t(side.neighbour)])
                back |= other.neighbour == int(i) && std::abs(other.area - side.area) < 1e-9;
            check(back || side.area < 1e-9, "two cells share a side of one size");
        }
    }
    check(std::abs(sum - 9) < 1e-6, "the cells fill the box");
    check(std::abs(border - 30) < 1e-6, "the cells cover the sides of the box");
    check(breakBox(low, high, {}).empty(), "no sites");
    check(breakBox(low, high, std::span(sites).first(1))[0].size() == 6, "one site gets the box");
}

int main() {
    booleans();
    limits();
    cells();
    std::thread(booleans).join();
    if (!failures) std::puts("solids: OK");
    return failures != 0;
}
