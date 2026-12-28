#pragma once
// Delaunay triangulations in the plane and in space, and the exact signs that they rest on. Written in Fledge
// (delaunay.fdg, exact.fdg). engine/spatial/Delaunay2.h and Tetrahedralization.h are what the engine uses.
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

struct ExactPoint {
    double x, y, z;
};

// 1 if d is on the side of the triangle a, b, c that its normal points to, -1 if on the other, 0 if on its plane. With
// `slow` the short way for clear cases is left out: for tests.
int exactSide(const ExactPoint& a, const ExactPoint& b, const ExactPoint& c, const ExactPoint& d, bool slow = false);
// For four points with exactSide 1: -1 if e is inside the sphere through them, 1 if outside, 0 if on it.
int exactSphere(const ExactPoint& a, const ExactPoint& b, const ExactPoint& c, const ExactPoint& d, const ExactPoint& e, bool slow = false);
// 1 if c is on the left of the way from a to b, seen along z.
int exactTurn(const ExactPoint& a, const ExactPoint& b, const ExactPoint& c);

struct PlaneDot {
    int32_t x, y; // within 2^20 of 0
};

struct PlaneTriangle {
    uint32_t a, b, c;
};

// Against the clock, the lowest corner first, in rising order. Of equal points only the first is used.
std::vector<PlaneTriangle> triangulatePlane(std::span<const PlaneDot> points);

struct SpaceCell {
    uint32_t v[4]; // rising, except that the last two may be the other way round, so that exactSide is 1
    uint32_t n[4]; // the cell across from each, or 0xffffffff
};

struct SpaceMesh {
    std::vector<SpaceCell> cells; // in rising order
    std::vector<uint32_t> first;  // of each point: the first one at the same place
    uint32_t places = 0;          // how many are different
    enum { None, TooFewPlaces, OnOnePlane } failure = None;
};

SpaceMesh triangulateSpace(std::span<const ExactPoint> points);

// A side of the mesh: the one of a cell across from this vertex.
struct SpaceSide {
    uint32_t cell, slot;
};

struct SpaceSpot {
    int32_t inside;
    uint32_t cell;
    uint32_t v[4]; // outside: three vertices of the nearest side, and 0xffffffff
    float weights[4];
    float distance;
    int32_t steps;
};

// Walks from the cell `hint` towards the point.
SpaceSpot findInSpace(std::span<const ExactPoint> points, std::span<const SpaceCell> cells, std::span<const SpaceSide> sides, const ExactPoint& at, uint32_t hint);

} // namespace nemi::fledge
