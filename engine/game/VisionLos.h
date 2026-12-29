// Flat-map line of sight of the vision reference (Vision.cpp visionFlatRef; engine/fledge/fog_sight.fdg) for tools and the
// GPU twin (engine/game/GpuVision.h). Heights are integers in 1/64 units (corner sums); occ = ground + dynamic blockers per
// cell, x fastest.
#pragma once
#include "engine/fledge/FogSight.h"
#include <cstdint>
#include <vector>

namespace nemi::game {

// One viewer of a vision pass. Mode 0: line of sight (eye = ground at the eye cell + eye heights, targets at
// base + targetUp); the eye cell must be inside the map, as in the reference. Mode 1: level rule (cells whose cliff level is above eye are hidden).
struct VisionFlatViewer {
    int32_t cx = 0, cy = 0, r = 0;
    int64_t eye = 0;
    uint32_t mode = 0;
};

// The cells one viewer sees, as the reference visits them: box (2r+1)^2 rows from (cx - r, cy - r), 1 = seen
// (inside the map, inside the sight ellipse dx^2 + e2 dy^2 <= r^2, visible). r < 0 gives an empty box.
inline void visionFlatViewerCells(const int64_t* occ, const int64_t* base, const int8_t* level, int W, int H, int e2,
                                  int64_t targetUp, const VisionFlatViewer& v, std::vector<uint8_t>& out) {
    out.clear();
    if (v.r < 0) return;
    const size_t n = size_t(W) * size_t(H);
    const fledge::SightEye eye{v.cx, v.cy, v.r, v.eye};
    out = fledge::sightSquare(v.mode == 0 ? fledge::sightSeen({occ, n}, {base, n}, W, H, eye, e2, targetUp) : fledge::sightBelow({level, n}, W, H, eye, e2), W, eye);
}

} // namespace nemi::game
