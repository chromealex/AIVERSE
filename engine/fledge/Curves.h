#pragma once
// Curves, and the surfaces that a flat outline makes when it moves along one, blends into others or turns around an
// axis. Written in Fledge (curves.fdg). For building models, not for the render loop.
#include "MeshEdit.h"

namespace nemi::fledge {

enum class CurveKind : int32_t {
    Line,       // through the points, with round corners if `radius` is not 0
    CatmullRom, // through the points, smooth
    Bezier,     // anchor, handle, handle, anchor ...
    Circle,     // takes no points
    Points,     // as they are
};

struct CurveStyle {
    CurveKind kind;
    int32_t closed, flat; // flat 1: in x and y, else what is flat lies in x and z
    int32_t steps;        // of each piece
    float radius, arc;    // arc: in degrees
    EditPlace centre;
    int32_t mirrored; // 1: an end on the axis x = 0 meets it at a right angle
    int32_t resample; // 0, or how many points at equal distances
    float offset;     // to the right of the way
    int32_t moved;    // 1: use `offset`
};

struct CurveResult {
    std::vector<EditPlace> points; // without a failure 2 to 4096
    std::vector<float> lengths;    // how far along each point is; for a closed curve also the way back to the first
    std::string failure;           // empty: it worked
};

CurveResult drawCurve(std::span<const EditPlace> points, const CurveStyle& style);

struct FlatPoint {
    float x, y;
};

struct SurfaceVertex {
    EditPlace position, normal;
    float u, v; // across from 0 to 1, along in metres
};

struct SurfaceMesh {
    std::vector<SurfaceVertex> vertices;
    std::vector<uint32_t> indices;
    std::string failure; // empty: it worked
};

// An outline is given against the clock, if it is closed. In the styles 1 stands for yes.
struct SweepStyle {
    float twist;           // over the whole way
    FlatPoint first, last; // the sizes at the ends
    EditPlace up;
    int32_t fixed; // `up` gives the direction of the outline
    int32_t openOutline, closedPath;
    int32_t smooth, caps;
};

SurfaceMesh sweepOutline(std::span<const FlatPoint> outline, std::span<const EditPlace> path, std::span<const float> lengths, const SweepStyle& style);

struct LoftSection {
    EditPlace at;
    float x, y, z, w; // its direction, a quaternion
    FlatPoint size;
    int32_t points; // of its outline
};

struct LoftStyle {
    int32_t samples; // of every outline
    int32_t steps;   // from a section to the next; 1: straight
    int32_t openOutline;
    int32_t smooth, caps;
};

// The outlines of all sections lie one after the other.
SurfaceMesh loftOutlines(std::span<const FlatPoint> outlines, std::span<const LoftSection> sections, const LoftStyle& style);

struct LatheStyle {
    int32_t segments;
    float angle;
    int32_t full; // a whole turn
    int32_t openOutline;
    int32_t smooth, caps;
};

SurfaceMesh turnOutline(std::span<const FlatPoint> outline, const LatheStyle& style);

} // namespace nemi::fledge
