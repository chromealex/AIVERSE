#pragma once
// Prepares flat outlines, such as those of text and logos, to become solid. Written in Fledge (outlines.fdg). For building
// models, not for the render loop.
#include "Curves.h"

namespace nemi::fledge {

struct RimPoint {
    FlatPoint point;
    FlatPoint target;        // the point at the inner end of the bevel; points of short edges can share one
    FlatPoint before, after; // the directions out of the edges next to it
    int32_t smooth;          // 1: both sides share a direction
};

// A region is one solid part with its holes. Its points, rings and caps follow those of the region before.
struct OutlinePlan {
    std::vector<RimPoint> points;
    std::vector<uint32_t> ringEnds;    // into `points`; the solid is on the left of every ring
    std::vector<uint32_t> regionRings; // for each region the number of rings up to its end
    std::vector<uint32_t> caps;        // triangles between the targets, into `points`
    std::vector<uint32_t> regionCaps;  // for each region the length of `caps` up to its end
    int holes = 0;
    float bevel = 0;     // smaller than asked if the shape is too thin
    std::string failure; // empty: it worked
};

// `ends` are where the outlines in `points` end; they can go either way. `eps` is the smallest length that counts, and
// `smooth` the cosine of the widest bend with one direction for both sides.
OutlinePlan planOutlines(std::span<const FlatPoint> points, std::span<const uint32_t> ends, float eps, float bevel, float smooth);

} // namespace nemi::fledge
