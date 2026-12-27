#pragma once
// The field of a navigation mesh: solid and open spans, connections, erosion, regions and contours. Written in Fledge
// (nav_field.fdg). engine/nav/NavMeshGeneration.h gives the layout of the words and the meaning of each value.
#include <cstdint>
#include <span>

namespace nemi::fledge {

struct NavGrid {
    int32_t width, depth, spans; // columns, and the most spans in one
    int32_t sub, height;
    int32_t agentHeight, agentClimb, agentRadius;
    int32_t tile, contourError;
    int32_t filters; // 1: low hanging obstacles, 2: ledges, 4: low height
};

struct NavPlace {
    int32_t x, y, z;
};

struct NavFace {
    int32_t a, b, c, area;
};

struct NavBox {
    int32_t x0, y0, z0, x1, y1, z1, area, unused;
};

struct NavWindow {
    int32_t x0, z0, x1, z1; // columns, both ends included; empty if x0 > x1
};

struct NavWindows {
    NavWindow raster, filter, open, connect, erode, tiles;
};

// Computes each stage anew in its window. False if a column has more solid spans than there is room for: then only the
// first stage has run.
bool updateNavField(std::span<uint32_t> words, const NavGrid& grid, std::span<const NavPlace> places, std::span<const NavFace> faces,
                    std::span<const NavBox> boxes, const NavWindows& windows);

} // namespace nemi::fledge
