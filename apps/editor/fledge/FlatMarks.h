#pragma once
// What Studio draws over a scene: lines, rings, arrows and crosses at places of the world that keep their size in pixels, the box of the
// selected object, the circle of a brush, the rectangle of a selection; and small lines in the world itself. Written in Fledge
// (flat_marks.fdg).
#include "apps/editor/fledge/Handles.h"

namespace nemi::fledge {

enum class MarkKind : int32_t { Line, Ring, Arrow, Cross, Stroke }; // Stroke: from a to b in pixels of the picture
struct FlatMark {
    render::float3 a, b;
    float width, size; // in pixels
    uint32_t color;
    MarkKind kind = MarkKind::Line;
    int32_t parts = 16; // of a ring
};
std::vector<FlatTriangle> markDrawing(const HandleView& view, std::span<const FlatMark> marks);

std::vector<FlatTriangle> boxDrawing(const HandleView& view, std::span<const render::float3, 8> corners);

struct BrushRing {
    render::float3 center;
    float radius;
    int32_t ball, fills; // for volumes
};
std::vector<FlatTriangle> brushDrawing(const HandleView& view, const BrushRing& brush);

// Corners in shares of the picture.
std::vector<FlatTriangle> marqueeDrawing(float w, float h, float ax, float ay, float bx, float by);

struct SceneLine {
    render::float3 a, b;
    uint32_t color;
};
std::vector<SceneLine> lightLines(std::span<const float> lights); // the place and the reach of each

struct NatureArrow {
    render::float3 at;
    float dx, dz, strength;
    int32_t fire;
};
std::vector<SceneLine> natureLines(std::span<const NatureArrow> arrows);

// Around what was found on the map; `left` goes from 1 to 0.
struct MapFlash {
    float lift;
    uint32_t fill, edge;
};
MapFlash flashAt(float left);

uint32_t fieldColor(int kind, int amount);         // of a resource
uint32_t borderColor(unsigned char letter, bool picked); // of a region

} // namespace nemi::fledge
